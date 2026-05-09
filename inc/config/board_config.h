/**
 * ===========================================================================
 * @file    board_config.h
 * @brief   板级硬件配置文件
 * ===========================================================================
 * 本文件集中管理所有硬件引脚分配、时钟参数和模块配置宏。
 * 移植到不同硬件平台时，只需修改本文件即可适配。
 *
 * 当前配置适用于: STM32F103C8T6 最小系统板 (蓝色药丸板)
 *
 * ===========================================================================
 *  引脚分配总表:
 * ===========================================================================
 *  PA0  - ADC1_CH0  (模拟输入，电位器/传感器)
 *  PA1  - ADC1_CH1  (模拟输入，温度传感器)
 *  PA6  - TIM3_CH1  (PWM 输出，舵机 1)
 *  PA7  - TIM3_CH2  (PWM 输出，舵机 2)
 *  PA9  - USART1_TX (串口发送)
 *  PA10 - USART1_RX (串口接收)
 *  PB0  - LED1 (状态指示灯)
 *  PB1  - LED2 (运行指示灯)
 *  PB12 - LED3 (告警指示灯)
 *  PC13 - LED_BUILTIN (板载 LED，低电平有效)
 * ===========================================================================
 */

#ifndef __BOARD_CONFIG_H
#define __BOARD_CONFIG_H

/* ===========================================================================
 * 系统时钟配置
 * ===========================================================================
 * HSE = 8MHz 外部晶振
 * PLL = HSE × 9 = 72MHz
 * AHB = 72MHz, APB1 = 36MHz, APB2 = 72MHz
 * ADC = 72MHz / 6 = 12MHz
 * =========================================================================== */
#define SYSCLK_FREQ_HZ         72000000UL   /* 系统时钟 72MHz */
#define AHB_FREQ_HZ             72000000UL   /* AHB 总线频率 */
#define APB1_FREQ_HZ            36000000UL   /* APB1 总线频率 (低速) */
#define APB2_FREQ_HZ            72000000UL   /* APB2 总线频率 (高速) */
#define HSE_VALUE               8000000UL    /* 外部高速晶振频率 8MHz */

/* ===========================================================================
 * SysTick 配置
 * =========================================================================== */
#define SYSTICK_FREQ_HZ         1000         /* 系统滴答频率 1kHz (1ms) */

/* ===========================================================================
 * PWM 舵机配置
 * ===========================================================================
 * 舵机控制参数:
 *   - PWM 频率: 50Hz (周期 20ms)
 *   - 脉宽范围: 0.5ms ~ 2.5ms 对应 0° ~ 180°
 *   - 定时器: TIM3
 *   - 通道: CH1 (PA6), CH2 (PA7)
 * =========================================================================== */
#define SERVO_TIM               TIM3
#define SERVO_TIM_IRQn          TIM3_IRQn
#define SERVO_TIM_RCC_EN()      (RCC->APB1ENR |= RCC_APB1ENR_TIM3EN)

/* 定时器参数 (APB1 = 36MHz, 定时器时钟 = 72MHz) */
#define SERVO_TIM_CLK_HZ        72000000UL   /* TIM3 时钟频率 */
#define SERVO_PWM_FREQ_HZ       50           /* PWM 频率 50Hz */
#define SERVO_TIM_PSC           71           /* 预分频: 72MHz/(71+1) = 1MHz */
#define SERVO_TIM_ARR           19999        /* 自动重装: 1MHz/(19999+1) = 50Hz */

/* 舵机通道数量 */
#define SERVO_CHANNEL_COUNT     2

/* 舵机 1: TIM3_CH1 (PA6) */
#define SERVO1_TIM_CCR          TIM3->CCR1
#define SERVO1_GPIO_PORT        GPIOA
#define SERVO1_GPIO_PIN         GPIO_PIN_6

/* 舵机 2: TIM3_CH2 (PA7) */
#define SERVO2_TIM_CCR          TIM3->CCR2
#define SERVO2_GPIO_PORT        GPIOA
#define SERVO2_GPIO_PIN         GPIO_PIN_7

/* 脉宽限制 (单位: 定时器计数, 对应 1MHz 时钟即 1us) */
#define SERVO_MIN_PULSE_US      500          /* 0.5ms -> 0° */
#define SERVO_MAX_PULSE_US      2500         /* 2.5ms -> 180° */
#define SERVO_DEFAULT_PULSE_US  1500         /* 1.5ms -> 90° */

/* 舵机角度范围 */
#define SERVO_MIN_ANGLE         0
#define SERVO_MAX_ANGLE         180

