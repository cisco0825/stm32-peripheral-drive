/**
 * ===========================================================================
 * @file    main.c
 * @brief   STM32F103 通用外设驱动库 - 主程序
 * ===========================================================================
 * 本文件是应用程序入口，演示如何使用各驱动模块：
 *
 * 功能概述:
 *   1. PWM 舵机控制 - 通过串口指令控制舵机角度
 *   2. ADC 数据采集 - 周期性采集电位器和温度传感器数据
 *   3. 串口指令解析 - 接收并解析 $CMD,PARAM# 格式的指令
 *   4. LED 联动控制 - 根据系统状态自动切换 LED 显示效果
 *
 * 支持的串口指令:
 *   $SERVO,<ch>,<angle>#   - 设置舵机角度 (ch: 0-1, angle: 0-180)
 *   $LED,<id>,<mode>#      - 设置 LED 模式 (id: 0-3, mode: OFF/ON/BLINK/BREATH)
 *   $ADC,<ch>#             - 查询 ADC 通道数据
 *   $STATUS#               - 查询系统状态
 *   $HELP#                 - 显示帮助信息
 *
 * 连接方式 (115200-8N1):
 *   发送: $HELP#
 *   发送: $SERVO,0,90#     (舵机1 转到 90°)
 *   发送: $ADC,0#          (查询电位器值)
 * ===========================================================================
 */

#include "stm32f103.h"
#include "board_config.h"
#include "pwm_servo.h"
#include "adc_sensor.h"
#include "uart_protocol.h"
#include "led_control.h"

#include <string.h>
#include <stdlib.h>

/* ===========================================================================
 * 外部变量声明
 * =========================================================================== */

/** @brief 系统滴答计数器 (定义在 system_stm32f103.c) */
extern volatile uint32_t g_sys_tick_ms;

/* ===========================================================================
 * 串口命令回调函数
 * =========================================================================== */

/**
 * @brief  舵机控制命令回调
 * @param  cmd  指令结构体: $SERVO,<ch>,<angle>#
 */
static void Cmd_Servo(const UART_Command_t *cmd)
{
    if (cmd->param_count < 2) {
        UART_Printf("[ERR] Usage: $SERVO,<ch>,<angle>#\r\n");
        UART_Printf("  ch: 0=Servo1(PA6), 1=Servo2(PA7)\r\n");
        UART_Printf("  angle: 0-180\r\n");
        return;
    }

    uint8_t ch = (uint8_t)atoi(cmd->params[0]);
    uint16_t angle = (uint16_t)atoi(cmd->params[1]);

    if (ch >= SERVO_CHANNEL_COUNT) {
        UART_Printf("[ERR] Invalid channel: %d (max: %d)\r\n", ch,
                     SERVO_CHANNEL_COUNT - 1);
        return;
    }

    Servo_Status_t ret = Servo_SetAngle((Servo_Channel_t)ch, angle);
    if (ret == SERVO_OK) {
        UART_Printf("[OK] Servo%d -> %d°\r\n", ch + 1, angle);
    } else {
        UART_Printf("[ERR] Servo set failed\r\n");
    }
}

/**
 * @brief  LED 控制命令回调
 * @param  cmd  指令结构体: $LED,<id>,<mode>#
 */
