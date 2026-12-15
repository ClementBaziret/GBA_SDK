#include "printf.h"

// writes n in decimal, without division since the ARM7 cannot divide:
// each digit is the number of times its power of 10 can be subtracted
static char *put_dec(char *buf, u32 n)
{
    static u32 const powers[] = {
        1000000000, 100000000, 10000000, 1000000, 100000,
        10000, 1000, 100, 10, 1,
    };
    int started = 0;

    for (int i = 0; i < 10; i++)
    {
        int digit = 0;
        while (n >= powers[i])
        {
            n -= powers[i];
            digit++;
        }
        // skip the leading zeros, but always write the last digit
        if (digit != 0 || started || i == 9)
        {
            *buf++ = '0' + digit;
            started = 1;
        }
    }
    return buf;
}

// writes n in base 2^shift (1 = binary, 4 = hexadecimal) with at least
// min_digits digits, each digit is just shift bits of n
static char *put_bits(char *buf, u32 n, int shift, char const *digits, int min_digits)
{
    int mask = (1 << shift) - 1;
    int count = 1;

    // number of digits needed to write n
    while (count * shift < 32 && (n >> (count * shift)) != 0)
        count++;
    if (count < min_digits)
        count = min_digits;

    // most significant digit first
    for (int i = count - 1; i >= 0; i--)
        *buf++ = digits[(n >> (i * shift)) & mask];
    return buf;
}

int mini_printf(char *buf, char const *format, va_list args)
{
    char *start = buf;

    for (int i = 0; format[i] != '\0'; i++)
    {
        if (format[i] != '%')
        {
            *buf++ = format[i];
            continue;
        }

        // format[i] is '%', the type is the next character
        i++;
        char type = format[i];

        if (type == 'd' || type == 'i')
        {
            int n = va_arg(args, int);
            if (n < 0)
            {
                *buf++ = '-';
                // negated as unsigned so that -2147483648 works too
                buf = put_dec(buf, -(u32)n);
            }
            else
                buf = put_dec(buf, n);
        }
        else if (type == 'u')
            buf = put_dec(buf, va_arg(args, u32));
        else if (type == 'x')
            buf = put_bits(buf, va_arg(args, u32), 4, "0123456789abcdef", 1);
        else if (type == 'X')
            buf = put_bits(buf, va_arg(args, u32), 4, "0123456789ABCDEF", 1);
        else if (type == 'b')
            buf = put_bits(buf, va_arg(args, u32), 1, "01", 1);
        else if (type == 'p')
        {
            // 0x and always 8 hexadecimal digits
            *buf++ = '0';
            *buf++ = 'x';
            buf = put_bits(buf, (u32)va_arg(args, void *), 4, "0123456789abcdef", 8);
        }
        else if (type == 'c')
            // a char is passed as an int through the ...
            *buf++ = va_arg(args, int);
        else if (type == 's')
        {
            char const *str = va_arg(args, char const *);
            while (*str != '\0')
                *buf++ = *str++;
        }
        else if (type == '%')
            *buf++ = '%';
        else if (type == '\0')
            // '%' at the very end of the format
            break;
        else
        {
            // unknown type: written as it is
            *buf++ = '%';
            *buf++ = type;
        }
    }

    *buf = '\0';
    return buf - start;
}
