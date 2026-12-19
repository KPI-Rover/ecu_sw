# ECU 2.0 timer test (STM32F407VGT6). Needs arm-none-eabi-gcc and newlib:
#   sudo apt install gcc-arm-none-eabi libnewlib-arm-none-eabi stlink-tools
#
#   make          build build/ecu20_timer_test.{elf,bin,hex}
#   make flash    write the .bin with st-flash (ST-Link on J26)

TARGET  = ecu20_timer_test
PREFIX ?= arm-none-eabi-
CC      = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
SIZE    = $(PREFIX)size

CMSIS ?= ../../Drivers/CMSIS
BUILD  = build
MCU   = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

CFLAGS  = $(MCU) -std=gnu11 -O2 -g3 -Wall -Wextra \
          -ffunction-sections -fdata-sections \
          -DSTM32F407xx -DHSE_VALUE=8000000U \
          -I$(CMSIS)/Include -I$(CMSIS)/Device/ST/STM32F4xx/Include
ASFLAGS = $(MCU) -x assembler-with-cpp
LDFLAGS = $(MCU) -T STM32F407XX_FLASH.ld -Wl,--gc-sections \
          -Wl,-Map=$(BUILD)/$(TARGET).map --specs=nano.specs --specs=nosys.specs

OBJS = $(BUILD)/main.o $(BUILD)/system_stm32f4xx.o $(BUILD)/startup_stm32f407xx.o

all: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).bin $(BUILD)/$(TARGET).hex
	$(SIZE) $(BUILD)/$(TARGET).elf

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: src/%.s | $(BUILD)
	$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJS) STM32F407XX_FLASH.ld
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

flash: $(BUILD)/$(TARGET).bin
	st-flash --reset --connect-under-reset write $< 0x08000000

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean
