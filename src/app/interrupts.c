/**
 * ===========================================================================
 * @file    interrupts.c
 * @brief   中断服务函数实现
 * ===========================================================================
 * 本文件集中定义所有中断服务函数 (ISR)。
 * 中断向量表中的 weak 符号在此被覆盖。
 *
 * 已实现的中断:
 *   - SysTick_Handler: 系统滴答 (1ms)，驱动 LED 更新
 *   - USART1_IRQHandler: 串口接收，调用 UART 驱动处理
 * ===========================================================================
 */

#include "stm32f103.h"
#include "board_config.h"
#include "led_control.h"
#include "uart_protocol.h"

/* 外部变量声明 (定义在 system_stm32f103.c 中) */
extern volatile uint32_t g_sys_tick_ms;

/* ===========================================================================
 * 中断服务函数
 * =========================================================================== */

/**
 * @brief  SysTick 中断处理函数
 * @note   每 1ms 触发一次 (由 SystemInit 配置)
 *         主要功能:
 *           1. 递增系统滴答计数器
 *           2. 驱动 LED 闪烁/呼吸效果
 */
void SysTick_Handler(void)
{
    /* 递增系统滴答计数器 */
    g_sys_tick_ms++;

    /* 更新 LED 状态 (闪烁/呼吸) */
    LED_Update();
}

/**
 * @brief  USART1 中断处理函数
 * @note   处理串口接收中断，将数据存入环形缓冲区
 */
void USART1_IRQHandler(void)
{
    UART_IRQHandler();
}