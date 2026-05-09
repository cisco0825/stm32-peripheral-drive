/**
 * ===========================================================================
 * @file    stm32f103.h
 * @brief   STM32F103 外设寄存器定义 (精简版)
 * ===========================================================================
 * 本文件定义了 STM32F103 中容量器件所有外设的寄存器结构体和基地址宏。
 * 基于 ST 参考手册 RM0008 编写，仅包含本项目使用的外设。
 *
 * 支持的外设: RCC, GPIO, TIM, ADC, USART, DMA, AFIO, EXTI, FLASH, PWR
 *
 * 参考文档: ST RM0008 - STM32F101xx/102xx/103xx/105xx/107xx Reference Manual
 * ===========================================================================
 */

#ifndef __STM32F103_H
#define __STM32F103_H

#include "core_cm3.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ===========================================================================
 * 中断号定义 (IRQn)
 * =========================================================================== */
typedef enum {
    /* Cortex-M3 处理器异常编号 */
    NonMaskableInt_IRQn     = -14,
    HardFault_IRQn          = -13,
    MemoryManagement_IRQn   = -12,
    BusFault_IRQn           = -11,
    UsageFault_IRQn         = -10,
    SVCall_IRQn             = -5,
    DebugMonitor_IRQn       = -4,
    PendSV_IRQn             = -2,
    SysTick_IRQn            = -1,

    /* STM32F103 中容量器件外设中断编号 */
    WWDG_IRQn               = 0,
    PVD_IRQn                = 1,
    TAMPER_IRQn             = 2,
    RTC_IRQn                = 3,
    FLASH_IRQn              = 4,
    RCC_IRQn                = 5,
    EXTI0_IRQn              = 6,
    EXTI1_IRQn              = 7,
    EXTI2_IRQn              = 8,
    EXTI3_IRQn              = 9,
    EXTI4_IRQn              = 10,
    DMA1_Channel1_IRQn      = 11,
    DMA1_Channel2_IRQn      = 12,
    DMA1_Channel3_IRQn      = 13,
    DMA1_Channel4_IRQn      = 14,
    DMA1_Channel5_IRQn      = 15,
    DMA1_Channel6_IRQn      = 16,
    DMA1_Channel7_IRQn      = 17,
    ADC1_2_IRQn             = 18,
    TIM1_BRK_IRQn           = 24,
    TIM1_UP_IRQn            = 25,
    TIM1_TRG_COM_IRQn       = 26,
    TIM1_CC_IRQn            = 27,
    TIM2_IRQn               = 28,
    TIM3_IRQn               = 29,
    TIM4_IRQn               = 30,
    I2C1_EV_IRQn            = 31,
    I2C1_ER_IRQn            = 32,
    I2C2_EV_IRQn            = 33,
    I2C2_ER_IRQn            = 34,
    SPI1_IRQn               = 35,
    SPI2_IRQn               = 36,
    USART1_IRQn             = 37,
    USART2_IRQn             = 38,
    USART3_IRQn             = 39,
    EXTI15_10_IRQn          = 40,
    RTCAlarm_IRQn           = 41,
} IRQn_Type;

/* ===========================================================================
 * RCC (复位和时钟控制) 寄存器结构体
 * ===========================================================================
 * 基地址: 0x40021000
 * =========================================================================== */
typedef struct {
    __IO uint32_t CR;        /*!< 时钟控制寄存器           (0x00) */
    __IO uint32_t CFGR;      /*!< 时钟配置寄存器           (0x04) */
    __IO uint32_t CIR;       /*!< 时钟中断寄存器           (0x08) */
    __IO uint32_t APB2RSTR;  /*!< APB2 外设复位寄存器      (0x0C) */
    __IO uint32_t APB1RSTR;  /*!< APB1 外设复位寄存器      (0x10) */
    __IO uint32_t AHBENR;    /*!< AHB 外设时钟使能寄存器   (0x14) */
    __IO uint32_t APB2ENR;   /*!< APB2 外设时钟使能寄存器  (0x18) */
    __IO uint32_t APB1ENR;   /*!< APB1 外设时钟使能寄存器  (0x1C) */
    __IO uint32_t BDCR;      /*!< 备份域控制寄存器         (0x20) */
    __IO uint32_t CSR;       /*!< 控制/状态寄存器          (0x24) */
} RCC_TypeDef;

