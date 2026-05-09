/**
 * ===========================================================================
 * @file    system_stm32f103.c
 * @brief   STM32F103 系统初始化
 * ===========================================================================
 * 本文件实现系统级初始化：
 *   1. 时钟树配置 (HSE -> PLL -> 72MHz)
 *   2. Flash 等待周期配置
 *   3. SysTick 定时器初始化 (1ms 滴答)
 *   4. 全局变量 SysTick 计数器维护
 *
 * 本文件由启动代码 startup_stm32f103.s 中的 Reset_Handler 调用。
 * ===========================================================================
 */

#include "stm32f103.h"
#include "board_config.h"

/* ===========================================================================
 * 全局变量
 * =========================================================================== */

/** @brief 系统滴答计数器 (每 1ms 递增一次) */
volatile uint32_t g_sys_tick_ms = 0;

/* ===========================================================================
 * 函数实现
 * =========================================================================== */

/**
 * @brief  系统时钟配置
 * @note   配置流程:
 *         1. 使能 HSE (外部 8MHz 晶振)
 *         2. 配置 Flash 等待周期 (72MHz 需要 2 个等待周期)
 *         3. 配置 PLL = HSE × 9 = 72MHz
 *         4. 设置 AHB/APB1/APB2 总线分频
 *         5. 使能 PLL 并切换系统时钟源
 */
static void SystemClock_Config(void)
{
    /* ---- 使能 HSE (外部高速晶振) ---- */
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY)) {
        /* 等待 HSE 就绪 */
    }

    /* ---- 配置 Flash 等待周期 ---- */
    /* 72MHz 时需要 2 个等待周期，同时使能预取缓冲区 */
    FLASH->ACR = FLASH_ACR_LATENCY_2 | FLASH_ACR_PRFTBE;

    /* ---- 配置总线分频 ---- */
    /* AHB 不分频 (72MHz), APB1 2分频 (36MHz), APB2 不分频 (72MHz) */
    RCC->CFGR &= ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk);
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;  /* APB1 = AHB/2 = 36MHz */

    /* ---- 配置 ADC 分频 ---- */
    /* APB2/6 = 72MHz/6 = 12MHz (ADC 时钟不超过 14MHz) */
    RCC->CFGR &= ~RCC_CFGR_ADCPRE_Msk;
    RCC->CFGR |= RCC_CFGR_ADCPRE_DIV6;

    /* ---- 配置 PLL ---- */
    /* PLL 源: HSE, 倍频系数: ×9 -> 8MHz × 9 = 72MHz */
    RCC->CFGR &= ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMULL_Msk);
    RCC->CFGR |= RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9;

    /* ---- 使能 PLL ---- */
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY)) {
        /* 等待 PLL 锁定 */
    }

    /* ---- 切换系统时钟到 PLL ---- */
    RCC->CFGR &= ~RCC_CFGR_SW_Msk;
    RCC->CFGR |= RCC_CFGR_SW_PLL;

    /* 确认时钟源已切换 */
    while ((RCC->CFGR & RCC_CFGR_SWS_Msk) != (RCC_CFGR_SW_PLL << (RCC_CFGR_SWS_Pos - RCC_CFGR_SW_Pos))) {
        /* 等待切换完成 */
    }
}

/**
 * @brief  SysTick 初始化
 * @note   配置 SysTick 为 1ms 中断模式 (72MHz / 1000 = 72000 次/滴答)
 */
static void SysTick_Init(void)
{
    /* 重装载值 = 系统时钟 / 1000 - 1 = 71999 */
    SysTick->LOAD = (SYSCLK_FREQ_HZ / SYSTICK_FREQ_HZ) - 1;

    /* 清除当前值 */
    SysTick->VAL = 0;

    /* 使能 SysTick: 使用处理器时钟, 使能中断 */
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;
}

/**
 * @brief  系统初始化函数 (由启动代码调用)
 * @note   此函数在 main() 之前执行，完成时钟和基础外设初始化。
 */
void SystemInit(void)
{
    /* 配置 NVIC 优先级分组: 全部 4 位用于抢占优先级 */
    NVIC_SetPriorityGrouping(NVIC_PRIORITY_GROUP);

    /* 配置系统时钟为 72MHz */
    SystemClock_Config();

    /* 初始化 SysTick (1ms 滴答) */
    SysTick_Init();

    /* 使能 AFIO 时钟 (部分外设需要) */
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
}

/**
 * @brief  获取系统运行时间 (毫秒)
 * @return 自系统启动以来的毫秒数
 */
uint32_t HAL_GetTick(void)
{
    return g_sys_tick_ms;
}

/**
 * @brief  毫秒延时 (阻塞方式)
 * @param  ms  延时毫秒数
 */
void Delay_ms(uint32_t ms)
{
    uint32_t start = g_sys_tick_ms;
    while ((g_sys_tick_ms - start) < ms) {
        /* 等待 */
    }
}

/**
 * @brief  微秒延时 (粗略延时，基于循环)
 * @param  us  延时微秒数
 * @note   在 72MHz 下，每个循环约 0.14us，延时不精确但足够使用
 */
void Delay_us(uint32_t us)
{
    /* 粗略实现: 72MHz 下约 9 个周期/循环 */
    us *= 9;
    while (us--) {
        __asm volatile("nop");
    }
}