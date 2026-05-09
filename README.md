<p align="center">
  <h1 align="center">🔧 STM32F103 通用外设驱动库</h1>
  <p align="center">
    <strong>标准化、模块化、可移植的 STM32 外设驱动集合</strong>
  </p>
  <p align="center">
    <img src="https://img.shields.io/badge/MCU-STM32F103-blue" alt="MCU">
    <img src="https://img.shields.io/badge/Cortex-M3-green" alt="Core">
    <img src="https://img.shields.io/badge/Language-C11-orange" alt="Language">
    <img src="https://img.shields.io/badge/License-MIT-yellow" alt="License">
    <img src="https://img.shields.io/badge/Toolchain-arm--none--eabi--gcc-red" alt="Toolchain">
  </p>
</p>

---

## 📖 项目简介

本项目是一个基于 **STM32F103C8T6** (蓝色药丸板) 的通用外设驱动库，采用纯寄存器操作 (无 HAL/LL 依赖)，提供以下标准化驱动模块：

| 模块 | 功能 | 引脚 |
|------|------|------|
| **PWM 舵机控制** | TIM3 双通道 50Hz PWM，角度/脉宽控制 | PA6, PA7 |
| **ADC 数据采集** | 12 位多通道采集，滑动平均滤波 | PA0, PA1 |
| **串口指令解析** | USART1 115200-8N1，中断接收 + 命令注册机制 | PA9, PA10 |
| **LED 联动控制** | 常亮/闪烁/呼吸灯，软件定时器驱动 | PB0, PB1, PB12, PC13 |

## 🏗️ 项目结构

```
stm32-peripheral-drive/
├── .clang-format              # 代码格式化配置
├── .gitignore                 # Git 忽略规则
├── LICENSE                    # MIT 许可证
├── Makefile                   # 构建脚本 (arm-none-eabi-gcc)
├── README.md                  # 项目说明文档
│
├── docs/                      # 文档目录
│   ├── getting_started.md     # 快速入门指南
│   └── api_reference.md       # API 参考手册
│
├── linker/                    # 链接脚本
│   └── STM32F103C8Tx_FLASH.ld # STM32F103C8T6 链接脚本
│
├── inc/                       # 头文件目录
│   ├── cmsis/                 # CMSIS 核心 + 芯片寄存器
│   │   ├── core_cm3.h         # Cortex-M3 核心外设 (NVIC, SysTick, SCB)
│   │   └── stm32f103.h        # STM32F103 外设寄存器定义
│   ├── config/                # 配置文件
│   │   └── board_config.h     # 板级硬件配置 (引脚/时钟/参数)
│   └── drivers/               # 驱动接口
│       ├── gpio_utils.h       # GPIO 操作工具
│       ├── pwm_servo.h        # PWM 舵机控制接口
│       ├── adc_sensor.h       # ADC 数据采集接口
│       ├── uart_protocol.h    # 串口指令解析接口
│       └── led_control.h      # LED 联动控制接口
│
└── src/                       # 源文件目录
    ├── startup/
    │   └── startup_stm32f103.s    # 启动文件 (汇编)
    ├── system/
    │   └── system_stm32f103.c     # 系统初始化 (时钟/SysTick)
    ├── drivers/                   # 驱动实现
    │   ├── pwm_servo.c            # PWM 舵机驱动
    │   ├── adc_sensor.c           # ADC 采集驱动
    │   ├── uart_protocol.c        # 串口协议驱动
    │   └── led_control.c          # LED 控制驱动
    └── app/                       # 应用层
        ├── main.c                 # 主程序 (命令行交互)
        └── interrupts.c           # 中断服务函数
```

## 🚀 快速开始

### 1. 环境准备

安装 ARM 交叉编译工具链：

```bash
# Ubuntu/Debian
sudo apt install gcc-arm-none-eabi

# macOS (Homebrew)
brew install --cask gcc-arm-embedded

# Windows
# 下载: https://developer.arm.com/downloads/-/gnu-rm
```

安装 OpenOCD (可选，用于烧录调试)：

```bash
# Ubuntu/Debian
sudo apt install openocd

# macOS
brew install openocd
```

### 2. 编译

```bash
# 克隆项目
git clone https://github.com/your-username/stm32-peripheral-drive.git
cd stm32-peripheral-drive

# 编译
make

# 清理
make clean
```

编译成功后，`build/` 目录下生成：
- `stm32f103_peripheral_drive.elf` - ELF 可执行文件
- `stm32f103_peripheral_drive.hex` - Intel HEX 烧录文件
- `stm32f103_peripheral_drive.bin` - 二进制烧录文件

### 3. 烧录

```bash
# 通过 ST-Link 烧录 (需要 OpenOCD)
make flash

# 或使用其他工具
st-flash write build/stm32f103_peripheral_drive.bin 0x08000000
```

### 4. 串口调试

连接 USB-TTL 转换器：
- TX (转换器) → PA10 (STM32 RX)
- RX (转换器) → PA9 (STM32 TX)
- GND → GND

使用串口工具 (115200-8N1) 连接后，发送指令：

```
$HELP#              → 显示帮助信息
$STATUS#            → 查询系统状态
$SERVO,0,90#        → 舵机1 转到 90°
$SERVO,1,180#       → 舵机2 转到 180°
$ADC,0#             → 查询电位器 ADC 值
$ADC,1#             → 查询温度传感器 ADC 值
$LED,0,ON#          → 打开 LED1
$LED,1,BLINK,500#   → LED2 以 500ms 周期闪烁
$LED,2,BREATH,2000# → LED3 呼吸灯 (2s 周期)
$LED,3,OFF#         → 关闭板载 LED
```