/* ---- RCC_CR 位定义 ---- */
#define RCC_CR_HSION            (1UL << 0)    /*!< 内部高速振荡器使能 */
#define RCC_CR_HSIRDY           (1UL << 1)    /*!< 内部高速振荡器就绪 */
#define RCC_CR_HSEON            (1UL << 16)   /*!< 外部高速振荡器使能 */
#define RCC_CR_HSERDY           (1UL << 17)   /*!< 外部高速振荡器就绪 */
#define RCC_CR_PLLON            (1UL << 24)   /*!< PLL 使能 */
#define RCC_CR_PLLRDY           (1UL << 25)   /*!< PLL 就绪 */

/* ---- RCC_CFGR 位定义 ---- */
#define RCC_CFGR_SW_Pos         0U
#define RCC_CFGR_SW_Msk         (3UL << RCC_CFGR_SW_Pos)
#define RCC_CFGR_SW_HSI         (0UL << RCC_CFGR_SW_Pos)  /*!< 选择 HSI */
#define RCC_CFGR_SW_HSE         (1UL << RCC_CFGR_SW_Pos)  /*!< 选择 HSE */
#define RCC_CFGR_SW_PLL         (2UL << RCC_CFGR_SW_Pos)  /*!< 选择 PLL */

#define RCC_CFGR_SWS_Pos        2U
#define RCC_CFGR_SWS_Msk        (3UL << RCC_CFGR_SWS_Pos)

#define RCC_CFGR_HPRE_Pos       4U
#define RCC_CFGR_HPRE_Msk       (0xFUL << RCC_CFGR_HPRE_Pos)

#define RCC_CFGR_PPRE1_Pos      8U
#define RCC_CFGR_PPRE1_Msk      (7UL << RCC_CFGR_PPRE1_Pos)
#define RCC_CFGR_PPRE1_DIV2     (4UL << RCC_CFGR_PPRE1_Pos)
#define RCC_CFGR_PPRE1_DIV4     (5UL << RCC_CFGR_PPRE1_Pos)

#define RCC_CFGR_PPRE2_Pos      11U
#define RCC_CFGR_PPRE2_Msk      (7UL << RCC_CFGR_PPRE2_Pos)

#define RCC_CFGR_ADCPRE_Pos     14U
#define RCC_CFGR_ADCPRE_Msk     (3UL << RCC_CFGR_ADCPRE_Pos)
#define RCC_CFGR_ADCPRE_DIV6    (2UL << RCC_CFGR_ADCPRE_Pos)

#define RCC_CFGR_PLLSRC         (1UL << 16)   /*!< PLL 输入源: 0=HSI/2, 1=HSE */
#define RCC_CFGR_PLLXTPRE       (1UL << 17)   /*!< HSE 分频: 0=不分频, 1=2分频 */
#define RCC_CFGR_PLLMULL_Pos    18U
#define RCC_CFGR_PLLMULL_Msk    (0xFUL << RCC_CFGR_PLLMULL_Pos)
#define RCC_CFGR_PLLMULL9       (7UL << RCC_CFGR_PLLMULL_Pos) /*!< PLL 9倍频 */

/* ---- RCC_AHBENR 位定义 ---- */
#define RCC_AHBENR_DMA1EN       (1UL << 0)

/* ---- RCC_APB2ENR 位定义 ---- */
#define RCC_APB2ENR_AFIOEN      (1UL << 0)
#define RCC_APB2ENR_IOPAEN      (1UL << 2)
#define RCC_APB2ENR_IOPBEN      (1UL << 3)
#define RCC_APB2ENR_IOPCEN      (1UL << 4)
#define RCC_APB2ENR_IOPDEN      (1UL << 5)
#define RCC_APB2ENR_ADC1EN      (1UL << 9)
#define RCC_APB2ENR_TIM1EN      (1UL << 11)
#define RCC_APB2ENR_SPI1EN      (1UL << 12)
#define RCC_APB2ENR_USART1EN    (1UL << 14)

/* ---- RCC_APB1ENR 位定义 ---- */
#define RCC_APB1ENR_TIM2EN      (1UL << 0)
#define RCC_APB1ENR_TIM3EN      (1UL << 1)
#define RCC_APB1ENR_TIM4EN      (1UL << 2)
#define RCC_APB1ENR_USART2EN    (1UL << 17)
#define RCC_APB1ENR_USART3EN    (1UL << 18)
#define RCC_APB1ENR_I2C1EN      (1UL << 21)
#define RCC_APB1ENR_I2C2EN      (1UL << 22)
#define RCC_APB1ENR_PWREN       (1UL << 28)

