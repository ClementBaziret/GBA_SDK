CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
CARTRIDGE = ../target/debug/cartridge

CFLAGS = -mcpu=arm7tdmi -mlittle-endian -nostdlib -T gba.ld

all: test.gba

# 1. compile + link with our linker script -> ELF executable
test.elf: bootstrap.S gba.ld
	$(CC) $(CFLAGS) -o test.elf bootstrap.S

# 2. keep only the raw instructions
test.bin: test.elf
	$(OBJCOPY) -O binary test.elf test.bin

# 3. add the cartridge header in front
test.gba: test.bin
	$(CARTRIDGE) hdr gen -o test.gba -b test.bin

clean:
	rm -f test.elf test.bin test.gba

.PHONY: all clean
