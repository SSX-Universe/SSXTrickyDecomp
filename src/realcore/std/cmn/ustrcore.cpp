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

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C5330);
#ifdef SKIP_ASM
int func_002C5330(const unsigned short* str, unsigned short ch)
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

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C5380);

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C5418);

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C5438);
#ifdef SKIP_ASM
int func_002C5438(const unsigned short* a, const unsigned short* b, int count)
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

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C5498);

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C54B8);
#ifdef SKIP_ASM
void func_002C54B8(unsigned short* dest, const unsigned short* src, int count)
{
    int i;
    for (i = 0; i < count && src[i] != 0; i++) {
        dest[i] = src[i];
    }
    dest[i] = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C5510);
#ifdef SKIP_ASM
void func_002C5510(unsigned short* dest, const char* src)
{
    int i;
    for (i = 0; src[i] != 0; i++) {
        dest[i] = (unsigned char)src[i];
    }
    dest[i] = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_002C5558);

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_format2);