/* ===========================================================================
 * GPIO 寄存器结构体
 * ===========================================================================
 * 基地址: GPIOA=0x40010800, GPIOB=0x40010C00, GPIOC=0x40011000
 * 每个 GPIO 端口偏移 0x400
 * =========================================================================== */
typedef struct {
    __IO uint32_t CRL;   /*!< 端口配置低寄存器  (0x00) - Pin 0~7  */
    __IO uint32_t CRH;   /*!< 端口配置高寄存器  (0x04) - Pin 8~15 */
    __IO uint32_t IDR;   /*!< 端口输入数据寄存器 (0x08) */
    __IO uint32_t ODR;   /*!< 端口输出数据寄存器 (0x0C) */
    __IO uint32_t BSRR;  /*!< 端口位设置/复位寄存器 (0x10) */
    __IO uint32_t BRR;   /*!< 端口位复位寄存器  (0x14) */
    __IO uint32_t LCKR;  /*!< 端口配置锁定寄存器 (0x18) */
} GPIO_TypeDef;

/* GPIO 模式定义 (用于 CRL/CRH 配置) */
#define GPIO_MODE_INPUT_ANALOG  0x0  /*!< 模拟输入 */
#define GPIO_MODE_INPUT_FLOAT   0x4  /*!< 浮空输入 */
#define GPIO_MODE_INPUT_PUPD    0x8  /*!< 上拉/下拉输入 */
#define GPIO_MODE_OUTPUT_PP_2M  0x2  /*!< 推挽输出, 2MHz */
#define GPIO_MODE_OUTPUT_PP_10M 0x1  /*!< 推挽输出, 10MHz */
#define GPIO_MODE_OUTPUT_PP_50M 0x3  /*!< 推挽输出, 50MHz */
#define GPIO_MODE_OUTPUT_OD_2M  0x6  /*!< 开漏输出, 2MHz */
#define GPIO_MODE_OUTPUT_OD_10M 0x5  /*!< 开漏输出, 10MHz */
#define GPIO_MODE_AF_PP_2M      0xA  /*!< 复用推挽, 2MHz */
#define GPIO_MODE_AF_PP_50M     0xB  /*!< 复用推挽, 50MHz */
#define GPIO_MODE_AF_OD_50M     0xF  /*!< 复用开漏, 50MHz */

/* GPIO 引脚编号 */
#define GPIO_PIN_0   (1UL << 0)
#define GPIO_PIN_1   (1UL << 1)
#define GPIO_PIN_2   (1UL << 2)
#define GPIO_PIN_3   (1UL << 3)
#define GPIO_PIN_4   (1UL << 4)
#define GPIO_PIN_5   (1UL << 5)
#define GPIO_PIN_6   (1UL << 6)
#define GPIO_PIN_7   (1UL << 7)
#define GPIO_PIN_8   (1UL << 8)
#define GPIO_PIN_9   (1UL << 9)
#define GPIO_PIN_10  (1UL << 10)
#define GPIO_PIN_11  (1UL << 11)
#define GPIO_PIN_12  (1UL << 12)
#define GPIO_PIN_13  (1UL << 13)
#define GPIO_PIN_14  (1UL << 14)
#define GPIO_PIN_15  (1UL << 15)

/* ===========================================================================
 * TIM (通用定时器) 寄存器结构体
 * ===========================================================================
 * 基地址: TIM1=0x40012C00, TIM2=0x40000000, TIM3=0x40000400, TIM4=0x40000800
 * =========================================================================== */
