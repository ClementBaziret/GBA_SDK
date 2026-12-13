#include "display.h"

void dinit(void)
{
    // LCD Display Control register
    volatile u16 *hw_lcd_dispcnt = (void *)0x04000000;

    // configure the LCD
    // - select mode 3 : full screen Video RAM
    // - select background 2 : required by the mode 3
    *hw_lcd_dispcnt = 0x0403;
}

void dclear(color_t color)
{
    // Video RAM: one u16 color per pixel, line by line (mode 3)
    volatile u16 *hw_vram = (void *)0x06000000;

    // special colors (C_NONE, C_INVERT) are ignored
    if (color == (color_t)C_NONE || color == (color_t)C_INVERT)
        return;

    // set the whole Video RAM
    for (int i = 0; i < D_WIDTH * D_HEIGHT; i++)
    {
        hw_vram[i] = color;
    }
}
