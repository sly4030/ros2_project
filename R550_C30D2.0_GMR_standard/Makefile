.DEFAULT_GOAL := all
ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /C
endif

TARGET := WHEELTEC
BUILD := build
PREFIX ?= arm-none-eabi-
CC := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE := $(PREFIX)size
OPENOCD_ROOT ?= D:/ProgramFiles/OpenOCD-20230103-0.12.0
OPENOCD ?= $(OPENOCD_ROOT)/bin/openocd.exe
INTERFACE ?= interface/stlink.cfg
include sources.mk
C_SOURCES += SYSTEM/gcc/gcc_syscalls.c
ASM_SOURCE := CORE/startup_stm32f407_gcc.S
OBJECTS := $(addprefix $(BUILD)/,$(addsuffix .o,$(C_SOURCES) $(ASM_SOURCE)))
CPU := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
DEFINES := -DSTM32F40_41xxx -DUSE_STDPERIPH_DRIVER -DARM_MATH_CM4 -DUSE_USB_OTG_FS -include SYSTEM/gcc/gcc_compat.h
CFLAGS := $(CPU) $(DEFINES) $(C_INCLUDES) -std=gnu99 -O2 -g3 -ffunction-sections -fdata-sections -fcommon -funsigned-char -fno-strict-aliasing -Wall -Wno-pointer-sign -Wno-unused-variable -Wno-unused-function
LDFLAGS := $(CPU) -TSTM32F407VE.ld --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections,-Map=$(BUILD)/$(TARGET).map -Wl,-u,_printf_float

.PHONY: all clean flash debug reset size
all: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).hex $(BUILD)/$(TARGET).bin

$(BUILD)/$(TARGET).elf: $(OBJECTS) STM32F407VE.ld Makefile sources.mk
	$(CC) $(OBJECTS) $(LDFLAGS) -lm -o "$@"
	$(SIZE) "$@"

$(BUILD)/%.o: % Makefile sources.mk SYSTEM/gcc/gcc_compat.h
ifeq ($(OS),Windows_NT)
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
else
	@mkdir -p "$(@D)"
endif
	$(CC) $(CFLAGS) -MMD -MP -x $(if $(filter %.S,$<),assembler-with-cpp,c) -c "$<" -o "$@"

$(BUILD)/%.hex: $(BUILD)/%.elf
	$(OBJCOPY) -O ihex "$<" "$@"
$(BUILD)/%.bin: $(BUILD)/%.elf
	$(OBJCOPY) -O binary "$<" "$@"
flash: all
	"$(OPENOCD)" -s "$(OPENOCD_ROOT)/share/openocd/scripts" -f $(INTERFACE) -f openocd.cfg -c "program {$(BUILD)/$(TARGET).elf} verify reset exit"
debug: $(BUILD)/$(TARGET).elf
	"$(OPENOCD)" -s "$(OPENOCD_ROOT)/share/openocd/scripts" -f $(INTERFACE) -f openocd.cfg
reset:
	"$(OPENOCD)" -s "$(OPENOCD_ROOT)/share/openocd/scripts" -f $(INTERFACE) -f openocd.cfg -c "init; reset run; shutdown"
size: $(BUILD)/$(TARGET).elf
	$(SIZE) "$<"
clean:
ifeq ($(OS),Windows_NT)
	@if exist "$(BUILD)" rmdir /s /q "$(BUILD)"
else
	rm -rf "$(BUILD)"
endif
-include $(OBJECTS:.o=.d)