typedef struct {
    __IO uint32_t CR1;    /*!< 控制寄存器 1          (0x00) */
    __IO uint32_t CR2;    /*!< 控制寄存器 2          (0x04) */
    __IO uint32_t SMCR;   /*!< 从模式控制寄存器      (0x08) */
    __IO uint32_t DIER;   /*!< DMA/中断使能寄存器    (0x0C) */
    __IO uint32_t SR;     /*!< 状态寄存器            (0x10) */
    __IO uint32_t EGR;    /*!< 事件产生寄存器        (0x14) */
    __IO uint32_t CCMR1;  /*!< 捕获/比较模式寄存器 1 (0x18) */
    __IO uint32_t CCMR2;  /*!< 捕获/比较模式寄存器 2 (0x1C) */
    __IO uint32_t CCER;   /*!< 捕获/比较使能寄存器   (0x20) */
    __IO uint32_t CNT;    /*!< 计数器                (0x24) */
    __IO uint32_t PSC;    /*!< 预分频器              (0x28) */
    __IO uint32_t ARR;    /*!< 自动重装载寄存器      (0x2C) */
    __IO uint32_t RCR;    /*!< 重复计数寄存器 (TIM1) (0x30) */
    __IO uint32_t CCR1;   /*!< 捕获/比较寄存器 1     (0x34) */
    __IO uint32_t CCR2;   /*!< 捕获/比较寄存器 2     (0x38) */
    __IO uint32_t CCR3;   /*!< 捕获/比较寄存器 3     (0x3C) */
    __IO uint32_t CCR4;   /*!< 捕获/比较寄存器 4     (0x40) */
    __IO uint32_t BDTR;   /*!< 断开和死区寄存器(TIM1)(0x44) */
    __IO uint32_t DCR;    /*!< DMA 控制寄存器        (0x48) */
    __IO uint32_t DMAR;   /*!< DMA 连续模式地址寄存器(0x4C) */
} TIM_TypeDef;

/* ---- TIM_CR1 位定义 ---- */
#define TIM_CR1_CEN             (1UL << 0)    /*!< 计数器使能 */
#define TIM_CR1_UDIS            (1UL << 1)    /*!< 更新禁止 */
#define TIM_CR1_URS             (1UL << 2)    /*!< 更新请求源 */
#define TIM_CR1_OPM             (1UL << 3)    /*!< 单脉冲模式 */
#define TIM_CR1_DIR             (1UL << 4)    /*!< 计数方向: 0=上, 1=下 */
#define TIM_CR1_CMS_Pos         5U
#define TIM_CR1_CMS_Msk         (3UL << TIM_CR1_CMS_Pos)
#define TIM_CR1_ARPE            (1UL << 7)    /*!< 自动重装载预装载使能 */

/* ---- TIM_CR2 位定义 ---- */
#define TIM_CR2_CCDS            (1UL << 3)    /*!< 捕获/比较 DMA 选择 */
#define TIM_CR2_MMS_Pos         4U
#define TIM_CR2_MMS_Msk         (7UL << TIM_CR2_MMS_Pos)
#define TIM_CR2_CCPC            (1UL << 0)    /*!< 捕获/比较预装载控制 */

/* ---- TIM_CCMR1 输出模式位定义 ---- */
#define TIM_CCMR1_OC1M_Pos      4U
#define TIM_CCMR1_OC1M_Msk      (7UL << TIM_CCMR1_OC1M_Pos)
#define TIM_CCMR1_OC1M_PWM1     (6UL << TIM_CCMR1_OC1M_Pos) /*!< PWM 模式 1 */
#define TIM_CCMR1_OC1M_PWM2     (7UL << TIM_CCMR1_OC1M_Pos) /*!< PWM 模式 2 */
#define TIM_CCMR1_OC1PE         (1UL << 3)    /*!< 输出比较 1 预装载使能 */
#define TIM_CCMR1_OC2M_Pos      12U
#define TIM_CCMR1_OC2M_Msk      (7UL << TIM_CCMR1_OC2M_Pos)
#define TIM_CCMR1_OC2M_PWM1     (6UL << TIM_CCMR1_OC2M_Pos)
#define TIM_CCMR1_OC2PE         (1UL << 11)

/* ---- TIM_CCER 位定义 ---- */
#define TIM_CCER_CC1E           (1UL << 0)    /*!< 通道 1 输出使能 */
#define TIM_CCER_CC1P           (1UL << 1)    /*!< 通道 1 极性: 0=高有效 */
#define TIM_CCER_CC2E           (1UL << 4)    /*!< 通道 2 输出使能 */
#define TIM_CCER_CC2P           (1UL << 5)    /*!< 通道 2 极性 */
#define TIM_CCER_CC3E           (1UL << 8)
#define TIM_CCER_CC3P           (1UL << 9)
#define TIM_CCER_CC4E           (1UL << 12)
#define TIM_CCER_CC4P           (1UL << 13)

/* ---- TIM_BDTR 位定义 ---- */
#define TIM_BDTR_MOE            (1UL << 15)   /*!< 主输出使能 (仅高级定时器) */
#define TIM_BDTR_AOE            (1UL << 14)   /*!< 自动输出使能 */

/* ---- TIM_EGR 位定义 ---- */
#define TIM_EGR_UG              (1UL << 0)    /*!< 产生更新事件 */

