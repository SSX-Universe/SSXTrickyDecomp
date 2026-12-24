#include "common.h"
#include "main/raceopening.h"

// Descriptive name: the animation bank and the sounds of a sequence. Size 0x8.
struct tSequenceAssets {
    /* 0x0 */ unsigned short Id;
    /* 0x2 */ unsigned short AnimBank;
    /* 0x4 */ int Sounds[1];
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

cRaceOpening gRaceOpening;
tRaceLoadList gRaceLoadList;
// Descriptive name: Where the variants of each race opening record start, how many there are, and their riders.
static tRaceRecordVariants gRaceRecordVariants[428];
#endif

#include "main/raceopening_data.inc"

INCLUDE_ASM("main/raceopening", __12cRaceOpening);
#ifdef SKIP_ASM
// Fills the table that finds the variants of a record in kRaceVariantSequences, and says which riders play its parts.
cRaceOpening::cRaceOpening()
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

INCLUDE_ASM("main/raceopening", _$_12cRaceOpening);
#ifdef SKIP_ASM
cRaceOpening::~cRaceOpening()
{
}
#endif

INCLUDE_ASM("main/raceopening", reset__12cRaceOpening);
#ifdef SKIP_ASM
void cRaceOpening::reset()
{
    for (int i = 0; i < 5; i++) {
        Others.Riders[i] = RIDER_COUNT;
    }
    for (int i = 0; i < 15; i++) {
        Records[i] = RACERECORD_NONE;
        Views[i] = RACEVIEW_NONE;
        Variants[i] = 0;
    }
    Rider = RIDER_COUNT;
}
#endif

INCLUDE_RODATA("main/raceopening", D_0037AB50);

INCLUDE_RODATA("main/raceopening", D_0037B260);

INCLUDE_RODATA("main/raceopening", D_0037B2D8);

INCLUDE_ASM("main/raceopening", chooseForRace__12cRaceOpeningiiii);
#ifdef SKIP_ASM
void cRaceOpening::chooseForRace(int rider, int course, int mode, int heat)
{
    reset();
    Rider = rider;
    chooseRecord(kRaceLoadMode_Loaded, 9, kLoadedOpeningRules, rider, course, mode, heat);
    chooseRecord(kRaceLoadMode_Course, 133, kCourseOpeningRules, rider, course, mode, heat);
    chooseRecord(kRaceLoadMode_Gate, 159, kGateOpeningRules, rider, course, mode, heat);
}
#endif

INCLUDE_ASM("main/raceopening", getScore__12cRaceOpeningiiiiPC16tRaceOpeningRule);
#ifdef SKIP_ASM
int cRaceOpening::getScore(int rider, int course, int mode, int heat, const tRaceOpeningRule* rule)
{
    int score = 0;
    if (rule->Rider != RULE_RIDER_OPEN && rule->Rider == rider) {
        score++;
    } else if (rule->Rider == RULE_RIDER_ANY) {
        score++;
    } else if (rule->Rider != RULE_RIDER_OPEN) {
        return -1;
    }
    if (rule->Course != RULE_COURSE_OPEN && rule->Course == course) {
        score++;
    } else if (rule->Course == RULE_COURSE_ANY) {
        score++;
    } else if (rule->Course != RULE_COURSE_OPEN) {
        return -1;
    }
    if (rule->Mode != RULE_MODE_OPEN && rule->Mode == mode) {
        score++;
    } else if (rule->Mode == RULE_MODE_ANY) {
        score++;
    } else if (rule->Mode != RULE_MODE_OPEN) {
        return -1;
    }
    if (rule->Heat != RULE_HEAT_OPEN && rule->Heat == heat) {
        score++;
    } else if (rule->Heat == RULE_HEAT_ANY) {
        score++;
    } else if (rule->Heat != RULE_HEAT_OPEN) {
        return -1;
    }
    return score;
}
#endif

INCLUDE_ASM("main/raceopening", getScoreWithRivals__12cRaceOpeningiiiiPCiiPC16tRaceOpeningRule);
#ifdef SKIP_ASM
int cRaceOpening::getScoreWithRivals(int rider, int course, int mode, int heat, const int* others, int count,
                                     const tRaceOpeningRule* rule)
{
    int score = getScore(rider, course, mode, heat, rule);
    if (score < 0) {
        return score;
    }
    if (count == 0) {
        for (int i = 0; i < 5; i++) {
            if (rule->Others[i] != RIDER_COUNT) {
                return -1;
            }
        }
        return score;
    }
    for (int i = 0; i < 5; i++) {
        if (rule->Others[i] != RIDER_COUNT) {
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

INCLUDE_ASM("main/raceopening", takeRivals__12cRaceOpeningPC16tRaceOpeningRule);
#ifdef SKIP_ASM
void cRaceOpening::takeRivals(const tRaceOpeningRule* rule)
{
    for (int i = 0; i < 5; i++) {
        if (rule->Others[i] != RIDER_COUNT) {
            Others.Riders[i] = static_cast<tRiderId>(rule->Others[i]);
        }
    }
}
#endif

INCLUDE_ASM("main/raceopening", chooseRecord__12cRaceOpeningiiPC16tRaceOpeningRuleiiii);
#ifdef SKIP_ASM
// Picks one of the entries that fit the race best for the slot, and takes its other riders.
void cRaceOpening::chooseRecord(int slot, int count, const tRaceOpeningRule* rules, int rider, int course,
                                int mode, int heat)
{
    int found[20];
    int best = 0;
    int foundCount = 0;
    for (int i = 0; i < count; i++) {
        int score = getScore(rider, course, mode, heat, &rules[i]);
        if (score >= 0 && score >= best) {
            if (score > best) {
                best = score;
                foundCount = 0;
            }
            found[foundCount++] = i;
        }
    }
    if (foundCount > 0) {
        const tRaceOpeningRule* rule = &rules[found[BXrand() % foundCount]];
        takeRivals(rule);
        Records[slot] = static_cast<tRaceRecord>(rule->Record);
        Views[slot] = static_cast<tRaceView>(rule->View);
    }
}
#endif

INCLUDE_ASM("main/raceopening", getRivals__12cRaceOpening);
#ifdef SKIP_ASM
tRaceRivals* cRaceOpening::getRivals()
{
    return &Others;
}
#endif

INCLUDE_ASM("main/raceopening", chooseForRoster__12cRaceOpeningP11tRaceRoster);
#ifdef SKIP_ASM
void cRaceOpening::chooseForRoster(tRaceRoster* roster)
{
    bool allPresent = true;
    for (int i = 0; i < 5 && allPresent; i++) {
        if (Others.Riders[i] != RIDER_COUNT) {
            allPresent = false;
            for (int j = 0; j < roster->Count && !allPresent; j++) {
                allPresent = roster->Entries[j].Rider == Others.Riders[i];
            }
        }
    }
    int others[5];
    for (int i = 0; i < 5; i++) {
        others[i] = RIDER_COUNT;
    }
    int entry = -1;
    int cheatEntry = -1;
    int sameRiders = 0;
    int players = 0;
    for (int i = 0, otherCount = 0; i < roster->Count; i++) {
        if (roster->Entries[i].CheatCharacter != 2 && cheatEntry < 0) {
            cheatEntry = i;
        }
        if (roster->Entries[i].Rider == Rider && entry < 0) {
            entry = i;
        } else {
            others[otherCount++] = roster->Entries[i].Rider;
        }
        if (roster->Entries[i].SlotId >= 0) {
            players++;
        }
        if (roster->Entries[i].Rider == Rider) {
            sameRiders++;
        }
    }
    if (cheatEntry >= 0) {
        entry = cheatEntry;
    }
    int heat = roster->HeatAndCourse & 0xFFFF;
    if (cheatEntry < 0 && sameRiders < 2) {
        if (!allPresent) {
            chooseRecordWithRivals(kRaceLoadMode_Loaded, 9, kLoadedOpeningRules, Rider, roster->Course, roster->Mode,
                                   heat, others, roster->Count - 1);
            chooseRecordWithRivals(kRaceLoadMode_Course, 133, kCourseOpeningRules, Rider, roster->Course, roster->Mode,
                                   heat, others, roster->Count - 1);
            chooseRecordWithRivals(kRaceLoadMode_Gate, 159, kGateOpeningRules, Rider, roster->Course, roster->Mode,
                                   heat, others, roster->Count - 1);
        }
        if (players < 2) {
            chooseRecordWithRivals(kRaceLoadMode_Win, 63, kWinOpeningRules, Rider, roster->Course, roster->Mode, heat,
                                   others, roster->Count - 1);
            chooseRecordWithRivals(kRaceLoadMode_Lose, 52, kLoseOpeningRules, Rider, roster->Course, roster->Mode, heat,
                                   others, roster->Count - 1);
        }
        if (roster->Count >= 6) {
            chooseRecordWithRivals(kRaceLoadMode_PlayerVsRival4, 1, kPlayerVsRivalOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[4], 1);
            chooseRecordWithRivals(kRaceLoadMode_RivalVsPlayer4, 133, kRivalVsPlayerOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[4], 1);
        }
        if (roster->Count >= 5) {
            chooseRecordWithRivals(kRaceLoadMode_PlayerVsRival3, 1, kPlayerVsRivalOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[3], 1);
            chooseRecordWithRivals(kRaceLoadMode_RivalVsPlayer3, 133, kRivalVsPlayerOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[3], 1);
        }
        if (roster->Count >= 4) {
            chooseRecordWithRivals(kRaceLoadMode_PlayerVsRival2, 1, kPlayerVsRivalOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[2], 1);
            chooseRecordWithRivals(kRaceLoadMode_RivalVsPlayer2, 133, kRivalVsPlayerOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[2], 1);
        }
        if (roster->Count >= 3) {
            chooseRecordWithRivals(kRaceLoadMode_PlayerVsRival1, 1, kPlayerVsRivalOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[1], 1);
            chooseRecordWithRivals(kRaceLoadMode_RivalVsPlayer1, 133, kRivalVsPlayerOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[1], 1);
        }
        if (roster->Count >= 2) {
            chooseRecordWithRivals(kRaceLoadMode_PlayerVsRival0, 1, kPlayerVsRivalOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[0], 1);
            chooseRecordWithRivals(kRaceLoadMode_RivalVsPlayer0, 133, kRivalVsPlayerOpeningRules, Rider, roster->Course,
                                   roster->Mode, heat, &others[0], 1);
        }
    } else {
        for (int i = 0; i < 15; i++) {
            Records[i] = RACERECORD_NONE;
            Views[i] = RACEVIEW_NONE;
        }
        chooseRecordWithRivals(kRaceLoadMode_Loaded, 9, kLoadedOpeningRules, RIDER_COUNT, roster->Course, roster->Mode,
                               heat, others, roster->Count - 1);
        chooseRecordWithRivals(kRaceLoadMode_Course, 133, kCourseOpeningRules, RIDER_COUNT, roster->Course,
                               roster->Mode, heat, others, roster->Count - 1);
        chooseRecordWithRivals(kRaceLoadMode_Gate, 159, kGateOpeningRules, RIDER_COUNT, roster->Course, roster->Mode,
                               heat, others, roster->Count - 1);
    }
    roster->OpeningEntry = entry;
    roster->Unknown91C = 0;
    setupRoster(roster, -1);
}
#endif

INCLUDE_ASM("main/raceopening", chooseRecordWithRivals__12cRaceOpeningiiPC16tRaceOpeningRuleiiiiPCii);
#ifdef SKIP_ASM
// As chooseRecord, with the other riders of the race among the conditions.
void cRaceOpening::chooseRecordWithRivals(int slot, int count, const tRaceOpeningRule* rules, int rider, int course,
                                          int mode, int heat, const int* others, int otherCount)
{
    int found[20];
    int best = 0;
    int foundCount = 0;
    Records[slot] = RACERECORD_NONE;
    Views[slot] = RACEVIEW_NONE;
    for (int i = 0; i < count; i++) {
        int score = getScoreWithRivals(rider, course, mode, heat, others, otherCount, &rules[i]);
        if (score >= 0 && score >= best) {
            if (score > best) {
                best = score;
                foundCount = 0;
            }
            found[foundCount++] = i;
        }
    }
    if (foundCount > 0) {
        const tRaceOpeningRule* rule = &rules[found[BXrand() % foundCount]];
        Records[slot] = static_cast<tRaceRecord>(rule->Record);
        Views[slot] = static_cast<tRaceView>(rule->View);
    }
}
#endif

INCLUDE_ASM("main/raceopening", setupRoster__12cRaceOpeningP11tRaceRosteri);
#ifdef SKIP_ASM
void cRaceOpening::setupRoster(tRaceRoster* roster, int variant)
{
    for (int i = 0; i < 15; i++) {
        roster->Modes[i].View = Views[i];
        if (Records[i] == RACERECORD_NONE) {
            for (int j = 0; j < 6; j++) {
                roster->Modes[i].Parts[j].Performer = RACEPERFORMER_NONE;
                roster->Modes[i].Parts[j].Sequence = RACESEQUENCE_NONE;
                roster->Modes[i].Parts[j].AnimBank = RACEANIMBANK_NONE;
                for (int k = 0; k < 1; k++) {
                    roster->Modes[i].Parts[j].Sounds[k] = -1;
                }
            }
        } else {
            tRaceRecordVariants* record = &gRaceRecordVariants[Records[i]];
            int choice = BXrand() % record->Count;
            int index = record->First + choice;
            if (variant >= 0) {
                index = record->First + variant;
                choice = variant;
            }
            Variants[i] = choice;
            for (int j = 0; j < 6; j++) {
                roster->Modes[i].Parts[j].Performer = static_cast<tRacePerformer>(record->Riders[j]);
                tRaceSequence sequence = static_cast<tRaceSequence>(kRaceVariantSequences[index][j]);
                roster->Modes[i].Parts[j].Sequence = sequence;
                for (int k = 0; k < 500; k++) {
                    if (kRaceSequenceAssets[k].Id == sequence) {
                        roster->Modes[i].Parts[j].AnimBank =
                            static_cast<tRaceAnimBank>(kRaceSequenceAssets[k].AnimBank);
                        for (int n = 0; n < 1; n++) {
                            roster->Modes[i].Parts[j].Sounds[n] = kRaceSequenceAssets[k].Sounds[n];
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

INCLUDE_ASM("main/raceopening", __13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::tRaceLoadList()
{
    reset();
}
#endif

INCLUDE_ASM("main/raceopening", _$_13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::~tRaceLoadList()
{
}
#endif

INCLUDE_ASM("main/raceopening", reset__13tRaceLoadList);
#ifdef SKIP_ASM
void tRaceLoadList::reset()
{
    Modes = 0;
    Mode = kRaceLoadMode_None;
}
#endif

INCLUDE_ASM("main/raceopening", setup__13tRaceLoadListP11tRaceRoster);
#ifdef SKIP_ASM
// Takes the parts from the roster and lists the animations they need, each once.
void tRaceLoadList::setup(tRaceRoster* roster)
{
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 6; j++) {
            Choices[i][j].Performer = roster->Modes[i].Parts[j].Performer;
            Choices[i][j].Sequence = roster->Modes[i].Parts[j].Sequence;
            int count = 0;
            for (; count < 1; count++) {
                if (roster->Modes[i].Parts[j].Sounds[count] < 0) {
                    break;
                }
            }
            if (count == 0) {
                Choices[i][j].Sound = -1;
            } else {
                Choices[i][j].Sound = roster->Modes[i].Parts[j].Sounds[BXrand() % count];
            }
        }
    }
    int count = 0;
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 6; j++) {
            tRaceAnimBank animBank = roster->Modes[i].Parts[j].AnimBank;
            if (animBank != RACEANIMBANK_NONE) {
                bool isNew = true;
                for (int k = 0; k < count && isNew; k++) {
                    isNew = AnimBanks[k] != animBank;
                }
                if (isNew) {
                    AnimBanks[count++] = animBank;
                }
            }
        }
    }
    if (count < 90) {
        AnimBanks[count] = RACEANIMBANK_NONE;
    }
    Modes = roster->Modes;
}
#endif

INCLUDE_ASM("main/raceopening", getAnimBanks__13tRaceLoadListPi);
#ifdef SKIP_ASM
int* tRaceLoadList::getAnimBanks(int* count)
{
    for (*count = 0; *count < 90; (*count)++) {
        if (AnimBanks[*count] == RACEANIMBANK_NONE) {
            break;
        }
    }
    return reinterpret_cast<int*>(AnimBanks);
}
#endif

INCLUDE_ASM("main/raceopening", setMode__13tRaceLoadListi);
#ifdef SKIP_ASM
// Lists the sounds of the mode's parts, the earliest first.
void tRaceLoadList::setMode(int mode)
{
    int sounds[6];
    int frames[6];
    int count = 0;
    Mode = static_cast<tRaceLoadModeId>(mode);
    for (int i = 0; i < 6; i++) {
        if (Choices[mode][i].Sound >= 0) {
            cBoarder* rider = cAppMan::TheAppMan->Game->getRider(0);
            sounds[count] = Choices[mode][i].Sound;
            frames[count] = rider->RiderAnim.getAnimSoundFrame(Choices[mode][i].Sequence);
            if (frames[count] >= 0) {
                count++;
            }
        }
    }
    int earliest;
    for (int i = 0; i < count; i++) {
        int best = -1;
        for (int j = 0; j < count; j++) {
            if (sounds[j] != -1) {
                if (best == -1 || frames[j] < earliest) {
                    best = j;
                    earliest = frames[j];
                }
            }
        }
        Sounds[i] = sounds[best];
        sounds[best] = -1;
    }
    if (count < 6) {
        Sounds[count] = -1;
    }
}
#endif

INCLUDE_ASM("main/raceopening", getSounds__13tRaceLoadListPi);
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

INCLUDE_ASM("main/raceopening", getViewName__13tRaceLoadList);
#ifdef SKIP_ASM
const char* tRaceLoadList::getViewName()
{
    return kRaceViewNames[Modes[Mode].View];
}
#endif

INCLUDE_ASM("main/raceopening", playSequence__13tRaceLoadListP8cBoarderi);
#ifdef SKIP_ASM
// Descriptive name: puts the rider's sequences back to their starting values. Inlined in retail: written in place,
// playSequence drops to 92.1%, because the constants and the sequences' address leave their registers.
static inline void resetSequences(cBoarderAnim* sequences)
{
    sequences->IsFlipped = false;
    sequences->HeadingOffset = minradian(0.0f);
    sequences->FrameRateFactor = 1.0f;
}

// Starts the sequence of the mode's part that this performer plays, on the rider.
void tRaceLoadList::playSequence(cBoarder* rider, int performer)
{
    for (int i = 0; i < 6; i++) {
        if (Choices[Mode][i].Performer == performer) {
            if (Choices[Mode][i].Sound >= 0) {
                rider->RiderAnim.setAnimSound(Choices[Mode][i].Sequence, Choices[Mode][i].Sound);
            }
            resetSequences(&rider->RiderAnim);
            rider->RiderAnim.play(Choices[Mode][i].Sequence, 0, PLAY_FROM_START);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/raceopening", _GLOBAL_$D$gRaceOpening);

INCLUDE_ASM("main/raceopening", _GLOBAL_$I$gRaceOpening);

INCLUDE_ASM("main/raceopening", func_00169DF8__FPv);
