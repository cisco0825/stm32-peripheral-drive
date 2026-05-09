/**
 * ===========================================================================
 * @file    uart_protocol.h
 * @brief   串口指令解析驱动
 * ===========================================================================
 * 本模块提供基于 USART1 的串口通信和指令解析功能。
 *
 * 协议格式:
 *   $CMD,PARAM1,PARAM2,...#
 *
 * 示例指令:
 *   $SERVO,1,90#        - 设置舵机1角度为90°
 *   $LED,1,ON#          - 打开 LED1
 *   $ADC,0#             - 查询 ADC 通道 0 的值
 *   $STATUS#            - 查询系统状态
 *   $HELP#              - 显示帮助信息
 *
 * 特性:
 *   - 中断接收，环形缓冲区存储
 *   - 帧头 '$' / 帧尾 '#' 自动提取完整帧
 *   - 命令注册机制，易于扩展自定义指令
 *   - 支持最多 8 个参数的指令
 * ===========================================================================
 */

#ifndef __UART_PROTOCOL_H
#define __UART_PROTOCOL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ===========================================================================
 * 类型定义
 * =========================================================================== */

/**
 * @brief  串口状态码
 */
typedef enum {
    UART_OK      = 0,  /*!< 操作成功 */
    UART_ERROR   = 1,  /*!< 通用错误 */
    UART_BUSY    = 2,  /*!< 忙碌 */
    UART_TIMEOUT = 3,  /*!< 超时 */
} UART_Status_t;

/**
 * @brief  解析后的指令结构体
 */
typedef struct {
    char     cmd[16];       /*!< 指令名称 (大写) */
    char     params[8][16]; /*!< 参数数组，最多 8 个参数 */
    uint8_t  param_count;   /*!< 实际参数个数 */
} UART_Command_t;

/**
 * @brief  命令回调函数类型
 * @param  cmd  指向解析后的指令结构体
 */
typedef void (*UART_CmdCallback_t)(const UART_Command_t *cmd);

/**
 * @brief  命令注册表条目
 */
typedef struct {
    const char          *name;     /*!< 命令名称字符串 */
    const char          *help;     /*!< 帮助信息字符串 */
    UART_CmdCallback_t   callback; /*!< 回调函数指针 */
} UART_CmdEntry_t;

/**
 * @brief  串口事件回调函数类型
 */
typedef void (*UART_RxCallback_t)(uint8_t data);

/* ===========================================================================
 * 公共 API
 * =========================================================================== */

/**
 * @brief  初始化串口驱动
 * @note   配置 USART1 为 115200-8N1，使能 RXNE 中断。
 *         同时配置 PA9 (TX) 和 PA10 (RX) 为复用功能。
 * @return UART_OK 成功
 */
UART_Status_t UART_Init(void);

/**
 * @brief  注册自定义命令
 * @param  entries      命令条目数组
 * @param  entry_count  数组元素个数
 * @return UART_OK 成功, UART_ERROR 超出最大注册数
 */
UART_Status_t UART_RegisterCommands(const UART_CmdEntry_t *entries, uint8_t entry_count);

/**
 * @brief  发送字符串 (阻塞方式)
 * @param  str  要发送的字符串 (以 '\0' 结尾)
 */
void UART_SendString(const char *str);

/**
 * @brief  发送格式化字符串 (类似 sprintf)
 * @param  fmt  格式化字符串
 * @param  ...  可变参数
 * @note   内部使用 256 字节缓冲区，超过将被截断
 */
void UART_Printf(const char *fmt, ...);

/**
 * @brief  处理接收到的数据并解析指令
 * @note   应在主循环中周期性调用。当检测到完整帧时，
 *         自动查找并执行对应的注册命令回调。
 */
void UART_Process(void);

/**
 * @brief  获取接收缓冲区中的待处理帧数
 * @return 待处理帧数
 */
uint8_t UART_GetPendingFrames(void);

/**
 * @brief  显示所有已注册命令的帮助信息
 */
void UART_PrintHelp(void);

/**
 * @brief  中断服务函数 (由 interrupts.c 调用)
 * @note   仅供内部使用，用户不应直接调用
 */
void UART_IRQHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* __UART_PROTOCOL_H */