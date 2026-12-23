#include "common.h"

#ifdef SKIP_ASM
#include "ustr.h"

int func_002FD260(const char* text); // strlen
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", format_uint);
#ifdef SKIP_ASM
unsigned short* format_uint(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits)
{
    if (value == 0) {
        *--end = digits[0];
    } else {
        do {
            *--end = digits[value % base];
            value /= base;
        } while (value);
    }
    return end;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", format_int);
#ifdef SKIP_ASM
// Writes the digits of value's magnitude backwards from end.
unsigned short* format_int(unsigned short* end, int value, unsigned int base, const unsigned short* digits)
{
    if (value < 0) {
        value = -value;
    }
    return format_uint(end, value, base, digits);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", format_double);
#ifdef SKIP_ASM
// Writes the number backwards from end as wide characters.
unsigned short* format_double(unsigned short* end, double value, int decimals)
{
    int point;
    int sign;
    int i = 0;
    int used = 0;
    char* digits = func_002FA330(value, decimals, &point, &sign);
    int length = func_002FD260(digits);
    int total = point + decimals;
    for (; i != total + 1; i++) {
        if (i == decimals) {
            *--end = '.';
        } else {
            int index = total - used;
            if (length < index) {
                *--end = '0';
            } else {
                *--end = digits[index - 1];
            }
            used++;
        }
    }
    return end;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", output_number__FPPUsdiiiiPCUs);
#ifdef SKIP_ASM
// Partial (97.7%, SN compiler): only the registers of s and flags are swapped.
// Formats one number at *out and advances it; returns the field's length.
int output_number(unsigned short** out, double value, int base, int flags, int width, int precision,
                  const unsigned short* digits)
{
    unsigned short buffer[128];
    unsigned short* s = &buffer[127];
    unsigned short* dest = *out;
    int left;
    int length;

    *s = 0;
    // The three float styles all go through the same writer.
    if (flags & 0x40) {
        if (flags & 0x80) {
            s = format_double(s, value, precision);
        } else if (flags & 0x100) {
            s = format_double(s, value, precision);
        } else {
            s = format_double(s, value, precision);
        }
    } else if (flags & 0x20) {
        s = format_uint(s, static_cast<unsigned int>(value), base, digits);
    } else {
        s = format_int(s, static_cast<int>(value), base, digits);
    }

    if ((flags & 0x18) == 8) {
        unsigned short zero = '0';

        for (int n = USTR_length(s); n < width; n++) {
            *--s = zero;
        }
    }

    left = flags & 0x10;
    if (base == 10 && !(flags & 0x20)) {
        if (value < 0) {
            *--s = '-';
        }
        if (value > 0 && (flags & 1)) {
            *--s = '+';
        }
        if (value == 0 && (flags & 1)) {
            *--s = ' ';
        }
        if (value >= 0 && (flags & 5) == 4) {
            *--s = ' ';
        }
    }
    if (base == 8 && (flags & 2)) {
        *--s = '0';
    }
    if (base == 16 && (flags & 2)) {
        *--s = 'x';
        *--s = '0';
    }

    if (!left) {
        unsigned short pad = (flags & 8) ? '0' : ' ';

        for (int n = USTR_length(s); n < width; n++) {
            *--s = pad;
        }
    }

    length = USTR_length(s);
    USTR_copy(dest, s);
    dest += length;
    if (left) {
        int space = ' ';

        for (; length < width; length++) {
            *dest++ = space;
        }
    }
    *out = dest;
    return length;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_vsprintf);
#ifdef SKIP_ASM
// The wide-character vsprintf: copies the format to dest, formatting each % conversion with output_number.
// It counts the characters it writes but returns nothing (the PSP copy has no return value either).
void USTR_vsprintf(unsigned short* dest, const unsigned short* format, va_list args)
{
    unsigned short lower[24];
    unsigned short upper[24];
    unsigned short c;
    int count;
    int flags;
    int width;
    int precision;
    int more;

    count = 0;
    USTR_copycstr(lower, "0123456789abcdef");
    USTR_copycstr(upper, "0123456789ABCDEF");
    c = *format++;
    for (;;) {
        while (c != 0 && c != '%') {
            count++;
            *dest++ = c;
            c = *format++;
        }
        if (c == 0) {
            break;
        }
        more = 1;
        c = *format++;
        flags = 0;
        width = 0;
        precision = 6;
        while (more) {
            switch (c) {
            case '-':
                flags |= 0x10;
                c = *format++;
                break;
            case '+':
                flags |= 1;
                c = *format++;
                break;
            case '0':
                flags |= 8;
                c = *format++;
                break;
            case ' ':
                flags |= 4;
                c = *format++;
                break;
            case '#':
                flags |= 2;
                c = *format++;
                break;
            default:
                more = 0;
                break;
            }
        }
        switch (c) {
        case '*':
            width = va_arg(args, int);
            c = *format++;
            break;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            width = 0;
            while (static_cast<unsigned int>(c - '0') < 10) {
                width = width * 10 + (c - '0');
                c = *format++;
            }
            break;
        }
        if (c == '.') {
            c = *format++;
            switch (c) {
            case '*':
                precision = va_arg(args, int);
                c = *format++;
                break;
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                precision = 0;
                while (static_cast<unsigned int>(c - '0') < 10) {
                    precision = precision * 10 + (c - '0');
                    c = *format++;
                }
                break;
            }
        }
        switch (c) {
        case 'c':
            count++;
            *dest++ = va_arg(args, int);
            break;
        case 'C':
            count++;
            {
                char ch = va_arg(args, int);
                *dest++ = ch;
            }
            break;
        case 'd':
        case 'i':
            count += output_number(&dest, (double)va_arg(args, int), 10, flags, width, precision, lower);
            break;
        case 'o':
            flags |= 0x20;
            count += output_number(&dest, (double)va_arg(args, int), 8, flags, width, precision, lower);
            break;
        case 'u':
            flags |= 0x20;
            count += output_number(&dest, (double)va_arg(args, int), 10, flags, width, precision, lower);
            break;
        case 'x':
        case 'X':
            flags |= 0x20;
            count += output_number(&dest, (double)va_arg(args, int), 16, flags, width, precision,
                                   c == 'x' ? lower : upper);
            break;
        case 'e':
        case 'E':
            count += output_number(&dest, va_arg(args, double), 10, flags | 0x80, width, precision, lower);
            break;
        case 'g':
        case 'G':
            count += output_number(&dest, va_arg(args, double), 10, flags | 0x100, width, precision, lower);
            break;
        case 'f':
            count += output_number(&dest, va_arg(args, double), 10, flags | 0x40, width, precision, lower);
            break;
        case 'n':
            *va_arg(args, int*) = count;
            break;
        case 'p':
        case 'P':
            flags |= 0x28;
            count += output_number(&dest, (double)va_arg(args, int), 16, flags, 8, precision,
                                   c == 'p' ? lower : upper);
            break;
        case 's': {
            const unsigned short* s = va_arg(args, const unsigned short*);
            if (s != 0) {
                unsigned short ch;
                while ((ch = *s++) != 0) {
                    count++;
                    *dest++ = ch;
                }
            } else {
                *dest++ = '(';
                *dest++ = 'n';
                *dest++ = 'u';
                *dest++ = 'l';
                *dest++ = 'l';
                *dest++ = ')';
                count += 6;
            }
            break;
        }
        case 'S': {
            const char* s = va_arg(args, const char*);
            if (s != 0) {
                char ch;
                while ((ch = *s++) != 0) {
                    count++;
                    *dest++ = ch;
                }
            } else {
                *dest++ = '(';
                *dest++ = 'n';
                *dest++ = 'u';
                *dest++ = 'l';
                *dest++ = 'l';
                *dest++ = ')';
                count += 6;
            }
            break;
        }
        default:
            count++;
            *dest++ = c;
            break;
        }
        c = *format++;
    }
    *dest++ = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_sprintf);
#ifdef SKIP_ASM
// The wide-character sprintf.
void USTR_sprintf(unsigned short* dest, const unsigned short* format, ...)
{
    va_list args;

    va_start(args, format);
    USTR_vsprintf(dest, format, args);
    va_end(args);
}
#endif
