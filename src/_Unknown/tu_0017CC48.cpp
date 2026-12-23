// Descriptive file name: SSX 3's util/bxustr, whose functions these are, in the same order (its C++ overloads of strlen,
// strcpy, strncpy, strcat and sprintf for 16-bit strings, and strtolower).
#include "common.h"
#include <stdarg.h>
#include "string.h"
#include "ustr.h"

int func_002FD260(const char* text); // strlen

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CC48__FPCUs);
#ifdef SKIP_ASM
int func_0017CC48(const unsigned short* string)
{
    int length = 0;

    while (*string++) {
        length++;
    }
    return length;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CC80__FPUsPCUs);
#ifdef SKIP_ASM
unsigned short* func_0017CC80(unsigned short* dest, const unsigned short* src)
{
    unsigned short* result = dest;

    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CCB8__FPUsPCc);
#ifdef SKIP_ASM
unsigned short* func_0017CCB8(unsigned short* dest, const char* src)
{
    unsigned short* start = dest;
    while (*src != 0) {
        *dest++ = *src++;
    }
    *dest = 0;
    return start;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CCF8__FPcPCUs);
#ifdef SKIP_ASM
char* func_0017CCF8(char* dest, const unsigned short* src)
{
    char* start = dest;
    while (*src != 0) {
        *dest++ = *src++;
    }
    *dest = 0;
    return start;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CD30__FPUsPCUsi);
#ifdef SKIP_ASM
// Copies at most size characters of a 16-bit string and terminates it.
unsigned short* func_0017CD30(unsigned short* dest, const unsigned short* src, int size)
{
    unsigned short* start = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return start;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CD70__FPUsPCci);
#ifdef SKIP_ASM
// Widens at most size characters of a string into 16-bit units.
unsigned short* func_0017CD70(unsigned short* dest, const char* src, int size)
{
    unsigned short* result = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CDB8__FPcPCUsi);
#ifdef SKIP_ASM
// Narrows at most size 16-bit units into a string.
char* func_0017CDB8(char* dest, const unsigned short* src, int size)
{
    char* result = dest;
    while (*src && size > 0) {
        *dest++ = *src++;
        size--;
    }
    *dest = 0;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CE00__FPUsPCUs);
#ifdef SKIP_ASM
// Appends a 16-bit string. void: our compiler makes the last call a jump only if there is no result.
void func_0017CE00(unsigned short* dest, const unsigned short* src)
{
    while (*dest) {
        dest++;
    }
    func_0017CC80(dest, src);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CE38__FPUsPCUse);
#ifdef SKIP_ASM
void func_0017CE38(unsigned short* dest, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    USTR_vsprintf(dest, format, args);
    va_end(args);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CE70__FPUsPCce);
#ifdef SKIP_ASM
// sprintf into a UTF-16 string, with an ASCII format.
void func_0017CE70(unsigned short* dest, const char* format, ...)
{
    unsigned short wideFormat[1024];
    unsigned short* out = wideFormat;
    const char* text = format;
    int length = func_002FD260(text);
    for (int i = 0; i < length; i++) {
        *out++ = *text++;
    }
    *out = 0;

    va_list args;
    va_start(args, format);
    USTR_vsprintf(dest, wideFormat, args);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CC48", func_0017CF18__FPc);
#ifdef SKIP_ASM
// Makes the string's ASCII letters lower case (PSP name: the PSP DWARF declares strtolower(char*) in bxustr).
void func_0017CF18(char* string)
{
    while (*string) {
        if (*string >= 'A' && *string <= 'Z') {
            *string += 'a' - 'A';
        }
        string++;
    }
}
#endif