/* ---- TIM_SR 位定义 ---- */
#define TIM_SR_UIF              (1UL << 0)    /*!< 更新中断标志 */

/* ---- TIM_DIER 位定义 ---- */
#define TIM_DIER_UIE            (1UL << 0)    /*!< 更新中断使能 */

/* ===========================================================================
 * ADC (模数转换器) 寄存器结构体
 * ===========================================================================
 * 基地址: ADC1=0x40012400
 * =========================================================================== */
typedef struct {
    __IO uint32_t SR;     /*!< 状态寄存器               (0x00) */
    __IO uint32_t CR1;    /*!< 控制寄存器 1             (0x04) */
    __IO uint32_t CR2;    /*!< 控制寄存器 2             (0x08) */
    __IO uint32_t SMPR1;  /*!< 采样时间寄存器 1         (0x0C) */
    __IO uint32_t SMPR2;  /*!< 采样时间寄存器 2         (0x10) */
    __IO uint32_t JOFR1;  /*!< 注入通道数据偏移寄存器 1 (0x14) */
    __IO uint32_t JOFR2;  /*!< 注入通道数据偏移寄存器 2 (0x18) */
    __IO uint32_t JOFR3;  /*!< 注入通道数据偏移寄存器 3 (0x1C) */
    __IO uint32_t JOFR4;  /*!< 注入通道数据偏移寄存器 4 (0x20) */
    __IO uint32_t HTR;    /*!< 看门狗高阈值寄存器       (0x24) */
    __IO uint32_t LTR;    /*!< 看门狗低阈值寄存器       (0x28) */
    __IO uint32_t SQR1;   /*!< 规则序列寄存器 1         (0x2C) */
    __IO uint32_t SQR2;   /*!< 规则序列寄存器 2         (0x30) */
    __IO uint32_t SQR3;   /*!< 规则序列寄存器 3         (0x34) */
    __IO uint32_t JSQR;   /*!< 注入序列寄存器           (0x38) */
    __IO uint32_t JDR1;   /*!< 注入数据寄存器 1         (0x3C) */
    __IO uint32_t JDR2;   /*!< 注入数据寄存器 2         (0x40) */
    __IO uint32_t JDR3;   /*!< 注入数据寄存器 3         (0x44) */
    __IO uint32_t JDR4;   /*!< 注入数据寄存器 4         (0x48) */
    __IO uint32_t DR;     /*!< 规则数据寄存器           (0x4C) */
} ADC_TypeDef;

/* ---- ADC_SR 位定义 ---- */
#define ADC_SR_AWD              (1UL << 0)    /*!< 模拟看门狗标志 */
#define ADC_SR_EOC              (1UL << 1)    /*!< 转换结束标志 */
#define ADC_SR_JEOC             (1UL << 2)    /*!< 注入转换结束 */
#define ADC_SR_JSTRT            (1UL << 3)    /*!< 注入通道开始 */
#define ADC_SR_STRT             (1UL << 4)    /*!< 规则通道开始 */

/* ---- ADC_CR1 位定义 ---- */
#define ADC_CR1_EOCIE           (1UL << 5)    /*!< EOC 中断使能 */
#define ADC_CR1_SCAN             (1UL << 8)    /*!< 扫描模式 */
#define ADC_CR1_DISCEN          (1UL << 11)   /*!< 不连续模式使能 */

/* ---- ADC_CR2 位定义 ---- */
#define ADC_CR2_ADON            (1UL << 0)    /*!< ADC 开关: 上电/开始转换 */
#define ADC_CR2_CONT            (1UL << 1)    /*!< 连续转换模式 */
#define ADC_CR2_CAL             (1UL << 2)    /*!< A/D 校准 */
#define ADC_CR2_RSTCAL          (1UL << 3)    /*!< 复位校准 */
#define ADC_CR2_DMA             (1UL << 8)    /*!< DMA 模式使能 */
#define ADC_CR2_EXTTRIG         (1UL << 20)   /*!< 外部触发使能 */
#define ADC_CR2_EXTSEL_Pos      17U
#define ADC_CR2_EXTSEL_Msk      (7UL << ADC_CR2_EXTSEL_Pos)
#define ADC_CR2_EXTSEL_SWSTART  (7UL << ADC_CR2_EXTSEL_Pos) /*!< SWSTART 触发 */
#define ADC_CR2_SWSTART         (1UL << 22)   /*!< 开始转换 */

