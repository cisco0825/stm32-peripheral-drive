/**
 * ===========================================================================
 * @file    core_cm3.h
 * @brief   ARM Cortex-M3 核心外设寄存器定义 (精简版)
 * ===========================================================================
 * 本文件基于 ARM CMSIS 标准，定义了 Cortex-M3 核心外设 (NVIC, SysTick,
 * SCB 等) 的寄存器结构体和访问宏。仅包含本项目实际使用的部分。
 *
 * 参考文档: ARM Cortex-M3 Technical Reference Manual (DDI0337E)
 * ===========================================================================
 */

#ifndef __CORE_CM3_H
#define __CORE_CM3_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ===========================================================================
 * 编译器抽象
 * =========================================================================== */
#define __IO    volatile       /*!< 可读可写寄存器 */
#define __I     volatile const /*!< 只读寄存器 */
#define __O     volatile       /*!< 只写寄存器 */

/* ===========================================================================
 * NVIC (嵌套向量中断控制器) 寄存器结构体
 * ===========================================================================
 * 基地址: 0xE000E100
 * =========================================================================== */
typedef struct {
    __IO uint32_t ISER[8];  /*!< 中断使能寄存器 (0x000-0x01C) */
    uint32_t RESERVED0[24];
    __IO uint32_t ICER[8];  /*!< 中断清除使能寄存器 (0x080-0x09C) */
    uint32_t RESERVED1[24];
    __IO uint32_t ISPR[8];  /*!< 中断挂起寄存器 (0x100-0x11C) */
    uint32_t RESERVED2[24];
    __IO uint32_t ICPR[8];  /*!< 中断清除挂起寄存器 (0x180-0x19C) */
    uint32_t RESERVED3[24];
    __IO uint32_t IABR[8];  /*!< 中断活动位寄存器 (0x200-0x21C) */
    uint32_t RESERVED4[56];
    __IO uint8_t  IP[240];  /*!< 中断优先级寄存器 (0x300-0x3EF) */
    uint32_t RESERVED5[644];
    __O  uint32_t STIR;     /*!< 软件触发中断寄存器 (0xE00) */
} NVIC_Type;

/* ===========================================================================
 * SCB (系统控制块) 寄存器结构体
 * ===========================================================================
 * 基地址: 0xE000ED00
 * =========================================================================== */
typedef struct {
    __I  uint32_t CPUID;    /*!< CPU ID 寄存器 (0x000) */
    __IO uint32_t ICSR;     /*!< 中断控制和状态寄存器 (0x004) */
    __IO uint32_t VTOR;     /*!< 向量表偏移寄存器 (0x008) */
    __IO uint32_t AIRCR;    /*!< 应用中断和复位控制寄存器 (0x00C) */
    __IO uint32_t SCR;      /*!< 系统控制寄存器 (0x010) */
    __IO uint32_t CCR;      /*!< 配置和控制寄存器 (0x014) */
    __IO uint8_t  SHP[12];  /*!< 系统处理程序优先级寄存器 (0x018-0x023) */
    __IO uint32_t SHCSR;    /*!< 系统处理程序控制和状态寄存器 (0x024) */
    __IO uint32_t CFSR;     /*!< 可配置故障状态寄存器 (0x028) */
    __IO uint32_t HFSR;     /*!< 硬故障状态寄存器 (0x02C) */
    __IO uint32_t DFSR;     /*!< 调试故障状态寄存器 (0x030) */
    __IO uint32_t MMFAR;    /*!< 内存管理故障地址寄存器 (0x034) */
    __IO uint32_t BFAR;     /*!< 总线故障地址寄存器 (0x038) */
    __IO uint32_t AFSR;     /*!< 辅助故障状态寄存器 (0x03C) */
} SCB_Type;

/* SCB_AIRCR 位定义 */
#define SCB_AIRCR_VECTKEY_Pos       16U
#define SCB_AIRCR_VECTKEY_Msk       (0xFFFFUL << SCB_AIRCR_VECTKEY_Pos)
#define SCB_AIRCR_PRIGROUP_Pos      8U
#define SCB_AIRCR_PRIGROUP_Msk      (7UL << SCB_AIRCR_PRIGROUP_Pos)

/* ===========================================================================
 * SysTick (系统滴答定时器) 寄存器结构体
 * ===========================================================================
 * 基地址: 0xE000E010
 * =========================================================================== */
