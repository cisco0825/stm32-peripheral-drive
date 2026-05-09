/**
 * ===========================================================================
 * @file    led_control.h
 * @brief   LED 联动控制驱动
 * ===========================================================================
 * 本模块提供多 LED 的统一控制接口，支持以下功能：
 *
 * 特性:
 *   - 支持多个 LED 独立控制
 *   - 常亮/常灭/闪烁/呼吸灯效果
 *   - 可配置闪烁周期和次数
 *   - 软件定时器驱动，无需硬件定时器
 *   - 支持高低电平有效 (适配不同板载 LED)
 *
 * LED 分配 (由 board_config.h 定义):
 *   LED1 (PB0)  - 状态指示灯 (绿色)
 *   LED2 (PB1)  - 运行指示灯 (蓝色)
 *   LED3 (PB12) - 告警指示灯 (红色)
 *   LED_BUILTIN (PC13) - 板载 LED (红色，低电平有效)
 * ===========================================================================
 */

#ifndef __LED_CONTROL_H
#define __LED_CONTROL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  LED 编号
 */
typedef enum {
    LED_ID_1       = 0,  /*!< LED1: PB0 (状态指示) */
    LED_ID_2       = 1,  /*!< LED2: PB1 (运行指示) */
    LED_ID_3       = 2,  /*!< LED3: PB12 (告警指示) */
    LED_ID_BUILTIN = 3,  /*!< 板载 LED: PC13 */
    LED_ID_COUNT        /*!< LED 总数 */
} LED_ID_t;

/**
 * @brief  LED 工作模式
 */
typedef enum {
    LED_MODE_OFF      = 0,  /*!< 常灭 */
    LED_MODE_ON       = 1,  /*!< 常亮 */
    LED_MODE_BLINK    = 2,  /*!< 闪烁 (等间隔翻转) */
    LED_MODE_BREATH   = 3,  /*!< 呼吸灯 (渐亮渐灭) */
} LED_Mode_t;

/**
 * @brief  LED 状态码
 */
typedef enum {
    LED_OK    = 0,  /*!< 操作成功 */
    LED_ERROR = 1,  /*!< 参数错误 */
} LED_Status_t;

/**
 * @brief  LED 控制句柄 (内部使用)
 */
typedef struct {
    LED_Mode_t  mode;          /*!< 当前工作模式 */
    uint16_t    period_ms;     /*!< 闪烁/呼吸周期 (毫秒) */
    uint16_t    timer;         /*!< 内部计时器 */
    uint8_t     state;         /*!< 当前亮灭状态 */
    uint8_t     breath_dir;    /*!< 呼吸方向: 0=渐亮, 1=渐灭 */
    uint16_t    breath_duty;   /*!< 呼吸占空比 */
} LED_Handle_t;

/* ===========================================================================
 * 公共 API
 * =========================================================================== */

/**
 * @brief  初始化所有 LED
 * @note   配置 LED 引脚为推挽输出，初始状态为灭。
 *         启动 SysTick 以支持 LED 定时效果。
 * @return LED_OK 成功
 */
LED_Status_t LED_Init(void);

/**
 * @brief  设置 LED 模式
 * @param  id    LED 编号
 * @param  mode  工作模式
 * @return LED_OK 成功, LED_ERROR 参数错误
 */
LED_Status_t LED_SetMode(LED_ID_t id, LED_Mode_t mode);

/**
 * @brief  设置 LED 闪烁
 * @param  id        LED 编号
 * @param  period_ms 闪烁周期 (毫秒, 100-5000)
 * @return LED_OK 成功, LED_ERROR 参数错误
 */
LED_Status_t LED_SetBlink(LED_ID_t id, uint16_t period_ms);

/**
 * @brief  设置 LED 呼吸灯效果
 * @param  id        LED 编号
 * @param  period_ms 呼吸周期 (毫秒, 500-5000)
 * @return LED_OK 成功, LED_ERROR 参数错误
 */
LED_Status_t LED_SetBreath(LED_ID_t id, uint16_t period_ms);

/**
 * @brief  打开 LED (常亮)
 * @param  id  LED 编号
 * @return LED_OK 成功
 */
LED_Status_t LED_On(LED_ID_t id);

/**
 * @brief  关闭 LED (常灭)
 * @param  id  LED 编号
 * @return LED_OK 成功
 */
LED_Status_t LED_Off(LED_ID_t id);

/**
 * @brief  翻转 LED 状态
 * @param  id  LED 编号
 * @return LED_OK 成功
 */
LED_Status_t LED_Toggle(LED_ID_t id);

/**
 * @brief  LED 定时更新函数
 * @note   应在 SysTick 中断 (每 1ms) 中调用，驱动闪烁和呼吸效果。
 */
void LED_Update(void);

/**
 * @brief  获取 LED 当前模式
 * @param  id  LED 编号
 * @return 当前 LED 模式
 */
LED_Mode_t LED_GetMode(LED_ID_t id);

#ifdef __cplusplus
}
#endif

#endif /* __LED_CONTROL_H */