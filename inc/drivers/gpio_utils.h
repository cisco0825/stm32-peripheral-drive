/**
 * ===========================================================================
 * @file    gpio_utils.h
 * @brief   GPIO 操作工具函数
 * ===========================================================================
 * 提供 GPIO 引脚配置、读写等通用操作的内联函数和宏。
 * 所有外设驱动模块共享此文件来操作 GPIO。
 * ===========================================================================
 */

#ifndef __GPIO_UTILS_H
#define __GPIO_UTILS_H

#include "stm32f103.h"
#include "board_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  配置 GPIO 引脚模式
 * @param  port  GPIO 端口指针 (如 GPIOA)
 * @param  pin   引脚编号 (0-15)
 * @param  mode  模式值 (4 位, 参见 stm32f103.h 中 GPIO_MODE_xxx 定义)
 *
 * @note   Pin 0-7 使用 CRL 寄存器, Pin 8-15 使用 CRH 寄存器。
 *         每个引脚占用 4 位配置位。
 */
static inline void GPIO_SetMode(GPIO_TypeDef *port, uint32_t pin, uint32_t mode)
{
    uint32_t pos;
    uint32_t shift;

    /* 计算引脚在寄存器中的位置 */
    for (pos = 0; pos < 16; pos++) {
        if (pin & (1UL << pos)) {
            shift = (pos & 0x07) * 4; /* 每个引脚占 4 位 */

            if (pos < 8) {
                /* CRL: 配置 Pin 0-7 */
                port->CRL &= ~(0xFUL << shift);
                port->CRL |= (mode & 0xFUL) << shift;
            } else {
                /* CRH: 配置 Pin 8-15 */
                port->CRH &= ~(0xFUL << shift);
                port->CRH |= (mode & 0xFUL) << shift;
            }
        }
    }
}

/**
 * @brief  设置 GPIO 引脚输出高电平
 * @param  port  GPIO 端口指针
 * @param  pin   引脚掩码 (可 OR 组合多个引脚)
 */
static inline void GPIO_SetPin(GPIO_TypeDef *port, uint32_t pin)
{
    port->BSRR = pin;
}

/**
 * @brief  设置 GPIO 引脚输出低电平
 * @param  port  GPIO 端口指针
 * @param  pin   引脚掩码
 */
static inline void GPIO_ClearPin(GPIO_TypeDef *port, uint32_t pin)
{
    port->BRR = pin;
}

/**
 * @brief  翻转 GPIO 引脚输出电平
 * @param  port  GPIO 端口指针
 * @param  pin   引脚掩码
 */
static inline void GPIO_TogglePin(GPIO_TypeDef *port, uint32_t pin)
{
    port->ODR ^= pin;
}

/**
 * @brief  读取 GPIO 引脚输入电平
 * @param  port  GPIO 端口指针
 * @param  pin   引脚掩码
 * @return 0 表示低电平, 非 0 表示高电平
 */
static inline uint32_t GPIO_ReadPin(GPIO_TypeDef *port, uint32_t pin)
{
    return (port->IDR & pin);
}

/**
 * @brief  使能 GPIO 端口时钟
 * @param  port  GPIO 端口指针
 */
static inline void GPIO_EnableClock(GPIO_TypeDef *port)
{
    if (port == GPIOA) {
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    } else if (port == GPIOB) {
        RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    } else if (port == GPIOC) {
        RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* __GPIO_UTILS_H */