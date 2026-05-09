/**
 * ===========================================================================
 * @file    adc_sensor.c
 * @brief   ADC 数据采集驱动实现
 * ===========================================================================
 * 本模块使用 ADC1 进行模拟信号采集，支持多通道和滑动平均滤波。
 *
 * 采样流程:
 *   1. 选择 ADC 通道 (写入 SQR3)
 *   2. 启动转换 (设置 CR2_SWSTART)
 *   3. 等待 EOC 标志
 *   4. 读取 DR 寄存器
 *   5. 送入滑动平均滤波器
 *
 * 滤波算法:
 *   使用环形缓冲区实现滑动平均，窗口大小由 ADC_FILTER_SIZE 定义。
 *   filtered = sum(buffer) / size
 * ===========================================================================
 */

#include "adc_sensor.h"
#include "stm32f103.h"
#include "board_config.h"
#include "gpio_utils.h"

/* ===========================================================================
 * 内部数据结构
 * =========================================================================== */

/** @brief 滤波器环形缓冲区 */
static uint16_t g_adc_buf[ADC_CH_COUNT][ADC_FILTER_SIZE];

/** @brief 滤波器写入索引 */
static uint8_t g_adc_buf_idx[ADC_CH_COUNT];

/** @brief 滤波器累加和 */
static uint32_t g_adc_sum[ADC_CH_COUNT];

/** @brief 各通道最新数据 */
static ADC_Data_t g_adc_data[ADC_CH_COUNT];

/** @brief 缓冲区是否已填满 */
static uint8_t g_adc_buf_full[ADC_CH_COUNT];

/* ===========================================================================
 * 内部辅助函数
 * =========================================================================== */

/**
 * @brief  配置指定 ADC 通道的采样时间
 * @param  ch      ADC 通道编号 (0-9 使用 SMPR2, 10-17 使用 SMPR1)
 * @param  sample  采样时间值 (3 位)
 */
static void ADC_SetSampleTime(uint8_t ch, uint32_t sample)
{
    if (ch <= 9) {
        /* SMPR2: 每通道 3 位，通道 0-9 */
        uint32_t shift = ch * 3;
        ADC_INSTANCE->SMPR2 &= ~(7UL << shift);
        ADC_INSTANCE->SMPR2 |= (sample & 7UL) << shift;
    } else {
        /* SMPR1: 每通道 3 位，通道 10-17 */
        uint32_t shift = (ch - 10) * 3;
        ADC_INSTANCE->SMPR1 &= ~(7UL << shift);
        ADC_INSTANCE->SMPR1 |= (sample & 7UL) << shift;
    }
}

/**
 * @brief  执行单次 ADC 转换
 * @param  ch  ADC 通道编号
 * @return 12 位 ADC 原始值 (0-4095)
 */
static uint16_t ADC_Convert(uint8_t ch)
{
    /* 选择规则通道 (写入 SQR3 的 SQ1 位) */
    ADC_INSTANCE->SQR3 = (ch & 0x1F);

    /* 清除 EOC 标志 (通过读取 DR) */
    (void)ADC_INSTANCE->DR;

    /* 启动转换 */
    ADC_INSTANCE->CR2 |= ADC_CR2_SWSTART;

    /* 等待转换完成 (EOC 标志) */
    while (!(ADC_INSTANCE->SR & ADC_SR_EOC)) {
        /* 忙等待 */
    }

    /* 读取转换结果 */
    return (uint16_t)(ADC_INSTANCE->DR & 0x0FFF);
}

/**
 * @brief  滑动平均滤波器
 * @param  ch     通道编号
 * @param  value  新采样值
 * @return 滤波后的值
 */
static uint16_t ADC_Filter(uint8_t ch, uint16_t value)
{
    /* 如果缓冲区已满，减去最旧的值 */
    if (g_adc_buf_full[ch]) {
        g_adc_sum[ch] -= g_adc_buf[ch][g_adc_buf_idx[ch]];
    }

    /* 写入新值并累加 */
    g_adc_buf[ch][g_adc_buf_idx[ch]] = value;
    g_adc_sum[ch] += value;

    /* 更新索引 */
    g_adc_buf_idx[ch]++;
    if (g_adc_buf_idx[ch] >= ADC_FILTER_SIZE) {
        g_adc_buf_idx[ch] = 0;
        g_adc_buf_full[ch] = 1;
    }

    /* 计算平均值 */
    uint8_t count = g_adc_buf_full[ch] ? ADC_FILTER_SIZE : g_adc_buf_idx[ch];
    if (count == 0) {
        return value;
    }

    return (uint16_t)(g_adc_sum[ch] / count);
}

/* ===========================================================================
 * 公共 API 实现
 * =========================================================================== */

