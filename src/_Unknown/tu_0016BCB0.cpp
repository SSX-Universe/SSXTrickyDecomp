#include "common.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "main/loadmodules.h"

// How the player's rivals are chosen between races: one per rider (descriptive name).
enum tRivalState { RIVAL_NO, RIVAL_TAKEN, RIVAL_FREE }; // descriptive
struct tRivalChoice {
    /* 0x0 */ tRivalState Unknown0[3]; // per race of the three
    /* 0xC */ tRivalState UnknownC;
};

#ifdef SKIP_ASM
#include "_Unknown/tu_00167208.h"
#include "_Unknown/tu_0016B9A0.h"
#include "render/ps2graphicsman.h"
#include "ui/overlaycolours.h"

// Descriptive name: Which riders can still be chosen as rivals.
extern tRivalChoice gRivalChoices[12];

// Descriptive name: The points of each medal.
extern const int kMedalPoints[4]; // the points for each medal, and none
extern int kFrontEndRiderOrder[12];

int getRaceMedal(int place);

// Descriptive name: adds a prize to the list. A macro: as an inline function it gives other code where the arguments are
// constants.
#define ADD_PRIZE(slot, kind, index)                  \
    gPrizes[gNumPrizes].Unknown00 = (slot);        \
    gPrizes[gNumPrizes].Unknown04 = (kind);        \
    gPrizes[gNumPrizes].Unknown08 = (index);       \
    gNumPrizes++
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016BCB0__14tAIUnknown320C);
#ifdef SKIP_ASM
// Descriptive name: gives the prizes and notes whether there were any. An inline: retail's two calls of addPrizes end
// in one shared tail, which our compiler only makes if both have the test after them.
inline void tAIUnknown320C::givePrizes(int before, int after, int medal)
{
    addPrizes(before, after, medal);
    if (gNumPrizes) {
        D_0032B390.Unknown3258 = 1;
    }
}

