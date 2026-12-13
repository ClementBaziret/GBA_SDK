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

#endif
