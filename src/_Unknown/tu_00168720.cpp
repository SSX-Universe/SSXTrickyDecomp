#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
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

// Where the variants of a record are in D_0032F468, and the riders of its parts (unnamed). Size 0xA.
struct tAIUnknown3CC028 {
    /* 0x0 */ signed char Riders[6];
    /* 0x6 */ short First;
    /* 0x8 */ short Count;
};
extern tAIUnknown3CC028 D_003CC028[];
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
extern int D_003352B8[1];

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
            Others[i] = rule->Others[i];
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
        Records[slot] = rule->Record;
        Views[slot] = rule->View;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00168B80);

INCLUDE_ASM("_Unknown/tu_00168720", func_00168B88__16cAIUnknown32ECF0P16tAIUnknownRoster);
#ifdef SKIP_ASM
// 95.7%, see doc/problematic_functions.md
void cAIUnknown32ECF0::func_00168B88(tAIUnknownRoster* roster)
{
    int riders = roster->Count;
    bool present = true;
    for (int i = 0; i < 5 && present; i++) {
        if (Others[i] != 12) {
            present = false;
            for (int j = 0; j < riders && !present; j++) {
                present = roster->Entries[j].Unknown38 == Others[i];
            }
        }
    }
    int others[5];
    for (int i = 0; i < 5; i++) {
        others[i] = 12;
    }
    int entry = -1;
    int special = -1;
    int otherCount = 0;
    int same = 0;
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
        if (roster->Entries[i].Unknown38 == Rider) {
            same++;
        }
        if (roster->Entries[i].Unknown65 >= 0) {
            players++;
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
        roster->Unknown918 = entry;
    } else {
        for (int i = 0; i < 15; i++) {
            Records[i] = 0x1AD;
            Views[i] = 0x39;
        }
        func_001691F0(0, 9, D_0037B390, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
        func_001691F0(1, 133, D_0037B400, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
        func_001691F0(2, 159, D_0037BA40, 12, roster->Unknown31C, roster->Unknown320, arg, others,
                      roster->Count - 1);
        roster->Unknown918 = entry;
    }
    roster->Unknown91C = 0;
    func_00169378(roster, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_001691F0__16cAIUnknown32ECF0iiPC16tAIUnknown37B390iiiiPCii);
#ifdef SKIP_ASM
// 83.1%, see doc/problematic_functions.md
// As func_00168A18, with the other riders of the race among the conditions.
void cAIUnknown32ECF0::func_001691F0(int slot, int count, const tAIUnknown37B390* rules, int rider, int course,
                                     int mode, int arg, const int* others, int otherCount)
{
    int found[20];
    int best = 0;
    int foundCount = 0;
    Records[slot] = 0x1AD;
    Views[slot] = 0x39;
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
        Records[slot] = rule->Record;
        Views[slot] = rule->View;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169378__16cAIUnknown32ECF0P16tAIUnknownRosteri);
#ifdef SKIP_ASM
// 93.2%, see doc/problematic_functions.md
void cAIUnknown32ECF0::func_00169378(tAIUnknownRoster* roster, int variant)
{
    for (int i = 0; i < 15; i++) {
        int id = Records[i];
        roster->Modes[i].View = Views[i];
        if (id == 0x1AD) {
            for (int j = 0; j < 6; j++) {
                roster->Modes[i].Parts[j].Unknown0 = 13;
                roster->Modes[i].Parts[j].Unknown4 = 0x300;
                roster->Modes[i].Parts[j].Unknown8 = 0x1BF;
                for (int k = 0; k < 1; k++) {
                    roster->Modes[i].Parts[j].UnknownC[k] = -1;
                }
            }
        } else {
            tAIUnknown3CC028* record = &D_003CC028[id];
            int choice = BXrand() % record->Count;
            int index = record->First + choice;
            if (variant >= 0) {
                index = record->First + variant;
                choice = variant;
            }
            Variants[i] = choice;
            for (int j = 0; j < 6; j++) {
                roster->Modes[i].Parts[j].Unknown0 = record->Riders[j];
                int unknown4 = D_0032F468[index][j];
                roster->Modes[i].Parts[j].Unknown4 = unknown4;
                for (int k = 0; k < 500; k++) {
                    if (D_0037CD70[k].Id == unknown4) {
                        roster->Modes[i].Parts[j].Unknown8 = D_0037CD70[k].Animation;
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
    Mode = 16;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169698__13tRaceLoadListP16tAIUnknownRoster);
#ifdef SKIP_ASM
// 77.1%, see doc/problematic_functions.md
// Takes the parts from the roster and lists the animations they need, each once.
void tRaceLoadList::func_00169698(tAIUnknownRoster* roster)
{
    int i;
    int j;
    for (i = 0; i < 15; i++) {
        for (j = 0; j < 6; j++) {
            Choices[i][j].Unknown0 = roster->Modes[i].Parts[j].Unknown0;
            Choices[i][j].Unknown4 = roster->Modes[i].Parts[j].Unknown4;
            int count = 0;
            while (count < 1 && roster->Modes[i].Parts[j].UnknownC[count] >= 0) {
                count++;
            }
            if (count == 0) {
                Choices[i][j].Unknown8 = -1;
            } else {
                Choices[i][j].Unknown8 = roster->Modes[i].Parts[j].UnknownC[BXrand() % count];
            }
        }
    }
    int count = 0;
    for (i = 0; i < 15; i++) {
        for (j = 0; j < 6; j++) {
            int animation = roster->Modes[i].Parts[j].Unknown8;
            if (animation != 0x1BF) {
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
        Animations[count] = 0x1BF;
    }
    Modes = roster->Modes;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169948__13tRaceLoadListPi);
#ifdef SKIP_ASM
// 82.7%, see doc/problematic_functions.md
int* tRaceLoadList::func_00169948(int* count)
{
    for (*count = 0; *count < 90; (*count)++) {
        if (Animations[*count] == 0x1BF) {
            break;
        }
    }
    return Animations;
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
    Mode = mode;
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
// 68.5%, see doc/problematic_functions.md
// Starts the sequence of the mode's part with this animation on the rider.
void tRaceLoadList::func_00169BE8(cBoarder* rider, int animation)
{
    for (int i = 0; i < 6; i++) {
        if (Choices[Mode][i].Unknown0 == animation) {
            if (Choices[Mode][i].Unknown8 >= 0) {
                rider->Unknown46C0.func_0015FBB8(Choices[Mode][i].Unknown4, Choices[Mode][i].Unknown8);
            }
            rider->Unknown46C0.Unknown014 = 0;
            rider->Unknown46C0.Unknown018 = 1.0f;
            rider->Unknown46C0.Unknown020 = minradian(0.0f);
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

INCLUDE_ASM("_Unknown/tu_00168720", func_00169E38);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016A978);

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

INCLUDE_ASM("_Unknown/tu_00168720", func_0016A9D8__15tAIUnknownTableP19tAIUnknownTableSlotP15tAIUnknownEntry);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016AE68__15tAIUnknownTableP16tAIUnknown331EA8iP15tAIUnknownEntry);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B1D0__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B1D0(int rider, int index)
{
    return D_003CD620[rider][index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B1F8__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B1F8(int rider, int index)
{
    return D_003CD0E0[rider][index].Id;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B220__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B220(int rider, int index)
{
    return D_003CD0E0[rider][index].Unknown08;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B248__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B248(int rider, int index)
{
    return D_003CD0E0[rider][index].Unknown04;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B270__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B270(int rider, int index)
{
    return D_003CD0E0[rider][index].Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B298__15tAIUnknownTablePUcPCUc);
#ifdef SKIP_ASM
// 99.2%, see doc/problematic_functions.md
void tAIUnknownTable::func_0016B298(unsigned char* out, const unsigned char* values)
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
