#include "common.h"
#include "realmem.h"
#include "util/bxps2memcard.h"

#ifdef SKIP_ASM
// The two per-character conversions.
short asciiToShiftJIS(unsigned char ascii);
unsigned char shiftJISToAscii(int character);

// The first code of a run of characters that follow each other in both sets, and its first ASCII character (SSX 3's
// structure).
struct tSjisRange {
    unsigned short base;
    unsigned short first;
};
// The same the other way round: the first trail byte of a run, and its ASCII character.
struct tSjisTrailRange {
    unsigned char first;
    unsigned char ascii;
};
extern tSjisRange D_00345E88[];     // digits, upper case, lower case (kSjisAsciiRanges in SSX 3)
extern unsigned short D_00345E98[]; // the punctuation, in ASCII order from the space (kSjisPunctuation)
extern tSjisTrailRange D_00345EE0[]; // digits, upper case, lower case
extern unsigned char D_00345EE8[];  // the full-width punctuation, from trail byte 0x40 (kSJISPunctuationToAscii)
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
#ifdef SKIP_ASM
void cMemCard::DeleteInstance(cMemCard* pMemCard)
{
    delete pMemCard;
}
#endif

INCLUDE_ASM("util/bxmemcard", asciiToShiftJIS__FUc);
#ifdef SKIP_ASM
// The full-width Shift-JIS form of a printable ASCII character, with the lead byte first in memory, or 0 for any
// other character.
short asciiToShiftJIS(unsigned char ascii)
{
    int offset = 0;
    int range = 0;
    unsigned short code;

    if (ascii >= 0x20 && ascii <= 0x2F) {
        offset = 1;
    } else if (ascii >= 0x30 && ascii <= 0x39) {
    } else if (ascii >= 0x3A && ascii <= 0x40) {
        offset = 11;
    } else if (ascii >= 0x41 && ascii <= 0x5A) {
        range = 1;
    } else if (ascii >= 0x5B && ascii <= 0x60) {
        offset = 37;
    } else if (ascii >= 0x61 && ascii <= 0x7A) {
        range = 2;
    } else if (ascii >= 0x7B && ascii <= 0x7E) {
        offset = 0x3F;
    } else {
        return 0;
    }
    if (offset != 0) {
        code = D_00345E98[(ascii - 0x20) + 1 - offset];
    } else {
        code = D_00345E88[range].base + ascii - D_00345E88[range].first;
    }
    return (code << 8) | (code >> 8);
}
#endif

INCLUDE_ASM("util/bxmemcard", shiftJISToAscii__Fi);
#ifdef SKIP_ASM
// 88.9%, see doc/problematic_functions.md
// The ASCII character of a two-byte Shift-JIS one (the lead byte in the low byte), or 0 if it has none. Lead byte
// 0x81 is the punctuation, 0x82 the digits and letters; a trail byte outside their ranges counts as a digit.
unsigned char shiftJISToAscii(int character)
{
    unsigned int code = character;
    unsigned int trail = (code >> 8) & 0xFF;
    code &= 0xFF;
    if (code == 0x81) {
        return D_00345EE8[trail - 0x40];
    }
    if (code == 0x82) {
        int i = 0;
        if (trail - 0x4F < 10) {
            i = 0;
        } else if (trail - 0x60 < 26) {
            i = 1;
        } else if ((unsigned char)(trail + 0x7F) < 26) {
            i = 2;
        }
        return D_00345EE0[i].ascii + (trail - D_00345EE0[i].first);
    }
    return 0;
}
#endif