/* ---- ADC_SMPR2 位定义 (采样时间) ---- */
/* 每通道 3 位: 000=1.5, 001=7.5, 010=13.5, 011=28.5, 100=41.5, 101=55.5, 110=71.5, 111=239.5 周期 */
#define ADC_SMPR2_SMP0_Pos      0U
#define ADC_SMPR2_SMP0_239_5    (7UL << ADC_SMPR2_SMP0_Pos)  /*!< 239.5 周期 (最慢) */

/* ---- ADC_SQR3 位定义 ---- */
#define ADC_SQR3_SQ1_Pos        0U
#define ADC_SQR3_SQ1_Msk        (0x1FUL << ADC_SQR3_SQ1_Pos)

/* ---- ADC_SQR1 位定义 ---- */
#define ADC_SQR1_L_Pos          20U
#define ADC_SQR1_L_Msk          (0xFUL << ADC_SQR1_L_Pos)
#define ADC_SQR1_L_1CONV        (0UL << ADC_SQR1_L_Pos)  /*!< 1 次转换 */

/* ===========================================================================
 * USART (通用同步异步收发器) 寄存器结构体
 * ===========================================================================
 * 基地址: USART1=0x40013800, USART2=0x40004400, USART3=0x40004800
 * =========================================================================== */
typedef struct {
    __IO uint32_t SR;     /*!< 状态寄存器       (0x00) */
    __IO uint32_t DR;     /*!< 数据寄存器       (0x04) */
    __IO uint32_t BRR;    /*!< 波特率寄存器     (0x08) */
    __IO uint32_t CR1;    /*!< 控制寄存器 1     (0x0C) */
    __IO uint32_t CR2;    /*!< 控制寄存器 2     (0x10) */
    __IO uint32_t CR3;    /*!< 控制寄存器 3     (0x14) */
    __IO uint32_t GTPR;   /*!< 保护时间和预分频 (0x18) */
} USART_TypeDef;

/* ---- USART_SR 位定义 ---- */
#define USART_SR_PE             (1UL << 0)    /*!< 奇偶校验错误 */
#define USART_SR_FE             (1UL << 1)    /*!< 帧错误 */
#define USART_SR_NE             (1UL << 2)    /*!< 噪声检测标志 */
#define USART_SR_ORE            (1UL << 3)    /*!< 溢出错误 */
#define USART_SR_IDLE           (1UL << 4)    /*!< 空闲线检测 */
#define USART_SR_RXNE           (1UL << 5)    /*!< 接收数据寄存器非空 */
#define USART_SR_TC             (1UL << 6)    /*!< 发送完成 */
#define USART_SR_TXE            (1UL << 7)    /*!< 发送数据寄存器空 */

/* ---- USART_CR1 位定义 ---- */
#define USART_CR1_RE            (1UL << 2)    /*!< 接收使能 */
#define USART_CR1_TE            (1UL << 3)    /*!< 发送使能 */
#define USART_CR1_IDLEIE        (1UL << 4)    /*!< 空闲中断使能 */
#define USART_CR1_RXNEIE        (1UL << 5)    /*!< RXNE 中断使能 */
#define USART_CR1_TCIE          (1UL << 6)    /*!< TC 中断使能 */
#define USART_CR1_TXEIE         (1UL << 7)    /*!< TXE 中断使能 */
#define USART_CR1_UE            (1UL << 13)   /*!< USART 使能 */

/* ---- USART_CR2 位定义 ---- */
#define USART_CR2_STOP_Pos      12U
#define USART_CR2_STOP_Msk      (3UL << USART_CR2_STOP_Pos)
#define USART_CR2_STOP_1        (0UL << USART_CR2_STOP_Pos)  /*!< 1 位停止位 */
#define USART_CR2_STOP_2        (2UL << USART_CR2_STOP_Pos)  /*!< 2 位停止位 */

/* ===========================================================================
 * DMA (直接内存访问) 寄存器结构体
 * ===========================================================================
 * 基地址: DMA1=0x40020000
 * =========================================================================== */
typedef struct {
    __IO uint32_t ISR;    /*!< 中断状态寄存器    (0x00) */
    __IO uint32_t IFCR;   /*!< 中断标志清除寄存器(0x04) */
} DMA_TypeDef;