static void Cmd_LED(const UART_Command_t *cmd)
{
    if (cmd->param_count < 2) {
        UART_Printf("[ERR] Usage: $LED,<id>,<mode>#\r\n");
        UART_Printf("  id: 0-3 (LED1-LED3, BUILTIN)\r\n");
        UART_Printf("  mode: OFF/ON/BLINK/BREATH\r\n");
        return;
    }

    uint8_t id = (uint8_t)atoi(cmd->params[0]);
    const char *mode_str = cmd->params[1];

    if (id >= LED_ID_COUNT) {
        UART_Printf("[ERR] Invalid LED id: %d (max: %d)\r\n", id,
                     LED_ID_COUNT - 1);
        return;
    }

    LED_Status_t ret = LED_OK;

    if (strcmp(mode_str, "OFF") == 0 || strcmp(mode_str, "off") == 0) {
        ret = LED_Off((LED_ID_t)id);
    } else if (strcmp(mode_str, "ON") == 0 || strcmp(mode_str, "on") == 0) {
        ret = LED_On((LED_ID_t)id);
    } else if (strcmp(mode_str, "BLINK") == 0 || strcmp(mode_str, "blink") == 0) {
        uint16_t period = 500;
        if (cmd->param_count >= 3) {
            period = (uint16_t)atoi(cmd->params[2]);
        }
        ret = LED_SetBlink((LED_ID_t)id, period);
    } else if (strcmp(mode_str, "BREATH") == 0 || strcmp(mode_str, "breath") == 0) {
        uint16_t period = 2000;
        if (cmd->param_count >= 3) {
            period = (uint16_t)atoi(cmd->params[2]);
        }
        ret = LED_SetBreath((LED_ID_t)id, period);
    } else {
        UART_Printf("[ERR] Unknown mode: %s\r\n", mode_str);
        return;
    }

    if (ret == LED_OK) {
        UART_Printf("[OK] LED%d -> %s\r\n", id + 1, mode_str);
    } else {
        UART_Printf("[ERR] LED set failed\r\n");
    }
}

/**
 * @brief  ADC 查询命令回调
 * @param  cmd  指令结构体: $ADC,<ch>#
 */
static void Cmd_ADC(const UART_Command_t *cmd)
{
    if (cmd->param_count < 1) {
        UART_Printf("[ERR] Usage: $ADC,<ch>#\r\n");
        UART_Printf("  ch: 0=Potentiometer, 1=Temperature\r\n");
        return;
    }

    uint8_t ch = (uint8_t)atoi(cmd->params[0]);

    if (ch >= ADC_CH_COUNT) {
        UART_Printf("[ERR] Invalid ADC channel: %d\r\n", ch);
        return;
    }

    /* 触发一次新的转换 */
    ADC_Sensor_Start((ADC_Channel_t)ch);

    uint16_t raw = ADC_Sensor_GetRaw((ADC_Channel_t)ch);
    uint16_t mv = ADC_Sensor_GetVoltage_mV((ADC_Channel_t)ch);
    uint8_t percent = ADC_Sensor_GetPercent((ADC_Channel_t)ch);

    const char *ch_name = (ch == 0) ? "Potentiometer" : "Temperature";
    UART_Printf("[ADC] CH%d (%s): raw=%d, %dmV, %d%%\r\n",
                ch, ch_name, raw, mv, percent);
}

/**
 * @brief  系统状态查询命令回调
 * @param  cmd  指令结构体: $STATUS#
 */
static void Cmd_Status(const UART_Command_t *cmd)
{
    (void)cmd; /* 未使用 */

    UART_SendString("\r\n======= System Status =======\r\n");
    UART_Printf("  Uptime:     %lu ms\r\n", (unsigned long)g_sys_tick_ms);
    UART_Printf("  SysClock:   %lu MHz\r\n", (unsigned long)(SYSCLK_FREQ_HZ / 1000000));

    /* 舵机状态 */
    UART_Printf("  Servo1:     %d° (%dus)\r\n",
                Servo_GetAngle(SERVO_CH1), Servo_GetPulse(SERVO_CH1));
    UART_Printf("  Servo2:     %d° (%dus)\r\n",
                Servo_GetAngle(SERVO_CH2), Servo_GetPulse(SERVO_CH2));

    /* ADC 状态 */
    UART_Printf("  ADC_CH0:    raw=%d, %dmV\r\n",
                ADC_Sensor_GetRaw(ADC_CH_POT),
                ADC_Sensor_GetVoltage_mV(ADC_CH_POT));
    UART_Printf("  ADC_CH1:    raw=%d, %dmV\r\n",
                ADC_Sensor_GetRaw(ADC_CH_TEMP),
                ADC_Sensor_GetVoltage_mV(ADC_CH_TEMP));

    /* LED 状态 */
    static const char *mode_names[] = {"OFF", "ON", "BLINK", "BREATH"};
    for (uint8_t i = 0; i < LED_ID_COUNT; i++) {
        UART_Printf("  LED%d:       %s\r\n", i + 1,
                     mode_names[LED_GetMode((LED_ID_t)i)]);
    }

    UART_SendString("=============================\r\n\r\n");
}

