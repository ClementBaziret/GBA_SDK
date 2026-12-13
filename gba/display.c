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

void drect(int x1, int y1, int x2, int y2, color_t color)
{
    for (int y = y1; y <= y2; y++)
    {
        for (int x = x1; x <= x2; x++)
        {
            dpixel(x, y, color);
        }
    }
}

void dpixel(int x, int y, color_t color)
{
    volatile u16 *hw_vram = (void *)0x06000000;

    // off-screen or transparent: nothing to draw
    if (x < 0 || x >= D_WIDTH || y < 0 || y >= D_HEIGHT)
        return;
    if (color == (color_t)C_NONE)
        return;

    // pixels are stored line by line
    int i = y * D_WIDTH + x;

    if (color == (color_t)C_INVERT)
    {
        // flip the 15 color bits (5 red, 5 green, 5 blue)
        hw_vram[i] = ~hw_vram[i] & 0x7fff;
    }
    else
    {
        hw_vram[i] = color;
    }
}

color_t dgetpixel(int x, int y)
{
    volatile u16 *hw_vram = (void *)0x06000000;

    if (x < 0 || x >= D_WIDTH || y < 0 || y >= D_HEIGHT)
        return C_NONE;
    return hw_vram[y * D_WIDTH + x];
}
