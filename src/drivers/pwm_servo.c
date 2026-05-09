/**
 * ===========================================================================
 * @file    pwm_servo.c
 * @brief   PWM 舵机控制驱动实现
 * ===========================================================================
 * 本模块使用 TIM3 的 CH1/CH2 产生 50Hz PWM 信号来控制舵机。
 *
 * 工作原理:
 *   - TIM3 配置为向上计数模式，ARR = 19999 (20ms 周期)
 *   - 预分频 PSC = 71 (72MHz -> 1MHz，1 计数 = 1us)
 *   - CCR1/CCR2 控制脉宽 (500us ~ 2500us 对应 0° ~ 180°)
 *
 * 舵机控制公式:
 *   pulse_us = min_pulse + (angle / max_angle) * (max_pulse - min_pulse)
 *   CCR = pulse_us (因为 1 计数 = 1us)
 * ===========================================================================
 */

#include "pwm_servo.h"
#include "stm32f103.h"
#include "board_config.h"
#include "gpio_utils.h"

/* ===========================================================================
 * 内部数据
 * =========================================================================== */

/** @brief 舵机通道句柄数组 */
static Servo_Handle_t g_servos[SERVO_CHANNEL_COUNT];

/** @brief 默认舵机配置 */
static const Servo_Config_t g_servo_config = {
    .min_pulse_us = SERVO_MIN_PULSE_US,  /* 500us  -> 0°   */
    .max_pulse_us = SERVO_MAX_PULSE_US,  /* 2500us -> 180° */
    .min_angle    = SERVO_MIN_ANGLE,     /* 0° */
    .max_angle    = SERVO_MAX_ANGLE,     /* 180° */
};

/* ===========================================================================
 * 内部辅助函数
 * =========================================================================== */

/**
 * @brief  角度转脉宽 (微秒)
 * @param  angle  目标角度 (0-180)
 * @return 对应的脉宽值 (微秒)
 */
static uint16_t Servo_AngleToPulse(uint16_t angle)
{
    if (angle > g_servo_config.max_angle) {
        angle = g_servo_config.max_angle;
    }

    /* 线性映射: pulse = min + angle * (max - min) / max_angle */
    uint32_t range = g_servo_config.max_pulse_us - g_servo_config.min_pulse_us;
    uint32_t pulse = g_servo_config.min_pulse_us +
                     (uint32_t)angle * range / g_servo_config.max_angle;

    return (uint16_t)pulse;
}

/**
 * @brief  设置指定通道的 PWM 比较值
 * @param  ch         舵机通道
 * @param  pulse_us   脉宽 (微秒)
 */
static void Servo_SetCCR(Servo_Channel_t ch, uint16_t pulse_us)
{
    switch (ch) {
    case SERVO_CH1:
        SERVO1_TIM_CCR = pulse_us;
        break;
    case SERVO_CH2:
        SERVO2_TIM_CCR = pulse_us;
        break;
    default:
        break;
    }
}

/* ===========================================================================
 * 公共 API 实现
 * =========================================================================== */

