#ifndef PRINTF_H
#define PRINTF_H

#include <stdarg.h>
#include "types.h"

/* mini_printf(): Format a string into a buffer
     Small printf without a C library. Writes the formatted string and its
     final '\0' into buf, which must be big enough, and returns the number of
     characters written (without the '\0').
     Supported: %d %i %u %x %X %b %p %c %s %%
     For %d %i %u %x %X: minimum width (%5d), zero padding (%05d) and
     0x prefix (%#x). */
int mini_printf(char *buf, char const *format, va_list args);

#endif
