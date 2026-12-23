#include "common.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "main/loadmodules.h"

#ifdef SKIP_ASM
#include "_Unknown/tu_00167208.h"
#include "render/ps2graphicsman.h"
#include "ui/overlaycolours.h"

// The eight courses in the order they are opened, with three numbers each (descriptive name).
struct tCourseOrder {
    /* 0x0 */ int Course;
    /* 0x4 */ int Values[3];
};
extern tCourseOrder D_003352F0[8];
extern tCourseOrder D_00335370[8]; // the same for the other kind of race: the values are its scores

// How the player's rivals are chosen between races: one per rider (descriptive name).
enum tRivalState { RIVAL_NO, RIVAL_TAKEN, RIVAL_FREE }; // descriptive
struct tRivalChoice {
    /* 0x0 */ tRivalState Unknown0[3]; // per race of the three
    /* 0xC */ tRivalState UnknownC;
};
extern tRivalChoice D_00335658[12];

extern const int D_0037EE40[4]; // the points for each medal, and none
extern int D_003352C0[12];
extern bool D_003353F0; // whether the prize of number 6 was given
extern bool D_003353F4; // the same for 7
extern int D_0032E5E8;

int* func_0016BA18(int course, int* index); // the place of a course in D_003352F0
int* func_0016BA60(int course, int* index); // the same in D_00335370
int func_0016BAA8(int score, int course);
int func_0016BB58(int place);

// Descriptive name: adds a prize to the list. A macro: as an inline function it gives other code where the arguments are
// constants.
#define ADD_PRIZE(slot, kind, index)                  \
    D_00335400[D_003353F8].Unknown00 = (slot);        \
    D_00335400[D_003353F8].Unknown04 = (kind);        \
    D_00335400[D_003353F8].Unknown08 = (index);       \
    D_003353F8++
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016BCB0__14tAIUnknown320C);
#ifdef SKIP_ASM
// Descriptive name: gives the prizes and notes whether there were any. An inline: retail's two calls of func_0016C420 end
// in one shared tail, which our compiler only makes if both have the test after them.
inline void tAIUnknown320C::givePrizes(int before, int after, int medal)
{
    func_0016C420(before, after, medal);
    if (D_003353F8) {
        D_0032E5E8 = 1;
    }
}