typedef struct {
    __IO uint32_t CTRL;     /*!< 控制和状态寄存器 (0x000) */
    __IO uint32_t LOAD;     /*!< 重装载值寄存器 (0x004) */
    __IO uint32_t VAL;      /*!< 当前值寄存器 (0x008) */
    __I  uint32_t CALIB;    /*!< 校准值寄存器 (0x00C) */
} SysTick_Type;

/* SysTick_CTRL 位定义 */
#define SysTick_CTRL_ENABLE_Pos     0U
#define SysTick_CTRL_ENABLE_Msk     (1UL << SysTick_CTRL_ENABLE_Pos)
#define SysTick_CTRL_TICKINT_Pos    1U
#define SysTick_CTRL_TICKINT_Msk    (1UL << SysTick_CTRL_TICKINT_Pos)
#define SysTick_CTRL_CLKSOURCE_Pos  2U
#define SysTick_CTRL_CLKSOURCE_Msk  (1UL << SysTick_CTRL_CLKSOURCE_Pos)
#define SysTick_CTRL_COUNTFLAG_Pos  16U
#define SysTick_CTRL_COUNTFLAG_Msk  (1UL << SysTick_CTRL_COUNTFLAG_Pos)

/* SysTick_LOAD 位定义 */
#define SysTick_LOAD_RELOAD_Msk     (0x00FFFFFFUL)

/* ===========================================================================
 * 基地址定义
 * =========================================================================== */
#define SCS_BASE        (0xE000E000UL)  /*!< 系统控制空间基地址 */
#define SysTick_BASE    (SCS_BASE + 0x0010UL)
#define NVIC_BASE       (SCS_BASE + 0x0100UL)
#define SCB_BASE        (SCS_BASE + 0x0D00UL)

/* ===========================================================================
 * 外设实例指针
 * =========================================================================== */
#define SCB         ((SCB_Type *)SCB_BASE)
#define SysTick     ((SysTick_Type *)SysTick_BASE)
#define NVIC        ((NVIC_Type *)NVIC_BASE)

/* ===========================================================================
 * NVIC 操作内联函数
 * =========================================================================== */

/**
 * @brief  使能指定中断
 * @param  IRQn  中断号 (正数为外设中断)
 */
static inline void NVIC_EnableIRQ(int32_t IRQn)
{
    NVIC->ISER[(uint32_t)IRQn >> 5] = (1UL << ((uint32_t)IRQn & 0x1F));
}

/**
 * @brief  禁用指定中断
 * @param  IRQn  中断号
 */
static inline void NVIC_DisableIRQ(int32_t IRQn)
{
    NVIC->ICER[(uint32_t)IRQn >> 5] = (1UL << ((uint32_t)IRQn & 0x1F));
}

/**
 * @brief  设置中断优先级 (STM32F103 使用 4 位优先级)
 * @param  IRQn      中断号
 * @param  priority  优先级值 (0-15, 数值越小优先级越高)
 */
static inline void NVIC_SetPriority(int32_t IRQn, uint32_t priority)
{
    if (IRQn >= 0) {
        NVIC->IP[(uint32_t)IRQn] = (uint8_t)((priority << 4) & 0xFF);
    } else {
        SCB->SHP[(uint32_t)(IRQn & 0xF) - 4] = (uint8_t)((priority << 4) & 0xFF);
    }
}

/**
 * @brief  设置优先级分组
 * @param  priority_group  优先级分组值 (0-7)
 *         - 0: 抢占优先级 0 位, 子优先级 4 位
 *         - 3: 抢占优先级 2 位, 子优先级 2 位 (推荐)
 *         - 4: 抢占优先级 3 位, 子优先级 1 位
 *         - 7: 抢占优先级 4 位, 子优先级 0 位
 */
static inline void NVIC_SetPriorityGrouping(uint32_t priority_group)
{
    uint32_t reg = SCB->AIRCR;
    reg &= ~(SCB_AIRCR_VECTKEY_Msk | SCB_AIRCR_PRIGROUP_Msk);
    reg |= (0x5FAUL << SCB_AIRCR_VECTKEY_Pos) |
           ((priority_group & 0x07UL) << SCB_AIRCR_PRIGROUP_Pos);
    SCB->AIRCR = reg;
}

#ifdef __cplusplus
}
#endif

#endif /* __CORE_CM3_H */