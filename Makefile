# ===========================================================================
# STM32F103 通用外设驱动库 - Makefile
# ===========================================================================
# 使用方法:
#   make          - 编译项目，生成 build/ 目录下的 .elf / .hex / .bin 文件
#   make clean    - 清除所有编译产物
#   make flash    - 通过 OpenOCD 烧录到目标芯片
#   make size     - 显示固件各段大小
#   make disasm   - 生成反汇编文件
#   make format   - 使用 clang-format 格式化所有源码
# ===========================================================================

# ----------------------------- 工具链配置 -----------------------------------
PREFIX  = arm-none-eabi-
CC      = $(PREFIX)gcc
AS      = $(PREFIX)gcc -x assembler-with-cpp
CP      = $(PREFIX)objcopy
SZ      = $(PREFIX)size
OD      = $(PREFIX)objdump

# ----------------------------- 目标芯片宏定义 --------------------------------
# STM32F103C8T6: 中容量器件，64KB Flash，20KB SRAM
DEVICE_DEFINE = STM32F103xB

# ----------------------------- 目录结构 -------------------------------------
BUILD_DIR   = build
TARGET_DIR  = build
TARGET_NAME = stm32f103_peripheral_drive

# 头文件搜索路径
C_INCLUDES = \
	-Iinc \
	-Iinc/cmsis \
	-Iinc/config

# 源文件目录
C_SOURCES = \
	src/system/system_stm32f103.c \
	src/drivers/pwm_servo.c \
	src/drivers/adc_sensor.c \
	src/drivers/uart_protocol.c \
	src/drivers/led_control.c \
	src/app/main.c \
	src/app/interrupts.c

# 汇编源文件
ASM_SOURCES = \
	src/startup/startup_stm32f103.s

# 链接脚本
LD_SCRIPT = linker/STM32F103C8Tx_FLASH.ld

# ----------------------------- 编译选项 -------------------------------------
# CPU 架构参数
CPU = -mcpu=cortex-m3
FPU =
FLOAT-ABI =
MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)

# C 编译选项
CFLAGS  = $(MCU)
CFLAGS += $(C_INCLUDES)
CFLAGS += -D$(DEVICE_DEFINE)
CFLAGS += -Wall -Wextra -Wshadow -Wdouble-promotion
CFLAGS += -fdata-sections -ffunction-sections
CFLAGS += -std=c11
CFLAGS += -g -Og
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)"

# 汇编编译选项
ASFLAGS = $(MCU)
ASFLAGS += $(C_INCLUDES)
ASFLAGS += -D$(DEVICE_DEFINE)
ASFLAGS += -Wall

# 链接选项
LDSCRIPT_FLAG = -T$(LD_SCRIPT)
LDFLAGS  = $(MCU)
LDFLAGS += $(LDSCRIPT_FLAG)
LDFLAGS += -specs=nano.specs
LDFLAGS += -lc -lm -lnosys
LDFLAGS += -Wl,-Map=$(TARGET_DIR)/$(TARGET_NAME).map,--cref
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,--print-memory-usage

# ----------------------------- 构建规则 -------------------------------------
# 目标文件列表
OBJECTS  = $(addprefix $(BUILD_DIR)/,$(C_SOURCES:.c=.o))
OBJECTS += $(addprefix $(BUILD_DIR)/,$(ASM_SOURCES:.s=.o))

# 依赖文件列表
DEPS = $(OBJECTS:.o=.d)

# 最终输出文件
ELF_FILE = $(TARGET_DIR)/$(TARGET_NAME).elf
HEX_FILE = $(TARGET_DIR)/$(TARGET_NAME).hex
BIN_FILE = $(TARGET_DIR)/$(TARGET_NAME).bin

# 默认目标
all: $(ELF_FILE) $(HEX_FILE) $(BIN_FILE) size

# 编译 C 源文件
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -Wa,-a,-ad,-alms=$(BUILD_DIR)/$(<:.c=.lst) $< -o $@

# 编译汇编源文件
$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) -c $(ASFLAGS) $< -o $@

# 链接
$(ELF_FILE): $(OBJECTS)
	@echo ""
	@echo "========================================="
	@echo "  Linking: $(TARGET_NAME)"
	@echo "========================================="
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	@echo ""

# 生成 HEX 文件
$(HEX_FILE): $(ELF_FILE)
	$(CP) -O ihex $< $@

# 生成 BIN 文件
$(BIN_FILE): $(ELF_FILE)
	$(CP) -O binary -S $< $@

# 显示固件大小
size: $(ELF_FILE)
	$(SZ) $<

# 生成反汇编
disasm: $(ELF_FILE)
	$(OD) -d -S $< > $(TARGET_DIR)/$(TARGET_NAME).dis

# 烧录 (OpenOCD)
flash: $(ELF_FILE)
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
		-c "program $(ELF_FILE) verify reset exit"

# 格式化代码
format:
	clang-format -i $(C_SOURCES) $(addprefix inc/,$(notdir $(wildcard inc/*.h)))

# 清理
clean:
	@echo "Cleaning build directory..."
	@rm -rf $(BUILD_DIR)
	@echo "Done."

# 包含依赖文件
-include $(DEPS)

.PHONY: all clean flash size disasm format