/**
 * ===========================================================================
 * @file    uart_protocol.c
 * @brief   串口指令解析驱动实现
 * ===========================================================================
 * 本模块实现 USART1 的中断接收、环形缓冲区管理和指令解析。
 *
 * 工作流程:
 *   1. USART1 RXNE 中断将收到的字节存入环形缓冲区
 *   2. UART_Process() 在主循环中调用，扫描缓冲区提取完整帧
 *   3. 解析帧内容，匹配已注册命令并执行回调
 *
 * 帧格式: $CMD,PARAM1,PARAM2,...#
 *   - 帧头 '$' 开始
 *   - 帧尾 '#' 结束
 *   - 参数以 ',' 分隔
 *   - 第一个字段为命令名，后续为参数
 * ===========================================================================
 */

#include "uart_protocol.h"
#include "stm32f103.h"
#include "board_config.h"
#include "gpio_utils.h"

#include <string.h>
#include <stdio.h>
#include <stdarg.h>

/* ===========================================================================
 * 内部常量
 * =========================================================================== */

/** @brief 最大可注册命令数 */
#define MAX_CMD_ENTRIES  16

/** @brief 帧缓冲区数量 (可缓存的完整帧数) */
#define FRAME_QUEUE_SIZE 4

/* ===========================================================================
 * 内部数据结构
 * =========================================================================== */

/** @brief 接收环形缓冲区 */
static volatile uint8_t g_rx_buf[UART_RX_BUF_SIZE];
static volatile uint16_t g_rx_head = 0;  /* 写入位置 (ISR) */
static volatile uint16_t g_rx_tail = 0;  /* 读取位置 (主循环) */

/** @brief 帧提取缓冲区 */
static char g_frame_buf[FRAME_QUEUE_SIZE][UART_CMD_MAX_LEN];
static volatile uint8_t g_frame_head = 0;
static volatile uint8_t g_frame_tail = 0;
static volatile uint8_t g_frame_count = 0;

/** @brief 帧组装临时缓冲区 */
static char g_assembly_buf[UART_CMD_MAX_LEN];
static uint16_t g_assembly_idx = 0;
static uint8_t g_frame_active = 0;  /* 正在接收帧 (已收到 '$') */

/** @brief 命令注册表 */
static UART_CmdEntry_t g_cmd_table[MAX_CMD_ENTRIES];
static uint8_t g_cmd_count = 0;

/** @brief 格式化输出缓冲区 */
static char g_printf_buf[UART_TX_BUF_SIZE];

/* ===========================================================================
 * 内部辅助函数
 * =========================================================================== */

/**
 * @brief  环形缓冲区写入一个字节
 * @param  data  要写入的字节
 * @return 0 成功, -1 缓冲区满
 */
static int RingBuf_Write(uint8_t data)
{
    uint16_t next = (g_rx_head + 1) % UART_RX_BUF_SIZE;
    if (next == g_rx_tail) {
        return -1; /* 缓冲区满 */
    }
    g_rx_buf[g_rx_head] = data;
    g_rx_head = next;
    return 0;
}

/**
 * @brief  环形缓冲区读取一个字节
 * @param  data  指向读取结果的指针
 * @return 0 成功, -1 缓冲区空
 */
static int RingBuf_Read(uint8_t *data)
{
    if (g_rx_head == g_rx_tail) {
        return -1; /* 缓冲区空 */
    }
    *data = g_rx_buf[g_rx_tail];
    g_rx_tail = (g_rx_tail + 1) % UART_RX_BUF_SIZE;
    return 0;
}

/**
 * @brief  发送单个字符 (阻塞)
 * @param  ch  要发送的字符
 */
static void UART_SendChar(char ch)
{
    /* 等待发送数据寄存器空 */
    while (!(UART_INSTANCE->SR & USART_SR_TXE)) {
    }
    UART_INSTANCE->DR = (uint32_t)ch;
}

/**
 * @brief  字符转大写
 * @param  ch  输入字符
 * @return 大写字符
 */
static char ToUpper(char ch)
{
    if (ch >= 'a' && ch <= 'z') {
        return ch - ('a' - 'A');
    }
    return ch;
}

/**
 * @brief  解析并执行指令
 * @param  frame  完整的帧字符串 (不含 '$' 和 '#')
 */
static void UART_ExecuteFrame(const char *frame)
{
    UART_Command_t cmd;
    memset(&cmd, 0, sizeof(cmd));

    /* 解析命令名和参数 */
    char buf[UART_CMD_MAX_LEN];
    strncpy(buf, frame, UART_CMD_MAX_LEN - 1);
    buf[UART_CMD_MAX_LEN - 1] = '\0';

    /* 使用 strtok 分割字段 */
    char *token = strtok(buf, ",");
    if (token == (void *)0) {
        return;
    }

    /* 复制命令名 (转大写) */
    for (uint8_t i = 0; token[i] && i < sizeof(cmd.cmd) - 1; i++) {
        cmd.cmd[i] = ToUpper(token[i]);
    }

    /* 解析参数 */
    cmd.param_count = 0;
    while ((token = strtok((void *)0, ",")) != (void *)0 &&
           cmd.param_count < 8) {
        strncpy(cmd.params[cmd.param_count], token, 15);
        cmd.params[cmd.param_count][15] = '\0';
        cmd.param_count++;
    }

    /* 查找并执行命令 */
    for (uint8_t i = 0; i < g_cmd_count; i++) {
        if (strcmp(cmd.cmd, g_cmd_table[i].name) == 0) {
            if (g_cmd_table[i].callback != (void *)0) {
                g_cmd_table[i].callback(&cmd);
            }
            return;
        }
    }

    /* 未找到匹配命令 */
    UART_Printf("[ERR] Unknown command: %s\r\n", cmd.cmd);
}

