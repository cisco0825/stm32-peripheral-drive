# API 参考手册

本文档详细描述 STM32F103 通用外设驱动库中所有模块的公共 API。

---

## 目录

1. [PWM 舵机控制 (pwm_servo)](#1-pwm-舵机控制-pwm_servo)
2. [ADC 数据采集 (adc_sensor)](#2-adc-数据采集-adc_sensor)
3. [串口指令解析 (uart_protocol)](#3-串口指令解析-uart_protocol)
4. [LED 联动控制 (led_control)](#4-led-联动控制-led_control)
5. [系统工具函数](#5-系统工具函数)

---

## 1. PWM 舵机控制 (pwm_servo)

头文件: `inc/drivers/pwm_servo.h`
源文件: `src/drivers/pwm_servo.c`

### 1.1 类型定义

#### Servo_Channel_t

```c
typedef enum {
    SERVO_CH1 = 0,  // TIM3_CH1 (PA6)
    SERVO_CH2 = 1,  // TIM3_CH2 (PA7)
} Servo_Channel_t;
```

#### Servo_Status_t

```c
typedef enum {
    SERVO_OK    = 0,  // 操作成功
    SERVO_ERROR = 1,  // 参数错误
} Servo_Status_t;
```

### 1.2 函数

#### Servo_Init

```c
Servo_Status_t Servo_Init(void);
```

初始化舵机驱动。配置 TIM3 为 50Hz PWM 输出，使能 CH1/CH2，设置默认位置 90°。

**参数:** 无
**返回:** `SERVO_OK` 成功
**示例:**

```c
Servo_Init();
// 舵机现在处于 90° 位置
```

#### Servo_SetAngle

```c
Servo_Status_t Servo_SetAngle(Servo_Channel_t ch, uint16_t angle);
```

设置舵机目标角度。

**参数:**
- `ch` - 舵机通道 (`SERVO_CH1` 或 `SERVO_CH2`)
- `angle` - 目标角度 (0-180)

**返回:** `SERVO_OK` 成功, `SERVO_ERROR` 参数越界
**示例:**

```c
Servo_SetAngle(SERVO_CH1, 45);   // 舵机1 转到 45°
Servo_SetAngle(SERVO_CH2, 180);  // 舵机2 转到 180°
```

#### Servo_SetPulse

```c
Servo_Status_t Servo_SetPulse(Servo_Channel_t ch, uint16_t pulse_us);
```

直接设置脉宽 (微秒)，适用于需要精细控制的场景。

**参数:**
- `ch` - 舵机通道
- `pulse_us` - 脉宽 (500-2500us)

**返回:** `SERVO_OK` 成功, `SERVO_ERROR` 参数越界

#### Servo_GetAngle

```c
uint16_t Servo_GetAngle(Servo_Channel_t ch);
```

获取舵机当前角度。

**参数:** `ch` - 舵机通道
**返回:** 当前角度 (0-180)

#### Servo_GetPulse

```c
uint16_t Servo_GetPulse(Servo_Channel_t ch);
```

获取舵机当前脉宽。

**参数:** `ch` - 舵机通道
**返回:** 当前脉宽 (微秒)

---

## 2. ADC 数据采集 (adc_sensor)

头文件: `inc/drivers/adc_sensor.h`
源文件: `src/drivers/adc_sensor.c`

### 2.1 类型定义

#### ADC_Channel_t

```c
typedef enum {
    ADC_CH_POT  = 0,  // 电位器 (PA0)
    ADC_CH_TEMP = 1,  // 温度传感器 (PA1)
    ADC_CH_COUNT      // 通道总数
} ADC_Channel_t;
```

#### ADC_Data_t

```c
typedef struct {
    uint16_t raw;         // 原始 ADC 值 (0-4095)
    uint16_t filtered;    // 滤波后 ADC 值
    uint16_t voltage_mv;  // 电压值 (毫伏)
} ADC_Data_t;
```

### 2.2 函数

#### ADC_Sensor_Init

```c
ADC_Status_t ADC_Sensor_Init(void);
```

初始化 ADC1，配置 GPIO 为模拟输入，执行上电校准。

**返回:** `ADC_OK`

#### ADC_Sensor_Start

```c
ADC_Status_t ADC_Sensor_Start(ADC_Channel_t ch);
```

启动指定通道的 ADC 转换并更新滤波数据。

**参数:** `ch` - ADC 通道编号
**返回:** `ADC_OK` 成功

**示例:**

```c
ADC_Sensor_Start(ADC_CH_POT);
uint16_t raw = ADC_Sensor_GetRaw(ADC_CH_POT);
```

#### ADC_Sensor_GetData

```c
ADC_Status_t ADC_Sensor_GetData(ADC_Channel_t ch, ADC_Data_t *data);
```

获取指定通道的完整 ADC 数据。

**参数:**
- `ch` - ADC 通道编号
- `data` - 指向 ADC_Data_t 的指针

**返回:** `ADC_OK` 成功

#### ADC_Sensor_GetRaw

```c
uint16_t ADC_Sensor_GetRaw(ADC_Channel_t ch);
```

获取滤波后的 ADC 原始值 (0-4095)。

#### ADC_Sensor_GetVoltage_mV

```c
uint16_t ADC_Sensor_GetVoltage_mV(ADC_Channel_t ch);
```

获取电压值 (毫伏)，范围 0-3300。

#### ADC_Sensor_GetPercent

```c
uint8_t ADC_Sensor_GetPercent(ADC_Channel_t ch);
```

获取百分比值 (0-100)，适用于电位器等线性传感器。

---

## 3. 串口指令解析 (uart_protocol)

头文件: `inc/drivers/uart_protocol.h`
源文件: `src/drivers/uart_protocol.c`

### 3.1 类型定义

#### UART_Command_t

```c
typedef struct {
    char     cmd[16];        // 命令名称 (大写)
    char     params[8][16];  // 参数数组 (最多 8 个)
    uint8_t  param_count;    // 实际参数个数
} UART_Command_t;
```

#### UART_CmdEntry_t

```c
typedef struct {
    const char          *name;      // 命令名称
    const char          *help;      // 帮助信息
    UART_CmdCallback_t   callback;  // 回调函数
} UART_CmdEntry_t;
```

#### 回调函数类型

```c
typedef void (*UART_CmdCallback_t)(const UART_Command_t *cmd);
```

### 3.2 函数

#### UART_Init

```c
UART_Status_t UART_Init(void);
```

初始化 USART1 为 115200-8N1，使能 RXNE 中断。

#### UART_RegisterCommands

```c
UART_Status_t UART_RegisterCommands(const UART_CmdEntry_t *entries, uint8_t entry_count);
```

注册自定义命令到命令表。

**示例:**

```c
static void Cmd_Motor(const UART_Command_t *cmd) {
    uint16_t speed = atoi(cmd->params[0]);
    Motor_SetSpeed(speed);
    UART_Printf("[OK] Motor speed: %d\r\n", speed);
}

const UART_CmdEntry_t my_cmds[] = {
    { "MOTOR", "Set motor speed: $MOTOR,<speed>#", Cmd_Motor },
};
UART_RegisterCommands(my_cmds, 1);
```

#### UART_SendString

```c
void UART_SendString(const char *str);
```

阻塞发送字符串。

#### UART_Printf

```c
void UART_Printf(const char *fmt, ...);
```

格式化输出 (类似 printf)，内部 256 字节缓冲区。

#### UART_Process

```c
void UART_Process(void);
```

处理接收缓冲区中的数据，提取完整帧并执行命令。**应在主循环中周期性调用。**

#### UART_PrintHelp

```c
void UART_PrintHelp(void);
```

打印所有已注册命令的帮助信息。

---

## 4. LED 联动控制 (led_control)

头文件: `inc/drivers/led_control.h`
源文件: `src/drivers/led_control.c`

### 4.1 类型定义

#### LED_ID_t

```c
typedef enum {
    LED_ID_1       = 0,  // PB0 (状态指示)
    LED_ID_2       = 1,  // PB1 (运行指示)
    LED_ID_3       = 2,  // PB12 (告警指示)
    LED_ID_BUILTIN = 3,  // PC13 (板载 LED)
    LED_ID_COUNT
} LED_ID_t;
```

#### LED_Mode_t

```c
typedef enum {
    LED_MODE_OFF    = 0,  // 常灭
    LED_MODE_ON     = 1,  // 常亮
    LED_MODE_BLINK  = 2,  // 闪烁
    LED_MODE_BREATH = 3,  // 呼吸灯
} LED_Mode_t;
```

### 4.2 函数

#### LED_Init

```c
LED_Status_t LED_Init(void);
```

初始化所有 LED 引脚为推挽输出，初始状态为灭。

#### LED_On / LED_Off

```c
LED_Status_t LED_On(LED_ID_t id);
LED_Status_t LED_Off(LED_ID_t id);
```

设置 LED 常亮/常灭。

#### LED_Toggle

```c
LED_Status_t LED_Toggle(LED_ID_t id);
```

翻转 LED 状态。

#### LED_SetMode

```c
LED_Status_t LED_SetMode(LED_ID_t id, LED_Mode_t mode);
```

设置 LED 工作模式。

#### LED_SetBlink

```c
LED_Status_t LED_SetBlink(LED_ID_t id, uint16_t period_ms);
```

设置 LED 闪烁。周期范围 100-5000ms。

#### LED_SetBreath

```c
LED_Status_t LED_SetBreath(LED_ID_t id, uint16_t period_ms);
```

设置 LED 呼吸灯效果。周期范围 500-5000ms。

#### LED_Update

```c
void LED_Update(void);
```

LED 定时更新函数。**由 SysTick 中断每 1ms 自动调用，用户无需手动调用。**

---

## 5. 系统工具函数

定义在 `src/system/system_stm32f103.c` 中。

### SystemInit

```c
void SystemInit(void);
```

系统初始化，由启动代码自动调用。配置时钟树 (72MHz)、Flash 等待周期、SysTick (1ms)。

### HAL_GetTick

```c
uint32_t HAL_GetTick(void);
```

获取系统运行时间 (毫秒)。

### Delay_ms

```c
void Delay_ms(uint32_t ms);
```

毫秒级阻塞延时。

### Delay_us

```c
void Delay_us(uint32_t us);
```

微秒级粗略延时 (基于循环计数)。