/* ===========================================================================
 * ADC 传感器配置
 * ===========================================================================
 * ADC1 配置:
 *   - 通道: CH0 (PA0), CH1 (PA1)
 *   - 转换模式: 单通道软件触发
 *   - 采样时间: 239.5 周期 (最慢，提高精度)
 *   - 分辨率: 12 位 (0-4095)
 * =========================================================================== */
#define ADC_INSTANCE            ADC1
#define ADC_RCC_EN()            (RCC->APB2ENR |= RCC_APB2ENR_ADC1EN)

/* ADC 通道 0 - 电位器 (PA0) */
#define ADC_CH_POTENTIOMETER    0
#define ADC_CH_POTENTIOMETER_PORT   GPIOA
#define ADC_CH_POTENTIOMETER_PIN    GPIO_PIN_0

/* ADC 通道 1 - 温度传感器 (PA1) */
#define ADC_CH_TEMPERATURE      1
#define ADC_CH_TEMPERATURE_PORT GPIOA
#define ADC_CH_TEMPERATURE_PIN  GPIO_PIN_1

/* ADC 参数 */
#define ADC_RESOLUTION          4096         /* 12 位分辨率 */
#define ADC_VREF_MV             3300         /* 参考电压 3.3V = 3300mV */

/* 滤波配置 */
#define ADC_FILTER_SIZE         8            /* 滑动平均窗口大小 (必须为 2 的幂) */

/* ===========================================================================
 * 串口通信配置
 * ===========================================================================
 * USART1 配置:
 *   - 波特率: 115200
 *   - 数据位: 8
 *   - 停止位: 1
 *   - 校验: 无
 *   - TX: PA9, RX: PA10
 * =========================================================================== */
#define UART_INSTANCE           USART1
#define UART_IRQn               USART1_IRQn
#define UART_RCC_EN()           (RCC->APB2ENR |= RCC_APB2ENR_USART1EN)

#define UART_BAUDRATE           115200
#define UART_TX_PORT            GPIOA
#define UART_TX_PIN             GPIO_PIN_9
#define UART_RX_PORT            GPIOA
#define UART_RX_PIN             GPIO_PIN_10

/* 接收缓冲区配置 */
#define UART_RX_BUF_SIZE        128          /* 接收环形缓冲区大小 */
#define UART_TX_BUF_SIZE        256          /* 发送缓冲区大小 */
#define UART_CMD_MAX_LEN        64           /* 单条指令最大长度 */

/* 协议帧配置 */
#define UART_FRAME_HEADER       '$'          /* 帧头标识 */
#define UART_FRAME_TAIL         '#'          /* 帧尾标识 */
#define UART_FRAME_SEPARATOR    ','          /* 参数分隔符 */

/* ===========================================================================
 * LED 指示灯配置
 * ===========================================================================
 * LED 引脚分配:
 *   PB0  - LED1 (状态指示灯 - 绿色)
 *   PB1  - LED2 (运行指示灯 - 蓝色)
 *   PB12 - LED3 (告警指示灯 - 红色)
 *   PC13 - LED_BUILTIN (板载 LED - 红色，低电平有效)
 * =========================================================================== */
#define LED1_PORT               GPIOB
#define LED1_PIN                GPIO_PIN_0
#define LED1_ACTIVE_HIGH        1            /* 高电平点亮 */

#define LED2_PORT               GPIOB
#define LED2_PIN                GPIO_PIN_1
#define LED2_ACTIVE_HIGH        1

#define LED3_PORT               GPIOB
#define LED3_PIN                GPIO_PIN_12
#define LED3_ACTIVE_HIGH        1

#define LED_BUILTIN_PORT        GPIOC
#define LED_BUILTIN_PIN         GPIO_PIN_13
#define LED_BUILTIN_ACTIVE_HIGH 0            /* 低电平有效 (板载 LED) */

#define LED_COUNT               4            /* LED 总数 */

/* ===========================================================================
 * 优先级分组配置
 * ===========================================================================
 * 使用 4 位优先级，全部用于抢占优先级 (0-15)
 * 数值越小优先级越高
 * =========================================================================== */
#define NVIC_PRIORITY_GROUP     4            /* 抢占 4 位, 子优先级 0 位 */

/* 各模块中断优先级 (数值越小越高) */
#define PRIO_SYSTICK            0            /* SysTick 最高优先级 */
#define PRIO_UART               1            /* 串口中断 */
#define PRIO_ADC                2            /* ADC 中断 */
#define PRIO_TIM_SERVO          3            /* 舵机定时器中断 */

#endif /* __BOARD_CONFIG_H */