void tAIUnknown320C::func_0016BCB0()
{
    gPrize7Given = false;
    gPrize6Given = false;
    gNumPrizes = 0;
    if ((Roster->Unknown320 != 4 && Roster->Unknown320 != 5) || (Roster->Unknown320 == 4 && Unknown14 != RIVAL_RACE_LAST)) {
        givePrizes(0, 0, 3);
    } else {
        int old;
        int medal = 3;
        if (Roster->Unknown320 == 5) {
            old = Slot->Unknown18->Unknown24[Roster->Unknown31C].A;
            medal = getShowoffMedal(Results->Unknown30[0].Unknown7C, Roster->Unknown31C);
        } else {
            old = Slot->Unknown18->Unknown24[Roster->Unknown31C].B;
            for (int i = 0; i < Roster->Count; i++) {
                if (Roster->Entries[Results->Unknown00[i]].Unknown65 >= 0) {
                    medal = getRaceMedal(i);
                    break;
                }
            }
        }
        int gain = kMedalPoints[medal] - kMedalPoints[old];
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
                most += gRiderRecords[Slot->Unknown14->Unknown00].StatScale[i] - Slot->Unknown18->ScaledStats[i];
            }
            if (most < Slot->Unknown18->ScaledPoints) {
                Slot->Unknown18->ScaledPoints = most;
            } else {
                bool all = true;
                for (int i = 0; i < 8; i++) {
                    if (Slot->Unknown18->Unknown24[kCourseOrder[i].Course].B != 0) {
                        all = false;
                        break;
                    }
                }
                if (all) {
                    for (int i = 0; i < 8; i++) {
                        if (Slot->Unknown18->Unknown24[kShowoffCourseOrder[i].Course].A != 0) {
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

INCLUDE_ASM("_Unknown/tu_0016BCB0", setupRelations__14tAIUnknown320CiP15tAIUnknownEntryP19tAIUnknownTableSlot);
#ifdef SKIP_ASM
void tAIUnknown320C::setupRelations(int count, tAIUnknownEntry* entries, tAIUnknownTableSlot* slots)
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
                        slots[D_0032B390.findSlot(id)].Unknown18->Values[rider].Unknown04;
                }
            } else {
                entry->Unknown20[j].Unknown0 = gpAggressionManager->func_00167DA0(rider, other);
            }
            entries[i].Unknown20[j].Unknown1 = gpAggressionManager->func_00167DE0(rider, other);
            entries[i].Unknown20[j].Unknown2 = gpAggressionManager->func_00167DC0(rider, other);
            entries[i].Unknown20[j].Unknown3 = gpAggressionManager->getRelation(rider, other);
        }
    }
    if (Unknown14 == RIVAL_RACE_FIRST) {
        gpAggressionManager->func_00168180(count, entries);
    } else {
        gpAggressionManager->func_00168028(count, entries);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", keepRelations__FP14tAIUnknown320CiP15tAIUnknownEntry);
#ifdef SKIP_ASM
void keepRelations(tAIUnknown320C* out, int count, tAIUnknownEntry* entries)
{
    int found = -1;
    int i;
    for (i = 0; i < count; i++) {
        tAIUnknownEntry* entry = &entries[i];
        if (entry->Unknown65 >= 0) {
            found = i;
        }
    }
    D_0032B390.findSlot(entries[found].Unknown65);
    for (i = 0; i < count; i++) {
        if (i != found) {
            out->Values[entries[i].Unknown38] = cAppMan::TheAppMan->Unknown730->Unknown1C->Boarders[i]->Slots[found].Unknown10;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", saveRelations__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::saveRelations()
{
    int index = D_0032B390.findSlot(Slot->Id);
    for (int i = 0; i < 12; i++) {
        if (Values[i] >= 0) {
            D_0032B390.Slots[index].Unknown18->Values[i].Unknown04 = Values[i];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", nextRace__14tAIUnknown320C);
#ifdef SKIP_ASM
int tAIUnknown320C::nextRace()
{
    if (Roster->Unknown320 == 4) {
        if (checkQualified()) {
            Unknown14 = static_cast<tRivalRace>(Unknown14 + 1);
            setupRace();
            return 4;
        }
    } else {
        func_0016D0A8();
    }
    Unknown14 = RIVAL_RACE_FIRST;
    return 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", addPrizes__14tAIUnknown320Ciii);
#ifdef SKIP_ASM
void tAIUnknown320C::addPrizes(int before, int after, int medal)
{
    if (medal != 3) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_7, medal);
    }
    for (int i = 0; i < 4; i++) {
        if (D_0032B390.isSlotUsed(i)) {
            int complete = 0;
            tAIUnknownSlotExtra* extra = D_0032B390.getProgress(D_0032B390.getSlotId(i));
            tAIUnknownSlotInfo* progress = reinterpret_cast<tAIUnknownSlotInfo*>(&extra->Unknown14);
            if (progress->isPageComplete(0)) {
                complete++;
                if (!(extra->Unknown5C & 0x2)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 1);
                }
            }
            if (progress->isPageComplete(1)) {
                complete++;
                if (!(extra->Unknown5C & 0x4)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 2);
                }
            }
            if (progress->isPageComplete(2)) {
                complete++;
                if (!(extra->Unknown5C & 0x8)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 3);
                }
            }
            if (progress->isPageComplete(3)) {
                complete++;
                if (!(extra->Unknown5C & 0x10)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 4);
                }
            }
            if (progress->isPageComplete(4)) {
                complete++;
                if (!(extra->Unknown5C & 0x20)) {
                    ADD_PRIZE(i, PRIZE_KIND_5, 5);
                }
            }
            if (progress->isPageComplete(5)) {
                complete++;
                if (complete == 6 && !extra->Unknown20) {
                    ADD_PRIZE(i, PRIZE_KIND_8, D_0032B390.getRiderId(D_0032B390.getSlotId(i)));
                }
            }
            int count = D_0032B390.countNew(D_0032B390.getSlotId(i));
            if (count > 0) {
                ADD_PRIZE(i, PRIZE_KIND_9, count);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        if (D_0032B390.isSlotUsed(i)) {
            int complete = 0;
            tAIUnknownSlotExtra* extra = D_0032B390.getProgress(D_0032B390.getSlotId(i));
            tAIUnknownSlotInfo* progress = reinterpret_cast<tAIUnknownSlotInfo*>(&extra->Unknown14);
            if (progress->isPageComplete(0)) {
                complete++;
                if (!(extra->Unknown5C & 0x2)) {
                    extra->Unknown5C |= 0x2;
                }
            }
            if (progress->isPageComplete(1)) {
                complete++;
                if (!(extra->Unknown5C & 0x4)) {
                    extra->Unknown5C |= 0x4;
                }
            }
            if (progress->isPageComplete(2)) {
                complete++;
                if (!(extra->Unknown5C & 0x8)) {
                    extra->Unknown5C |= 0x8;
                }
            }
            if (progress->isPageComplete(3)) {
                complete++;
                if (!(extra->Unknown5C & 0x10)) {
                    extra->Unknown5C |= 0x10;
                }
            }
            if (progress->isPageComplete(4)) {
                complete++;
                if (!(extra->Unknown5C & 0x20)) {
                    extra->Unknown5C |= 0x20;
                }
            }
            if (progress->isPageComplete(5)) {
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
        findRaceOrder(course, &index);
        if (index < 7) {
            course = kCourseOrder[index + 1].Course;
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
        findShowoffOrder(course, &index);
        if (index < 7) {
            course = kShowoffCourseOrder[index + 1].Course;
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
    int last = kCourseOrder[7].Course;
    if (Slot->Unknown18->Unknown24[last].B < 3) {
        int opened = 7;
        if (!((Options->Unknown0000 >> opened) & 1)) {
            Options->Unknown0000 |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_2, opened);
            gPrize7Given = true;
        }
    }
    if (Slot->Unknown18->Unknown24[last].A < 3) {
        int opened = 6;
        if (!((Options->Unknown0000 >> opened) & 1)) {
            Options->Unknown0000 |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_2, opened);
            gPrize6Given = true;
        }
    }
    if (medal == 0) {
        for (int i = 0; i < 12; i++) {
            int index = kFrontEndRiderOrder[i];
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

INCLUDE_ASM("_Unknown/tu_0016BCB0", setupEntry__14tAIUnknown320Cii);
#ifdef SKIP_ASM
void tAIUnknown320C::setupEntry(int index, int rider)
{
    if (Slot->Unknown14->Unknown00 != rider) {
        setupComputer(&gRiderRecords[rider], &Slot->Unknown18->Values[rider], &Roster->Entries[index]);
    } else {
        Slot->Unknown04 = Options->Unknown1684[Slot->Id];
        setupPlayer(Slot, &Roster->Entries[index]);
        Roster->Entries[index].Unknown70 = Unknown18;
    }
}
#endif

void tAIUnknown320C::func_0016D0A8()
{
}

INCLUDE_ASM("_Unknown/tu_0016BCB0", checkQualified__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::checkQualified()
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
            gRivalChoices[rider].UnknownC = RIVAL_TAKEN;
        }
    }
    if (Unknown14 == RIVAL_RACE_LAST && !gRivalChoices[Slot->Unknown14->Unknown00].UnknownC) {
        saveRelations();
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

INCLUDE_ASM("_Unknown/tu_0016BCB0", setupShowoff__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::setupShowoff()
{
    Roster->Count = 1;
    Slot->Unknown04 = Options->Unknown1684[Slot->Id];
    setupPlayer(Slot, &Roster->Entries[0]);
    Unknown14 = RIVAL_RACE_LAST;
    int index;
    findShowoffOrder(Roster->Unknown31C, &index);
    Roster->Unknown330 = Unknown14 + (index << 16);
    gRaceOpening.reset();
    gRaceOpening.func_00168720(Slot->Unknown14->Unknown00, Roster->Unknown31C, Roster->Unknown320, 3);
    gRaceOpening.func_00168B88(Roster);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", setupRace__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::setupRace()
{
    int index;
    findRaceOrder(Roster->Unknown31C, &index);
    Roster->Count = 6;
    Roster->Unknown330 = Unknown14 + (index << 16);
    if (Unknown14 == RIVAL_RACE_FIRST) {
        tRaceRivals others[3];
        for (int i = 0; i < 3; i++) {
            gRaceOpening.reset();
            gRaceOpening.func_00168720(Slot->Unknown14->Unknown00, Roster->Unknown31C, Roster->Unknown320, i);
            others[i] = *gRaceOpening.getRivals();
        }
        for (int i = 0; i < 12; i++) {
            gRivalChoices[i].UnknownC = RIVAL_NO;
            for (int j = 0; j < 3; j++) {
                gRivalChoices[i].Unknown0[j] = RIVAL_FREE;
            }
            for (int j = 0; j < 3; j++) {
                if (gRiderRecords[i].Unknown00 == Slot->Unknown14->Unknown00) {
                    gRivalChoices[i].Unknown0[j] = RIVAL_NO;
                } else {
                    for (int k = 0; k < 5; k++) {
                        if (gRiderRecords[i].Unknown00 == others[j].Riders[k]) {
                            gRivalChoices[i].Unknown0[j] = RIVAL_NO;
                            for (int l = 0; l < j; l++) {
                                gRivalChoices[i].Unknown0[l] = RIVAL_TAKEN;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    gRaceOpening.reset();
    gRaceOpening.func_00168720(Slot->Unknown14->Unknown00, Roster->Unknown31C, Roster->Unknown320, Unknown14);
    tRaceRivals* rivals = gRaceOpening.getRivals();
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
        gRivalChoices[rivals->Riders[0]].UnknownC = RIVAL_NO;
        gRivalChoices[rivals->Riders[0]].Unknown0[Unknown14] = RIVAL_NO;
    }
    if (rivals->Riders[1] != RIDER_COUNT) {
        riders[place + 1] = rivals->Riders[1];
        gRivalChoices[rivals->Riders[1]].UnknownC = RIVAL_NO;
        gRivalChoices[rivals->Riders[1]].Unknown0[Unknown14] = RIVAL_NO;
    }
    for (int i = 0; i < 5; i++) {
        if (i != 0 && i != 1) {
            tRiderId rival = rivals->Riders[i];
            if (rival != RIDER_COUNT) {
                for (int j = 0; j < 6; j++) {
                    if (riders[j] == RIDER_COUNT) {
                        riders[j] = rival;
                        gRivalChoices[rival].UnknownC = RIVAL_NO;
                        gRivalChoices[rival].Unknown0[Unknown14] = RIVAL_NO;
                        break;
                    }
                }
            }
        }
    }
    int weights[12];
    for (int i = 0; i < 12; i++) {
        if (!gRivalChoices[i].UnknownC && gRivalChoices[i].Unknown0[Unknown14] == RIVAL_FREE) {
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
        setupEntry(i, riders[i]);
    }
    setupRelations(Roster->Count, Roster->Entries, Slot);
    gRaceOpening.func_00168B88(Roster);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", _GLOBAL_$I$func_0016BCB0__14tAIUnknown320C);

// The points for each medal, and none; the rest of the piece is zero padding.
extern const int kMedalPoints[4] = {
    0xF, 0xA, 5, 0,
};

INCLUDE_RODATA("_Unknown/tu_0016BCB0", D_0037EE50);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "main/loadmodules.h"

bool gPrize6Given = false;
bool gPrize7Given = false;
int gNumPrizes = 0;
tAIUnknown335400 gPrizes[50] = { { 0 } };
tRivalChoice gRivalChoices[12] = { { { RIVAL_NO } } };
