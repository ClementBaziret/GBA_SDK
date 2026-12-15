#include <stdbool.h>
#include "display.h"

void main(void)
{
    dinit();
    dclear(C_WHITE);
    int width, height;
    dtext_size(&width, &height, "Welcome!");

    drect(D_WIDTH / 2 - 1, 0, D_WIDTH / 2 + 1, D_HEIGHT, C_RED);
    dtext_opt(D_WIDTH / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_CENTER, "Welcome!");
    dtext_opt(D_WIDTH / 2 + width / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_LEFT, "Welcome!");
    dtext_opt(D_WIDTH / 2 - width / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_RIGHT, "Welcome!");
    dtext_opt(D_WIDTH / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_TOP, DTEXT_VALIGN_CENTER, "Welcome!");
    dtext_opt(D_WIDTH / 2, 12, C_BLACK, C_NONE, DTEXT_HALIGN_BOTTOM, DTEXT_VALIGN_CENTER, "Welcome!");
    drect(D_WIDTH / 2 - 1, 11, D_WIDTH / 2 + 1, 13, C_BLUE);

    return;
}

// void main(u32 sp, u32 lr)
// {
// u32 rom_size;
// u32 code_size;
// u32 const_size;
// int y;
// rom_size = ... // <-- à vous de faire de la magie avec le linkerscript
// code_size = ... // <-- à vous de faire de la magie avec le linkerscript
// const_size = ... // <-- à vous de faire de la magie avec le linkerscrpit
// dinit();
// dclear(C_RED);
// dtext_opt(
// D_WIDTH/2 - 32, 12,
// C_BLACK, C_NONE,
// DTEXT_HALIGN_MIDDLE, DTEXT_VALIGN_CENTER,
// "Welcome!"
// );
// y = 3;
// dprint(1, (13 * y++), C_BLACK, "ROM: %do", rom_size);
// dprint(1, (13 * y++), C_BLACK, "Code: %do", code_size);
// dprint(1, (13 * y++), C_BLACK, "read-only data: %do", const_size);
// dprint(1, (13 * y++), C_BLACK, "stack: %p", sp);
// dprint(1, (13 * y++), C_BLACK, "BIOS: %p", lr);
// return;
// }
