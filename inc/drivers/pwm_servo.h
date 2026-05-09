/**
 * ===========================================================================
 * @file    pwm_servo.h
 * @brief   PWM 舵机控制驱动
 * ===========================================================================
 * 本模块提供标准舵机 (SG90/MG996R 等) 的 PWM 控制接口。
 *
 * 特性:
 *   - 支持多通道舵机独立控制
 *   - 角度到脉宽的线性映射 (0°-180°)
 *   - 可配置最小/最大脉宽
 *   - 支持直接设置脉宽 (微秒)
 *
 * 硬件连接:
 *   - 舵机信号线 -> PA6 (TIM3_CH1) 或 PA7 (TIM3_CH2)
 *   - 舵机电源 -> 5V (建议外部供电)
 *   - 舵机地线 -> GND
 * ===========================================================================
 */

#ifndef __PWM_SERVO_H
#define __PWM_SERVO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  舵机通道编号
 */
typedef enum {
    SERVO_CH1 = 0,  /*!< 通道 1: TIM3_CH1 (PA6) */
    SERVO_CH2 = 1,  /*!< 通道 2: TIM3_CH2 (PA7) */
} Servo_Channel_t;

/**
 * @brief  舵机状态
 */
typedef enum {
    SERVO_OK    = 0,  /*!< 操作成功 */
    SERVO_ERROR = 1,  /*!< 参数错误 */
} Servo_Status_t;

/**
 * @brief  舵机配置结构体
 */
typedef struct {
    uint16_t min_pulse_us;  /*!< 0° 对应脉宽 (微秒) */
    uint16_t max_pulse_us;  /*!< 180° 对应脉宽 (微秒) */
    uint16_t min_angle;     /*!< 最小角度 (度) */
    uint16_t max_angle;     /*!< 最大角度 (度) */
} Servo_Config_t;

/**
 * @brief  舵机控制句柄
 */
typedef struct {
    Servo_Channel_t channel;    /*!< 舵机通道 */
    uint16_t        cur_angle;  /*!< 当前角度 */
    uint16_t        cur_pulse;  /*!< 当前脉宽 (微秒) */
} Servo_Handle_t;

/* ===========================================================================
 * 公共 API
 * =========================================================================== */

/**
 * @brief  初始化舵机驱动
 * @note   配置 TIM3 为 50Hz PWM 输出，使能 CH1/CH2。
 *         调用后舵机默认位于 90° 位置。
 * @return SERVO_OK 成功
 */
Servo_Status_t Servo_Init(void);

/**
 * @brief  设置舵机角度
 * @param  ch     舵机通道 (SERVO_CH1 或 SERVO_CH2)
 * @param  angle  目标角度 (0-180)
 * @return SERVO_OK 成功, SERVO_ERROR 参数越界
 */
Servo_Status_t Servo_SetAngle(Servo_Channel_t ch, uint16_t angle);

/**
 * @brief  直接设置舵机脉宽 (微秒)
 * @param  ch         舵机通道
 * @param  pulse_us   脉宽 (500-2500us)
 * @return SERVO_OK 成功, SERVO_ERROR 参数越界
 */
Servo_Status_t Servo_SetPulse(Servo_Channel_t ch, uint16_t pulse_us);

/**
 * @brief  获取舵机当前角度
 * @param  ch   舵机通道
 * @return 当前角度 (0-180)
 */
uint16_t Servo_GetAngle(Servo_Channel_t ch);

/**
 * @brief  获取舵机当前脉宽
 * @param  ch   舵机通道
 * @return 当前脉宽 (微秒)
 */
uint16_t Servo_GetPulse(Servo_Channel_t ch);

#ifdef __cplusplus
}
#endif

#endif /* __PWM_SERVO_H */