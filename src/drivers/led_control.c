/**
 * ===========================================================================
 * @file    led_control.c
 * @brief   LED 联动控制驱动实现
 * ===========================================================================
 * 本模块通过软件定时器实现 LED 的多种显示效果。
 *
 * 工作原理:
 *   - LED_Update() 由 SysTick 中断每 1ms 调用一次
 *   - 闪烁模式: 每 period/2 毫秒翻转一次 LED 状态
 *   - 呼吸模式: 使用 PWM 占空比渐变实现 (通过快速开关实现)
 *     由于没有硬件 PWM，使用软件模拟: 在 20ms 周期内，
 *     高电平时间由 breath_duty 控制
 * ===========================================================================
 */

#include "led_control.h"
#include "stm32f103.h"
#include "board_config.h"
#include "gpio_utils.h"

/* ===========================================================================
 * 内部数据
 * =========================================================================== */

/** @brief LED GPIO 配置表 (由 board_config.h 定义) */
typedef struct {
    GPIO_TypeDef *port;
    uint32_t      pin;
    uint8_t       active_high;  /* 1=高电平有效, 0=低电平有效 */
} LED_HwConfig_t;

static const LED_HwConfig_t g_led_hw[LED_ID_COUNT] = {
    { LED1_PORT,       LED1_PIN,       LED1_ACTIVE_HIGH },
    { LED2_PORT,       LED2_PIN,       LED2_ACTIVE_HIGH },
    { LED3_PORT,       LED3_PIN,       LED3_ACTIVE_HIGH },
    { LED_BUILTIN_PORT, LED_BUILTIN_PIN, LED_BUILTIN_ACTIVE_HIGH },
};

/** @brief LED 控制句柄数组 */
static LED_Handle_t g_leds[LED_ID_COUNT];

/** @brief 呼吸灯 PWM 计数器 (20ms 周期) */
static uint8_t g_breath_pwm_cnt = 0;

/* ===========================================================================
 * 内部辅助函数
 * =========================================================================== */

/**
 * @brief  设置 LED 物理电平
 * @param  id     LED 编号
 * @param  state  1=亮, 0=灭
 */
static void LED_SetPhysical(LED_ID_t id, uint8_t state)
{
    if (id >= LED_ID_COUNT) {
        return;
    }

    const LED_HwConfig_t *hw = &g_led_hw[id];

    if (state) {
        /* 点亮: 根据有效电平设置 */
        if (hw->active_high) {
            GPIO_SetPin(hw->port, hw->pin);
        } else {
            GPIO_ClearPin(hw->port, hw->pin);
        }
    } else {
        /* 熄灭 */
        if (hw->active_high) {
            GPIO_ClearPin(hw->port, hw->pin);
        } else {
            GPIO_SetPin(hw->port, hw->pin);
        }
    }
}

/* ===========================================================================
 * 公共 API 实现
 * =========================================================================== */

LED_Status_t LED_Init(void)
{
    /* ---- 使能 GPIO 时钟 ---- */
    GPIO_EnableClock(LED1_PORT);
    GPIO_EnableClock(LED2_PORT);
    GPIO_EnableClock(LED_BUILTIN_PORT);

    /* ---- 配置所有 LED 引脚为推挽输出 ---- */
    for (uint8_t i = 0; i < LED_ID_COUNT; i++) {
        GPIO_SetMode(g_led_hw[i].port, g_led_hw[i].pin, GPIO_MODE_OUTPUT_PP_2M);

        /* 初始状态: 灭 */
        LED_SetPhysical((LED_ID_t)i, 0);

        /* 初始化句柄 */
        g_leds[i].mode = LED_MODE_OFF;
        g_leds[i].period_ms = 0;
        g_leds[i].timer = 0;
        g_leds[i].state = 0;
        g_leds[i].breath_dir = 0;
        g_leds[i].breath_duty = 0;
    }

    return LED_OK;
}

