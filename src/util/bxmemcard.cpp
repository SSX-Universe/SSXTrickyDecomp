#include "common.h"
#include "realmem.h"
#include "util/bxps2memcard.h"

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
// Descriptive name: SSX 3 (descriptive): kSjisAsciiRanges at 0x00445940.
extern tSjisRange kSjisAsciiRanges[];     // digits, upper case, lower case (kSjisAsciiRanges in SSX 3)
// Descriptive name: SSX 3 (descriptive): kSjisPunctuation at 0x00445950.
extern unsigned short kSjisPunctuation[]; // the punctuation, in ASCII order from the space (kSjisPunctuation)
// Descriptive name: SSX 3 (descriptive): kSjisTrailRanges at 0x004A3890.
extern tSjisTrailRange kSjisTrailRanges[]; // digits, upper case, lower case
// Descriptive name: SSX 3 (descriptive): kSJISPunctuationToAscii at 0x00445998.
extern unsigned char kSJISPunctuationToAscii[];  // the full-width punctuation, from trail byte 0x40 (kSJISPunctuationToAscii)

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
        code = kSjisPunctuation[(ascii - 0x20) + 1 - offset];
    } else {
        code = kSjisAsciiRanges[range].base + ascii - kSjisAsciiRanges[range].first;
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
        return kSJISPunctuationToAscii[trail - 0x40];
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
        return kSjisTrailRanges[i].ascii + (trail - kSjisTrailRanges[i].first);
    }
    return 0;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// Digits, upper case, lower case (kSjisAsciiRanges in SSX 3).
tSjisRange kSjisAsciiRanges[4] = {
    { 0x824F, 0x30 },
    { 0x8260, 0x41 },
    { 0x8281, 0x61 },
    { 0x0000, 0x00 }
};
// The punctuation, in ASCII order from the space (kSjisPunctuation).
unsigned short kSjisPunctuation[36] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166,
    0x8169, 0x816A, 0x8196, 0x817B, 0x8143, 0x817C, 0x8144, 0x815E,
    0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816D,
    0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170,
    0x8150, 0x0000, 0x0000, 0x0000
};
// The same the other way round (SSX 3's trail ranges).
tSjisTrailRange kSjisTrailRanges[4] = { { 0x4F, 0x30 }, { 0x60, 0x41 }, { 0x81, 0x61 }, { 0x00, 0x00 } };
// The full-width punctuation, from trail byte 0x40 (kSJISPunctuationToAscii).
unsigned char kSJISPunctuationToAscii[88] = {
    0x20, 0x00, 0x00, 0x2C, 0x2E, 0x00, 0x3A, 0x3B, 0x3F, 0x21, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x5E, 0x7E, 0x5F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2F, 0x00, 0x00, 0x00, 0x7C, 0x00,
    0x00, 0x60, 0x27, 0x00, 0x22, 0x28, 0x29, 0x00, 0x00, 0x5B, 0x5D, 0x7B,
    0x7D, 0x3C, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2B,
    0x2D, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5C, 0x24, 0x00, 0x00, 0x25,
    0x23, 0x26, 0x2A, 0x40
};
