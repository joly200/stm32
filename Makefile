TARGET  := stm32f103_demo
BUILD   := build

# ----- 工具链 -----
TOOLCHAIN := /f/C_Drive/msys64/ucrt64/bin
# 把 ucrt64/bin 前置到 PATH，避免 cc1 加载 Git/Strawberry 的旧 DLL
export PATH := $(TOOLCHAIN):$(PATH)
# TEMP/TMP 短路径名 (ADMINI~1) 会导致 gcc 无法创建临时文件，使用完整路径
export TMP  := C:\Users\Administrator\AppData\Local\Temp
export TEMP := C:\Users\Administrator\AppData\Local\Temp
CC  := $(TOOLCHAIN)/arm-none-eabi-gcc
AS  := $(TOOLCHAIN)/arm-none-eabi-gcc   # 用 GCC 驱动 .s，可处理预处理指令
LD  := $(TOOLCHAIN)/arm-none-eabi-gcc
SZ  := $(TOOLCHAIN)/arm-none-eabi-size
OBJCOPY := $(TOOLCHAIN)/arm-none-eabi-objcopy

# ----- CPU 参数 -----
CPU_FLAGS := -mcpu=cortex-m3 -mthumb

# ----- 源文件 -----
C_SRC := main.c \
         Core/Src/i2c_soft.c \
         Core/Src/ssd1306.c \
         Core/Src/font5x8.c \
         Core/Src/data.c	\
		 Core/Src/delay.c	\
		 Core/Src/gy_302.c

ASM_SRC := Core/Startup/startup_stm32f103xb.s \
           Core/Src/asm_funcs.s

# ----- 编译标志 -----
CFLAGS := $(CPU_FLAGS) \
          -O2 -Wall -Wextra \
          -ffunction-sections -fdata-sections \
          -std=c11 \
          -ICore/Inc

ASFLAGS := $(CPU_FLAGS) -x assembler-with-cpp

LDFLAGS := $(CPU_FLAGS) \
           -T STM32F103C8TX.ld \
           -Wl,--gc-sections \
           -Wl,-Map=$(BUILD)/$(TARGET).map \
           --specs=nano.specs --specs=nosys.specs \
           -nostartfiles

# ----- 目标文件列表 -----
OBJ_DIR := $(BUILD)/obj
C_OBJ   := $(C_SRC:%.c=$(OBJ_DIR)/%.o)
ASM_OBJ := $(ASM_SRC:%.s=$(OBJ_DIR)/%.o)
OBJS    := $(C_OBJ) $(ASM_OBJ)

OPENOCD := /f/C_Drive/msys64/ucrt64/bin/openocd
OCD_SCRIPTS := /f/C_Drive/msys64/ucrt64/share/openocd/scripts

# ----- 规则 -----
.PHONY: all clean flash size

all: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).hex $(BUILD)/$(TARGET).bin
	@$(SZ) $<

$(BUILD)/$(TARGET).elf: $(OBJS) | $(BUILD)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.s | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -c $< -o $@

$(BUILD) $(OBJ_DIR):
	mkdir -p $@

# 通过 OpenOCD + ST-Link 烧录
flash: $(BUILD)/$(TARGET).bin
	$(OPENOCD) -s $(OCD_SCRIPTS) -f interface/stlink.cfg -f target/stm32f1x.cfg \
	        -c "program $< 0x08000000 verify reset exit"

size: $(BUILD)/$(TARGET).elf
	$(SZ) $<

clean:
	rm -rf $(BUILD)