/* ===========================================================================
 * 公共 API 实现
 * =========================================================================== */

UART_Status_t UART_Init(void)
{
    /* ---- 使能外设时钟 ---- */
    UART_RCC_EN();  /* USART1 时钟 */
    GPIO_EnableClock(UART_TX_PORT);  /* GPIOA 时钟 */

    /* ---- 配置 GPIO ---- */
    /* PA9 (TX): 复用推挽输出, 50MHz */
    GPIO_SetMode(UART_TX_PORT, UART_TX_PIN, GPIO_MODE_AF_PP_50M);
    /* PA10 (RX): 浮空输入 */
    GPIO_SetMode(UART_RX_PORT, UART_RX_PIN, GPIO_MODE_INPUT_FLOAT);

    /* ---- 配置 USART1 ---- */
    /* 波特率: 115200
     * BRR = fck / baudrate = 72000000 / 115200 = 625 = 0x271
     */
    UART_INSTANCE->BRR = APB2_FREQ_HZ / UART_BAUDRATE;

    /* 配置: 8 数据位, 无校验, 1 停止位 */
    UART_INSTANCE->CR2 &= ~USART_CR2_STOP_Msk;
    UART_INSTANCE->CR2 |= USART_CR2_STOP_1;

    /* 使能: 发送、接收、RXNE 中断、USART */
    UART_INSTANCE->CR1 = USART_CR1_TE | USART_CR1_RE |
                          USART_CR1_RXNEIE | USART_CR1_UE;

    /* ---- 配置 NVIC ---- */
    NVIC_SetPriority(UART_IRQn, PRIO_UART);
    NVIC_EnableIRQ(UART_IRQn);

    /* ---- 初始化内部数据 ---- */
    g_rx_head = 0;
    g_rx_tail = 0;
    g_frame_head = 0;
    g_frame_tail = 0;
    g_frame_count = 0;
    g_assembly_idx = 0;
    g_frame_active = 0;
    g_cmd_count = 0;

    return UART_OK;
}

UART_Status_t UART_RegisterCommands(const UART_CmdEntry_t *entries, uint8_t entry_count)
{
    if (entries == (void *)0 || g_cmd_count + entry_count > MAX_CMD_ENTRIES) {
        return UART_ERROR;
    }

    for (uint8_t i = 0; i < entry_count; i++) {
        g_cmd_table[g_cmd_count++] = entries[i];
    }

    return UART_OK;
}

void UART_SendString(const char *str)
{
    if (str == (void *)0) {
        return;
    }

    while (*str) {
        UART_SendChar(*str++);
    }

    /* 等待最后一个字节发送完成 */
    while (!(UART_INSTANCE->SR & USART_SR_TC)) {
    }
}

void UART_Printf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vsnprintf(g_printf_buf, sizeof(g_printf_buf), fmt, args);
    va_end(args);

    UART_SendString(g_printf_buf);
}

void UART_Process(void)
{
    /* ---- 第一步: 从环形缓冲区提取完整帧 ---- */
    uint8_t data;
    while (RingBuf_Read(&data) == 0) {
        char ch = (char)data;

        if (ch == UART_FRAME_HEADER) {
            /* 收到帧头，开始新帧 */
            g_frame_active = 1;
            g_assembly_idx = 0;
        } else if (ch == UART_FRAME_TAIL && g_frame_active) {
            /* 收到帧尾，帧组装完成 */
            g_frame_active = 0;
            g_assembly_buf[g_assembly_idx] = '\0';

            /* 存入帧队列 */
            if (g_frame_count < FRAME_QUEUE_SIZE) {
                strncpy(g_frame_buf[g_frame_head], g_assembly_buf,
                        UART_CMD_MAX_LEN - 1);
                g_frame_buf[g_frame_head][UART_CMD_MAX_LEN - 1] = '\0';
                g_frame_head = (g_frame_head + 1) % FRAME_QUEUE_SIZE;
                g_frame_count++;
            }
        } else if (g_frame_active) {
            /* 帧数据 */
            if (g_assembly_idx < UART_CMD_MAX_LEN - 1) {
                g_assembly_buf[g_assembly_idx++] = ch;
            }
        }
    }

    /* ---- 第二步: 处理帧队列中的指令 ---- */
    while (g_frame_count > 0) {
        UART_ExecuteFrame(g_frame_buf[g_frame_tail]);
        g_frame_tail = (g_frame_tail + 1) % FRAME_QUEUE_SIZE;
        g_frame_count--;
    }
}

uint8_t UART_GetPendingFrames(void)
{
    return g_frame_count;
}

void UART_PrintHelp(void)
{
    UART_SendString("\r\n======= Command List =======\r\n");
    for (uint8_t i = 0; i < g_cmd_count; i++) {
        UART_Printf("  %-12s - %s\r\n",
                     g_cmd_table[i].name,
                     g_cmd_table[i].help);
    }
    UART_SendString("============================\r\n");
    UART_SendString("Format: $CMD,PARAM1,PARAM2,...#\r\n\r\n");
}

void UART_IRQHandler(void)
{
    /* 检查 RXNE 中断标志 */
    if (UART_INSTANCE->SR & USART_SR_RXNE) {
        uint8_t data = (uint8_t)(UART_INSTANCE->DR & 0xFF);
        RingBuf_Write(data);
    }

    /* 清除溢出错误标志 */
    if (UART_INSTANCE->SR & USART_SR_ORE) {
        (void)UART_INSTANCE->DR; /* 读 DR 清除 ORE */
    }
}