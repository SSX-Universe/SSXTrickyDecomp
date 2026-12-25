#include "common.h"
#include "realmem.h"
#include "util/bxps2memcard.h"

// Descriptive names, up to the first function; most are as SSX 3 has them.
// The first of some characters that follow each other in both sets, in Shift-JIS and in ASCII.
struct tSjisRange {
    unsigned short base;
    unsigned short first;
};
// The same with only the second byte of the Shift-JIS character.
struct tSjisTrailRange {
    unsigned char first;
    unsigned char ascii;
};
// Digits, upper case and lower case.
extern tSjisRange kSjisAsciiRanges[];
extern tSjisTrailRange kSjisTrailRanges[];
// The punctuation in ASCII order from the space, and in Shift-JIS order from 0x8140.
extern unsigned short kSjisPunctuation[];
extern unsigned char kSJISPunctuationToAscii[];

#ifdef SKIP_ASM
short asciiToShiftJIS(unsigned char ascii);
unsigned char shiftJISToAscii(int character);
#endif

INCLUDE_ASM("util/bxmemcard", AsciiToShiftJIS__FPvPUsPCc);
#ifdef SKIP_ASM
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
    return new ("cPS2MemCard", MEMF_FROMTOP) cPS2MemCard;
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
// other character. offset - 1 is how many digits and letters come before a punctuation mark; the table leaves them out.
short asciiToShiftJIS(unsigned char ascii)
{
    int offset = 0;
    int range = 0;
    unsigned short code;

    if (ascii >= ' ' && ascii <= '/') {
        offset = 1;
    } else if (ascii >= '0' && ascii <= '9') {
    } else if (ascii >= ':' && ascii <= '@') {
        offset = 11;
    } else if (ascii >= 'A' && ascii <= 'Z') {
        range = 1;
    } else if (ascii >= '[' && ascii <= '`') {
        offset = 37;
    } else if (ascii >= 'a' && ascii <= 'z') {
        range = 2;
    } else if (ascii >= '{' && ascii <= '~') {
        offset = 63;
    } else {
        return 0;
    }
    if (offset != 0) {
        code = kSjisPunctuation[ascii - ' ' + 1 - offset];
    } else {
        code = kSjisAsciiRanges[range].base + ascii - kSjisAsciiRanges[range].first;
    }
    return (code << 8) | (code >> 8);
}
#endif

INCLUDE_ASM("util/bxmemcard", shiftJISToAscii__Fi);
#ifdef SKIP_ASM
// The ASCII character of a two-byte Shift-JIS one (the lead byte in the low byte), or 0 if it has none. Lead byte
// 0x81 is the punctuation, 0x82 the digits and letters; a trail byte outside their ranges counts as a digit.
unsigned char shiftJISToAscii(int character)
{
    unsigned char lead = character;
    unsigned char trail = character >> 8;
    int i = 0;
    if (lead == 0x81) {
        return kSJISPunctuationToAscii[trail - 0x40];
    } else if (lead == 0x82) {
        if (trail >= 0x4F && trail <= 0x58) {
            i = 0;
        } else if (trail >= 0x60 && trail <= 0x79) {
            i = 1;
        } else if (trail >= 0x81 && trail <= 0x9A) {
            i = 2;
        }
        return kSjisTrailRanges[i].ascii + (trail - kSjisTrailRanges[i].first);
    }
    return 0;
}
#endif

tSjisRange kSjisAsciiRanges[4] = {
    { 0x824F, '0' },
    { 0x8260, 'A' },
    { 0x8281, 'a' },
    { 0x0000, 0x00 }
};
unsigned short kSjisPunctuation[36] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166,
    0x8169, 0x816A, 0x8196, 0x817B, 0x8143, 0x817C, 0x8144, 0x815E,
    0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816D,
    0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170,
    0x8150, 0x0000, 0x0000, 0x0000
};
tSjisTrailRange kSjisTrailRanges[4] = { { 0x4F, '0' }, { 0x60, 'A' }, { 0x81, 'a' }, { 0x00, 0x00 } };
unsigned char kSJISPunctuationToAscii[88] = {
    ' ', 0, 0, ',', '.', 0, ':', ';', '?', '!', 0, 0, 0, 0, 0, '^',
    '~', '_', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '/', 0,
    0, 0, '|', 0, 0, '`', '\'', 0, '"', '(', ')', 0, 0, '[', ']', '{',
    '}', '<', '>', 0, 0, 0, 0, 0, 0, 0, 0, '+', '-', 0, 0, 0,
    0, '=', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '\\',
    '$', 0, 0, '%', '#', '&', '*', '@'
};