Servo_Status_t Servo_Init(void)
{
    /* ---- 使能外设时钟 ---- */
    SERVO_TIM_RCC_EN();                                    /* TIM3 时钟 */
    GPIO_EnableClock(SERVO1_GPIO_PORT);                    /* GPIOA 时钟 */

    /* ---- 配置 GPIO: PA6, PA7 为复用推挽输出 (50MHz) ---- */
    GPIO_SetMode(SERVO1_GPIO_PORT, SERVO1_GPIO_PIN, GPIO_MODE_AF_PP_50M);
    GPIO_SetMode(SERVO2_GPIO_PORT, SERVO2_GPIO_PIN, GPIO_MODE_AF_PP_50M);

    /* ---- 配置 TIM3 ---- */
    /* 预分频: 72MHz / (71+1) = 1MHz */
    SERVO_TIM->PSC = SERVO_TIM_PSC;

    /* 自动重装: 1MHz / (19999+1) = 50Hz (20ms 周期) */
    SERVO_TIM->ARR = SERVO_TIM_ARR;

    /* 使能自动重装载预装载 */
    SERVO_TIM->CR1 |= TIM_CR1_ARPE;

    /* ---- 配置 CH1 为 PWM 模式 1 ---- */
    /* OC1M = 110 (PWM 模式 1), OC1PE = 1 (预装载使能) */
    SERVO_TIM->CCMR1 &= ~(TIM_CCMR1_OC1M_Msk | TIM_CCMR1_OC1PE);
    SERVO_TIM->CCMR1 |= TIM_CCMR1_OC1M_PWM1 | TIM_CCMR1_OC1PE;

    /* ---- 配置 CH2 为 PWM 模式 1 ---- */
    /* OC2M = 110 (PWM 模式 1), OC2PE = 1 (预装载使能) */
    SERVO_TIM->CCMR1 &= ~(TIM_CCMR1_OC2M_Msk | TIM_CCMR1_OC2PE);
    SERVO_TIM->CCMR1 |= TIM_CCMR1_OC2M_PWM1 | TIM_CCMR1_OC2PE;

    /* ---- 使能 CH1/CH2 输出，高电平有效 ---- */
    SERVO_TIM->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;

    /* ---- 设置默认位置 (90°) ---- */
    uint16_t default_pulse = SERVO_DEFAULT_PULSE_US;
    SERVO1_TIM_CCR = default_pulse;
    SERVO2_TIM_CCR = default_pulse;

    /* ---- 初始化句柄 ---- */
    g_servos[SERVO_CH1].channel   = SERVO_CH1;
    g_servos[SERVO_CH1].cur_angle = 90;
    g_servos[SERVO_CH1].cur_pulse = default_pulse;

    g_servos[SERVO_CH2].channel   = SERVO_CH2;
    g_servos[SERVO_CH2].cur_angle = 90;
    g_servos[SERVO_CH2].cur_pulse = default_pulse;

    /* ---- 产生更新事件，加载 PSC 和 ARR ---- */
    SERVO_TIM->EGR = TIM_EGR_UG;

    /* ---- 启动定时器 ---- */
    SERVO_TIM->CR1 |= TIM_CR1_CEN;

    return SERVO_OK;
}

Servo_Status_t Servo_SetAngle(Servo_Channel_t ch, uint16_t angle)
{
    if (ch >= SERVO_CHANNEL_COUNT || angle > SERVO_MAX_ANGLE) {
        return SERVO_ERROR;
    }

    uint16_t pulse = Servo_AngleToPulse(angle);

    /* 限制脉宽范围 */
    if (pulse < SERVO_MIN_PULSE_US) {
        pulse = SERVO_MIN_PULSE_US;
    }
    if (pulse > SERVO_MAX_PULSE_US) {
        pulse = SERVO_MAX_PULSE_US;
    }

    Servo_SetCCR(ch, pulse);

    /* 更新句柄 */
    g_servos[ch].cur_angle = angle;
    g_servos[ch].cur_pulse = pulse;

    return SERVO_OK;
}

Servo_Status_t Servo_SetPulse(Servo_Channel_t ch, uint16_t pulse_us)
{
    if (ch >= SERVO_CHANNEL_COUNT) {
        return SERVO_ERROR;
    }

    /* 限制脉宽范围 */
    if (pulse_us < SERVO_MIN_PULSE_US || pulse_us > SERVO_MAX_PULSE_US) {
        return SERVO_ERROR;
    }

    Servo_SetCCR(ch, pulse_us);

    /* 反算角度 */
    uint32_t range = g_servo_config.max_pulse_us - g_servo_config.min_pulse_us;
    uint16_t angle = (uint16_t)((uint32_t)(pulse_us - g_servo_config.min_pulse_us) *
                                g_servo_config.max_angle / range);

    g_servos[ch].cur_angle = angle;
    g_servos[ch].cur_pulse = pulse_us;

    return SERVO_OK;
}

uint16_t Servo_GetAngle(Servo_Channel_t ch)
{
    if (ch >= SERVO_CHANNEL_COUNT) {
        return 0;
    }
    return g_servos[ch].cur_angle;
}

uint16_t Servo_GetPulse(Servo_Channel_t ch)
{
    if (ch >= SERVO_CHANNEL_COUNT) {
        return 0;
    }
    return g_servos[ch].cur_pulse;
}