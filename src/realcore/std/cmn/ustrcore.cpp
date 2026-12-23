#include "common.h"

#ifdef SKIP_ASM
#include "ustr.h"
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_length);
#ifdef SKIP_ASM
int USTR_length(const unsigned short* str)
{
    int length = 0;
    while (*str != 0) {
        str++;
        length++;
    }
    return length;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_findchar);
#ifdef SKIP_ASM
int USTR_findchar(const unsigned short* str, unsigned short ch)
{
    int index;
    for (index = 0; str[index] != 0; index++) {
        if (str[index] == ch) {
            return index;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_find);
#ifdef SKIP_ASM
int USTR_find(const unsigned short* str, const unsigned short* sub)
{
    int length = USTR_length(sub);
    int index;
    for (index = 0; str[index] != 0; index++) {
        if (USTR_ncompare(&str[index], sub, length) == 0) {
            return index;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_compare);
#ifdef SKIP_ASM
int USTR_compare(const unsigned short* a, const unsigned short* b)
{
    return USTR_ncompare(a, b, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncompare);
#ifdef SKIP_ASM
int USTR_ncompare(const unsigned short* a, const unsigned short* b, int count)
{
    int i;
    int diff = 0;
    for (i = 0; i < count && diff == 0; i++) {
        diff = a[i] - b[i];
        if (a[i] == 0) {
            break;
        }
    }
    return diff;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copy);
#ifdef SKIP_ASM
void USTR_copy(unsigned short* dest, const unsigned short* src)
{
    USTR_ncopy(dest, src, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncopy);
#ifdef SKIP_ASM
void USTR_ncopy(unsigned short* dest, const unsigned short* src, int count)
{
    int i;
    for (i = 0; i < count && src[i] != 0; i++) {
        dest[i] = src[i];
    }
    dest[i] = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copycstr);
#ifdef SKIP_ASM
void USTR_copycstr(unsigned short* dest, const unsigned char* src)
{
    int i;
    for (i = 0; src[i] != 0; i++) {
        dest[i] = src[i];
    }
    dest[i] = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_format1);
#ifdef SKIP_ASM
// USTR_format2 with no second string.
void USTR_format1(unsigned short* output, const unsigned short* format, const unsigned short* first)
{
    USTR_format2(output, format, first, 0);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_format2);
#ifdef SKIP_ASM
// Copies the format string, replacing %1 and %2 with the two strings.
void USTR_format2(unsigned short* output, const unsigned short* format, const unsigned short* first,
                   const unsigned short* second)
{
    while (*format) {
        if (*format == '%') {
            if (format[1] == '1') {
                USTR_copy(output, first);
                format += 2;
                output += USTR_length(first);
                continue;
            }
            if (format[1] == '2') {
                USTR_copy(output, second);
                format += 2;
                output += USTR_length(second);
                continue;
            }
        }
        *output++ = *format++;
    }
    *output = 0;
}
#endif
