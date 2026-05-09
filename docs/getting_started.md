# 快速入门指南

本文档帮助你快速上手 STM32F103 通用外设驱动库，从环境搭建到运行第一个程序。

## 目录

1. [环境准备](#1-环境准备)
2. [编译项目](#2-编译项目)
3. [硬件连接](#3-硬件连接)
4. [烧录固件](#4-烧录固件)
5. [串口调试](#5-串口调试)
6. [自定义开发](#6-自定义开发)

---

## 1. 环境准备

### 1.1 安装工具链

本项目使用 `arm-none-eabi-gcc` 交叉编译工具链。

**Windows:**

1. 访问 [ARM 官方下载页](https://developer.arm.com/downloads/-/gnu-rm)
2. 下载并安装 `gcc-arm-none-eabi` 安装包
3. 安装时勾选 "Add to PATH" 选项
4. 打开命令提示符验证：

```cmd
arm-none-eabi-gcc --version
```

**Ubuntu/Debian:**

```bash
sudo apt update
sudo apt install gcc-arm-none-eabi gdb-multiarch
```

**macOS:**

```bash
brew install --cask gcc-arm-embedded
```

### 1.2 安装烧录工具 (可选)

**OpenOCD** - 通用烧录调试工具：

```bash
# Ubuntu/Debian
sudo apt install openocd

# macOS
brew install openocd

# Windows
# 从 https://github.com/openocd-org/openocd/releases 下载
```

**ST-Link 工具** - ST 官方工具：

```bash
# Ubuntu/Debian
sudo apt install stlink-tools

# macOS
brew install stlink
```

### 1.3 安装串口终端 (可选)

推荐以下串口调试工具：

- **PuTTY** (Windows/Linux): https://www.putty.org/
- **minicom** (Linux/macOS): `sudo apt install minicom`
- **VS Code 插件**: Serial Monitor 或 Serial Terminal
- **SSCOM** (Windows): 国产串口调试工具

---

## 2. 编译项目

### 2.1 克隆项目

```bash
git clone https://github.com/your-username/stm32-peripheral-drive.git
cd stm32-peripheral-drive
```

### 2.2 编译

```bash
make
```

正常输出示例：

```
=========================================
  Linking: stm32f103_peripheral_drive
=========================================
arm-none-eabi-gcc build/src/system/system_stm32f103.o \
    build/src/drivers/pwm_servo.o \
    build/src/drivers/adc_sensor.o \
    ...
    -o build/stm32f103_peripheral_drive.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:        8256 B        64 KB     12.52%
             RAM:        1536 B        20 KB      7.50%
arm-none-eabi-size build/stm32f103_peripheral_drive.elf
   text    data     bss     dec     hex filename
   8256       0    1536    9792    2640 build/stm32f103_peripheral_drive.elf
```

### 2.3 其他 Make 目标

```bash
make clean    # 清除编译产物
make size     # 显示固件大小
make disasm   # 生成反汇编文件
make format   # 格式化代码 (需要 clang-format)
```

### 2.4 编译选项说明

| 选项 | 说明 |
|------|------|
| `-mcpu=cortex-m3` | 目标 CPU 架构 |
| `-mthumb` | 使用 Thumb 指令集 |
| `-std=c11` | C 语言标准 |
| `-Og` | 调试优化级别 |
| `-g` | 生成调试信息 |
| `-Wall -Wextra` | 开启所有警告 |
| `-fdata-sections` | 数据段分离 (配合 --gc-sections 减小体积) |
| `-ffunction-sections` | 函数段分离 |

---

## 3. 硬件连接

### 3.1 所需材料

- STM32F103C8T6 最小系统板 (蓝色药丸板) × 1
- ST-Link V2 调试器 × 1
- USB-TTL 串口转换器 × 1
- SG90 舵机 × 2 (可选)
- 10KΩ 电位器 × 1 (可选)
- LED × 3 + 220Ω 电阻 × 3 (可选)
- 面包板 + 杜邦线

### 3.2 最小连接 (必需)

仅需 ST-Link 即可烧录和调试：

```
ST-Link        STM32F103
------         ---------
SWDIO    <-->  PA13
SWCLK    <-->  PA14
GND      <-->  GND
3.3V     <-->  3.3V
```

### 3.3 串口连接

```
USB-TTL        STM32F103
-------        ---------
TX       -->   PA10 (USART1_RX)
RX       <--   PA9  (USART1_TX)
GND      <-->  GND
```

### 3.4 舵机连接

```
舵机           STM32F103
----           ---------
信号线 (橙) --> PA6 (舵机1) / PA7 (舵机2)
电源线 (红) --> 5V (建议外部供电)
地线   (棕) --> GND
```

> ⚠️ **注意**: 舵机工作电流较大，建议使用外部 5V 电源供电，不要直接从 STM32 取电。

### 3.5 ADC 传感器连接

```
电位器          STM32F103
------          ---------
左脚      -->   GND
中间脚    -->   PA0 (ADC1_CH0)
右脚      -->   3.3V
```

### 3.6 LED 连接

```
LED            STM32F103
---            ---------
LED1 阳极 --> PB0 (通过 220Ω 电阻)
LED1 阴极 --> GND
LED2 阳极 --> PB1 (通过 220Ω 电阻)
LED2 阴极 --> GND
LED3 阳极 --> PB12 (通过 220Ω 电阻)
LED3 阴极 --> GND
```

> 📌 PC13 连接板载 LED，无需外接。

---

## 4. 烧录固件

### 4.1 使用 OpenOCD + ST-Link

```bash
make flash
```

等效命令：

```bash
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
    -c "program build/stm32f103_peripheral_drive.elf verify reset exit"
```

### 4.2 使用 ST-Flash

```bash
st-flash write build/stm32f103_peripheral_drive.bin 0x08000000
```

### 4.3 使用 STM32CubeProgrammer

1. 打开 STM32CubeProgrammer
2. 连接 ST-Link
3. 选择 `build/stm32f103_peripheral_drive.hex`
4. 点击 "Download"

---

## 5. 串口调试

### 5.1 打开串口终端

使用任意串口工具，设置：
- 波特率: **115200**
- 数据位: **8**
- 停止位: **1**
- 校验: **无**

### 5.2 首次通信

连接后，按下复位键或发送任意数据，应看到：

```
================================================
  STM32F103 Peripheral Drive Library v1.0
  Build: May  9 2026 10:00:00
  MCU:   STM32F103C8T6 @ 72MHz
================================================
Type $HELP# to see available commands.
```

### 5.3 测试命令

发送以下指令测试各功能：

```
$HELP#              显示帮助
$STATUS#            系统状态
$SERVO,0,90#        舵机1 转到 90°
$ADC,0#             读取电位器
$LED,1,BLINK,500#   LED2 闪烁
```

---

## 6. 自定义开发

### 6.1 添加自定义命令

编辑 `src/app/main.c`，在命令注册表中添加新条目：

```c
static void Cmd_Buzzer(const UART_Command_t *cmd) {
    if (cmd->param_count < 1) {
        UART_Printf("[ERR] Usage: $BUZZER,<ON/OFF>#\r\n");
        return;
    }
    // 实现蜂鸣器控制逻辑
    UART_Printf("[OK] Buzzer %s\r\n", cmd->params[0]);
}

static const UART_CmdEntry_t g_commands[] = {
    // ... 已有命令 ...
    { "BUZZER", "Control buzzer: $BUZZER,<ON/OFF>#", Cmd_Buzzer },
};
```

### 6.2 修改引脚分配

编辑 `inc/config/board_config.h`，修改对应的宏定义：

```c
// 将 LED1 从 PB0 改为 PB5
#define LED1_PORT    GPIOB
#define LED1_PIN     GPIO_PIN_5
```

### 6.3 添加新驱动模块

1. 在 `inc/drivers/` 创建头文件 `my_driver.h`
2. 在 `src/drivers/` 创建源文件 `my_driver.c`
3. 在 `Makefile` 的 `C_SOURCES` 中添加 `src/drivers/my_driver.c`
4. 在 `main.c` 中 `#include "my_driver.h"` 并调用

---

## 常见问题

### Q: 编译报错 "arm-none-eabi-gcc: command not found"

A: 工具链未安装或未添加到 PATH。请参考 1.1 节安装工具链。

### Q: 烧录失败 "Error: no device found"

A: 检查 ST-Link 连接，确保 SWDIO 和 SWCLK 正确连接。

### Q: 串口无输出

A: 检查：
1. TX/RX 是否交叉连接
2. 波特率是否为 115200
3. GND 是否共地

### Q: 舵机抖动

A: 可能原因：
1. 电源不稳 - 使用外部 5V 供电
2. PWM 精度不足 - 检查 TIM 时钟配置
3. 信号线过长 - 缩短接线或加屏蔽