void tAIUnknown320C::func_0016BCB0()
{
    D_003353F4 = false;
    D_003353F0 = false;
    D_003353F8 = 0;
    if ((Roster->Unknown320 != 4 && Roster->Unknown320 != 5) || (Roster->Unknown320 == 4 && Unknown14 != RIVAL_RACE_LAST)) {
        givePrizes(0, 0, 3);
    } else {
        int old;
        int medal = 3;
        if (Roster->Unknown320 == 5) {
            old = Slot->Unknown18->Unknown24[Roster->Unknown31C].A;
            medal = func_0016BAA8(Results->Unknown30[0].Unknown7C, Roster->Unknown31C);
        } else {
            old = Slot->Unknown18->Unknown24[Roster->Unknown31C].B;
            for (int i = 0; i < Roster->Count; i++) {
                if (Roster->Entries[Results->Unknown00[i]].Unknown65 >= 0) {
                    medal = func_0016BB58(i);
                    break;
                }
            }
        }
        int gain = D_0037EE40[medal] - D_0037EE40[old];
        int before = Slot->Unknown18->Unknown04 + Slot->Unknown18->Unknown08;
        if (medal < old) {
            if (Roster->Unknown320 == 5) {
                int course = Roster->Unknown31C;
                Slot->Unknown18->Unknown08 += gain;
                Slot->Unknown18->Unknown24[course].A = medal;
            } else {
                int course = Roster->Unknown31C;
                Slot->Unknown18->Unknown04 += gain;
                Slot->Unknown18->Unknown24[course].B = medal;
            }
            Slot->Unknown18->ScaledPoints += gain;
            func_0016D1F8(gain);
            int most = 0;
            for (int i = 0; i < 4; i++) {
                most += D_00331EA8[Slot->Unknown14->Unknown00].StatScale[i] - Slot->Unknown18->ScaledStats[i];
            }
            if (most < Slot->Unknown18->ScaledPoints) {
                Slot->Unknown18->ScaledPoints = most;
            } else {
                bool all = true;
                for (int i = 0; i < 8; i++) {
                    if (Slot->Unknown18->Unknown24[D_003352F0[i].Course].B != 0) {
                        all = false;
                        break;
                    }
                }
                if (all) {
                    for (int i = 0; i < 8; i++) {
                        if (Slot->Unknown18->Unknown24[D_00335370[i].Course].A != 0) {
                            all = false;
                            break;
                        }
                    }
                    if (all) {
                        Slot->Unknown18->ScaledPoints = most;
                    }
                }
            }
        }
        givePrizes(before, Slot->Unknown18->Unknown04 + Slot->Unknown18->Unknown08, medal);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C008__14tAIUnknown320CiP15tAIUnknownEntryP19tAIUnknownTableSlot);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016C008(int count, tAIUnknownEntry* entries, tAIUnknownTableSlot* slots)
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            tAIUnknownEntry* entry = &entries[i];
            int rider = entry->Unknown38;
            int other = entries[j].Unknown38;
            int id = entries[j].Unknown65;
            if (id >= 0) {
                if (Unknown14 != RIVAL_RACE_FIRST && Values[rider] >= 0) {
                    entry->Unknown20[j].Unknown0 = Values[rider];
                } else {
                    entry->Unknown20[j].Unknown0 =
                        slots[D_0032B390.func_00166550(id)].Unknown18->Values[rider].Unknown04;
                }
            } else {
                entry->Unknown20[j].Unknown0 = D_003352B4->func_00167DA0(rider, other);
            }
            entries[i].Unknown20[j].Unknown1 = D_003352B4->func_00167DE0(rider, other);
            entries[i].Unknown20[j].Unknown2 = D_003352B4->func_00167DC0(rider, other);
            entries[i].Unknown20[j].Unknown3 = D_003352B4->func_00167E00(rider, other);
        }
    }
    if (Unknown14 == RIVAL_RACE_FIRST) {
        D_003352B4->func_00168180(count, entries);
    } else {
        D_003352B4->func_00168028(count, entries);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C228__FP14tAIUnknown320CiP15tAIUnknownEntry);
