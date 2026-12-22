PREFIX ?= arm-none-eabi-
CC := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE := $(PREFIX)size
TARGET = build/blink
FLAGS = -mcpu=cortex-m0plus -mthumb -Os -ffreestanding -Wall -Wextra -fdata-sections -ffunction-sections
CFLAGS = $(FLAGS) -std=c11
LDFLAGS = $(FLAGS) -nostdlib -T STM32G030F6.ld -Wl,--gc-sections,-Map=build/blink.map
.PHONY: all clean
all: $(TARGET).elf $(TARGET).hex $(TARGET).bin
build:
	mkdir -p build
build/main.o: main.c | build
	$(CC) $(CFLAGS) -c $< -o $@
build/startup.o: startup.S | build
	$(CC) $(FLAGS) -c $< -o $@
$(TARGET).elf: build/main.o build/startup.o STM32G030F6.ld
	$(CC) $(LDFLAGS) build/startup.o build/main.o -o $@
	$(SIZE) $@
$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@
clean:
	rm -rf build