## 📐 硬件连接

### 引脚分配图

```
STM32F103C8T6 (蓝色药丸板)
┌─────────────────────────────────┐
│                                 │
│  PA0  ← ADC 电位器 (3.3V)      │
│  PA1  ← ADC 温度传感器          │
│  PA6  → 舵机1 PWM 信号线        │
│  PA7  → 舵机2 PWM 信号线        │
│  PA9  → USART1 TX (串口发送)    │
│  PA10 ← USART1 RX (串口接收)    │
│                                 │
│  PB0  → LED1 (绿色/状态指示)    │
│  PB1  → LED2 (蓝色/运行指示)    │
│  PB12 → LED3 (红色/告警指示)    │
│  PC13 → 板载 LED (红色/低有效)  │
│                                 │
│  GND  → 公共地线                │
│  3.3V → 传感器电源              │
│  5V   → 舵机电源 (建议外部)     │
└─────────────────────────────────┘
```

### 典型接线示意

```
                    ┌──────────────┐
  电位器 ──────────┤ PA0 (ADC)    │
  温度传感器 ──────┤ PA1 (ADC)    │
                    │              │
  舵机1 信号线 ────┤ PA6 (PWM)    │
  舵机2 信号线 ────┤ PA7 (PWM)    │
                    │   STM32F103  │
  USB-TTL TX ──────┤ PA10 (RX)    │
  USB-TTL RX ──────┤ PA9  (TX)    │
                    │              │
  LED1 (绿) ───────┤ PB0          │
  LED2 (蓝) ───────┤ PB1          │
  LED3 (红) ───────┤ PB12         │
  板载LED ──────────┤ PC13         │
                    └──────────────┘
```

## ⚙️ 配置说明

### 时钟配置

在 `inc/config/board_config.h` 中修改时钟参数：

```c
#define SYSCLK_FREQ_HZ   72000000UL   // 系统时钟 72MHz
#define HSE_VALUE         8000000UL    // 外部晶振 8MHz
```

### 舵机参数调整

```c
#define SERVO_MIN_PULSE_US    500      // 0° 脉宽 (微秒)
#define SERVO_MAX_PULSE_US    2500     // 180° 脉宽 (微秒)
#define SERVO_PWM_FREQ_HZ     50       // PWM 频率 (Hz)
```

### ADC 滤波配置

```c
#define ADC_FILTER_SIZE       8        // 滑动平均窗口 (2的幂)
#define ADC_VREF_MV           3300     // 参考电压 (mV)
```

### 串口协议配置

```c
#define UART_BAUDRATE         115200   // 波特率
#define UART_FRAME_HEADER     '$'      // 帧头
#define UART_FRAME_TAIL       '#'      // 帧尾
#define UART_FRAME_SEPARATOR  ','      // 分隔符
```

## 🔌 移植指南

本驱动库可轻松移植到其他 STM32F103 系列芯片：

1. **修改链接脚本** (`linker/STM32F103C8Tx_FLASH.ld`)
   - 调整 Flash 和 RAM 大小

2. **修改启动文件** (`src/startup/startup_stm32f103.s`)
   - 更新中断向量表 (根据芯片型号)

3. **修改板级配置** (`inc/config/board_config.h`)
   - 更新引脚分配
   - 调整时钟参数
   - 修改外设实例

4. **无需修改驱动代码** — 所有驱动通过 `board_config.h` 间接访问硬件

## 📝 串口协议格式

### 帧结构

```
┌──────┬──────────┬──────┬──────────┬──────┬───┐
│ 帧头 │  命令名   │ 分隔 │  参数1   │ 分隔 │...│ 帧尾
│  $   │  CMD     │  ,   │  PARAM1  │  ,   │...│  #
└──────┴──────────┴──────┴──────────┴──────┴───┘
```

### 自定义命令扩展

在 `main.c` 中添加新的命令回调：

```c
// 1. 实现回调函数
static void Cmd_MyCommand(const UART_Command_t *cmd) {
    // 解析参数: cmd->params[0], cmd->params[1], ...
    // 发送响应: UART_Printf("[OK] result\r\n");
}

// 2. 添加到命令注册表
static const UART_CmdEntry_t g_commands[] = {
    // ... 已有命令 ...
    { "MYCMD", "My custom command: $MYCMD,<param>#", Cmd_MyCommand },
};
```

## 🛠️ 构建系统

### Makefile 目标

| 命令 | 说明 |
|------|------|
| `make` | 编译项目 (默认) |
| `make clean` | 清除编译产物 |
| `make flash` | 通过 OpenOCD 烧录 |
| `make size` | 显示固件大小 |
| `make disasm` | 生成反汇编文件 |
| `make format` | 格式化代码 (需要 clang-format) |

### 代码格式化

项目使用 `.clang-format` 统一代码风格：

```bash
# 格式化所有源码
make format

# 或手动格式化单个文件
clang-format -i src/app/main.c
```

## 📄 许可证

本项目采用 [MIT License](LICENSE) 开源许可证。

## 🙏 致谢

- [ARM CMSIS](https://github.com/ARM-software/CMSIS) - Cortex 微控制器软件接口标准
- [ST RM0008](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx102xx103xx105xx-and-107xx-armbased-32bit-mcus-stmicroelectronics.pdf) - STM32F1 参考手册
- [STM32 Base Project](https://github.com/noahp/stm32-base-project) - 项目结构参考