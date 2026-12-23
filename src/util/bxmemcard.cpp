#include "common.h"
#include "realmem.h"
#include "util/bxps2memcard.h"

#ifdef SKIP_ASM
// The two per-character conversions.
short asciiToShiftJIS(unsigned char ascii);
unsigned char shiftJISToAscii(int character);
#endif

INCLUDE_ASM("util/bxmemcard", AsciiToShiftJIS__FPvPUsPCc);
#ifdef SKIP_ASM
// Converts a string to Shift-JIS; the first argument is unused.
void AsciiToShiftJIS(void*, unsigned short* dest, const char* src)
{
    while (*src) {
        *dest++ = asciiToShiftJIS(*src++);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("util/bxmemcard", ShiftJISToAscii__FPvPcPCs);
#ifdef SKIP_ASM
// Converts a string of 16-bit Shift-JIS characters to ASCII; the first argument is unused.
void ShiftJISToAscii(void*, char* dest, const short* src)
{
    for (; *src != 0; src++, dest++) {
        *dest = shiftJISToAscii(*src);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("util/bxmemcard", CreateInstance__8cMemCard);
#ifdef SKIP_ASM
cMemCard* cMemCard::CreateInstance()
{
    return new ("cPS2MemCard", 0x10) cPS2MemCard;
}
#endif

INCLUDE_ASM("util/bxmemcard", DeleteInstance__8cMemCardP8cMemCard);

INCLUDE_ASM("util/bxmemcard", asciiToShiftJIS__FUc);

INCLUDE_ASM("util/bxmemcard", shiftJISToAscii__Fi);