LED_Status_t LED_SetMode(LED_ID_t id, LED_Mode_t mode)
{
    if (id >= LED_ID_COUNT) {
        return LED_ERROR;
    }

    g_leds[id].mode = mode;
    g_leds[id].timer = 0;
    g_leds[id].state = 0;
    g_leds[id].breath_dir = 0;
    g_leds[id].breath_duty = 0;

    switch (mode) {
    case LED_MODE_OFF:
        LED_SetPhysical(id, 0);
        break;
    case LED_MODE_ON:
        LED_SetPhysical(id, 1);
        break;
    case LED_MODE_BLINK:
        /* 默认 500ms 闪烁周期 */
        g_leds[id].period_ms = 500;
        LED_SetPhysical(id, 1);
        g_leds[id].state = 1;
        break;
    case LED_MODE_BREATH:
        /* 默认 2000ms 呼吸周期 */
        g_leds[id].period_ms = 2000;
        break;
    default:
        return LED_ERROR;
    }

    return LED_OK;
}

LED_Status_t LED_SetBlink(LED_ID_t id, uint16_t period_ms)
{
    if (id >= LED_ID_COUNT || period_ms < 100 || period_ms > 5000) {
        return LED_ERROR;
    }

    g_leds[id].mode = LED_MODE_BLINK;
    g_leds[id].period_ms = period_ms;
    g_leds[id].timer = 0;
    g_leds[id].state = 1;
    LED_SetPhysical(id, 1);

    return LED_OK;
}

LED_Status_t LED_SetBreath(LED_ID_t id, uint16_t period_ms)
{
    if (id >= LED_ID_COUNT || period_ms < 500 || period_ms > 5000) {
        return LED_ERROR;
    }

    g_leds[id].mode = LED_MODE_BREATH;
    g_leds[id].period_ms = period_ms;
    g_leds[id].timer = 0;
    g_leds[id].breath_dir = 0;
    g_leds[id].breath_duty = 0;

    return LED_OK;
}

LED_Status_t LED_On(LED_ID_t id)
{
    return LED_SetMode(id, LED_MODE_ON);
}

LED_Status_t LED_Off(LED_ID_t id)
{
    return LED_SetMode(id, LED_MODE_OFF);
}

LED_Status_t LED_Toggle(LED_ID_t id)
{
    if (id >= LED_ID_COUNT) {
        return LED_ERROR;
    }

    if (g_leds[id].mode == LED_MODE_ON) {
        LED_SetMode(id, LED_MODE_OFF);
    } else if (g_leds[id].mode == LED_MODE_OFF) {
        LED_SetMode(id, LED_MODE_ON);
    } else {
        /* 对于闪烁/呼吸模式，直接翻转物理状态 */
        g_leds[id].state = !g_leds[id].state;
        LED_SetPhysical(id, g_leds[id].state);
    }

    return LED_OK;
}

void LED_Update(void)
{
    for (uint8_t i = 0; i < LED_ID_COUNT; i++) {
        LED_Handle_t *led = &g_leds[i];

        switch (led->mode) {
        case LED_MODE_BLINK: {
            led->timer++;
            uint16_t half_period = led->period_ms / 2;
            if (led->timer >= half_period) {
                led->timer = 0;
                led->state = !led->state;
                LED_SetPhysical((LED_ID_t)i, led->state);
            }
            break;
        }

        case LED_MODE_BREATH: {
            led->timer++;
            /* 每 20ms 更新一次占空比 (50Hz PWM 模拟) */
            uint16_t step_interval = led->period_ms / 200; /* 100 步渐亮 + 100 步渐灭 */
            if (step_interval < 1) {
                step_interval = 1;
            }

            if (led->timer >= step_interval) {
                led->timer = 0;

                if (led->breath_dir == 0) {
                    /* 渐亮 */
                    led->breath_duty++;
                    if (led->breath_duty >= 100) {
                        led->breath_dir = 1;
                    }
                } else {
                    /* 渐灭 */
                    if (led->breath_duty > 0) {
                        led->breath_duty--;
                    }
                    if (led->breath_duty == 0) {
                        led->breath_dir = 0;
                    }
                }
            }

            /* 呼吸灯 PWM 输出 */
            g_breath_pwm_cnt = (g_breath_pwm_cnt + 1) % 100;
            LED_SetPhysical((LED_ID_t)i, (g_breath_pwm_cnt < led->breath_duty) ? 1 : 0);
            break;
        }

        default:
            /* OFF 和 ON 模式不需要更新 */
            break;
        }
    }
}

LED_Mode_t LED_GetMode(LED_ID_t id)
{
    if (id >= LED_ID_COUNT) {
        return LED_MODE_OFF;
    }
    return g_leds[id].mode;
}