#ifdef SKIP_ASM
// 94.3%, see doc/problematic_functions.md
void func_0016C228(tAIUnknown320C* out, int count, tAIUnknownEntry* entries)
{
    int found = -1;
    int i;
    for (i = 0; i < count; i++) {
        tAIUnknownEntry* entry = &entries[i];
        if (entry->Unknown65 >= 0) {
            found = i;
        }
    }
    D_0032B390.func_00166550(entries[found].Unknown65);
    for (i = 0; i < count; i++) {
        if (i != found) {
            out->Values[entries[i].Unknown38] = D_00337C58->Unknown730->Unknown1C->Boarders[i]->Slots[found].Unknown10;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C328__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016C328()
{
    int index = D_0032B390.func_00166550(Slot->Id);
    for (int i = 0; i < 12; i++) {
        if (Values[i] >= 0) {
            D_0032B390.Slots[index].Unknown18->Values[i].Unknown04 = Values[i];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C3B0__14tAIUnknown320C);
#ifdef SKIP_ASM
int tAIUnknown320C::func_0016C3B0()
{
    if (Roster->Unknown320 == 4) {
        if (func_0016D0B0()) {
            Unknown14 = static_cast<tRivalRace>(Unknown14 + 1);
            func_0016D300();
            return 4;
        }
    } else {
        func_0016D0A8();
    }
    Unknown14 = RIVAL_RACE_FIRST;
    return 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C420__14tAIUnknown320Ciii);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016C420(int before, int after, int medal)
{
    if (medal != 3) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_7, medal);
    }
    for (int i = 0; i < 4; i++) {
        if (D_0032B390.func_00161900(i)) {
            int complete = 0;
            tAIUnknownSlotExtra* extra = D_0032B390.func_00163FE8(D_0032B390.func_00166580(i));
            tAIUnknownSlotInfo* progress = reinterpret_cast<tAIUnknownSlotInfo*>(&extra->Unknown14);
            if (progress->func_00164020(0)) {
                complete++;
                if (!(extra->Unknown5C & 0x2)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 1);
                }
            }
            if (progress->func_00164020(1)) {
                complete++;
                if (!(extra->Unknown5C & 0x4)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 2);
                }
            }
            if (progress->func_00164020(2)) {
                complete++;
                if (!(extra->Unknown5C & 0x8)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 3);
                }
            }
            if (progress->func_00164020(3)) {
                complete++;
                if (!(extra->Unknown5C & 0x10)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 4);
                }
            }
            if (progress->func_00164020(4)) {
                complete++;
                if (!(extra->Unknown5C & 0x20)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 5);
                }
            }
            if (progress->func_00164020(5)) {
                complete++;
                if (complete == 6 && !extra->Unknown20) {
                    ADD_PRIZE(i, PRIZE_KIND_8, D_0032B390.func_00164330(D_0032B390.func_00166580(i)));
                }
            }
            int count = D_0032B390.func_00163F88(D_0032B390.func_00166580(i));
            if (count > 0) {
                ADD_PRIZE(i, PRIZE_KIND_9, count);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        if (D_0032B390.func_00161900(i)) {
            int complete = 0;
            tAIUnknownSlotExtra* extra = D_0032B390.func_00163FE8(D_0032B390.func_00166580(i));
            tAIUnknownSlotInfo* progress = reinterpret_cast<tAIUnknownSlotInfo*>(&extra->Unknown14);
            if (progress->func_00164020(0)) {
                complete++;
                if (!(extra->Unknown5C & 0x2)) {
                    extra->Unknown5C |= 0x2;
                }
            }
            if (progress->func_00164020(1)) {
                complete++;
                if (!(extra->Unknown5C & 0x4)) {
                    extra->Unknown5C |= 0x4;
                }
            }
            if (progress->func_00164020(2)) {
                complete++;
                if (!(extra->Unknown5C & 0x8)) {
                    extra->Unknown5C |= 0x8;
                }
            }
            if (progress->func_00164020(3)) {
                complete++;
                if (!(extra->Unknown5C & 0x10)) {
                    extra->Unknown5C |= 0x10;
                }
            }
            if (progress->func_00164020(4)) {
                complete++;
                if (!(extra->Unknown5C & 0x20)) {
                    extra->Unknown5C |= 0x20;
                }
            }
            if (progress->func_00164020(5)) {
                complete++;
                if (complete == 6) {
                    extra->Unknown20 = 1;
                    if (!(Slot->Unknown18->Unknown58 & 0x800)) {
                        Slot->Unknown18->Unknown58 |= 0x800;
                    }
                }
            }
        }
    }
    if (before == after) {
        return;
    }
    int rider = Slot->Unknown14->Unknown00;
    int course = Roster->Unknown31C;
    if (Roster->Unknown320 == 4) {
        int index;
        func_0016BA18(course, &index);
        if (index < 7) {
            course = D_003352F0[index + 1].Course;
            if (!((Options->Unknown0000 >> course) & 1)) {
                Options->Unknown0000 |= 1 << course;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_2, course);
            }
            if (!Slot->Unknown18->Unknown24[course].C) {
                Slot->Unknown18->Unknown24[course].C = 1;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_1, course);
            }
        }
    } else {
        int index;
        func_0016BA60(course, &index);
        if (index < 7) {
            course = D_00335370[index + 1].Course;
            if (!((Options->Unknown0000 >> course) & 1)) {
                Options->Unknown0000 |= 1 << course;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_2, course);
            }
            if (!Slot->Unknown18->Unknown24[course].D) {
                Slot->Unknown18->Unknown24[course].D = 1;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_0, course);
            }
        }
    }
    int last = D_003352F0[7].Course;
    if (Slot->Unknown18->Unknown24[last].B < 3) {
        int opened = 7;
        if (!((Options->Unknown0000 >> opened) & 1)) {
            Options->Unknown0000 |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_2, opened);
            D_003353F4 = true;
        }
    }
    if (Slot->Unknown18->Unknown24[last].A < 3) {
        int opened = 6;
        if (!((Options->Unknown0000 >> opened) & 1)) {
            Options->Unknown0000 |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_2, opened);
            D_003353F0 = true;
        }
    }
    if (medal == 0) {
        for (int i = 0; i < 12; i++) {
            int index = D_003352C0[i];
            if (!((Options->Unknown0004 >> index) & 1)) {
                Options->Unknown0004 |= 1 << index;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_3, index);
                break;
            }
        }
    }
    for (int i = 0; i < 12; i++) {
        if (after >= riderBoard(rider, i).Unknown0C) {
            if (!((Slot->Unknown18->Unknown58 >> i) & 1)) {
                Slot->Unknown18->Unknown58 |= 1 << i;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_BOARD, i);
            }
        }
    }
    int level = -1;
    if (after >= 240 && before < 240) {
        level = 0;
    }
    if (after >= 200 && before < 200) {
        level = 1;
    }
    if (after >= 160 && before < 160) {
        level = 2;
    }
    if (after >= 120 && before < 120) {
        level = 3;
    }
    if (after >= 90 && before < 90) {
        level = 4;
    }
    if (after >= 60 && before < 60) {
        level = 5;
    }
    if (after >= 35 && before < 35) {
        level = 6;
    }
    if (after >= 20 && before < 20) {
        level = 7;
    }
    if (after >= 5 && before < 5) {
        level = 8;
    }
    if (after >= 0 && before < 0) {
        level = 9;
    }
    if (level >= 0) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_6, level);
        D_0032B390.Unknown370C = true;
        if (level == 0) {
            Slot->Unknown18->Unknown5C |= 0x40;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016CFD8__14tAIUnknown320Cii);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016CFD8(int index, int rider)
{
    if (Slot->Unknown14->Unknown00 != rider) {
        func_0016AE68(&D_00331EA8[rider], &Slot->Unknown18->Values[rider], &Roster->Entries[index]);
    } else {
        Slot->Unknown04 = Options->Unknown1684[Slot->Id];
        func_0016A9D8(Slot, &Roster->Entries[index]);
        Roster->Entries[index].Unknown70 = Unknown18;
    }
}
#endif