/**
 * @brief  帮助命令回调
 * @param  cmd  指令结构体: $HELP#
 */
static void Cmd_Help(const UART_Command_t *cmd)
{
    (void)cmd;
    UART_PrintHelp();
}

/* ===========================================================================
 * 命令注册表
 * =========================================================================== */

static const UART_CmdEntry_t g_commands[] = {
    { "SERVO",  "Set servo angle:      $SERVO,<ch>,<angle>#",    Cmd_Servo  },
    { "LED",    "Set LED mode:         $LED,<id>,<mode>#",       Cmd_LED    },
    { "ADC",    "Read ADC channel:     $ADC,<ch>#",              Cmd_ADC    },
    { "STATUS", "Show system status:   $STATUS#",                Cmd_Status },
    { "HELP",   "Show help:            $HELP#",                  Cmd_Help   },
};

/* ===========================================================================
 * 主函数
 * =========================================================================== */

/**
 * @brief  应用程序入口
 *
 * @note   初始化流程:
 *         1. SystemInit() 已由启动代码调用 (时钟 + SysTick)
 *         2. 初始化各驱动模块
 *         3. 注册串口命令
 *         4. 进入主循环
 *
 *         主循环任务:
 *         - 周期性采集 ADC 数据 (每 100ms)
 *         - 处理串口指令
 *         - LED 由 SysTick 中断自动驱动
 */
int main(void)
{
    /* =======================================================================
     * 第一阶段: 驱动初始化
     * ======================================================================= */

    /* 初始化 LED 驱动 (配置 GPIO 推挽输出) */
    LED_Init();

    /* 上电指示: LED1 常亮表示系统启动 */
    LED_On(LED_ID_1);

    /* 初始化串口驱动 (115200-8N1, 中断接收) */
    UART_Init();

    /* 初始化 PWM 舵机驱动 (TIM3, 50Hz, 两通道) */
    Servo_Init();

    /* 初始化 ADC 传感器驱动 (ADC1, 双通道) */
    ADC_Sensor_Init();

    /* =======================================================================
     * 第二阶段: 注册串口命令
     * ======================================================================= */

    uint8_t cmd_count = sizeof(g_commands) / sizeof(g_commands[0]);
    UART_RegisterCommands(g_commands, cmd_count);

    /* =======================================================================
     * 第三阶段: 启动完成，发送欢迎信息
     * ======================================================================= */

    UART_SendString("\r\n");
    UART_SendString("================================================\r\n");
    UART_SendString("  STM32F103 Peripheral Drive Library v1.0\r\n");
    UART_SendString("  Build: " __DATE__ " " __TIME__ "\r\n");
    UART_SendString("  MCU:   STM32F103C8T6 @ 72MHz\r\n");
    UART_SendString("================================================\r\n");
    UART_SendString("Type $HELP# to see available commands.\r\n\r\n");

    /* LED2 慢闪表示正常运行 */
    LED_SetBlink(LED_ID_2, 1000);

    /* =======================================================================
     * 第四阶段: 主循环
     * ======================================================================= */

    uint32_t last_adc_tick = 0;

    while (1) {
        /* ---- 处理串口指令 ---- */
        UART_Process();

        /* ---- 周期性 ADC 采集 (每 100ms) ---- */
        if ((g_sys_tick_ms - last_adc_tick) >= 100) {
            last_adc_tick = g_sys_tick_ms;

            /* 采集所有 ADC 通道 */
            ADC_Sensor_Start(ADC_CH_POT);
            ADC_Sensor_Start(ADC_CH_TEMP);
        }
    }

    /* main 不应返回 */
    return 0;
}