typedef struct {
    __IO uint32_t CCR;    /*!< 通道配置寄存器    (0x00) */
    __IO uint32_t CNDTR;  /*!< 传输数量寄存器    (0x04) */
    __IO uint32_t CPAR;   /*!< 外设地址寄存器    (0x08) */
    __IO uint32_t CMAR;   /*!< 内存地址寄存器    (0x0C) */
} DMA_Channel_TypeDef;

/* ---- DMA_CCR 位定义 ---- */
#define DMA_CCR_EN              (1UL << 0)    /*!< 通道使能 */
#define DMA_CCR_TCIE            (1UL << 1)    /*!< 传输完成中断使能 */
#define DMA_CCR_HTIE            (1UL << 2)    /*!< 半传输中断使能 */
#define DMA_CCR_TEIE            (1UL << 3)    /*!< 传输错误中断使能 */
#define DMA_CCR_DIR             (1UL << 4)    /*!< 方向: 0=外设->存储, 1=存储->外设 */
#define DMA_CCR_CIRC            (1UL << 5)    /*!< 循环模式 */
#define DMA_CCR_PINC            (1UL << 6)    /*!< 外设地址自增 */
#define DMA_CCR_MINC            (1UL << 7)    /*!< 内存地址自增 */
#define DMA_CCR_PSIZE_Pos       8U
#define DMA_CCR_PSIZE_32BIT     (2UL << DMA_CCR_PSIZE_Pos)
#define DMA_CCR_MSIZE_Pos       10U
#define DMA_CCR_MSIZE_32BIT     (2UL << DMA_CCR_MSIZE_Pos)
#define DMA_CCR_PL_Pos          12U
#define DMA_CCR_PL_HIGH         (2UL << DMA_CCR_PL_Pos)

/* ===========================================================================
 * FLASH 寄存器结构体
 * ===========================================================================
 * 基地址: 0x40022000
 * =========================================================================== */
typedef struct {
    __IO uint32_t ACR;     /*!< Flash 访问控制寄存器 (0x00) */
    __IO uint32_t KEYR;    /*!< 键寄存器            (0x04) */
    __IO uint32_t OPTKEYR; /*!< 选项键寄存器        (0x08) */
    __IO uint32_t SR;      /*!< 状态寄存器          (0x0C) */
    __IO uint32_t CR;      /*!< 控制寄存器          (0x10) */
    __IO uint32_t AR;      /*!< 地址寄存器          (0x14) */
    uint32_t RESERVED;
    __IO uint32_t OBR;     /*!< 选项字节寄存器      (0x1C) */
    __IO uint32_t WRPR;    /*!< 写保护寄存器        (0x20) */
} FLASH_TypeDef;

/* ---- FLASH_ACR 位定义 ---- */
#define FLASH_ACR_LATENCY_Pos   0U
#define FLASH_ACR_LATENCY_Msk   (7UL << FLASH_ACR_LATENCY_Pos)
#define FLASH_ACR_LATENCY_0     (0UL << FLASH_ACR_LATENCY_Pos)  /*!< 0 等待 */
#define FLASH_ACR_LATENCY_1     (1UL << FLASH_ACR_LATENCY_Pos)  /*!< 1 等待 */
#define FLASH_ACR_LATENCY_2     (2UL << FLASH_ACR_LATENCY_Pos)  /*!< 2 等待 */
#define FLASH_ACR_PRFTBE        (1UL << 4)    /*!< 预取缓冲区使能 */

/* ===========================================================================
 * AFIO (复用功能 I/O) 寄存器结构体
 * ===========================================================================
 * 基地址: 0x40010000
 * =========================================================================== */
typedef struct {
    __IO uint32_t EVCR;       /*!< 事件控制寄存器       (0x00) */
    __IO uint32_t MAPR;       /*!< 复用重映射和调试I/O  (0x04) */
    __IO uint32_t EXTICR[4];  /*!< 外部中断配置寄存器   (0x08-0x14) */
    uint32_t RESERVED;
    __IO uint32_t MAPR2;      /*!< 复用重映射寄存器 2   (0x1C) */
} AFIO_TypeDef;

/* ===========================================================================
 * PWR (电源控制) 寄存器结构体
 * ===========================================================================
 * 基地址: 0x40007000
 * =========================================================================== */
typedef struct {
    __IO uint32_t CR;   /*!< 电源控制寄存器 (0x00) */
    __IO uint32_t CSR;  /*!< 电源控制/状态寄存器 (0x04) */
} PWR_TypeDef;

/* ===========================================================================
 * 外设基地址
 * =========================================================================== */
