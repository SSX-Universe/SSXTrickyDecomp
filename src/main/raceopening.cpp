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
// Descriptive name: how many rules a table has, and the table.
#define RULES(table) sizeof(table) / sizeof((table)[0]), table

// Descriptive names: records that follow each other, and one record for so many variants.
#define FOUR_FROM(record) record, (record) + 1, (record) + 2, (record) + 3
#define TWELVE_FROM(record) FOUR_FROM(record), FOUR_FROM((record) + 4), FOUR_FROM((record) + 8)
#define TWICE(record) record, record
#define THRICE(record) record, record, record
#define FOUR_TIMES(record) record, record, record, record

// Fills the table that finds the variants of a record in kRaceVariantSequences, and says which riders play its parts.
cRaceOpening::cRaceOpening()
{
    reset();
    // The record of each variant, by the runs that riders and counts describe.
    short records[kNumRaceVariants] = {
        // Run 0.
        FOUR_FROM(0x78),
        // Run 1.
        TWELVE_FROM(0x0), TWELVE_FROM(0xC), TWELVE_FROM(0x18), TWELVE_FROM(0x24), TWELVE_FROM(0x30),
        TWELVE_FROM(0x3C), TWELVE_FROM(0x48), TWELVE_FROM(0x54), TWELVE_FROM(0x60), TWELVE_FROM(0x6C),
        // Run 2.
        TWELVE_FROM(0xAC), TWELVE_FROM(0xB8), TWELVE_FROM(0xC4), TWELVE_FROM(0xD0),
        // Run 3.
        TWELVE_FROM(0x7C), TWELVE_FROM(0x88), TWELVE_FROM(0x94), TWELVE_FROM(0xA0),
        // Run 4.
        FOUR_FROM(0xDC),
        // Run 5.
        THRICE(0xE0), THRICE(0xE1), THRICE(0xE4), THRICE(0xE5), THRICE(0xE8), THRICE(0xE9), THRICE(0xEC),
        THRICE(0xED), THRICE(0xF0), THRICE(0xF1), THRICE(0xF4), THRICE(0xF5), THRICE(0xF8), THRICE(0xF9),
        THRICE(0xFC), THRICE(0xFD), THRICE(0x100), THRICE(0x101), THRICE(0x104), THRICE(0x105), THRICE(0x108),
        THRICE(0x109), THRICE(0x10C), THRICE(0x10D),
        // Run 6.
        THRICE(0xE2), THRICE(0xE3), THRICE(0xE6), THRICE(0xE7), THRICE(0xEA), THRICE(0xEB), THRICE(0xEE),
        THRICE(0xEF), THRICE(0xF2), THRICE(0xF3), THRICE(0xF6), THRICE(0xF7), THRICE(0xFA), THRICE(0xFB),
        THRICE(0xFE), THRICE(0xFF), THRICE(0x102), THRICE(0x103), THRICE(0x106), THRICE(0x107), THRICE(0x10A),
        THRICE(0x10B), THRICE(0x10E), THRICE(0x10F),
        // Run 7.
        TWICE(0x110), TWICE(0x111), TWICE(0x112), TWICE(0x113), TWICE(0x114), TWICE(0x115), TWICE(0x116),
        TWICE(0x117), TWICE(0x118), TWICE(0x119), TWICE(0x11A), TWICE(0x11B), TWICE(0x11C), TWICE(0x11D),
        TWICE(0x11E), TWICE(0x11F), TWICE(0x120), TWICE(0x121), TWICE(0x122), TWICE(0x123), TWICE(0x124),
        TWICE(0x125), TWICE(0x126), TWICE(0x127),
        // Run 8.
        FOUR_TIMES(0x128), THRICE(0x129), FOUR_TIMES(0x12A), FOUR_TIMES(0x12B), FOUR_TIMES(0x12C), FOUR_TIMES(0x12D),
        FOUR_TIMES(0x12E), FOUR_TIMES(0x12F), FOUR_TIMES(0x130), FOUR_TIMES(0x131), FOUR_TIMES(0x132),
        // Run 9.
        FOUR_TIMES(0x133), THRICE(0x134), FOUR_TIMES(0x135), FOUR_TIMES(0x136), FOUR_TIMES(0x137), FOUR_TIMES(0x138),
        FOUR_TIMES(0x139), FOUR_TIMES(0x13A), FOUR_TIMES(0x13B), FOUR_TIMES(0x13C), FOUR_TIMES(0x13D),
        // Run 10.
        TWICE(0x13E), TWICE(0x13F), TWICE(0x140), TWICE(0x141), TWICE(0x142), TWICE(0x143), TWICE(0x144),
        TWICE(0x145), TWICE(0x146), TWICE(0x147), TWICE(0x148),
        // Run 11.
        FOUR_TIMES(0x149), FOUR_TIMES(0x14A), THRICE(0x14B), FOUR_TIMES(0x14C), FOUR_TIMES(0x14D), FOUR_TIMES(0x14E),
        FOUR_TIMES(0x14F), FOUR_TIMES(0x150), FOUR_TIMES(0x151), FOUR_TIMES(0x152), FOUR_TIMES(0x153),
        // Run 12.
        FOUR_TIMES(0x154), FOUR_TIMES(0x155), THRICE(0x156), FOUR_TIMES(0x157), FOUR_TIMES(0x158), FOUR_TIMES(0x159),
        FOUR_TIMES(0x15A), FOUR_TIMES(0x15B), FOUR_TIMES(0x15C), FOUR_TIMES(0x15D), FOUR_TIMES(0x15E),
        // Run 13.
        THRICE(0x15F), THRICE(0x160), THRICE(0x161), THRICE(0x162), THRICE(0x163), THRICE(0x164), THRICE(0x165),
        THRICE(0x166), THRICE(0x167), THRICE(0x168), THRICE(0x169),
        // Run 14.
        FOUR_TIMES(0x16A), FOUR_TIMES(0x16B), THRICE(0x16C), FOUR_TIMES(0x16D), FOUR_TIMES(0x16E), FOUR_TIMES(0x16F),
        FOUR_TIMES(0x170), FOUR_TIMES(0x171), FOUR_TIMES(0x172), FOUR_TIMES(0x173), FOUR_TIMES(0x174),
        // Run 15.
        FOUR_TIMES(0x175), FOUR_TIMES(0x176), THRICE(0x177), FOUR_TIMES(0x178), FOUR_TIMES(0x179), FOUR_TIMES(0x17A),
        FOUR_TIMES(0x17B), FOUR_TIMES(0x17C), FOUR_TIMES(0x17D), FOUR_TIMES(0x17E), FOUR_TIMES(0x17F),
        // Run 16.
        FOUR_TIMES(0x180), FOUR_TIMES(0x181), THRICE(0x182), FOUR_TIMES(0x183), FOUR_TIMES(0x184), FOUR_TIMES(0x185),
        FOUR_TIMES(0x186), FOUR_TIMES(0x187), FOUR_TIMES(0x188), FOUR_TIMES(0x189), FOUR_TIMES(0x18A),
        // Run 17.
        FOUR_TIMES(0x18B), FOUR_TIMES(0x18C), THRICE(0x18D), FOUR_TIMES(0x18E), FOUR_TIMES(0x18F), FOUR_TIMES(0x190),
        FOUR_TIMES(0x191), FOUR_TIMES(0x192), FOUR_TIMES(0x193), FOUR_TIMES(0x194), FOUR_TIMES(0x195),
        // Run 18.
        FOUR_TIMES(0x196), FOUR_TIMES(0x197), THRICE(0x198), FOUR_TIMES(0x199), FOUR_TIMES(0x19A), FOUR_TIMES(0x19B),
        FOUR_TIMES(0x19C), FOUR_TIMES(0x19D), FOUR_TIMES(0x19E), FOUR_TIMES(0x19F), FOUR_TIMES(0x1A0),
        // Run 19.
        FOUR_TIMES(0x1A1), FOUR_TIMES(0x1A2), THRICE(0x1A3), FOUR_TIMES(0x1A4), FOUR_TIMES(0x1A5), FOUR_TIMES(0x1A6),
        FOUR_TIMES(0x1A7), FOUR_TIMES(0x1A8), FOUR_TIMES(0x1A9), FOUR_TIMES(0x1AA), FOUR_TIMES(0x1AB),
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
    short runLengths[20] = { 4, 120, 48, 48, 4, 72, 72, 48, 43, 43, 22, 43, 43, 33, 43, 43, 43, 43, 43, 43 };

    // A record's variants follow each other, and all variants of a run have the same riders.
    int record = RACERECORD_NONE;
    int inRun = 0;
    int run = 0;
    for (int i = 0; i < kNumRaceVariants; i++) {
        inRun++;
        if (runLengths[run] < inRun) {
            inRun = 1;
            run++;
        }
        if (records[i] != record) {
            record = records[i];
            gRaceRecordVariants[record].First = i;
            gRaceRecordVariants[record].Count = 1;
            // A loop over the six riders doesn't match.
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
    for (int i = 0; i < kNumRaceRivals; i++) {
        Others.Riders[i] = RIDER_COUNT;
    }
    for (int i = 0; i < kNumRaceLoadModes; i++) {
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
    chooseRecord(kRaceLoadMode_Loaded, RULES(kLoadedOpeningRules), rider, course, mode, heat);
    chooseRecord(kRaceLoadMode_Course, RULES(kCourseOpeningRules), rider, course, mode, heat);
    chooseRecord(kRaceLoadMode_Gate, RULES(kGateOpeningRules), rider, course, mode, heat);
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
int cRaceOpening::getScoreWithRivals(int rider, int course, int mode, int heat, const int* others, int otherCount,
                                     const tRaceOpeningRule* rule)
{
    int score = getScore(rider, course, mode, heat, rule);
    if (score < 0) {
        return score;
    }
    if (otherCount == 0) {
        for (int i = 0; i < kNumRaceRivals; i++) {
            if (rule->Others[i] != RIDER_COUNT) {
                return -1;
            }
        }
        return score;
    }
    for (int i = 0; i < kNumRaceRivals; i++) {
        if (rule->Others[i] != RIDER_COUNT) {
            int j = 0;
            while (others[j] != rule->Others[i]) {
                j++;
                if (j == otherCount) {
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
    for (int i = 0; i < kNumRaceRivals; i++) {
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
    int matches[20];
    int bestScore = 0;
    int numMatches = 0;
    for (int i = 0; i < count; i++) {
        int score = getScore(rider, course, mode, heat, &rules[i]);
        if (score >= 0 && score >= bestScore) {
            if (score > bestScore) {
                bestScore = score;
                numMatches = 0;
            }
            matches[numMatches++] = i;
        }
    }
    if (numMatches > 0) {
        const tRaceOpeningRule* rule = &rules[matches[BXrand() % numMatches]];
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
// Descriptive name: picks the two records in which the player and one of the rivals are seen against each other.
#define CHOOSE_FACE_OFF(rival, roster, heat, others)                                                         \
    if ((roster)->Count >= (rival) + 2) {                                                                    \
        chooseRecordWithRivals(kRaceLoadMode_PlayerVsRival##rival, RULES(kPlayerVsRivalOpeningRules), Rider, \
                               (roster)->Course, (roster)->Mode, heat, &(others)[rival], 1);                 \
        chooseRecordWithRivals(kRaceLoadMode_RivalVsPlayer##rival, RULES(kRivalVsPlayerOpeningRules), Rider, \
                               (roster)->Course, (roster)->Mode, heat, &(others)[rival], 1);                 \
    }

// Looks for the entry the opening is about: the hidden character, or else the rider it was chosen for. The records follow
// the rider unless there is a hidden character or two of the same rider.
void cRaceOpening::chooseForRoster(tRaceRoster* roster)
{
    bool allPresent = true;
    for (int i = 0; i < kNumRaceRivals && allPresent; i++) {
        if (Others.Riders[i] != RIDER_COUNT) {
            allPresent = false;
            for (int j = 0; j < roster->Count && !allPresent; j++) {
                allPresent = roster->Entries[j].Rider == Others.Riders[i];
            }
        }
    }
    int others[kNumRaceRivals];
    for (int i = 0; i < kNumRaceRivals; i++) {
        others[i] = RIDER_COUNT;
    }
    int entry = -1;
    int cheatEntry = -1;
    int sameRiders = 0;
    int players = 0;
    for (int i = 0, otherCount = 0; i < roster->Count; i++) {
        if (roster->Entries[i].CheatCharacter != CHEAT_CHARACTER_NONE && cheatEntry < 0) {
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
            chooseRecordWithRivals(kRaceLoadMode_Loaded, RULES(kLoadedOpeningRules), Rider, roster->Course, roster->Mode,
                                   heat, others, roster->Count - 1);
            chooseRecordWithRivals(kRaceLoadMode_Course, RULES(kCourseOpeningRules), Rider, roster->Course, roster->Mode,
                                   heat, others, roster->Count - 1);
            chooseRecordWithRivals(kRaceLoadMode_Gate, RULES(kGateOpeningRules), Rider, roster->Course, roster->Mode,
                                   heat, others, roster->Count - 1);
        }
        if (players < 2) {
            chooseRecordWithRivals(kRaceLoadMode_Win, RULES(kWinOpeningRules), Rider, roster->Course, roster->Mode, heat,
                                   others, roster->Count - 1);
            chooseRecordWithRivals(kRaceLoadMode_Lose, RULES(kLoseOpeningRules), Rider, roster->Course, roster->Mode, heat,
                                   others, roster->Count - 1);
        }
        CHOOSE_FACE_OFF(4, roster, heat, others);
        CHOOSE_FACE_OFF(3, roster, heat, others);
        CHOOSE_FACE_OFF(2, roster, heat, others);
        CHOOSE_FACE_OFF(1, roster, heat, others);
        CHOOSE_FACE_OFF(0, roster, heat, others);
    } else {
        for (int i = 0; i < kNumRaceLoadModes; i++) {
            Records[i] = RACERECORD_NONE;
            Views[i] = RACEVIEW_NONE;
        }
        chooseRecordWithRivals(kRaceLoadMode_Loaded, RULES(kLoadedOpeningRules), RIDER_COUNT, roster->Course, roster->Mode,
                               heat, others, roster->Count - 1);
        chooseRecordWithRivals(kRaceLoadMode_Course, RULES(kCourseOpeningRules), RIDER_COUNT, roster->Course,
                               roster->Mode, heat, others, roster->Count - 1);
        chooseRecordWithRivals(kRaceLoadMode_Gate, RULES(kGateOpeningRules), RIDER_COUNT, roster->Course, roster->Mode,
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
    int matches[20];
    int bestScore = 0;
    int numMatches = 0;
    Records[slot] = RACERECORD_NONE;
    Views[slot] = RACEVIEW_NONE;
    for (int i = 0; i < count; i++) {
        int score = getScoreWithRivals(rider, course, mode, heat, others, otherCount, &rules[i]);
        if (score >= 0 && score >= bestScore) {
            if (score > bestScore) {
                bestScore = score;
                numMatches = 0;
            }
            matches[numMatches++] = i;
        }
    }
    if (numMatches > 0) {
        const tRaceOpeningRule* rule = &rules[matches[BXrand() % numMatches]];
        Records[slot] = static_cast<tRaceRecord>(rule->Record);
        Views[slot] = static_cast<tRaceView>(rule->View);
    }
}
#endif

INCLUDE_ASM("main/raceopening", setupRoster__12cRaceOpeningP11tRaceRosteri);
#ifdef SKIP_ASM
void cRaceOpening::setupRoster(tRaceRoster* roster, int variant)
{
    for (int i = 0; i < kNumRaceLoadModes; i++) {
        roster->Modes[i].View = Views[i];
        if (Records[i] == RACERECORD_NONE) {
            for (int j = 0; j < kNumRaceLoadParts; j++) {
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
            for (int j = 0; j < kNumRaceLoadParts; j++) {
                roster->Modes[i].Parts[j].Performer = static_cast<tRacePerformer>(record->Riders[j]);
                tRaceSequence sequence = static_cast<tRaceSequence>(kRaceVariantSequences[index][j]);
                roster->Modes[i].Parts[j].Sequence = sequence;
                for (int k = 0; k < kNumRaceSequenceAssets; k++) {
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

// Empty; nothing calls it.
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
    for (int i = 0; i < kNumRaceLoadModes; i++) {
        for (int j = 0; j < kNumRaceLoadParts; j++) {
            Choices[i][j].Performer = roster->Modes[i].Parts[j].Performer;
            Choices[i][j].Sequence = roster->Modes[i].Parts[j].Sequence;
            int numSounds = 0;
            for (; numSounds < 1; numSounds++) {
                if (roster->Modes[i].Parts[j].Sounds[numSounds] < 0) {
                    break;
                }
            }
            if (numSounds == 0) {
                Choices[i][j].Sound = -1;
            } else {
                Choices[i][j].Sound = roster->Modes[i].Parts[j].Sounds[BXrand() % numSounds];
            }
        }
    }
    int numBanks = 0;
    for (int i = 0; i < kNumRaceLoadModes; i++) {
        for (int j = 0; j < kNumRaceLoadParts; j++) {
            tRaceAnimBank animBank = roster->Modes[i].Parts[j].AnimBank;
            if (animBank != RACEANIMBANK_NONE) {
                bool isNew = true;
                for (int k = 0; k < numBanks && isNew; k++) {
                    isNew = AnimBanks[k] != animBank;
                }
                if (isNew) {
                    AnimBanks[numBanks++] = animBank;
                }
            }
        }
    }
    if (numBanks < kMaxRaceAnimBanks) {
        AnimBanks[numBanks] = RACEANIMBANK_NONE;
    }
    Modes = roster->Modes;
}
#endif

INCLUDE_ASM("main/raceopening", getAnimBanks__13tRaceLoadListPi);
#ifdef SKIP_ASM
int* tRaceLoadList::getAnimBanks(int* count)
{
    for (*count = 0; *count < kMaxRaceAnimBanks; (*count)++) {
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
    int sounds[kNumRaceLoadParts];
    int frames[kNumRaceLoadParts];
    int numSounds = 0;
    Mode = static_cast<tRaceLoadModeId>(mode);
    for (int i = 0; i < kNumRaceLoadParts; i++) {
        if (Choices[mode][i].Sound >= 0) {
            cBoarder* rider = cAppMan::TheAppMan->Game->getRider(0);
            sounds[numSounds] = Choices[mode][i].Sound;
            frames[numSounds] = rider->RiderAnim.getAnimSoundFrame(Choices[mode][i].Sequence);
            if (frames[numSounds] >= 0) {
                numSounds++;
            }
        }
    }
    int earliest;
    for (int i = 0; i < numSounds; i++) {
        int next = -1;
        for (int j = 0; j < numSounds; j++) {
            if (sounds[j] != -1) {
                if (next == -1 || frames[j] < earliest) {
                    next = j;
                    earliest = frames[j];
                }
            }
        }
        Sounds[i] = sounds[next];
        sounds[next] = -1;
    }
    if (numSounds < kNumRaceLoadParts) {
        Sounds[numSounds] = -1;
    }
}
#endif

INCLUDE_ASM("main/raceopening", getSounds__13tRaceLoadListPi);
#ifdef SKIP_ASM
int* tRaceLoadList::getSounds(int* count)
{
    for (*count = 0; *count < kNumRaceLoadParts; (*count)++) {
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
// Descriptive name: puts the rider's sequences back to their starting values.
static inline void resetSequences(cBoarderAnim* sequences)
{
    sequences->IsFlipped = false;
    sequences->HeadingOffset = minradian(0.0f);
    sequences->FrameRateFactor = 1.0f;
}

// Starts the sequence of the mode's part that this performer plays, on the rider.
void tRaceLoadList::playSequence(cBoarder* rider, int performer)
{
    for (int i = 0; i < kNumRaceLoadParts; i++) {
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
