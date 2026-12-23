#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "math/eamath.h"
#include "bx/bxutil.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#include "realmem.h"

// descriptive name
struct tRiderOption {
    /* 0x00 */ int Id;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
};

extern short D_0032F468[][6];

// The animations of a part (unnamed). Size 0x8.
struct tAIUnknown37CD70 {
    /* 0x0 */ unsigned short Id;
    /* 0x2 */ unsigned short Animation;
    /* 0x4 */ int Others[1];
};
extern const tAIUnknown37CD70 D_0037CD70[500];

extern const tAIUnknown37B390 D_0037B390[9];
extern const tAIUnknown37B390 D_0037B400[133];
extern const tAIUnknown37B390 D_0037BA40[159];
extern const tAIUnknown37B390 D_0037C1B8[63];
extern const tAIUnknown37B390 D_0037C4B0[52];
extern const tAIUnknown37B390 D_0037C720[133];
extern const tAIUnknown37B390 D_0037CD60[1];

extern const char* D_0032F380[];
extern tRiderOption D_003CD0E0[12][7];
extern int D_003CD620[12][12];
extern int D_003352A4;
extern int D_003352A8;
extern int D_003352B0;
extern int D_003352B8[1];
extern int D_00335258; // set until the tables above are filled

// Which of a rider's sixteen values a stat averages (unnamed). Size 0x10.
struct tAIUnknown335260 {
    /* 0x0 */ int Count;
    /* 0x4 */ int Indices[3];
};
extern const tAIUnknown335260 D_00335260[4];

