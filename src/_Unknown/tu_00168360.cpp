#include "common.h"
#include "_Unknown/tu_00168360.h"

// The animations of a part (unnamed). Size 0x8.
struct tAIUnknown37CD70 {
    /* 0x0 */ unsigned short Id;
    /* 0x2 */ unsigned short Animation;
    /* 0x4 */ int Others[1];
};

#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/boarder.h"
#include "main/game.h"
#include "math/eamath.h"
#include "bx/bxutil.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#include "realmem.h"

cAIUnknown32ECF0 gRaceOpening;
tRaceLoadList gRaceLoadList;
#endif

#include "_Unknown/tu_00168360_data.inc"

INCLUDE_ASM("_Unknown/tu_00168360", __16cAIUnknown32ECF0);
#ifdef SKIP_ASM
// Fills the table that finds the variants of a record in kRaceVariantSequences, and says which riders play its parts.
cAIUnknown32ECF0::cAIUnknown32ECF0()
{
    reset();
    // The record of each variant.
    short records[901] = {
        0x78, 0x79, 0x7A, 0x7B, 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE,
        0xF, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
        0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30,
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41,
        0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52,
        0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63,
        0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74,
        0x75, 0x76, 0x77, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9,
        0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA,
        0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB,
        0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C,
        0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D,
        0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xDC, 0xDD, 0xDE,
        0xDF, 0xE0, 0xE0, 0xE0, 0xE1, 0xE1, 0xE1, 0xE4, 0xE4, 0xE4, 0xE5, 0xE5, 0xE5, 0xE8, 0xE8, 0xE8, 0xE9,
        0xE9, 0xE9, 0xEC, 0xEC, 0xEC, 0xED, 0xED, 0xED, 0xF0, 0xF0, 0xF0, 0xF1, 0xF1, 0xF1, 0xF4, 0xF4, 0xF4,
        0xF5, 0xF5, 0xF5, 0xF8, 0xF8, 0xF8, 0xF9, 0xF9, 0xF9, 0xFC, 0xFC, 0xFC, 0xFD, 0xFD, 0xFD, 0x100,
        0x100, 0x100, 0x101, 0x101, 0x101, 0x104, 0x104, 0x104, 0x105, 0x105, 0x105, 0x108, 0x108, 0x108,
        0x109, 0x109, 0x109, 0x10C, 0x10C, 0x10C, 0x10D, 0x10D, 0x10D, 0xE2, 0xE2, 0xE2, 0xE3, 0xE3, 0xE3,
        0xE6, 0xE6, 0xE6, 0xE7, 0xE7, 0xE7, 0xEA, 0xEA, 0xEA, 0xEB, 0xEB, 0xEB, 0xEE, 0xEE, 0xEE, 0xEF, 0xEF,
        0xEF, 0xF2, 0xF2, 0xF2, 0xF3, 0xF3, 0xF3, 0xF6, 0xF6, 0xF6, 0xF7, 0xF7, 0xF7, 0xFA, 0xFA, 0xFA, 0xFB,
        0xFB, 0xFB, 0xFE, 0xFE, 0xFE, 0xFF, 0xFF, 0xFF, 0x102, 0x102, 0x102, 0x103, 0x103, 0x103, 0x106,
        0x106, 0x106, 0x107, 0x107, 0x107, 0x10A, 0x10A, 0x10A, 0x10B, 0x10B, 0x10B, 0x10E, 0x10E, 0x10E,
        0x10F, 0x10F, 0x10F, 0x110, 0x110, 0x111, 0x111, 0x112, 0x112, 0x113, 0x113, 0x114, 0x114, 0x115,
        0x115, 0x116, 0x116, 0x117, 0x117, 0x118, 0x118, 0x119, 0x119, 0x11A, 0x11A, 0x11B, 0x11B, 0x11C,
        0x11C, 0x11D, 0x11D, 0x11E, 0x11E, 0x11F, 0x11F, 0x120, 0x120, 0x121, 0x121, 0x122, 0x122, 0x123,
        0x123, 0x124, 0x124, 0x125, 0x125, 0x126, 0x126, 0x127, 0x127, 0x128, 0x128, 0x128, 0x128, 0x129,
        0x129, 0x129, 0x12A, 0x12A, 0x12A, 0x12A, 0x12B, 0x12B, 0x12B, 0x12B, 0x12C, 0x12C, 0x12C, 0x12C,
        0x12D, 0x12D, 0x12D, 0x12D, 0x12E, 0x12E, 0x12E, 0x12E, 0x12F, 0x12F, 0x12F, 0x12F, 0x130, 0x130,
        0x130, 0x130, 0x131, 0x131, 0x131, 0x131, 0x132, 0x132, 0x132, 0x132, 0x133, 0x133, 0x133, 0x133,
        0x134, 0x134, 0x134, 0x135, 0x135, 0x135, 0x135, 0x136, 0x136, 0x136, 0x136, 0x137, 0x137, 0x137,
        0x137, 0x138, 0x138, 0x138, 0x138, 0x139, 0x139, 0x139, 0x139, 0x13A, 0x13A, 0x13A, 0x13A, 0x13B,
        0x13B, 0x13B, 0x13B, 0x13C, 0x13C, 0x13C, 0x13C, 0x13D, 0x13D, 0x13D, 0x13D, 0x13E, 0x13E, 0x13F,
        0x13F, 0x140, 0x140, 0x141, 0x141, 0x142, 0x142, 0x143, 0x143, 0x144, 0x144, 0x145, 0x145, 0x146,
        0x146, 0x147, 0x147, 0x148, 0x148, 0x149, 0x149, 0x149, 0x149, 0x14A, 0x14A, 0x14A, 0x14A, 0x14B,
        0x14B, 0x14B, 0x14C, 0x14C, 0x14C, 0x14C, 0x14D, 0x14D, 0x14D, 0x14D, 0x14E, 0x14E, 0x14E, 0x14E,
        0x14F, 0x14F, 0x14F, 0x14F, 0x150, 0x150, 0x150, 0x150, 0x151, 0x151, 0x151, 0x151, 0x152, 0x152,
        0x152, 0x152, 0x153, 0x153, 0x153, 0x153, 0x154, 0x154, 0x154, 0x154, 0x155, 0x155, 0x155, 0x155,
        0x156, 0x156, 0x156, 0x157, 0x157, 0x157, 0x157, 0x158, 0x158, 0x158, 0x158, 0x159, 0x159, 0x159,
        0x159, 0x15A, 0x15A, 0x15A, 0x15A, 0x15B, 0x15B, 0x15B, 0x15B, 0x15C, 0x15C, 0x15C, 0x15C, 0x15D,
        0x15D, 0x15D, 0x15D, 0x15E, 0x15E, 0x15E, 0x15E, 0x15F, 0x15F, 0x15F, 0x160, 0x160, 0x160, 0x161,
        0x161, 0x161, 0x162, 0x162, 0x162, 0x163, 0x163, 0x163, 0x164, 0x164, 0x164, 0x165, 0x165, 0x165,
        0x166, 0x166, 0x166, 0x167, 0x167, 0x167, 0x168, 0x168, 0x168, 0x169, 0x169, 0x169, 0x16A, 0x16A,
        0x16A, 0x16A, 0x16B, 0x16B, 0x16B, 0x16B, 0x16C, 0x16C, 0x16C, 0x16D, 0x16D, 0x16D, 0x16D, 0x16E,
        0x16E, 0x16E, 0x16E, 0x16F, 0x16F, 0x16F, 0x16F, 0x170, 0x170, 0x170, 0x170, 0x171, 0x171, 0x171,
        0x171, 0x172, 0x172, 0x172, 0x172, 0x173, 0x173, 0x173, 0x173, 0x174, 0x174, 0x174, 0x174, 0x175,
        0x175, 0x175, 0x175, 0x176, 0x176, 0x176, 0x176, 0x177, 0x177, 0x177, 0x178, 0x178, 0x178, 0x178,
        0x179, 0x179, 0x179, 0x179, 0x17A, 0x17A, 0x17A, 0x17A, 0x17B, 0x17B, 0x17B, 0x17B, 0x17C, 0x17C,
        0x17C, 0x17C, 0x17D, 0x17D, 0x17D, 0x17D, 0x17E, 0x17E, 0x17E, 0x17E, 0x17F, 0x17F, 0x17F, 0x17F,
        0x180, 0x180, 0x180, 0x180, 0x181, 0x181, 0x181, 0x181, 0x182, 0x182, 0x182, 0x183, 0x183, 0x183,
        0x183, 0x184, 0x184, 0x184, 0x184, 0x185, 0x185, 0x185, 0x185, 0x186, 0x186, 0x186, 0x186, 0x187,
        0x187, 0x187, 0x187, 0x188, 0x188, 0x188, 0x188, 0x189, 0x189, 0x189, 0x189, 0x18A, 0x18A, 0x18A,
        0x18A, 0x18B, 0x18B, 0x18B, 0x18B, 0x18C, 0x18C, 0x18C, 0x18C, 0x18D, 0x18D, 0x18D, 0x18E, 0x18E,
        0x18E, 0x18E, 0x18F, 0x18F, 0x18F, 0x18F, 0x190, 0x190, 0x190, 0x190, 0x191, 0x191, 0x191, 0x191,
        0x192, 0x192, 0x192, 0x192, 0x193, 0x193, 0x193, 0x193, 0x194, 0x194, 0x194, 0x194, 0x195, 0x195,
        0x195, 0x195, 0x196, 0x196, 0x196, 0x196, 0x197, 0x197, 0x197, 0x197, 0x198, 0x198, 0x198, 0x199,
        0x199, 0x199, 0x199, 0x19A, 0x19A, 0x19A, 0x19A, 0x19B, 0x19B, 0x19B, 0x19B, 0x19C, 0x19C, 0x19C,
        0x19C, 0x19D, 0x19D, 0x19D, 0x19D, 0x19E, 0x19E, 0x19E, 0x19E, 0x19F, 0x19F, 0x19F, 0x19F, 0x1A0,
        0x1A0, 0x1A0, 0x1A0, 0x1A1, 0x1A1, 0x1A1, 0x1A1, 0x1A2, 0x1A2, 0x1A2, 0x1A2, 0x1A3, 0x1A3, 0x1A3,
        0x1A4, 0x1A4, 0x1A4, 0x1A4, 0x1A5, 0x1A5, 0x1A5, 0x1A5, 0x1A6, 0x1A6, 0x1A6, 0x1A6, 0x1A7, 0x1A7,
        0x1A7, 0x1A7, 0x1A8, 0x1A8, 0x1A8, 0x1A8, 0x1A9, 0x1A9, 0x1A9, 0x1A9, 0x1AA, 0x1AA, 0x1AA, 0x1AA,
        0x1AB, 0x1AB, 0x1AB, 0x1AB,
    };
    // The riders of the parts of a run of variants, and how many variants the run has.
    signed char riders[20][6] = {
        { 6, 7, 8, 9, 10, 11 },
        { 0, 6, 7, 8, 9, 10 },
        { 0, 6, 7, 8, 9, 10 },
        { 0, 6, 7, 8, 9, 10 },
        { 6, 7, 8, 9, 10, 11 },
        { 0, 1, 6, 7, 8, 9 },
        { 0, 2, 6, 7, 8, 9 },
        { 0, 6, 7, 8, 9, 10 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
        { 3, 1, 6, 7, 8, 9 },
    };
    short counts[20] = { 4, 120, 48, 48, 4, 72, 72, 48, 43, 43, 22, 43, 43, 33, 43, 43, 43, 43, 43, 43 };

    int record = 0x1AD;
    int count = 0;
    int run = 0;
    for (int i = 0; i < 901; i++) {
        count++;
        if (counts[run] < count) {
            count = 1;
            run++;
        }
        if (records[i] != record) {
            record = records[i];
            gRaceRecordVariants[record].First = i;
            gRaceRecordVariants[record].Count = 1;
            gRaceRecordVariants[record].Riders[0] = riders[run][0];
            gRaceRecordVariants[record].Riders[1] = riders[run][1];
            gRaceRecordVariants[record].Riders[2] = riders[run][2];
            gRaceRecordVariants[record].Riders[3] = riders[run][3];
            gRaceRecordVariants[record].Riders[4] = riders[run][4];
            gRaceRecordVariants[record].Riders[5] = riders[run][5];
        } else {
            gRaceRecordVariants[record].Count++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", _$_16cAIUnknown32ECF0);
#ifdef SKIP_ASM
cAIUnknown32ECF0::~cAIUnknown32ECF0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", reset__16cAIUnknown32ECF0);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::reset()
{
    for (int i = 0; i < 5; i++) {
        Others.Riders[i] = RIDER_COUNT;
    }
    for (int i = 0; i < 15; i++) {
        Records[i] = RACERECORD_NONE;
        Views[i] = RACEVIEW_NONE;
        Variants[i] = 0;
    }
    Rider = 12;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00168360", D_0037AB50);

INCLUDE_RODATA("_Unknown/tu_00168360", D_0037B260);

INCLUDE_RODATA("_Unknown/tu_00168360", D_0037B2D8);

INCLUDE_ASM("_Unknown/tu_00168360", func_00168720__16cAIUnknown32ECF0iiii);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::func_00168720(int rider, int course, int mode, int arg)
{
    reset();
    Rider = rider;
    chooseRecord(0, 9, kOpeningRules0, rider, course, mode, arg);
    chooseRecord(1, 133, kOpeningRules1, rider, course, mode, arg);
    chooseRecord(2, 159, kOpeningRules2, rider, course, mode, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", getScore__16cAIUnknown32ECF0iiiiPC16tAIUnknown37B390);
#ifdef SKIP_ASM
int cAIUnknown32ECF0::getScore(int rider, int course, int mode, int arg, const tAIUnknown37B390* rule)
{
    int score = 0;
    if (rule->Rider != 12 && rule->Rider == rider) {
        score++;
    } else if (rule->Rider == 13) {
        score++;
    } else if (rule->Rider != 12) {
        return -1;
    }
    if (rule->Unknown1 != 13 && rule->Unknown1 == course) {
        score++;
    } else if (rule->Unknown1 == 14) {
        score++;
    } else if (rule->Unknown1 != 13) {
        return -1;
    }
    if (rule->Unknown2 != 10 && rule->Unknown2 == mode) {
        score++;
    } else if (rule->Unknown2 == 11) {
        score++;
    } else if (rule->Unknown2 != 10) {
        return -1;
    }
    if (rule->Unknown3 != 3 && rule->Unknown3 == arg) {
        score++;
    } else if (rule->Unknown3 == 4) {
        score++;
    } else if (rule->Unknown3 != 3) {
        return -1;
    }
    return score;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", getScoreWithRivals__16cAIUnknown32ECF0iiiiPCiiPC16tAIUnknown37B390);
#ifdef SKIP_ASM
int cAIUnknown32ECF0::getScoreWithRivals(int rider, int course, int mode, int arg, const int* others, int count,
                                    const tAIUnknown37B390* rule)
{
    int score = getScore(rider, course, mode, arg, rule);
    if (score < 0) {
        return score;
    }
    if (count == 0) {
        for (int i = 0; i < 5; i++) {
            if (rule->Others[i] != 12) {
                return -1;
            }
        }
        return score;
    }
    for (int i = 0; i < 5; i++) {
        if (rule->Others[i] != 12) {
            int j = 0;
            while (others[j] != rule->Others[i]) {
                j++;
                if (j == count) {
                    return -1;
                }
            }
            score++;
        }
    }
    return score;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", takeRivals__16cAIUnknown32ECF0PC16tAIUnknown37B390);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::takeRivals(const tAIUnknown37B390* rule)
{
    for (int i = 0; i < 5; i++) {
        if (rule->Others[i] != 12) {
            Others.Riders[i] = static_cast<tRiderId>(rule->Others[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", chooseRecord__16cAIUnknown32ECF0iiPC16tAIUnknown37B390iiii);
#ifdef SKIP_ASM
// Picks one of the entries that fit the race best for the slot, and takes its other riders.
void cAIUnknown32ECF0::chooseRecord(int slot, int count, const tAIUnknown37B390* rules, int rider, int course,
                                     int mode, int arg)
{
    int found[20];
    int best = 0;
    int foundCount = 0;
    for (int i = 0; i < count; i++) {
        int score = getScore(rider, course, mode, arg, &rules[i]);
        if (score >= 0 && score >= best) {
            if (score > best) {
                best = score;
                foundCount = 0;
            }
            found[foundCount++] = i;
        }
    }
    if (foundCount > 0) {
        const tAIUnknown37B390* rule = &rules[found[BXrand() % foundCount]];
        takeRivals(rule);
        Records[slot] = static_cast<tRaceRecord>(rule->Record);
        Views[slot] = static_cast<tRaceView>(rule->View);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", getRivals__16cAIUnknown32ECF0);
#ifdef SKIP_ASM
tRaceRivals* cAIUnknown32ECF0::getRivals()
{
    return &Others;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", func_00168B88__16cAIUnknown32ECF0P16tAIUnknownRoster);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::func_00168B88(tAIUnknownRoster* roster)
{
    bool present = true;
    for (int i = 0; i < 5 && present; i++) {
        if (Others.Riders[i] != 12) {
            present = false;
            for (int j = 0; j < roster->Count && !present; j++) {
                present = roster->Entries[j].Unknown38 == Others.Riders[i];
            }
        }
    }
    int others[5];
    for (int i = 0; i < 5; i++) {
        others[i] = 12;
    }
    int entry = -1;
    int special = -1;
    int same = 0;
    int players = 0;
    for (int i = 0, otherCount = 0; i < roster->Count; i++) {
        if (roster->Entries[i].Unknown80 != 2 && special < 0) {
            special = i;
        }
        if (roster->Entries[i].Unknown38 == Rider && entry < 0) {
            entry = i;
        } else {
            others[otherCount++] = roster->Entries[i].Unknown38;
        }
        if (roster->Entries[i].Unknown65 >= 0) {
            players++;
        }
        if (roster->Entries[i].Unknown38 == Rider) {
            same++;
        }
    }
    if (special >= 0) {
        entry = special;
    }
    int arg = roster->Unknown330 & 0xFFFF;
    if (special < 0 && same < 2) {
        if (!present) {
            chooseRecordWithRivals(0, 9, kOpeningRules0, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
            chooseRecordWithRivals(1, 133, kOpeningRules1, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
            chooseRecordWithRivals(2, 159, kOpeningRules2, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
        }
        if (players < 2) {
            chooseRecordWithRivals(3, 63, kOpeningRules3, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
            chooseRecordWithRivals(4, 52, kOpeningRules4, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
        }
        if (roster->Count >= 6) {
            chooseRecordWithRivals(9, 1, kOpeningRules5To9, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[4],
                          1);
            chooseRecordWithRivals(14, 133, kOpeningRules10To14, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[4],
                          1);
        }
        if (roster->Count >= 5) {
            chooseRecordWithRivals(8, 1, kOpeningRules5To9, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[3],
                          1);
            chooseRecordWithRivals(13, 133, kOpeningRules10To14, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[3],
                          1);
        }
        if (roster->Count >= 4) {
            chooseRecordWithRivals(7, 1, kOpeningRules5To9, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[2],
                          1);
            chooseRecordWithRivals(12, 133, kOpeningRules10To14, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[2],
                          1);
        }
        if (roster->Count >= 3) {
            chooseRecordWithRivals(6, 1, kOpeningRules5To9, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[1],
                          1);
            chooseRecordWithRivals(11, 133, kOpeningRules10To14, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[1],
                          1);
        }
        if (roster->Count >= 2) {
            chooseRecordWithRivals(5, 1, kOpeningRules5To9, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[0],
                          1);
            chooseRecordWithRivals(10, 133, kOpeningRules10To14, Rider, roster->Unknown31C, roster->Unknown320, arg,
                &others[0],
                          1);
        }
    } else {
        for (int i = 0; i < 15; i++) {
            Records[i] = RACERECORD_NONE;
            Views[i] = RACEVIEW_NONE;
        }
        chooseRecordWithRivals(0, 9, kOpeningRules0, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
        chooseRecordWithRivals(1, 133, kOpeningRules1, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
        chooseRecordWithRivals(2, 159, kOpeningRules2, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
    }
    roster->Unknown918 = entry;
    roster->Unknown91C = 0;
    setupRoster(roster, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", chooseRecordWithRivals__16cAIUnknown32ECF0iiPC16tAIUnknown37B390iiiiPCii);
#ifdef SKIP_ASM
// As chooseRecord, with the other riders of the race among the conditions.
void cAIUnknown32ECF0::chooseRecordWithRivals(int slot, int count, const tAIUnknown37B390* rules, int rider, int course,
                                     int mode, int arg, const int* others, int otherCount)
{
    int found[20];
    int best = 0;
    int foundCount = 0;
    Records[slot] = RACERECORD_NONE;
    Views[slot] = RACEVIEW_NONE;
    for (int i = 0; i < count; i++) {
        int score = getScoreWithRivals(rider, course, mode, arg, others, otherCount, &rules[i]);
        if (score >= 0 && score >= best) {
            if (score > best) {
                best = score;
                foundCount = 0;
            }
            found[foundCount++] = i;
        }
    }
    if (foundCount > 0) {
        const tAIUnknown37B390* rule = &rules[found[BXrand() % foundCount]];
        Records[slot] = static_cast<tRaceRecord>(rule->Record);
        Views[slot] = static_cast<tRaceView>(rule->View);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", setupRoster__16cAIUnknown32ECF0P16tAIUnknownRosteri);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::setupRoster(tAIUnknownRoster* roster, int variant)
{
    for (int i = 0; i < 15; i++) {
        roster->Modes[i].View = Views[i];
        if (Records[i] == RACERECORD_NONE) {
            for (int j = 0; j < 6; j++) {
                roster->Modes[i].Parts[j].Unknown0 = RACEPERFORMER_NONE;
                roster->Modes[i].Parts[j].Unknown4 = RACESEQUENCE_NONE;
                roster->Modes[i].Parts[j].Unknown8 = RACEANIMATION_NONE;
                for (int k = 0; k < 1; k++) {
                    roster->Modes[i].Parts[j].UnknownC[k] = -1;
                }
            }
        } else {
            tAIUnknown3CC028* record = &gRaceRecordVariants[Records[i]];
            int choice = BXrand() % record->Count;
            int index = record->First + choice;
            if (variant >= 0) {
                index = record->First + variant;
                choice = variant;
            }
            Variants[i] = choice;
            for (int j = 0; j < 6; j++) {
                roster->Modes[i].Parts[j].Unknown0 = static_cast<tRacePerformer>(record->Riders[j]);
                tRaceSequence sequence = static_cast<tRaceSequence>(kRaceVariantSequences[index][j]);
                roster->Modes[i].Parts[j].Unknown4 = sequence;
                for (int k = 0; k < 500; k++) {
                    if (kRaceSequenceAnims[k].Id == sequence) {
                        roster->Modes[i].Parts[j].Unknown8 =
                            static_cast<tRaceAnimation>(kRaceSequenceAnims[k].Animation);
                        for (int n = 0; n < 1; n++) {
                            roster->Modes[i].Parts[j].UnknownC[n] = kRaceSequenceAnims[k].Others[n];
                        }
                        break;
                    }
                }
            }
        }
    }
}
#endif

void func_00169638()
{
}

INCLUDE_ASM("_Unknown/tu_00168360", __13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::tRaceLoadList()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", _$_13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::~tRaceLoadList()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", reset__13tRaceLoadList);
#ifdef SKIP_ASM
void tRaceLoadList::reset()
{
    Modes = 0;
    Mode = RACEMODE_NONE;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", setup__13tRaceLoadListP16tAIUnknownRoster);
#ifdef SKIP_ASM
// Takes the parts from the roster and lists the animations they need, each once.
void tRaceLoadList::setup(tAIUnknownRoster* roster)
{
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 6; j++) {
            Choices[i][j].Unknown0 = roster->Modes[i].Parts[j].Unknown0;
            Choices[i][j].Unknown4 = roster->Modes[i].Parts[j].Unknown4;
            int count = 0;
            for (; count < 1; count++) {
                if (roster->Modes[i].Parts[j].UnknownC[count] < 0) {
                    break;
                }
            }
            if (count == 0) {
                Choices[i][j].Unknown8 = -1;
            } else {
                Choices[i][j].Unknown8 = roster->Modes[i].Parts[j].UnknownC[BXrand() % count];
            }
        }
    }
    int count = 0;
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 6; j++) {
            tRaceAnimation animation = roster->Modes[i].Parts[j].Unknown8;
            if (animation != RACEANIMATION_NONE) {
                bool isNew = true;
                for (int k = 0; k < count && isNew; k++) {
                    isNew = Animations[k] != animation;
                }
                if (isNew) {
                    Animations[count++] = animation;
                }
            }
        }
    }
    if (count < 90) {
        Animations[count] = RACEANIMATION_NONE;
    }
    Modes = roster->Modes;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", getAnimations__13tRaceLoadListPi);
#ifdef SKIP_ASM
int* tRaceLoadList::getAnimations(int* count)
{
    for (*count = 0; *count < 90; (*count)++) {
        if (Animations[*count] == RACEANIMATION_NONE) {
            break;
        }
    }
    return reinterpret_cast<int*>(Animations);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", setMode__13tRaceLoadListi);
#ifdef SKIP_ASM
// Lists the animations the mode's parts play, the shortest first.
void tRaceLoadList::setMode(int mode)
{
    int animations[6];
    int lengths[6];
    int count = 0;
    Mode = static_cast<tRaceModeId>(mode);
    for (int i = 0; i < 6; i++) {
        if (Choices[mode][i].Unknown8 >= 0) {
            cBoarder* rider = cAppMan::TheAppMan->Unknown730->getRider(0);
            animations[count] = Choices[mode][i].Unknown8;
            lengths[count] = rider->Unknown46C0.getAnimMark(Choices[mode][i].Unknown4);
            if (lengths[count] >= 0) {
                count++;
            }
        }
    }
    int shortest;
    for (int i = 0; i < count; i++) {
        int best = -1;
        for (int j = 0; j < count; j++) {
            if (animations[j] != -1) {
                if (best == -1 || lengths[j] < shortest) {
                    best = j;
                    shortest = lengths[j];
                }
            }
        }
        Sounds[i] = animations[best];
        animations[best] = -1;
    }
    if (count < 6) {
        Sounds[count] = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", getSounds__13tRaceLoadListPi);
#ifdef SKIP_ASM
int* tRaceLoadList::getSounds(int* count)
{
    for (*count = 0; *count < 6; (*count)++) {
        if (Sounds[*count] == -1) {
            break;
        }
    }
    return Sounds;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", getViewName__13tRaceLoadList);
#ifdef SKIP_ASM
const char* tRaceLoadList::getViewName()
{
    return kRaceViewNames[Modes[Mode].View];
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", playSequence__13tRaceLoadListP8cBoarderi);
#ifdef SKIP_ASM
// Descriptive name: puts the rider's sequences back to their starting values. Inlined in retail: written in place,
// playSequence drops to 92.1%, because the constants and the sequences' address leave their registers.
static inline void resetSequences(cAIUnknown46C0* sequences)
{
    sequences->Unknown014 = 0;
    sequences->Unknown020 = minradian(0.0f);
    sequences->Unknown018 = 1.0f;
}

// Starts the sequence of the mode's part with this animation on the rider.
void tRaceLoadList::playSequence(cBoarder* rider, int animation)
{
    for (int i = 0; i < 6; i++) {
        if (Choices[Mode][i].Unknown0 == animation) {
            if (Choices[Mode][i].Unknown8 >= 0) {
                rider->Unknown46C0.setAnimMark(Choices[Mode][i].Unknown4, Choices[Mode][i].Unknown8);
            }
            resetSequences(&rider->Unknown46C0);
            rider->Unknown46C0.play(Choices[Mode][i].Unknown4, 0, 5);
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168360", _GLOBAL_$D$gRaceOpening);

INCLUDE_ASM("_Unknown/tu_00168360", _GLOBAL_$I$gRaceOpening);

INCLUDE_ASM("_Unknown/tu_00168360", func_00169DF8__FPv);
