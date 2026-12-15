#ifndef DISPLAY_H
#define DISPLAY_H

#include "types.h"

//---
// Driver-specific functions
//---

/* Dimensions of the display */
#define D_WIDTH 240
#define D_HEIGHT 160

/* dinit(): Initialize the LCD
     This function will initialize the LCD module by manipulating the
     DISPCNT register in order to force the mode 3 with the backgroud 2
     enabled.
     This will allow the direct use the Video RAM which is constantly replicated
     to the screen. */
extern void dinit(void);

//---
// Color-specific information
//---

/* Provide a platform-agnostic definition of color_t.
     Some functions also support transparency, in which case they take an [int]
     as argument and recognize negative values as transparent. */
typedef u16 color_t;

enum
{
     /* some basic colors */
     C_WHITE = 0x7fff,
     C_LIGHT = 0xad55,
     C_DARK = 0x528a,
     C_BLACK = 0x0000,
     C_BLUE = 0x7c00,
     C_GREEN = 0x03e0,
     C_RED = 0x001f,
     /* special colors */
     C_NONE = -1,
     C_INVERT = -2,
};

/* RGB color maker. Takes three channels of value 0..31 each (the extra bit is
     not used). */
#define C_RGB(r, g, b) (((b) << 10) | ((g) << 5) | (r))

//---
// Area rendering functions
//---

/* dclear(): Fill the screen with a single color
     This function clears the screen by painting all the pixels in a single
     color.
     @color normal: Any R5G5B5 color
            special: Any use of special color such as INVERT, will be ignored
     Use drect() if you need operators that modify existing pixels instead of
     replacing them such as invert. */
extern void dclear(color_t color);

/* drect(): Fill a rectangle of the screen
     This functions applies a color or an operator to a rectangle defined by two
     points (x1 y1) and (x2 y2). Both are included in the rectangle.
     @x1 @y1 Top-left rectangle corner (included)
     @x2 @y2 Bottom-right rectangle corner (included)
     @color Any R5G6B5 color, C_NONE or C_INVERT */
extern void drect(int x1, int y1, int x2, int y2, color_t color);

//---
// Point drawing functions
//---

/* dpixel(): Change a pixel's color
     Paints the selected pixel with an opaque color or applies an operator to a
     pixel. Setting pixels individually is a slow method for rendering. Other
     functions that draw lines, rectangles, images or text will take advantage of
     possible optimizations to make the rendering faster, so prefer using them
     when they apply.
     If an operator such as invert is used, the result will depend on the current
     color of the pixel.
     @x @y Coordinates of the pixel to repaint
     @color Any R5G6B5 color, C_NONE or C_INVERT */
extern void dpixel(int x, int y, color_t color);

/* dgetpixel(): Get a pixel's color
     Returns the current color of any pixel in the VRAM. This function ignores
     the rendering window. Returns C_NONE if (x,y) is out of bounds. */
extern color_t dgetpixel(int x, int y);

//---
// Text rendering functions
//---

/* Alignment settings for dtext_opt() and dprint_opt(). Combining a vertical
     and a horizontal alignment option specifies where a given point (x,y) should
     be relative to the rendered string. */
enum {
    /* Horizontal settings: default in dtext() is DTEXT_VALIGN_LEFT */
    DTEXT_VALIGN_LEFT = 0,
    DTEXT_VALIGN_CENTER = 1,
    DTEXT_VALIGN_RIGHT = 2,
    /* Vertical settings: default in dtext() is DTEXT_HALIGN_TOP */
    DTEXT_HALIGN_TOP = 0,
    DTEXT_HALIGN_MIDDLE = 1,
    DTEXT_HALIGN_BOTTOM = 2,
};

/* dtext_opt(): Display a string of text
    This function is the core of the text rendering interface */
extern void dtext_opt(
    int x, int y,           // Coordinates of the anchor of the rendered string
    color_t fg, color_t bg, // Text color and background color
    int halign,             // Where x should be relative to the rendered string
    int valign,             // Where y should be relative to the rendered string
    char const *str         // String to display
);

/* dtext(): Simple version of dtext_opt() with defaults
     Calls dtext_opt() with bg=C_NONE, halign=DTEXT_VALIGN_LEFT and valign=DTEXT_HALIGN_TOP. */
extern void dtext(int x, int y, color_t fg, char const *text);

/* dprint_opt(): Display a formatted string
    This function is exactly like dtext_opt(), but accepts printf-like formats with
    arguments. */
extern void dprint_opt(
    int x, int y,           // Coordinates of the anchor of the rendered string
    color_t fg, color_t bg, // Text color and background color
    int halign,             // Where x should be relative to the rendered string
    int valign,             // Where y should be relative to the rendered string
    char const *format,     // Printf-like format string to display
    ...                     // Potential variadic arguments
);

/* dprint(): Simple version of dprint_op() with defaults
     Calls dprint_opt() with bg=C_NONE, halign=DTEXT_VALIGN_LEFT and valign=DTEXT_HALIGN_TOP */
extern void dprint(int x, int y, int fg, char const *format, ...);

/* dtext_size(): Get the width and height of rendered text
    This function computes the size that the given string would take up if
    rendered */
extern void dtext_size(
    int *width,             // Rendered width
    int *height,            // Rendered height
    char const *str         // String to display
);

/* dprint_size(): Get the width and height of rendered formatted string
    This function is exactly like dtext_size(), but accepts printf-like formats
    with arguments. */
extern void dprint_size(
    int *width,             // Rendered width
    int *height,            // Rendered height
    char const *format,     // Printf-like format string to display
    ...                     // Potential variadic arguments
);

#endif