ADC_Status_t ADC_Sensor_Init(void)
{
    /* ---- 使能外设时钟 ---- */
    ADC_RCC_EN();  /* ADC1 时钟 */
    GPIO_EnableClock(ADC_CH_POTENTIOMETER_PORT);  /* GPIOA 时钟 */

    /* ---- 配置 GPIO: PA0, PA1 为模拟输入 ---- */
    GPIO_SetMode(ADC_CH_POTENTIOMETER_PORT, ADC_CH_POTENTIOMETER_PIN,
                 GPIO_MODE_INPUT_ANALOG);
    GPIO_SetMode(ADC_CH_TEMPERATURE_PORT, ADC_CH_TEMPERATURE_PIN,
                 GPIO_MODE_INPUT_ANALOG);

    /* ---- 配置 ADC1 ---- */
    /* 确保 ADC 关闭 */
    ADC_INSTANCE->CR2 = 0;

    /* 设置采样时间: 所有使用通道均为 239.5 周期 (最慢，提高精度) */
    ADC_SetSampleTime(ADC_CH_POTENTIOMETER, 7);  /* 239.5 周期 */
    ADC_SetSampleTime(ADC_CH_TEMPERATURE, 7);

    /* 规则序列长度 = 1 次转换 */
    ADC_INSTANCE->SQR1 = ADC_SQR1_L_1CONV;

    /* 配置: 单次转换模式，软件触发 */
    ADC_INSTANCE->CR2 = ADC_CR2_EXTSEL_SWSTART | ADC_CR2_EXTTRIG;

    /* ---- 上电 ADC ---- */
    ADC_INSTANCE->CR2 |= ADC_CR2_ADON;

    /* 等待 ADC 稳定 (至少需要 2 个 ADC 时钟周期) */
    for (volatile uint32_t i = 0; i < 10000; i++) {
        __asm volatile("nop");
    }

    /* ---- 复位校准 ---- */
    ADC_INSTANCE->CR2 |= ADC_CR2_RSTCAL;
    while (ADC_INSTANCE->CR2 & ADC_CR2_RSTCAL) {
        /* 等待复位校准完成 */
    }

    /* ---- 执行校准 ---- */
    ADC_INSTANCE->CR2 |= ADC_CR2_CAL;
    while (ADC_INSTANCE->CR2 & ADC_CR2_CAL) {
        /* 等待校准完成 */
    }

    /* ---- 初始化内部数据 ---- */
    for (uint8_t i = 0; i < ADC_CH_COUNT; i++) {
        g_adc_buf_idx[i] = 0;
        g_adc_sum[i] = 0;
        g_adc_buf_full[i] = 0;
        g_adc_data[i].raw = 0;
        g_adc_data[i].filtered = 0;
        g_adc_data[i].voltage_mv = 0;

        for (uint8_t j = 0; j < ADC_FILTER_SIZE; j++) {
            g_adc_buf[i][j] = 0;
        }
    }

    return ADC_OK;
}

ADC_Status_t ADC_Sensor_Start(ADC_Channel_t ch)
{
    if (ch >= ADC_CH_COUNT) {
        return ADC_ERROR;
    }

    /* 执行一次转换 */
    uint16_t raw = ADC_Convert((uint8_t)ch);

    /* 保存原始值 */
    g_adc_data[ch].raw = raw;

    /* 滤波处理 */
    uint16_t filtered = ADC_Filter((uint8_t)ch, raw);
    g_adc_data[ch].filtered = filtered;

    /* 计算电压值 (毫伏) */
    g_adc_data[ch].voltage_mv = (uint16_t)((uint32_t)filtered * ADC_VREF_MV /
                                            ADC_RESOLUTION);

    return ADC_OK;
}

ADC_Status_t ADC_Sensor_GetData(ADC_Channel_t ch, ADC_Data_t *data)
{
    if (ch >= ADC_CH_COUNT || data == (void *)0) {
        return ADC_ERROR;
    }

    *data = g_adc_data[ch];
    return ADC_OK;
}

uint16_t ADC_Sensor_GetRaw(ADC_Channel_t ch)
{
    if (ch >= ADC_CH_COUNT) {
        return 0;
    }
    return g_adc_data[ch].filtered;
}

uint16_t ADC_Sensor_GetVoltage_mV(ADC_Channel_t ch)
{
    if (ch >= ADC_CH_COUNT) {
        return 0;
    }
    return g_adc_data[ch].voltage_mv;
}

uint8_t ADC_Sensor_GetPercent(ADC_Channel_t ch)
{
    if (ch >= ADC_CH_COUNT) {
        return 0;
    }

    uint16_t filtered = g_adc_data[ch].filtered;
    if (filtered > ADC_RESOLUTION - 1) {
        filtered = ADC_RESOLUTION - 1;
    }

    return (uint8_t)((uint32_t)filtered * 100 / (ADC_RESOLUTION - 1));
}