#define PERIPH_BASE         (0x40000000UL)
#define APB1_BASE           (PERIPH_BASE)
#define APB2_BASE           (PERIPH_BASE + 0x10000UL)
#define AHB_BASE            (PERIPH_BASE + 0x20000UL)

/* APB2 外设 */
#define AFIO_BASE           (APB2_BASE + 0x0000UL)
#define GPIOA_BASE          (APB2_BASE + 0x0800UL)
#define GPIOB_BASE          (APB2_BASE + 0x0C00UL)
#define GPIOC_BASE          (APB2_BASE + 0x1000UL)
#define ADC1_BASE           (APB2_BASE + 0x2400UL)
#define TIM1_BASE           (APB2_BASE + 0x2C00UL)
#define USART1_BASE         (APB2_BASE + 0x3800UL)

/* APB1 外设 */
#define TIM2_BASE           (APB1_BASE + 0x0000UL)
#define TIM3_BASE           (APB1_BASE + 0x0400UL)
#define TIM4_BASE           (APB1_BASE + 0x0800UL)
#define USART2_BASE         (APB1_BASE + 0x4400UL)
#define USART3_BASE         (APB1_BASE + 0x4800UL)
#define PWR_BASE            (APB1_BASE + 0x7000UL)

/* AHB 外设 */
#define DMA1_BASE           (AHB_BASE + 0x0000UL)
#define DMA1_Channel1_BASE  (AHB_BASE + 0x0008UL)
#define DMA1_Channel2_BASE  (AHB_BASE + 0x001CUL)
#define DMA1_Channel3_BASE  (AHB_BASE + 0x0030UL)
#define DMA1_Channel4_BASE  (AHB_BASE + 0x0044UL)
#define DMA1_Channel5_BASE  (AHB_BASE + 0x0058UL)
#define DMA1_Channel6_BASE  (AHB_BASE + 0x006CUL)
#define DMA1_Channel7_BASE  (AHB_BASE + 0x0080UL)
#define FLASH_R_BASE        (AHB_BASE + 0x2000UL)

/* ===========================================================================
 * 外设实例指针
 * =========================================================================== */
#define RCC         ((RCC_TypeDef *)      APB1_BASE + 0x1000) /* 0x40021000 */
#define GPIOA       ((GPIO_TypeDef *)     GPIOA_BASE)
#define GPIOB       ((GPIO_TypeDef *)     GPIOB_BASE)
#define GPIOC       ((GPIO_TypeDef *)     GPIOC_BASE)
#define AFIO        ((AFIO_TypeDef *)     AFIO_BASE)
#define TIM1        ((TIM_TypeDef *)      TIM1_BASE)
#define TIM2        ((TIM_TypeDef *)      TIM2_BASE)
#define TIM3        ((TIM_TypeDef *)      TIM3_BASE)
#define TIM4        ((TIM_TypeDef *)      TIM4_BASE)
#define ADC1        ((ADC_TypeDef *)      ADC1_BASE)
#define USART1      ((USART_TypeDef *)    USART1_BASE)
#define USART2      ((USART_TypeDef *)    USART2_BASE)
#define USART3      ((USART_TypeDef *)    USART3_BASE)
#define DMA1        ((DMA_TypeDef *)      DMA1_BASE)
#define DMA1_CH1    ((DMA_Channel_TypeDef *)DMA1_Channel1_BASE)
#define DMA1_CH2    ((DMA_Channel_TypeDef *)DMA1_Channel2_BASE)
#define DMA1_CH3    ((DMA_Channel_TypeDef *)DMA1_Channel3_BASE)
#define DMA1_CH4    ((DMA_Channel_TypeDef *)DMA1_Channel4_BASE)
#define DMA1_CH5    ((DMA_Channel_TypeDef *)DMA1_Channel5_BASE)
#define DMA1_CH6    ((DMA_Channel_TypeDef *)DMA1_Channel6_BASE)
#define DMA1_CH7    ((DMA_Channel_TypeDef *)DMA1_Channel7_BASE)
#define FLASH       ((FLASH_TypeDef *)    FLASH_R_BASE)
#define PWR         ((PWR_TypeDef *)      PWR_BASE)

/* 注意: RCC 基地址实际上是 0x40021000，上面用宏计算可能有误，直接修正 */
#undef RCC
#define RCC         ((RCC_TypeDef *)      0x40021000UL)

#ifdef __cplusplus
}
#endif

#endif /* __STM32F103_H */