void tAIUnknown320C::func_0016D0A8()
{
}

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D0B0__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::func_0016D0B0()
{
    bool result = Unknown14 != RIVAL_RACE_LAST;
    for (int i = 0; i < Roster->Count; i++) {
        int rider = Roster->Entries[Results->Unknown00[i]].Unknown38;
        if (rider == Slot->Unknown14->Unknown00) {
            if (i == 0) {
                Unknown18 = 0.83299613f;
            } else if (i == 1) {
                Unknown18 = 0.33362994f;
            } else if (i == 2) {
                Unknown18 = 0.16681497f;
            } else {
                result = false;
            }
        }
        if (i >= 3) {
            D_00335658[rider].UnknownC = RIVAL_TAKEN;
        }
    }
    if (Unknown14 == RIVAL_RACE_LAST && !D_00335658[Slot->Unknown14->Unknown00].UnknownC) {
        func_0016C328();
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D1F8__14tAIUnknown320Ci);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016D1F8(int amount)
{
    tAIUnknownSlotExtra* extra = Slot->Unknown18;
    for (int i = 0; i < 12; i++) {
        extra->Values[i].Unknown00 += amount;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D230__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016D230()
{
    Roster->Count = 1;
    Slot->Unknown04 = Options->Unknown1684[Slot->Id];
    func_0016A9D8(Slot, &Roster->Entries[0]);
    Unknown14 = RIVAL_RACE_LAST;
    int index;
    func_0016BA60(Roster->Unknown31C, &index);
    Roster->Unknown330 = Unknown14 + (index << 16);
    D_0032ECF0.func_001686A8();
    D_0032ECF0.func_00168720(Slot->Unknown14->Unknown00, Roster->Unknown31C, Roster->Unknown320, 3);
    D_0032ECF0.func_00168B88(Roster);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D300__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016D300()
{
    int index;
    func_0016BA18(Roster->Unknown31C, &index);
    Roster->Count = 6;
    Roster->Unknown330 = Unknown14 + (index << 16);
    if (Unknown14 == RIVAL_RACE_FIRST) {
        tRaceRivals others[3];
        for (int i = 0; i < 3; i++) {
            D_0032ECF0.func_001686A8();
            D_0032ECF0.func_00168720(Slot->Unknown14->Unknown00, Roster->Unknown31C, Roster->Unknown320, i);
            others[i] = *D_0032ECF0.func_00168B80();
        }
        for (int i = 0; i < 12; i++) {
            D_00335658[i].UnknownC = RIVAL_NO;
            for (int j = 0; j < 3; j++) {
                D_00335658[i].Unknown0[j] = RIVAL_FREE;
            }
            for (int j = 0; j < 3; j++) {
                if (D_00331EA8[i].Unknown00 == Slot->Unknown14->Unknown00) {
                    D_00335658[i].Unknown0[j] = RIVAL_NO;
                } else {
                    for (int k = 0; k < 5; k++) {
                        if (D_00331EA8[i].Unknown00 == others[j].Riders[k]) {
                            D_00335658[i].Unknown0[j] = RIVAL_NO;
                            for (int l = 0; l < j; l++) {
                                D_00335658[i].Unknown0[l] = RIVAL_TAKEN;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    D_0032ECF0.func_001686A8();
    D_0032ECF0.func_00168720(Slot->Unknown14->Unknown00, Roster->Unknown31C, Roster->Unknown320, Unknown14);
    tRaceRivals* rivals = D_0032ECF0.func_00168B80();
    tRiderId riders[6];
    for (int i = 0; i < 6; i++) {
        riders[i] = RIDER_COUNT;
    }
    int place = (BXrand() & 3) + 1;
    if (Roster->Unknown31C == 11 && (place == 2 || place == 3)) {
        place = 1;
    }
    riders[place] = Slot->Unknown14->Unknown00;
    if (rivals->Riders[0] != RIDER_COUNT) {
        riders[place - 1] = rivals->Riders[0];
        D_00335658[rivals->Riders[0]].UnknownC = RIVAL_NO;
        D_00335658[rivals->Riders[0]].Unknown0[Unknown14] = RIVAL_NO;
    }
    if (rivals->Riders[1] != RIDER_COUNT) {
        riders[place + 1] = rivals->Riders[1];
        D_00335658[rivals->Riders[1]].UnknownC = RIVAL_NO;
        D_00335658[rivals->Riders[1]].Unknown0[Unknown14] = RIVAL_NO;
    }
    for (int i = 0; i < 5; i++) {
        if (i != 0 && i != 1) {
            tRiderId rival = rivals->Riders[i];
            if (rival != RIDER_COUNT) {
                for (int j = 0; j < 6; j++) {
                    if (riders[j] == RIDER_COUNT) {
                        riders[j] = rival;
                        D_00335658[rival].UnknownC = RIVAL_NO;
                        D_00335658[rival].Unknown0[Unknown14] = RIVAL_NO;
                        break;
                    }
                }
            }
        }
    }
    int weights[12];
    for (int i = 0; i < 12; i++) {
        if (!D_00335658[i].UnknownC && D_00335658[i].Unknown0[Unknown14] == RIVAL_FREE) {
            weights[i] = BXrand() % 10000;
        } else {
            weights[i] = -1;
        }
    }
    int used = 0;
    for (int i = 0; i < 6; i++) {
        if (riders[i] != RIDER_COUNT) {
            used |= 1 << riders[i];
        } else {
            int most = -1;
            tRiderId rider = RIDER_COUNT;
            for (int j = 0; j < 12; j++) {
                if (weights[j] > most) {
                    most = weights[j];
                    rider = static_cast<tRiderId>(j);
                }
            }
            if (rider == RIDER_COUNT) {
                for (int j = 0; j < 12; j++) {
                    if ((used >> j) & 1) {
                        continue;
                    }
                    rider = static_cast<tRiderId>(j);
                    break;
                }
            }
            weights[rider] = -1;
            riders[i] = rider;
            used |= 1 << rider;
        }
    }
    for (int i = 0; i < 6; i++) {
        func_0016CFD8(i, riders[i]);
    }
    func_0016C008(Roster->Count, Roster->Entries, Slot);
    D_0032ECF0.func_00168B88(Roster);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", _GLOBAL_$I$func_0016BCB0__14tAIUnknown320C);
