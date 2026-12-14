/* custom linker script in order to generate a GameBoyAdvance binary */
OUTPUT_FORMAT("elf32-littlearm", "elf32-bigarm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_bootstrap)

/* address only the cartridge memory area
 * @notes:
 * - skip the cartridge header
 * - other memory area will be cover soon.. */
MEMORY {
    rom (rx) : ORIGIN = 0x080000c0, LENGTH = 32M
}

/* aggressively keep code binary and force it to be located at the start of the ROM
 */
SECTIONS {
    .text : {
        __text_start = . ;
        KEEP(*(.bootstrap));
        KEEP(*(.text));
        __text_end = . ;
    } > rom

    .rodata : {
        __rodata_start = . ;
        KEEP(*(.rodata*));
        __rodata_end = . ;
    } > rom

    __text_size = SIZEOF(.text);
    __rodata_size = SIZEOF(.rodata);
    __rom_size = __rodata_end - 0x08000000;
}
