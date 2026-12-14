CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
CARTRIDGE = ../target/debug/cartridge

# every generated file goes in this folder
BUILD = build

CFLAGS = -mcpu=arm7tdmi -mlittle-endian -nostdlib -T gba.ld -Wl,-Map=$(BUILD)/gba.map

all: $(BUILD)/test.gba

# 1. compile + link with our linker script -> ELF executable
SRC = main.c display.c bootstrap.S
HEADERS = display.h types.h

$(BUILD)/test.elf: $(SRC) $(HEADERS) gba.ld
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -o $(BUILD)/test.elf $(SRC)

# 2. keep only the raw instructions
$(BUILD)/test.bin: $(BUILD)/test.elf
	$(OBJCOPY) -O binary $(BUILD)/test.elf $(BUILD)/test.bin

# 3. add the cartridge header in front
$(BUILD)/test.gba: $(BUILD)/test.bin
	$(CARTRIDGE) hdr gen -o $(BUILD)/test.gba -b $(BUILD)/test.bin

clean:
	rm -rf $(BUILD)

.PHONY: all clean
