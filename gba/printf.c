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

// writes n in base 2^shift (1 = binary, 4 = hexadecimal),
// each digit is just shift bits of n
static char *put_bits(char *buf, u32 n, int shift, char const *digits)
{
    int mask = (1 << shift) - 1;
    int count = 1;

    // number of digits needed to write n
    while (count * shift < 32 && (n >> (count * shift)) != 0)
        count++;

    // most significant digit first
    for (int i = count - 1; i >= 0; i--)
        *buf++ = digits[(n >> (i * shift)) & mask];
    return buf;
}

// writes prefix ("-", "0x" or "") and the len digits, padded up to width
// characters with spaces before the prefix or with zeros after it
static char *put_padded(char *buf, char const *digits, int len,
                        char const *prefix, int width, int zero)
{
    int prefix_len = 0;
    while (prefix[prefix_len] != '\0')
        prefix_len++;

    int pad = width - prefix_len - len;

    if (!zero)
    {
        for (; pad > 0; pad--)
            *buf++ = ' ';
    }
    while (*prefix != '\0')
        *buf++ = *prefix++;
    if (zero)
    {
        for (; pad > 0; pad--)
            *buf++ = '0';
    }
    for (int i = 0; i < len; i++)
        *buf++ = digits[i];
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
        i++;

        // flags: '0' pads with zeros, '#' adds the 0x prefix
        int zero = 0;
        int hash = 0;
        while (format[i] == '0' || format[i] == '#')
        {
            if (format[i] == '0')
                zero = 1;
            else
                hash = 1;
            i++;
        }

        // minimum width (a multiplication is fine, only division is missing)
        int width = 0;
        while (format[i] >= '0' && format[i] <= '9')
        {
            width = width * 10 + format[i] - '0';
            i++;
        }

        // the digits of a number are written here first, then padded into buf
        char type = format[i];
        char digits[32];
        char *end;

        if (type == 'd' || type == 'i')
        {
            int n = va_arg(args, int);
            // negated as unsigned so that -2147483648 works too
            if (n < 0)
                end = put_dec(digits, -(u32)n);
            else
                end = put_dec(digits, n);
            buf = put_padded(buf, digits, end - digits, n < 0 ? "-" : "", width, zero);
        }
        else if (type == 'u')
        {
            end = put_dec(digits, va_arg(args, u32));
            buf = put_padded(buf, digits, end - digits, "", width, zero);
        }
        else if (type == 'x')
        {
            end = put_bits(digits, va_arg(args, u32), 4, "0123456789abcdef");
            buf = put_padded(buf, digits, end - digits, hash ? "0x" : "", width, zero);
        }
        else if (type == 'X')
        {
            end = put_bits(digits, va_arg(args, u32), 4, "0123456789ABCDEF");
            buf = put_padded(buf, digits, end - digits, hash ? "0X" : "", width, zero);
        }
        else if (type == 'p')
        {
            // same as %#010x: 0x and always 8 hexadecimal digits
            end = put_bits(digits, (u32)va_arg(args, void *), 4, "0123456789abcdef");
            buf = put_padded(buf, digits, end - digits, "0x", 10, 1);
        }
        else if (type == 'b')
            buf = put_bits(buf, va_arg(args, u32), 1, "01");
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
