/**
 * ===========================================================================
 * @file    adc_sensor.h
 * @brief   ADC 数据采集驱动
 * ===========================================================================
 * 本模块提供基于 ADC1 的模拟传感器数据采集功能。
 *
 * 特性:
 *   - 支持多通道 ADC 采集 (CH0: 电位器, CH1: 温度传感器)
 *   - 12 位分辨率，软件触发
 *   - 滑动平均滤波，减少采样噪声
 *   - 原始值和电压值双接口
 *
 * 硬件连接:
 *   - PA0 -> ADC1_CH0 (电位器中间引脚)
 *   - PA1 -> ADC1_CH1 (模拟温度传感器输出)
 * ===========================================================================
 */

#ifndef __ADC_SENSOR_H
#define __ADC_SENSOR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  ADC 通道编号
 */
typedef enum {
    ADC_CH_POT  = 0,  /*!< 通道 0: 电位器 (PA0) */
    ADC_CH_TEMP = 1,  /*!< 通道 1: 温度传感器 (PA1) */
    ADC_CH_COUNT      /*!< 通道总数 (枚举结束标记) */
} ADC_Channel_t;

/**
 * @brief  ADC 状态码
 */
typedef enum {
    ADC_OK    = 0,  /*!< 操作成功 */
    ADC_ERROR = 1,  /*!< 参数错误 */
} ADC_Status_t;

/**
 * @brief  ADC 通道数据结构
 */
typedef struct {
    uint16_t raw;           /*!< 最新原始 ADC 值 (0-4095) */
    uint16_t filtered;      /*!< 滤波后 ADC 值 */
    uint16_t voltage_mv;    /*!< 换算后电压值 (毫伏) */
} ADC_Data_t;

/* ===========================================================================
 * 公共 API
 * =========================================================================== */

/**
 * @brief  初始化 ADC1
 * @note   配置 ADC1 为单通道软件触发模式，初始化所有已配置通道。
 *         首次上电后执行自动校准。
 * @return ADC_OK 成功
 */
ADC_Status_t ADC_Sensor_Init(void);

/**
 * @brief  启动指定通道的 ADC 转换
 * @param  ch  ADC 通道编号
 * @return ADC_OK 成功, ADC_ERROR 参数错误
 */
ADC_Status_t ADC_Sensor_Start(ADC_Channel_t ch);

/**
 * @brief  获取指定通道的最新 ADC 数据
 * @param  ch    ADC 通道编号
 * @param  data  指向 ADC_Data_t 结构体的指针，用于接收数据
 * @return ADC_OK 成功, ADC_ERROR 参数错误
 */
ADC_Status_t ADC_Sensor_GetData(ADC_Channel_t ch, ADC_Data_t *data);

/**
 * @brief  获取指定通道的滤波后 ADC 原始值
 * @param  ch  ADC 通道编号
 * @return 滤波后的 12 位 ADC 值 (0-4095)
 */
uint16_t ADC_Sensor_GetRaw(ADC_Channel_t ch);

/**
 * @brief  获取指定通道的电压值
 * @param  ch  ADC 通道编号
 * @return 电压值 (毫伏), 范围 0-3300
 */
uint16_t ADC_Sensor_GetVoltage_mV(ADC_Channel_t ch);

/**
 * @brief  获取指定通道的百分比值 (0-100)
 * @param  ch  ADC 通道编号
 * @return 百分比值 (0-100), 适用于电位器等线性传感器
 */
uint8_t ADC_Sensor_GetPercent(ADC_Channel_t ch);

#ifdef __cplusplus
}
#endif

#endif /* __ADC_SENSOR_H */