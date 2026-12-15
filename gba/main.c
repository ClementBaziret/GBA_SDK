#include <stdbool.h>
#include "display.h"

void layout_test(void)
{
    int width, height;
    dtext_size(&width, &height, "Welcome!");

    drect(D_WIDTH / 2 - 1, 0, D_WIDTH / 2 + 1, D_HEIGHT, C_RED);
    dtext_opt(D_WIDTH / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_CENTER, "Welcome!");
    dtext_opt(D_WIDTH / 2 + width / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_LEFT, "Welcome!");
    dtext_opt(D_WIDTH / 2 - width / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_RIGHT, "Welcome!");
    dtext_opt(D_WIDTH / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_TOP, DTEXT_VALIGN_CENTER, "Welcome!");
    dtext_opt(D_WIDTH / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_BOTTOM, DTEXT_VALIGN_CENTER, "Welcome!");
    drect(D_WIDTH / 2 - 1, 11, D_WIDTH / 2 + 1, 13, C_BLUE);
}

void printf_test(void)
{
    dprint(4, 40 + 15 * 0, C_BLACK, "d:%d i:%i u:%u", -42, 1234, 4000000000u);
    dprint(4, 40 + 15 * 1, C_BLACK, "x:%x X:%X %#x", 0xabcdef, 0xABCDEF, 0xFF);
    dprint(4, 40 + 15 * 2, C_BLACK, "p:%p 08x:[%08x]", (void *)0x03007f00, 0x3007f00);
    dprint(4, 40 + 15 * 3, C_BLACK, "5d:[%5d] 05d:[%05d]", 42, -42);
    dprint(4, 40 + 15 * 4, C_BLACK, "s:%s c:%c b:%b 100%%", "GBA", '!', 5);

    int width, height;
    dprint_size(&width, &height, "size: %dx%d", 50, 50);
    dprint_opt(6, 140, C_WHITE, C_INVERT, DTEXT_HALIGN_TOP, DTEXT_VALIGN_LEFT, "size: %dx%d", width, height);
}

// linker script symbols: they have no content, their address is the value
extern void __rom_size;
extern void __text_size;
extern void __rodata_size;

// sp and lr are the r13 and r14 left by the BIOS, sent by the bootstrap
void main(u32 sp, u32 lr)
{
    u32 rom_size;
    u32 code_size;
    u32 const_size;
    int y;

    rom_size = (u32)&__rom_size;
    code_size = (u32)&__text_size;
    const_size = (u32)&__rodata_size;

    dinit();
    dclear(C_RED);
    dtext_opt(
        D_WIDTH / 2 - 32, 12,
        C_BLACK, C_NONE,
        DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_CENTER,
        "Welcome!");
    y = 3;
    dprint(1, (13 * y++), C_BLACK, "ROM: %do", rom_size);
    dprint(1, (13 * y++), C_BLACK, "Code: %do", code_size);
    dprint(1, (13 * y++), C_BLACK, "read-only data: %do", const_size);
    dprint(1, (13 * y++), C_BLACK, "stack: %p", sp);
    dprint(1, (13 * y++), C_BLACK, "BIOS: %p", lr);
    return;
}
