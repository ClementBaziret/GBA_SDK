#include "display.h"
#include "font.h"
#include "printf.h"

extern struct font const font8x12;
#define DTEXT_FONT font8x12

#define DTEXT_SPACING 1

// size of the stack buffer that holds a formatted string
#define DPRINT_BUFFER 256

// glyph number of a character, characters outside of the font use the last glyph
static int glyph_index(struct font const *font, char c)
{
    int i = (u8)c - font->first;

    if (i < 0 || i >= font->count)
        return font->count - 1;
    return i;
}

// width of one glyph, spacing included
static int glyph_advance(struct font const *font, int i)
{
    if (!font->proportional)
        return font->width;
    return font->glyphs[i].width + DTEXT_SPACING;
}

// draws one glyph with its top-left corner of the cell at (x, y)
static void draw_glyph(struct font const *font, int i, int x, int y, color_t fg)
{
    // monospace: the full cell, glyphs one after the other
    u32 offset = i * font->width * font->height;
    int width = font->width;
    int height = font->height;

    // proportional: cropped glyph, starting at row y of the cell
    if (font->proportional)
    {
        offset = font->glyphs[i].offset;
        width = font->glyphs[i].width;
        height = font->glyphs[i].height;
        y += font->glyphs[i].y;
    }

    for (int gy = 0; gy < height; gy++)
    {
        for (int gx = 0; gx < width; gx++)
        {
            // 1 bit per pixel, most significant bit first
            u32 bit = offset + gy * width + gx;
            if (font->data[bit / 8] & (0x80 >> (bit % 8)))
                dpixel(x + gx, y + gy, fg);
        }
    }
}

void dtext_size(int *width, int *height, char const *str)
{
    struct font const *font = &DTEXT_FONT;

    *width = 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        *width += glyph_advance(font, glyph_index(font, str[i]));
    }
    // no spacing after the last glyph
    if (font->proportional && *width > 0)
        *width -= DTEXT_SPACING;
    *height = font->height;
}

void dtext_opt(
    int x, int y,
    color_t fg, color_t bg,
    int halign,
    int valign,
    char const *str)
{
    struct font const *font = &DTEXT_FONT;
    int width;
    int height;

    dtext_size(&width, &height, str);

    if (valign == DTEXT_VALIGN_CENTER)
        x -= width / 2;
    if (valign == DTEXT_VALIGN_RIGHT)
        x -= width;
    if (halign == DTEXT_HALIGN_MIDDLE)
        y -= height / 2;
    if (halign == DTEXT_HALIGN_BOTTOM)
        y -= height;

    drect(x, y, x + width - 1, y + height - 1, bg);

    for (int i = 0; str[i] != '\0'; i++)
    {
        int glyph = glyph_index(font, str[i]);
        draw_glyph(font, glyph, x, y, fg);
        x += glyph_advance(font, glyph);
    }
}

void dtext(int x, int y, color_t fg, char const *text)
{
    dtext_opt(x, y, fg, C_NONE, DTEXT_HALIGN_TOP, DTEXT_VALIGN_LEFT, text);
}

void dprint_opt(
    int x, int y,
    color_t fg, color_t bg,
    int halign,
    int valign,
    char const *format, ...)
{
    char str[DPRINT_BUFFER];
    va_list args;

    va_start(args, format);
    mini_printf(str, format, args);
    va_end(args);
    dtext_opt(x, y, fg, bg, halign, valign, str);
}

void dprint(int x, int y, int fg, char const *format, ...)
{
    char str[DPRINT_BUFFER];
    va_list args;

    va_start(args, format);
    mini_printf(str, format, args);
    va_end(args);
    dtext(x, y, fg, str);
}

void dprint_size(int *width, int *height, char const *format, ...)
{
    char str[DPRINT_BUFFER];
    va_list args;

    va_start(args, format);
    mini_printf(str, format, args);
    va_end(args);
    dtext_size(width, height, str);
}