cAIUnknown32ECF0 D_0032ECF0;
tRaceLoadList D_0032EDC0;
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00168720__16cAIUnknown32ECF0iiii);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::func_00168720(int rider, int course, int mode, int arg)
{
    func_001686A8();
    Rider = rider;
    func_00168A18(0, 9, D_0037B390, rider, course, mode, arg);
    func_00168A18(1, 133, D_0037B400, rider, course, mode, arg);
    func_00168A18(2, 159, D_0037BA40, rider, course, mode, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_001687F0__16cAIUnknown32ECF0iiiiPC16tAIUnknown37B390);
#ifdef SKIP_ASM
int cAIUnknown32ECF0::func_001687F0(int rider, int course, int mode, int arg, const tAIUnknown37B390* rule)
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

INCLUDE_ASM("_Unknown/tu_00168720", func_001688F0__16cAIUnknown32ECF0iiiiPCiiPC16tAIUnknown37B390);
#ifdef SKIP_ASM
int cAIUnknown32ECF0::func_001688F0(int rider, int course, int mode, int arg, const int* others, int count,
                                    const tAIUnknown37B390* rule)
{
    int score = func_001687F0(rider, course, mode, arg, rule);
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

INCLUDE_ASM("_Unknown/tu_00168720", func_001689E0__16cAIUnknown32ECF0PC16tAIUnknown37B390);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::func_001689E0(const tAIUnknown37B390* rule)
{
    for (int i = 0; i < 5; i++) {
        if (rule->Others[i] != 12) {
            Others.Riders[i] = static_cast<tRiderId>(rule->Others[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00168A18__16cAIUnknown32ECF0iiPC16tAIUnknown37B390iiii);
#ifdef SKIP_ASM
// Picks one of the entries that fit the race best for the slot, and takes its other riders.
void cAIUnknown32ECF0::func_00168A18(int slot, int count, const tAIUnknown37B390* rules, int rider, int course,
                                     int mode, int arg)
{
    int found[20];
    int best = 0;
    int foundCount = 0;
    for (int i = 0; i < count; i++) {
        int score = func_001687F0(rider, course, mode, arg, &rules[i]);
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
        func_001689E0(rule);
        Records[slot] = static_cast<tRaceRecord>(rule->Record);
        Views[slot] = static_cast<tRaceView>(rule->View);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00168B80__16cAIUnknown32ECF0);
#ifdef SKIP_ASM
tRaceRivals* cAIUnknown32ECF0::func_00168B80()
{
    return &Others;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00168B88__16cAIUnknown32ECF0P16tAIUnknownRoster);
#ifdef SKIP_ASM
// 98.4%, see doc/problematic_functions.md
void cAIUnknown32ECF0::func_00168B88(tAIUnknownRoster* roster)
{
    int riders = roster->Count;
    bool present = true;
    for (int i = 0; i < 5 && present; i++) {
        if (Others.Riders[i] != 12) {
            present = false;
            for (int j = 0; j < riders && !present; j++) {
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
    int otherCount = 0;
    int players = 0;
    for (int i = 0; i < riders; i++) {
        if (roster->Entries[i].Unknown80 == 2 && special < 0) {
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
    int arg = static_cast<unsigned short>(roster->Unknown330);
    if (special < 0 && same < 2) {
        if (!present) {
            func_001691F0(0, 9, D_0037B390, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
            func_001691F0(1, 133, D_0037B400, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
            func_001691F0(2, 159, D_0037BA40, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
        }
        if (players < 2) {
            func_001691F0(3, 63, D_0037C1B8, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
            func_001691F0(4, 52, D_0037C4B0, Rider, roster->Unknown31C, roster->Unknown320, arg, others,
                          roster->Count - 1);
        }
        if (roster->Count >= 6) {
            func_001691F0(9, 1, D_0037CD60, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[4],
                          1);
            func_001691F0(14, 133, D_0037C720, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[4],
                          1);
        }
        if (roster->Count >= 5) {
            func_001691F0(8, 1, D_0037CD60, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[3],
                          1);
            func_001691F0(13, 133, D_0037C720, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[3],
                          1);
        }
        if (roster->Count >= 4) {
            func_001691F0(7, 1, D_0037CD60, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[2],
                          1);
            func_001691F0(12, 133, D_0037C720, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[2],
                          1);
        }
        if (roster->Count >= 3) {
            func_001691F0(6, 1, D_0037CD60, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[1],
                          1);
            func_001691F0(11, 133, D_0037C720, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[1],
                          1);
        }
        if (roster->Count >= 2) {
            func_001691F0(5, 1, D_0037CD60, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[0],
                          1);
            func_001691F0(10, 133, D_0037C720, Rider, roster->Unknown31C, roster->Unknown320, arg, &others[0],
                          1);
        }
    } else {
        for (int i = 0; i < 15; i++) {
            Records[i] = RACERECORD_NONE;
            Views[i] = RACEVIEW_NONE;
        }
        func_001691F0(0, 9, D_0037B390, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
        func_001691F0(1, 133, D_0037B400, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
        func_001691F0(2, 159, D_0037BA40, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
    }
    roster->Unknown918 = entry;
    roster->Unknown91C = 0;
    func_00169378(roster, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_001691F0__16cAIUnknown32ECF0iiPC16tAIUnknown37B390iiiiPCii);
#ifdef SKIP_ASM
// As func_00168A18, with the other riders of the race among the conditions.
void cAIUnknown32ECF0::func_001691F0(int slot, int count, const tAIUnknown37B390* rules, int rider, int course,
                                     int mode, int arg, const int* others, int otherCount)
{
    int found[20];
    int best = 0;
    int foundCount = 0;
    Records[slot] = RACERECORD_NONE;
    Views[slot] = RACEVIEW_NONE;
    for (int i = 0; i < count; i++) {
        int score = func_001688F0(rider, course, mode, arg, others, otherCount, &rules[i]);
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

INCLUDE_ASM("_Unknown/tu_00168720", func_00169378__16cAIUnknown32ECF0P16tAIUnknownRosteri);
#ifdef SKIP_ASM
void cAIUnknown32ECF0::func_00169378(tAIUnknownRoster* roster, int variant)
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
            tAIUnknown3CC028* record = &D_003CC028[Records[i]];
            int choice = BXrand() % record->Count;
            int index = record->First + choice;
            if (variant >= 0) {
                index = record->First + variant;
                choice = variant;
            }
            Variants[i] = choice;
            for (int j = 0; j < 6; j++) {
                roster->Modes[i].Parts[j].Unknown0 = static_cast<tRacePerformer>(record->Riders[j]);
                tRaceSequence sequence = static_cast<tRaceSequence>(D_0032F468[index][j]);
                roster->Modes[i].Parts[j].Unknown4 = sequence;
                for (int k = 0; k < 500; k++) {
                    if (D_0037CD70[k].Id == sequence) {
                        roster->Modes[i].Parts[j].Unknown8 = static_cast<tRaceAnimation>(D_0037CD70[k].Animation);
                        for (int n = 0; n < 1; n++) {
                            roster->Modes[i].Parts[j].UnknownC[n] = D_0037CD70[k].Others[n];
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

INCLUDE_ASM("_Unknown/tu_00168720", __13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::tRaceLoadList()
{
    func_00169688();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", _$_13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::~tRaceLoadList()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169688__13tRaceLoadList);
#ifdef SKIP_ASM
void tRaceLoadList::func_00169688()
{
    Modes = 0;
    Mode = RACEMODE_NONE;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169698__13tRaceLoadListP16tAIUnknownRoster);
#ifdef SKIP_ASM
// Takes the parts from the roster and lists the animations they need, each once.
void tRaceLoadList::func_00169698(tAIUnknownRoster* roster)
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

INCLUDE_ASM("_Unknown/tu_00168720", func_00169948__13tRaceLoadListPi);
#ifdef SKIP_ASM
int* tRaceLoadList::func_00169948(int* count)
{
    for (*count = 0; *count < 90; (*count)++) {
        if (Animations[*count] == RACEANIMATION_NONE) {
            break;
        }
    }
    return reinterpret_cast<int*>(Animations);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_001699A0__13tRaceLoadListi);
#ifdef SKIP_ASM
// Lists the animations the mode's parts play, the shortest first.
void tRaceLoadList::func_001699A0(int mode)
{
    int animations[6];
    int lengths[6];
    int count = 0;
    Mode = static_cast<tRaceModeId>(mode);
    for (int i = 0; i < 6; i++) {
        if (Choices[mode][i].Unknown8 >= 0) {
            cBoarder* rider = D_00337C58->Unknown730->func_001814A8(0);
            animations[count] = Choices[mode][i].Unknown8;
            lengths[count] = rider->Unknown46C0.func_0015FB08(Choices[mode][i].Unknown4);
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

INCLUDE_ASM("_Unknown/tu_00168720", func_00169B60__13tRaceLoadListPi);
#ifdef SKIP_ASM
int* tRaceLoadList::func_00169B60(int* count)
{
    for (*count = 0; *count < 6; (*count)++) {
        if (Sounds[*count] == -1) {
            break;
        }
    }
    return Sounds;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169BB8__13tRaceLoadList);
#ifdef SKIP_ASM
const char* tRaceLoadList::func_00169BB8()
{
    return D_0032F380[Modes[Mode].View];
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169BE8__13tRaceLoadListP8cBoarderi);
#ifdef SKIP_ASM
// Descriptive name: puts the rider's sequences back to their starting values. Inlined in retail: written in place,
// func_00169BE8 drops to 92.1%, because the constants and the sequences' address leave their registers.
static inline void resetSequences(cAIUnknown46C0* sequences)
{
    sequences->Unknown014 = 0;
    sequences->Unknown020 = minradian(0.0f);
    sequences->Unknown018 = 1.0f;
}

// Starts the sequence of the mode's part with this animation on the rider.
void tRaceLoadList::func_00169BE8(cBoarder* rider, int animation)
{
    for (int i = 0; i < 6; i++) {
        if (Choices[Mode][i].Unknown0 == animation) {
            if (Choices[Mode][i].Unknown8 >= 0) {
                rider->Unknown46C0.func_0015FBB8(Choices[Mode][i].Unknown4, Choices[Mode][i].Unknown8);
            }
            resetSequences(&rider->Unknown46C0);
            rider->Unknown46C0.func_0015FCF8(Choices[Mode][i].Unknown4, 0, 5);
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", _GLOBAL_$D$D_0032ECF0);

INCLUDE_ASM("_Unknown/tu_00168720", _GLOBAL_$I$D_0032ECF0);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169DF8__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void func_00169DF8(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", __14cUnknown169E38);
#ifdef SKIP_ASM
// 98.8%, see doc/problematic_functions.md
cUnknown169E38::cUnknown169E38()
{
    if (!D_00335258) {
        return;
    }
    D_00335258 = 0;
    D_003CD0E0[0][0].Id = 0;
    D_003CD0E0[0][0].Unknown04 = 0;
    D_003CD0E0[0][0].Unknown08 = 0;
    D_003CD0E0[0][0].Unknown0C = 0;
    D_003CD0E0[0][1].Id = 1;
    D_003CD0E0[0][1].Unknown04 = 0;
    D_003CD0E0[0][1].Unknown08 = 0;
    D_003CD0E0[0][1].Unknown0C = 0;
    D_003CD0E0[0][2].Id = 2;
    D_003CD0E0[0][2].Unknown04 = 0;
    D_003CD0E0[0][2].Unknown08 = 0;
    D_003CD0E0[0][2].Unknown0C = 0;
    D_003CD0E0[0][3].Id = 3;
    D_003CD0E0[0][3].Unknown04 = 0;
    D_003CD0E0[0][3].Unknown08 = 0;
    D_003CD0E0[0][3].Unknown0C = 0;
    D_003CD0E0[0][4].Id = 4;
    D_003CD0E0[0][4].Unknown04 = 0;
    D_003CD0E0[0][4].Unknown08 = 0;
    D_003CD0E0[0][4].Unknown0C = 0;
    D_003CD0E0[0][5].Id = 5;
    D_003CD0E0[0][5].Unknown04 = 0;
    D_003CD0E0[0][5].Unknown08 = 0;
    D_003CD0E0[0][5].Unknown0C = 0;
    D_003CD0E0[0][6].Id = 5;
    D_003CD0E0[0][6].Unknown04 = 0;
    D_003CD0E0[0][6].Unknown08 = 0;
    D_003CD0E0[0][6].Unknown0C = 0;
    D_003CD0E0[1][0].Id = 7;
    D_003CD0E0[1][0].Unknown04 = 1;
    D_003CD0E0[1][0].Unknown08 = 1;
    D_003CD0E0[1][0].Unknown0C = 1;
    D_003CD0E0[1][1].Id = 8;
    D_003CD0E0[1][1].Unknown04 = 1;
    D_003CD0E0[1][1].Unknown08 = 1;
    D_003CD0E0[1][1].Unknown0C = 1;
    D_003CD0E0[1][2].Id = 9;
    D_003CD0E0[1][2].Unknown04 = 1;
    D_003CD0E0[1][2].Unknown08 = 1;
    D_003CD0E0[1][2].Unknown0C = 1;
    D_003CD0E0[1][3].Id = 10;
    D_003CD0E0[1][3].Unknown04 = 1;
    D_003CD0E0[1][3].Unknown08 = 1;
    D_003CD0E0[1][3].Unknown0C = 1;
    D_003CD0E0[1][4].Id = 11;
    D_003CD0E0[1][4].Unknown04 = 1;
    D_003CD0E0[1][4].Unknown08 = 1;
    D_003CD0E0[1][4].Unknown0C = 1;
    D_003CD0E0[1][5].Id = 12;
    D_003CD0E0[1][5].Unknown04 = 1;
    D_003CD0E0[1][5].Unknown08 = 1;
    D_003CD0E0[1][5].Unknown0C = 1;
    D_003CD0E0[1][6].Id = 12;
    D_003CD0E0[1][6].Unknown04 = 1;
    D_003CD0E0[1][6].Unknown08 = 1;
    D_003CD0E0[1][6].Unknown0C = 1;
    D_003CD0E0[2][0].Id = 14;
    D_003CD0E0[2][0].Unknown04 = 2;
    D_003CD0E0[2][0].Unknown08 = 2;
    D_003CD0E0[2][0].Unknown0C = 2;
    D_003CD0E0[2][1].Id = 15;
    D_003CD0E0[2][1].Unknown04 = 2;
    D_003CD0E0[2][1].Unknown08 = 2;
    D_003CD0E0[2][1].Unknown0C = 2;
    D_003CD0E0[2][2].Id = 16;
    D_003CD0E0[2][2].Unknown04 = 2;
    D_003CD0E0[2][2].Unknown08 = 2;
    D_003CD0E0[2][2].Unknown0C = 2;
    D_003CD0E0[2][3].Id = 17;
    D_003CD0E0[2][3].Unknown04 = 2;
    D_003CD0E0[2][3].Unknown08 = 2;
    D_003CD0E0[2][3].Unknown0C = 2;
    D_003CD0E0[2][4].Id = 18;
    D_003CD0E0[2][4].Unknown04 = 2;
    D_003CD0E0[2][4].Unknown08 = 2;
    D_003CD0E0[2][4].Unknown0C = 2;
    D_003CD0E0[2][5].Id = 19;
    D_003CD0E0[2][5].Unknown04 = 2;
    D_003CD0E0[2][5].Unknown08 = 2;
    D_003CD0E0[2][5].Unknown0C = 2;
    D_003CD0E0[2][6].Id = 19;
    D_003CD0E0[2][6].Unknown04 = 2;
    D_003CD0E0[2][6].Unknown08 = 2;
    D_003CD0E0[2][6].Unknown0C = 2;
    D_003CD0E0[3][0].Id = 21;
    D_003CD0E0[3][0].Unknown04 = 3;
    D_003CD0E0[3][0].Unknown08 = 3;
    D_003CD0E0[3][0].Unknown0C = 3;
    D_003CD0E0[3][1].Id = 22;
    D_003CD0E0[3][1].Unknown04 = 3;
    D_003CD0E0[3][1].Unknown08 = 3;
    D_003CD0E0[3][1].Unknown0C = 3;
    D_003CD0E0[3][2].Id = 23;
    D_003CD0E0[3][2].Unknown04 = 3;
    D_003CD0E0[3][2].Unknown08 = 3;
    D_003CD0E0[3][2].Unknown0C = 3;
    D_003CD0E0[3][3].Id = 24;
    D_003CD0E0[3][3].Unknown04 = 3;
    D_003CD0E0[3][3].Unknown08 = 3;
    D_003CD0E0[3][3].Unknown0C = 3;
    D_003CD0E0[3][4].Id = 25;
    D_003CD0E0[3][4].Unknown04 = 3;
    D_003CD0E0[3][4].Unknown08 = 3;
    D_003CD0E0[3][4].Unknown0C = 3;
    D_003CD0E0[3][5].Id = 26;
    D_003CD0E0[3][5].Unknown04 = 3;
    D_003CD0E0[3][5].Unknown08 = 3;
    D_003CD0E0[3][5].Unknown0C = 3;
    D_003CD0E0[3][6].Id = 26;
    D_003CD0E0[3][6].Unknown04 = 3;
    D_003CD0E0[3][6].Unknown08 = 3;
    D_003CD0E0[3][6].Unknown0C = 3;
    D_003CD0E0[4][0].Id = 28;
    D_003CD0E0[4][0].Unknown04 = 4;
    D_003CD0E0[4][0].Unknown08 = 4;
    D_003CD0E0[4][0].Unknown0C = 4;
    D_003CD0E0[4][1].Id = 29;
    D_003CD0E0[4][1].Unknown04 = 4;
    D_003CD0E0[4][1].Unknown08 = 4;
    D_003CD0E0[4][1].Unknown0C = 4;
    D_003CD0E0[4][2].Id = 30;
    D_003CD0E0[4][2].Unknown04 = 4;
    D_003CD0E0[4][2].Unknown08 = 4;
    D_003CD0E0[4][2].Unknown0C = 4;
    D_003CD0E0[4][3].Id = 31;
    D_003CD0E0[4][3].Unknown04 = 4;
    D_003CD0E0[4][3].Unknown08 = 4;
    D_003CD0E0[4][3].Unknown0C = 4;
    D_003CD0E0[4][4].Id = 32;
    D_003CD0E0[4][4].Unknown04 = 4;
    D_003CD0E0[4][4].Unknown08 = 4;
    D_003CD0E0[4][4].Unknown0C = 4;
    D_003CD0E0[4][5].Id = 33;
    D_003CD0E0[4][5].Unknown04 = 4;
    D_003CD0E0[4][5].Unknown08 = 4;
    D_003CD0E0[4][5].Unknown0C = 4;
    D_003CD0E0[4][6].Id = 33;
    D_003CD0E0[4][6].Unknown04 = 4;
    D_003CD0E0[4][6].Unknown08 = 4;
    D_003CD0E0[4][6].Unknown0C = 4;
    D_003CD0E0[5][0].Id = 35;
    D_003CD0E0[5][0].Unknown04 = 5;
    D_003CD0E0[5][0].Unknown08 = 5;
    D_003CD0E0[5][0].Unknown0C = 5;
    D_003CD0E0[5][1].Id = 36;
    D_003CD0E0[5][1].Unknown04 = 5;
    D_003CD0E0[5][1].Unknown08 = 5;
    D_003CD0E0[5][1].Unknown0C = 5;
    D_003CD0E0[5][2].Id = 37;
    D_003CD0E0[5][2].Unknown04 = 5;
    D_003CD0E0[5][2].Unknown08 = 5;
    D_003CD0E0[5][2].Unknown0C = 5;
    D_003CD0E0[5][3].Id = 38;
    D_003CD0E0[5][3].Unknown04 = 5;
    D_003CD0E0[5][3].Unknown08 = 5;
    D_003CD0E0[5][3].Unknown0C = 5;
    D_003CD0E0[5][4].Id = 39;
    D_003CD0E0[5][4].Unknown04 = 5;
    D_003CD0E0[5][4].Unknown08 = 5;
    D_003CD0E0[5][4].Unknown0C = 5;
    D_003CD0E0[5][5].Id = 40;
    D_003CD0E0[5][5].Unknown04 = 5;
    D_003CD0E0[5][5].Unknown08 = 5;
    D_003CD0E0[5][5].Unknown0C = 5;
    D_003CD0E0[5][6].Id = 40;
    D_003CD0E0[5][6].Unknown04 = 5;
    D_003CD0E0[5][6].Unknown08 = 5;
    D_003CD0E0[5][6].Unknown0C = 5;
    D_003CD0E0[6][0].Id = 42;
    D_003CD0E0[6][0].Unknown04 = 6;
    D_003CD0E0[6][0].Unknown08 = 6;
    D_003CD0E0[6][0].Unknown0C = 6;
    D_003CD0E0[6][1].Id = 43;
    D_003CD0E0[6][1].Unknown04 = 6;
    D_003CD0E0[6][1].Unknown08 = 6;
    D_003CD0E0[6][1].Unknown0C = 6;
    D_003CD0E0[6][2].Id = 44;
    D_003CD0E0[6][2].Unknown04 = 6;
    D_003CD0E0[6][2].Unknown08 = 6;
    D_003CD0E0[6][2].Unknown0C = 6;
    D_003CD0E0[6][3].Id = 45;
    D_003CD0E0[6][3].Unknown04 = 6;
    D_003CD0E0[6][3].Unknown08 = 6;
    D_003CD0E0[6][3].Unknown0C = 6;
    D_003CD0E0[6][4].Id = 46;
    D_003CD0E0[6][4].Unknown04 = 6;
    D_003CD0E0[6][4].Unknown08 = 6;
    D_003CD0E0[6][4].Unknown0C = 6;
    D_003CD0E0[6][5].Id = 47;
    D_003CD0E0[6][5].Unknown04 = 6;
    D_003CD0E0[6][5].Unknown08 = 6;
    D_003CD0E0[6][5].Unknown0C = 6;
    D_003CD0E0[6][6].Id = 47;
    D_003CD0E0[6][6].Unknown04 = 6;
    D_003CD0E0[6][6].Unknown08 = 6;
    D_003CD0E0[6][6].Unknown0C = 6;
    D_003CD0E0[7][0].Id = 49;
    D_003CD0E0[7][0].Unknown04 = 7;
    D_003CD0E0[7][0].Unknown08 = 7;
    D_003CD0E0[7][0].Unknown0C = 7;
    D_003CD0E0[7][1].Id = 50;
    D_003CD0E0[7][1].Unknown04 = 7;
    D_003CD0E0[7][1].Unknown08 = 7;
    D_003CD0E0[7][1].Unknown0C = 7;
    D_003CD0E0[7][2].Id = 51;
    D_003CD0E0[7][2].Unknown04 = 7;
    D_003CD0E0[7][2].Unknown08 = 7;
    D_003CD0E0[7][2].Unknown0C = 7;
    D_003CD0E0[7][3].Id = 52;
    D_003CD0E0[7][3].Unknown04 = 7;
    D_003CD0E0[7][3].Unknown08 = 7;
    D_003CD0E0[7][3].Unknown0C = 7;
    D_003CD0E0[7][4].Id = 53;
    D_003CD0E0[7][4].Unknown04 = 7;
    D_003CD0E0[7][4].Unknown08 = 7;
    D_003CD0E0[7][4].Unknown0C = 7;
    D_003CD0E0[7][5].Id = 54;
    D_003CD0E0[7][5].Unknown04 = 7;
    D_003CD0E0[7][5].Unknown08 = 7;
    D_003CD0E0[7][5].Unknown0C = 7;
    D_003CD0E0[7][6].Id = 54;
    D_003CD0E0[7][6].Unknown04 = 7;
    D_003CD0E0[7][6].Unknown08 = 7;
    D_003CD0E0[7][6].Unknown0C = 7;
    D_003CD0E0[8][0].Id = 56;
    D_003CD0E0[8][0].Unknown04 = 8;
    D_003CD0E0[8][0].Unknown08 = 8;
    D_003CD0E0[8][0].Unknown0C = 8;
    D_003CD0E0[8][1].Id = 57;
    D_003CD0E0[8][1].Unknown04 = 8;
    D_003CD0E0[8][1].Unknown08 = 8;
    D_003CD0E0[8][1].Unknown0C = 8;
    D_003CD0E0[8][2].Id = 58;
    D_003CD0E0[8][2].Unknown04 = 8;
    D_003CD0E0[8][2].Unknown08 = 8;
    D_003CD0E0[8][2].Unknown0C = 8;
    D_003CD0E0[8][3].Id = 59;
    D_003CD0E0[8][3].Unknown04 = 8;
    D_003CD0E0[8][3].Unknown08 = 8;
    D_003CD0E0[8][3].Unknown0C = 8;
    D_003CD0E0[8][4].Id = 60;
    D_003CD0E0[8][4].Unknown04 = 8;
    D_003CD0E0[8][4].Unknown08 = 8;
    D_003CD0E0[8][4].Unknown0C = 8;
    D_003CD0E0[8][5].Id = 61;
    D_003CD0E0[8][5].Unknown04 = 8;
    D_003CD0E0[8][5].Unknown08 = 8;
    D_003CD0E0[8][5].Unknown0C = 8;
    D_003CD0E0[8][6].Id = 61;
    D_003CD0E0[8][6].Unknown04 = 8;
    D_003CD0E0[8][6].Unknown08 = 8;
    D_003CD0E0[8][6].Unknown0C = 8;
    D_003CD0E0[9][0].Id = 63;
    D_003CD0E0[9][0].Unknown04 = 9;
    D_003CD0E0[9][0].Unknown08 = 9;
    D_003CD0E0[9][0].Unknown0C = 9;
    D_003CD0E0[9][1].Id = 64;
    D_003CD0E0[9][1].Unknown04 = 9;
    D_003CD0E0[9][1].Unknown08 = 9;
    D_003CD0E0[9][1].Unknown0C = 9;
    D_003CD0E0[9][2].Id = 65;
    D_003CD0E0[9][2].Unknown04 = 9;
    D_003CD0E0[9][2].Unknown08 = 9;
    D_003CD0E0[9][2].Unknown0C = 9;
    D_003CD0E0[9][3].Id = 66;
    D_003CD0E0[9][3].Unknown04 = 9;
    D_003CD0E0[9][3].Unknown08 = 9;
    D_003CD0E0[9][3].Unknown0C = 9;
    D_003CD0E0[9][4].Id = 67;
    D_003CD0E0[9][4].Unknown04 = 9;
    D_003CD0E0[9][4].Unknown08 = 9;
    D_003CD0E0[9][4].Unknown0C = 9;
    D_003CD0E0[9][5].Id = 68;
    D_003CD0E0[9][5].Unknown04 = 9;
    D_003CD0E0[9][5].Unknown08 = 9;
    D_003CD0E0[9][5].Unknown0C = 9;
    D_003CD0E0[9][6].Id = 68;
    D_003CD0E0[9][6].Unknown04 = 9;
    D_003CD0E0[9][6].Unknown08 = 9;
    D_003CD0E0[9][6].Unknown0C = 9;
    D_003CD0E0[10][0].Id = 70;
    D_003CD0E0[10][0].Unknown04 = 10;
    D_003CD0E0[10][0].Unknown08 = 10;
    D_003CD0E0[10][0].Unknown0C = 10;
    D_003CD0E0[10][1].Id = 71;
    D_003CD0E0[10][1].Unknown04 = 10;
    D_003CD0E0[10][1].Unknown08 = 10;
    D_003CD0E0[10][1].Unknown0C = 10;
    D_003CD0E0[10][2].Id = 72;
    D_003CD0E0[10][2].Unknown04 = 10;
    D_003CD0E0[10][2].Unknown08 = 10;
    D_003CD0E0[10][2].Unknown0C = 10;
    D_003CD0E0[10][3].Id = 73;
    D_003CD0E0[10][3].Unknown04 = 10;
    D_003CD0E0[10][3].Unknown08 = 10;
    D_003CD0E0[10][3].Unknown0C = 10;
    D_003CD0E0[10][4].Id = 74;
    D_003CD0E0[10][4].Unknown04 = 10;
    D_003CD0E0[10][4].Unknown08 = 10;
    D_003CD0E0[10][4].Unknown0C = 10;
    D_003CD0E0[10][5].Id = 75;
    D_003CD0E0[10][5].Unknown04 = 10;
    D_003CD0E0[10][5].Unknown08 = 10;
    D_003CD0E0[10][5].Unknown0C = 10;
    D_003CD0E0[10][6].Id = 75;
    D_003CD0E0[10][6].Unknown04 = 10;
    D_003CD0E0[10][6].Unknown08 = 10;
    D_003CD0E0[10][6].Unknown0C = 10;
    D_003CD0E0[11][0].Id = 77;
    D_003CD0E0[11][0].Unknown04 = 11;
    D_003CD0E0[11][0].Unknown08 = 11;
    D_003CD0E0[11][0].Unknown0C = 11;
    D_003CD0E0[11][1].Id = 78;
    D_003CD0E0[11][1].Unknown04 = 11;
    D_003CD0E0[11][1].Unknown08 = 11;
    D_003CD0E0[11][1].Unknown0C = 11;
    D_003CD0E0[11][2].Id = 79;
    D_003CD0E0[11][2].Unknown04 = 11;
    D_003CD0E0[11][2].Unknown08 = 11;
    D_003CD0E0[11][2].Unknown0C = 11;
    D_003CD0E0[11][3].Id = 80;
    D_003CD0E0[11][3].Unknown04 = 11;
    D_003CD0E0[11][3].Unknown08 = 11;
    D_003CD0E0[11][3].Unknown0C = 11;
    D_003CD0E0[11][4].Id = 81;
    D_003CD0E0[11][4].Unknown04 = 11;
    D_003CD0E0[11][4].Unknown08 = 11;
    D_003CD0E0[11][4].Unknown0C = 11;
    D_003CD0E0[11][5].Id = 82;
    D_003CD0E0[11][5].Unknown04 = 11;
    D_003CD0E0[11][5].Unknown08 = 11;
    D_003CD0E0[11][5].Unknown0C = 11;
    D_003CD0E0[11][6].Id = 82;
    D_003CD0E0[11][6].Unknown04 = 11;
    D_003CD0E0[11][6].Unknown08 = 11;
    D_003CD0E0[11][6].Unknown0C = 11;
    D_003CD620[0][0] = 0;
    D_003CD620[0][1] = 1;
    D_003CD620[0][2] = 2;
    D_003CD620[0][3] = 3;
    D_003CD620[0][4] = 4;
    D_003CD620[0][5] = 5;
    D_003CD620[0][6] = 6;
    D_003CD620[0][7] = 7;
    D_003CD620[0][8] = 8;
    D_003CD620[0][9] = 9;
    D_003CD620[0][10] = 10;
    D_003CD620[0][11] = 11;
    D_003CD620[1][0] = 12;
    D_003CD620[1][1] = 13;
    D_003CD620[1][2] = 14;
    D_003CD620[1][3] = 15;
    D_003CD620[1][4] = 16;
    D_003CD620[1][5] = 17;
    D_003CD620[1][6] = 18;
    D_003CD620[1][7] = 19;
    D_003CD620[1][8] = 20;
    D_003CD620[1][9] = 21;
    D_003CD620[1][10] = 22;
    D_003CD620[1][11] = 23;
    D_003CD620[2][0] = 24;
    D_003CD620[2][1] = 25;
    D_003CD620[2][2] = 26;
    D_003CD620[2][3] = 27;
    D_003CD620[2][4] = 28;
    D_003CD620[2][5] = 29;
    D_003CD620[2][6] = 30;
    D_003CD620[2][7] = 31;
    D_003CD620[2][8] = 32;
    D_003CD620[2][9] = 33;
    D_003CD620[2][10] = 34;
    D_003CD620[2][11] = 35;
    D_003CD620[3][0] = 36;
    D_003CD620[3][1] = 37;
    D_003CD620[3][2] = 38;
    D_003CD620[3][3] = 39;
    D_003CD620[3][4] = 40;
    D_003CD620[3][5] = 41;
    D_003CD620[3][6] = 42;
    D_003CD620[3][7] = 43;
    D_003CD620[3][8] = 44;
    D_003CD620[3][9] = 45;
    D_003CD620[3][10] = 46;
    D_003CD620[3][11] = 47;
    D_003CD620[4][0] = 48;
    D_003CD620[4][1] = 49;
    D_003CD620[4][2] = 50;
    D_003CD620[4][3] = 51;
    D_003CD620[4][4] = 52;
    D_003CD620[4][5] = 53;
    D_003CD620[4][6] = 54;
    D_003CD620[4][7] = 55;
    D_003CD620[4][8] = 56;
    D_003CD620[4][9] = 57;
    D_003CD620[4][10] = 58;
    D_003CD620[4][11] = 59;
    D_003CD620[5][0] = 60;
    D_003CD620[5][1] = 61;
    D_003CD620[5][2] = 62;
    D_003CD620[5][3] = 63;
    D_003CD620[5][4] = 64;
    D_003CD620[5][5] = 65;
    D_003CD620[5][6] = 66;
    D_003CD620[5][7] = 67;
    D_003CD620[5][8] = 68;
    D_003CD620[5][9] = 69;
    D_003CD620[5][10] = 70;
    D_003CD620[5][11] = 71;
    D_003CD620[6][0] = 72;
    D_003CD620[6][1] = 73;
    D_003CD620[6][2] = 74;
    D_003CD620[6][3] = 75;
    D_003CD620[6][4] = 76;
    D_003CD620[6][5] = 77;
    D_003CD620[6][6] = 78;
    D_003CD620[6][7] = 79;
    D_003CD620[6][8] = 80;
    D_003CD620[6][9] = 81;
    D_003CD620[6][10] = 82;
    D_003CD620[6][11] = 83;
    D_003CD620[7][0] = 84;
    D_003CD620[7][1] = 85;
    D_003CD620[7][2] = 86;
    D_003CD620[7][3] = 87;
    D_003CD620[7][4] = 88;
    D_003CD620[7][5] = 89;
    D_003CD620[7][6] = 90;
    D_003CD620[7][7] = 91;
    D_003CD620[7][8] = 92;
    D_003CD620[7][9] = 93;
    D_003CD620[7][10] = 94;
    D_003CD620[7][11] = 95;
    D_003CD620[8][0] = 96;
    D_003CD620[8][1] = 97;
    D_003CD620[8][2] = 98;
    D_003CD620[8][3] = 99;
    D_003CD620[8][4] = 100;
    D_003CD620[8][5] = 101;
    D_003CD620[8][6] = 102;
    D_003CD620[8][7] = 103;
    D_003CD620[8][8] = 104;
    D_003CD620[8][9] = 105;
    D_003CD620[8][10] = 106;
    D_003CD620[8][11] = 107;
    D_003CD620[9][0] = 108;
    D_003CD620[9][1] = 109;
    D_003CD620[9][2] = 110;
    D_003CD620[9][3] = 111;
    D_003CD620[9][4] = 112;
    D_003CD620[9][5] = 113;
    D_003CD620[9][6] = 114;
    D_003CD620[9][7] = 115;
    D_003CD620[9][8] = 116;
    D_003CD620[9][9] = 117;
    D_003CD620[9][10] = 118;
    D_003CD620[9][11] = 119;
    D_003CD620[10][0] = 120;
    D_003CD620[10][1] = 121;
    D_003CD620[10][2] = 122;
    D_003CD620[10][3] = 123;
    D_003CD620[10][4] = 124;
    D_003CD620[10][5] = 125;
    D_003CD620[10][6] = 126;
    D_003CD620[10][7] = 127;
    D_003CD620[10][8] = 128;
    D_003CD620[10][9] = 129;
    D_003CD620[10][10] = 130;
    D_003CD620[10][11] = 131;
    D_003CD620[11][0] = 132;
    D_003CD620[11][1] = 133;
    D_003CD620[11][2] = 134;
    D_003CD620[11][3] = 135;
    D_003CD620[11][4] = 136;
    D_003CD620[11][5] = 137;
    D_003CD620[11][6] = 138;
    D_003CD620[11][7] = 139;
    D_003CD620[11][8] = 140;
    D_003CD620[11][9] = 141;
    D_003CD620[11][10] = 142;
    D_003CD620[11][11] = 143;
    for (int i = 0; i < 1; i++) {
        D_003352B8[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", _$_14cUnknown169E38);
#ifdef SKIP_ASM
cUnknown169E38::~cUnknown169E38()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016A998__15tAIUnknownTablei);
#ifdef SKIP_ASM
// Flips the flag at index and clears the others.
void tAIUnknownTable::func_0016A998(int index)
{
    D_003352B8[index] ^= 1;
    for (int i = 0; i < 1; i++) {
        if (i != index) {
            D_003352B8[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016A9D8__14cUnknown169E38P19tAIUnknownTableSlotP15tAIUnknownEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a player.
void cUnknown169E38::func_0016A9D8(tAIUnknownTableSlot* slot, tAIUnknownEntry* entry)
{
    tAIUnknownSlotInfo* info = slot->Unknown14;
    const tAIUnknown331EA8* record = &riderRecord(info->Unknown00);
    const tBoardInfo* board = &riderBoard(info->Unknown00, info->Unknown10);
    tAIUnknownSlotExtra* extra = slot->Unknown18;
    bool raised = false;

    libc__strcpy_newlib_(entry->Name, slot->Name);
    entry->Unknown38 = record->Unknown00;
    entry->Unknown3C = record->Unknown00;
    entry->Unknown1E = record->Unknown20;
    entry->Unknown5C = static_cast<tEntryValue>(record->Unknown2C);
    entry->Unknown60 = record->Unknown24;
    entry->Unknown64 = record->Unknown34;
    entry->Unknown40 = static_cast<tEntryValue>(info->Unknown04);
    entry->Unknown65 = slot->Id;
    entry->Unknown6C = slot->Unknown04;
    entry->Slot = D_0032B390.func_00166550(slot->Id);
    entry->Unknown44 = board->Unknown08;
    entry->Unknown67 = entry->Unknown66 = -1;
    if (D_0032B390.Roster.Unknown320 == 6) {
        entry->Unknown78 = 0;
        entry->Unknown7C = 0;
    } else {
        entry->Unknown78 = D_003352A4;
        entry->Unknown7C = D_003352A8;
    }
    entry->Unknown70 = 0.0f;
    entry->Unknown80 = static_cast<tEntryValue>(2);
    entry->Unknown74 = D_0032B390.func_00164840(slot->Id);
    entry->Unknown4C = func_0016B1F8(record->Unknown00, info->Unknown0C);
    entry->Unknown50 = func_0016B220(record->Unknown00, info->Unknown0C);
    entry->Unknown54 = func_0016B248(record->Unknown00, info->Unknown0C);
    entry->Unknown58 = func_0016B270(record->Unknown00, info->Unknown0C);
    entry->Unknown48 = func_0016B1D0(record->Unknown00, info->Unknown10);
    if (D_003352B8[0]) {
        entry->Unknown80 = static_cast<tEntryValue>(0);
        entry->Unknown50 = static_cast<tEntryValue>(12);
        entry->Unknown54 = static_cast<tEntryValue>(12);
        entry->Unknown4C = static_cast<tEntryValue>(0x54);
        entry->Unknown58 = static_cast<tEntryValue>(12);
        entry->Unknown48 = static_cast<tEntryValue>(0x91);
        if (D_0032B390.Roster.Unknown320 != 6) {
            entry->Unknown3C = static_cast<tRiderId>(1);
            entry->Unknown60 = 0.8f;
        }
    }
    if (entry->Unknown80 != 2) {
        raised = true;
        entry->Unknown64 = 12;
    }
    if (D_003352B0 && entry->Unknown38 == 7) {
        entry->Unknown4C = static_cast<tEntryValue>(0x55);
        entry->Unknown48 = static_cast<tEntryValue>(0x90);
        raised = true;
    }

    // The sixteen values: the rider's own, raised by the player's stats and the board.
    unsigned char stats[4];
    MEM_copy(entry->Unknown0E, record->Unknown0C, 16);
    func_0016B298(stats, record->Unknown0C);
    for (int i = 0; i < 4; i++) {
        float bonus = board->Bonuses[i] * 0.2f;
        float amount;
        if (stats[i] == 100) {
            amount = 0.0f;
        } else {
            amount = static_cast<float>(extra->ScaledStats[i] - stats[i]) / static_cast<float>(100 - stats[i]);
        }
        for (int j = 0; j < D_00335260[i].Count; j++) {
            int index = D_00335260[i].Indices[j];
            float value = record->Unknown0C[index];
            if ((D_003352AC || raised) && D_0032B390.getRoster()->Unknown320 != 6) {
                entry->Unknown0E[index] = record->StatScale[i];
            } else {
                entry->Unknown0E[index] = EA::Math::floatToInt(bonus + (value + amount * (100.0f - value)) * 0.8f);
            }
        }
    }
    for (int k = 0; k < 16; k++) {
        entry->Unknown0E[k] = EA::Math::floatToInt(entry->Unknown0E[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016AE68__14cUnknown169E38P16tAIUnknown331EA8P10tSlotValueP15tAIUnknownEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a rider of the computer, with a random outfit and board.
void cUnknown169E38::func_0016AE68(tAIUnknown331EA8* record, tSlotValue* value, tAIUnknownEntry* entry)
{
    libc__strcpy_newlib_(entry->Name, record->Unknown04);
    int outfit = BXrand() % 5;
    int board = BXrand() % 12;
    entry->Unknown38 = record->Unknown00;
    entry->Unknown3C = record->Unknown00;
    entry->Unknown1E = record->Unknown20;
    entry->Unknown60 = record->Unknown24;
    entry->Unknown40 = static_cast<tEntryValue>(record->Unknown28);
    entry->Unknown5C = static_cast<tEntryValue>(record->Unknown2C);
    entry->Unknown44 = riderBoard(entry->Unknown38, board).Unknown08;
    entry->Unknown64 = record->Unknown34;
    entry->Unknown65 = -1;
    entry->Unknown66 = -1;
    entry->Unknown67 = -1;
    entry->Unknown70 = 0.0f;
    entry->Unknown74 = 0;
    entry->Unknown78 = 0;
    entry->Unknown7C = 0;
    entry->Unknown6C = -1;
    entry->Slot = -1;
    entry->Unknown80 = static_cast<tEntryValue>(2);
    entry->Unknown4C = func_0016B1F8(record->Unknown00, outfit);
    entry->Unknown50 = func_0016B220(record->Unknown00, outfit);
    entry->Unknown54 = func_0016B248(record->Unknown00, outfit);
    entry->Unknown58 = func_0016B270(record->Unknown00, outfit);
    entry->Unknown48 = func_0016B1D0(record->Unknown00, board);
    MEM_copy(entry->Unknown0E, record->Unknown0C, 16);
    if (value) {
        unsigned char stats[4];
        func_0016B298(stats, record->Unknown0C);
        float bonus = 0.0f;
        for (int i = 0; i < 4; i++) {
            float amount;
            if (stats[i] == 100) {
                amount = 0.0f;
            } else {
                amount = value->Unknown00 * 0.25f / static_cast<float>(100 - stats[i]);
            }
            if (amount > 1.0f) {
                amount = 1.0f;
            }
            for (int j = 0; j < D_00335260[i].Count; j++) {
                int index = D_00335260[i].Indices[j];
                float start = record->Unknown0C[index];
                if (D_003352AC) {
                    entry->Unknown0E[index] = record->StatScale[i];
                } else {
                    entry->Unknown0E[index] = EA::Math::floatToInt(bonus + start + amount * (100.0f - start));
                }
            }
        }
    }
    for (int k = 0; k < 16; k++) {
        entry->Unknown0E[k] = EA::Math::floatToInt(entry->Unknown0E[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B1D0__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B1D0(int rider, int index)
{
    return static_cast<tEntryValue>(D_003CD620[rider][index]);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B1F8__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B1F8(int rider, int index)
{
    return static_cast<tEntryValue>(D_003CD0E0[rider][index].Id);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B220__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B220(int rider, int index)
{
    return static_cast<tEntryValue>(D_003CD0E0[rider][index].Unknown08);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B248__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B248(int rider, int index)
{
    return static_cast<tEntryValue>(D_003CD0E0[rider][index].Unknown04);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B270__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B270(int rider, int index)
{
    return static_cast<tEntryValue>(D_003CD0E0[rider][index].Unknown0C);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B298__14cUnknown169E38PUcPCUc);
#ifdef SKIP_ASM
void cUnknown169E38::func_0016B298(unsigned char* out, const unsigned char* values)
{
    for (int i = 0; i < 4; i++) {
        int count = D_00335260[i].Count;
        int sum = 0;
        for (int j = 0; j < count; j++) {
            sum += values[D_00335260[i].Indices[j]];
        }
        out[i] = sum / count;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B330__15tAIUnknownTablei);
#ifdef SKIP_ASM
// Four texts of a course (unnamed), from the text table.
const unsigned short* tAIUnknownTable::func_0016B330(int course)
{
    switch (course) {
    case 0:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEF);
    case 1:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x20C);
    case 2:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x2B);
    case 3:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x141);
    case 4:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x13B);
    case 5:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xD);
    case 6:
    case 9:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1F1);
    case 8:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x224);
    case 7:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x241);
    case 11:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xC96);
    case 10:
    default:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x117);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B3F8__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_0016B3F8(int course)
{
    switch (course) {
    case 0:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xF2);
    case 1:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x20F);
    case 2:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x2E);
    case 3:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x144);
    case 4:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x13E);
    case 5:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x10);
    case 6:
    case 9:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1F4);
    case 8:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x227);
    case 7:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x244);
    case 11:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xC98);
    case 10:
    default:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x119);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B4C0__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_0016B4C0(int course)
{
    switch (course) {
    case 0:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xF3);
    case 1:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x210);
    case 2:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x2F);
    case 3:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x145);
    case 4:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x13F);
    case 5:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x11);
    case 6:
    case 9:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1F5);
    case 8:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x228);
    case 7:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x245);
    case 11:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xC97);
    case 10:
    default:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x11A);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B588__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_0016B588(int course)
{
    switch (course) {
    case 0:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xF1);
    case 1:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x20E);
    case 2:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x2D);
    case 3:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x143);
    case 4:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x13D);
    case 5:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xF);
    case 6:
    case 9:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1F3);
    case 8:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x226);
    case 7:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x243);
    case 11:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xC94);
    case 10:
    default:
        return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x118);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B650__15tAIUnknownTablei);
#ifdef SKIP_ASM
// Three text ids and two factors of a course (unnamed).
int tAIUnknownTable::func_0016B650(int course)
{
    switch (course) {
    case 0:
        return 0xE1D;
    case 1:
        return 0xE68;
    case 2:
        return 0xDF8;
    case 3:
        return 0xE3E;
    case 4:
        return 0xE3D;
    case 5:
        return 0xDF5;
    case 6:
    case 9:
        return 0xE65;
    case 8:
        return 0xE69;
    case 7:
        return 0xE6C;
    case 11:
        return 0xE6D;
    case 10:
        return 0xE1A;
    }
    return 0xE1D;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B6D8__15tAIUnknownTablei);
#ifdef SKIP_ASM
float tAIUnknownTable::func_0016B6D8(int course)
{
    switch (course) {
    case 0:
        return 0.092f;
    case 1:
    case 8:
        return 0.92f;
    case 2:
        return 0.47f;
    case 3:
        return 0.12f;
    case 4:
        return 0.22f;
    case 5:
        return 0.035f;
    case 6:
    case 9:
        return 0.46f;
    case 7:
    case 11:
        return 0.08f;
    case 10:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B7B0__15tAIUnknownTablei);
#ifdef SKIP_ASM
float tAIUnknownTable::func_0016B7B0(int course)
{
    switch (course) {
    case 0:
        return 0.25f;
    case 1:
    case 3:
    case 8:
        return 0.38f;
    case 2:
    case 6:
    case 9:
        return 0.29f;
    case 4:
        return 0.34f;
    case 5:
        return 0.37f;
    case 7:
    case 11:
        return 0.2f;
    case 10:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B860__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B860(int course)
{
    switch (course) {
    case 0:
        return 0xF0;
    case 1:
        return 0x20D;
    case 2:
        return 0x2C;
    case 3:
        return 0x142;
    case 4:
        return 0x13C;
    case 5:
        return 0xE;
    case 6:
    case 9:
        return 0x1F2;
    case 8:
        return 0x225;
    case 7:
        return 0x242;
    case 11:
        return 0xD30;
    }
    return 0x242;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B8E0__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B8E0(int course)
{
    switch (course) {
    case 0:
        return 0xCCD;
    case 1:
        return 0xCCE;
    case 2:
        return 0xCCF;
    case 3:
        return 0xCD0;
    case 4:
        return 0xCD1;
    case 5:
        return 0xCD2;
    case 6:
    case 9:
        return 0xCD3;
    case 8:
        return 0xCD4;
    case 7:
        return 0xCD6;
    case 11:
        return 0xCD5;
    }
    return 0x240;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B960__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void func_0016B960(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
