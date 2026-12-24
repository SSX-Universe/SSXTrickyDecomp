#include "common.h"
#include "ai/boarder.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "main/gamedata.h"
#include "bx/bxutil.h"
#include "main/loadmodules.h"
#ifdef SKIP_ASM
#include "main/raceprogress.h"
#include "ai/aggressionmanager.h"
#include "render/graphicsman.h"
#include "ui/overlaycolours.h"

// How many venues the three tables have. Other files read them, so retail has them in front of the type names.
extern const int kNumRaceVenues = 8;
extern const int kNumShowoffVenues = 8;
extern const int kNumVenues = 10;

// Both tables are the file's own: retail has them behind the type names, where GCC writes constants no other file sees.
// Descriptive name: The venue of each index.
const tVenue kVenues[10] = {
    kVenueGaribaldi, kVenueSnowdream, kVenueElysiumAlps, kVenueMesablanca, kVenueMerquryCity,
    kVenueTokyoMegaplex, kVenueAlohaIceJam, kVenueAlaska, kVenueUntracked, kVenuePipedream,
};
#endif

// How the player's rivals are chosen between races: one per rider (descriptive name).
enum tRivalState { RIVAL_NO, RIVAL_TAKEN, RIVAL_FREE }; // descriptive
struct tRivalChoice {
    /* 0x0 */ tRivalState Unknown0[3]; // per race of the three
    /* 0xC */ tRivalState UnknownC;
};

#ifdef SKIP_ASM
// Descriptive name: Which riders can still be chosen as rivals.
extern tRivalChoice gRivalChoices[12];

// Descriptive name: The points of each medal, and of none.
const int kMedalPoints[4] = { 15, 10, 5, 0 };

// Descriptive name: adds a prize to the list. A macro: as an inline function it gives other code where the arguments are
// constants.
#define ADD_PRIZE(slot, kind, index)                  \
    gPrizes[gNumPrizes].Unknown00 = (slot);        \
    gPrizes[gNumPrizes].Unknown04 = (kind);        \
    gPrizes[gNumPrizes].Unknown08 = (index);       \
    gNumPrizes++
#endif

INCLUDE_ASM("main/raceprogress", getRaceVenue__Fi);
#ifdef SKIP_ASM
tVenue getRaceVenue(int index)
{
    if (index < 0 || index >= kNumRaceVenues) {
        return kVenueNone;
    }
    return kCourseOrder[index].Course;
}
#endif

INCLUDE_ASM("main/raceprogress", getShowoffVenue__Fi);
#ifdef SKIP_ASM
tVenue getShowoffVenue(int index)
{
    if (index < 0 || index >= kNumShowoffVenues) {
        return kVenueNone;
    }
    return kShowoffCourseOrder[index].Course;
}
#endif

INCLUDE_ASM("main/raceprogress", getVenue__Fi);
#ifdef SKIP_ASM
tVenue getVenue(int index)
{
    if (index < 0 || index >= kNumVenues) {
        return kVenueNone;
    }
    return kVenues[index];
}
#endif

INCLUDE_ASM("main/raceprogress", findRaceOrder__FiPi);
#ifdef SKIP_ASM
tCourseOrder* findRaceOrder(int course, int* index)
{
    for (*index = 0; *index < 8; (*index)++) {
        if (kCourseOrder[*index].Course == course) {
            return &kCourseOrder[*index];
        }
    }
    return &kCourseOrder[7];
}
#endif

INCLUDE_ASM("main/raceprogress", findShowoffOrder__FiPi);
#ifdef SKIP_ASM
tCourseOrder* findShowoffOrder(int course, int* index)
{
    for (*index = 0; *index < 8; (*index)++) {
        if (kShowoffCourseOrder[*index].Course == course) {
            return &kShowoffCourseOrder[*index];
        }
    }
    return &kShowoffCourseOrder[7];
}
#endif

INCLUDE_ASM("main/raceprogress", getShowoffMedal__Fii);
#ifdef SKIP_ASM
int getShowoffMedal(int score, int course)
{
    if (course == kVenuePipedream) {
        if (score >= 800000) {
            return kMedalGold;
        }
        if (score >= 500000) {
            return kMedalSilver;
        }
        if (score >= 250000) {
            return kMedalBronze;
        }
        return kMedalNone;
    }
    int index;
    tCourseOrder* order = findShowoffOrder(course, &index);
    for (int i = 0; i < 3; i++) {
        if (score >= order->Values[i]) {
            return i;
        }
    }
    return kMedalNone;
}
#endif

INCLUDE_ASM("main/raceprogress", getRaceMedal__Fi);
#ifdef SKIP_ASM
int getRaceMedal(int value)
{
    int medal = kMedalNone;
    if (value <= kMedalBronze) {
        medal = value;
    }
    return medal;
}
#endif

INCLUDE_ASM("main/raceprogress", __14tAIUnknown320C);
#ifdef SKIP_ASM
tAIUnknown320C::tAIUnknown320C()
{
}
#endif

INCLUDE_ASM("main/raceprogress", _$_14tAIUnknown320C);
#ifdef SKIP_ASM
tAIUnknown320C::~tAIUnknown320C()
{
}
#endif

INCLUDE_ASM("main/raceprogress", init__14tAIUnknown320CP11tPlayerSlot);
#ifdef SKIP_ASM
void tAIUnknown320C::init(tPlayerSlot* slot)
{
    Slot = slot;
    Unknown14 = RIVAL_RACE_FIRST;
    Options = gGameData.getOptions();
    Roster = &gGameData.Roster;
    Results = &gGameData.Unknown3264;
    Unknown18 = 0.0f;
}
#endif

INCLUDE_ASM("main/raceprogress", isLastCourse__14tAIUnknown320C);
#ifdef SKIP_ASM
// Whether the course is the last one of its kind of race.
bool tAIUnknown320C::isLastCourse()
{
    int index;
    if (Roster->Mode == kGameModeCircuitRace) {
        findRaceOrder(Roster->Course, &index);
        return index == 7;
    }
    if (Roster->Mode == kGameModeCircuitShowoff) {
        findShowoffOrder(Roster->Course, &index);
        return index == 7;
    }
    return false;
}
#endif

INCLUDE_ASM("main/raceprogress", func_0016BC30__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::func_0016BC30()
{
    return gPrize7Given;
}
#endif

INCLUDE_ASM("main/raceprogress", func_0016BC40__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::func_0016BC40()
{
    return gPrize6Given;
}
#endif

INCLUDE_ASM("main/raceprogress", setup__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::setup()
{
    for (int i = 0; i < 12; i++) {
        Values[i] = -1;
    }
    Unknown18 = 0.0f;
    if (Roster->Mode == kGameModeCircuitRace) {
        setupRace();
    } else {
        setupShowoff();
    }
}
#endif

INCLUDE_ASM("main/raceprogress", resetRivalRace__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::resetRivalRace()
{
    Unknown14 = RIVAL_RACE_FIRST;
}
#endif

INCLUDE_ASM("main/raceprogress", func_0016BCA8__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016BCA8()
{
    Unknown14 = RIVAL_RACE_FIRST;
}
#endif

INCLUDE_ASM("main/raceprogress", func_0016BCB0__14tAIUnknown320C);
#ifdef SKIP_ASM
// Descriptive name: gives the prizes and notes whether there were any. An inline: retail's two calls of addPrizes end
// in one shared tail, which our compiler only makes if both have the test after them.
inline void tAIUnknown320C::givePrizes(int before, int after, int medal)
{
    addPrizes(before, after, medal);
    if (gNumPrizes) {
        gGameData.HasUnsavedChanges = 1;
    }
}

void tAIUnknown320C::func_0016BCB0()
{
    gPrize7Given = false;
    gPrize6Given = false;
    gNumPrizes = 0;
    if ((Roster->Mode != kGameModeCircuitRace && Roster->Mode != kGameModeCircuitShowoff) ||
        (Roster->Mode == kGameModeCircuitRace && Unknown14 != RIVAL_RACE_LAST)) {
        givePrizes(0, 0, 3);
    } else {
        int old;
        int medal = 3;
        if (Roster->Mode == kGameModeCircuitShowoff) {
            old = Slot->Progress->Unknown24[Roster->Course].A;
            medal = getShowoffMedal(Results->Records[0].Unknown7C, Roster->Course);
        } else {
            old = Slot->Progress->Unknown24[Roster->Course].B;
            for (int i = 0; i < Roster->Count; i++) {
                if (Roster->Entries[Results->Order[i]].SlotId >= 0) {
                    medal = getRaceMedal(i);
                    break;
                }
            }
        }
        int gain = kMedalPoints[medal] - kMedalPoints[old];
        int before = Slot->Progress->Unknown04 + Slot->Progress->Unknown08;
        if (medal < old) {
            if (Roster->Mode == kGameModeCircuitShowoff) {
                int course = Roster->Course;
                Slot->Progress->Unknown08 += gain;
                Slot->Progress->Unknown24[course].A = medal;
            } else {
                int course = Roster->Course;
                Slot->Progress->Unknown04 += gain;
                Slot->Progress->Unknown24[course].B = medal;
            }
            Slot->Progress->ScaledPoints += gain;
            func_0016D1F8(gain);
            int most = 0;
            for (int i = 0; i < 4; i++) {
                most += gRiderRecords[Slot->Info->Rider].StatScale[i] - Slot->Progress->ScaledStats[i];
            }
            if (most < Slot->Progress->ScaledPoints) {
                Slot->Progress->ScaledPoints = most;
            } else {
                bool all = true;
                for (int i = 0; i < 8; i++) {
                    if (Slot->Progress->Unknown24[kCourseOrder[i].Course].B != 0) {
                        all = false;
                        break;
                    }
                }
                if (all) {
                    for (int i = 0; i < 8; i++) {
                        if (Slot->Progress->Unknown24[kShowoffCourseOrder[i].Course].A != 0) {
                            all = false;
                            break;
                        }
                    }
                    if (all) {
                        Slot->Progress->ScaledPoints = most;
                    }
                }
            }
        }
        givePrizes(before, Slot->Progress->Unknown04 + Slot->Progress->Unknown08, medal);
    }
}
#endif

INCLUDE_ASM("main/raceprogress", setupRelations__14tAIUnknown320CiP12tRosterEntryP11tPlayerSlot);
#ifdef SKIP_ASM
void tAIUnknown320C::setupRelations(int count, tRosterEntry* entries, tPlayerSlot* slots)
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            tRosterEntry* entry = &entries[i];
            int rider = entry->Rider;
            int other = entries[j].Rider;
            int id = entries[j].SlotId;
            if (id >= 0) {
                if (Unknown14 != RIVAL_RACE_FIRST && Values[rider] >= 0) {
                    entry->Opinions[j].Anger = Values[rider];
                } else {
                    entry->Opinions[j].Anger =
                        slots[gGameData.findSlot(id)].Progress->Values[rider].Anger;
                }
            } else {
                entry->Opinions[j].Anger = gpAggressionManager->getStartAnger(rider, other);
            }
            entries[i].Opinions[j].MaxAnger = gpAggressionManager->getMaxAnger(rider, other);
            entries[i].Opinions[j].AngerLimit = gpAggressionManager->getAngerLimit(rider, other);
            entries[i].Opinions[j].Relation = gpAggressionManager->getRelation(rider, other);
        }
    }
    if (Unknown14 == RIVAL_RACE_FIRST) {
        gpAggressionManager->coolRosterFirstRace(count, entries);
    } else {
        gpAggressionManager->coolRoster(count, entries);
    }
}
#endif

INCLUDE_ASM("main/raceprogress", keepRelations__FP14tAIUnknown320CiP12tRosterEntry);
#ifdef SKIP_ASM
void keepRelations(tAIUnknown320C* out, int count, tRosterEntry* entries)
{
    int found = -1;
    int i;
    for (i = 0; i < count; i++) {
        tRosterEntry* entry = &entries[i];
        if (entry->SlotId >= 0) {
            found = i;
        }
    }
    gGameData.findSlot(entries[found].SlotId);
    for (i = 0; i < count; i++) {
        if (i != found) {
            out->Values[entries[i].Rider] = cAppMan::TheAppMan->Game->AI->Boarders[i]->Slots[found].Unknown10;
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", saveRelations__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::saveRelations()
{
    int index = gGameData.findSlot(Slot->Id);
    for (int i = 0; i < 12; i++) {
        if (Values[i] >= 0) {
            gGameData.Slots[index].Progress->Values[i].Anger = Values[i];
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", nextRace__14tAIUnknown320C);
#ifdef SKIP_ASM
tUnknown3260 tAIUnknown320C::nextRace()
{
    if (Roster->Mode == kGameModeCircuitRace) {
        if (checkQualified()) {
            Unknown14 = static_cast<tRivalRace>(Unknown14 + 1);
            setupRace();
            return tUnknown3260_4;
        }
    } else {
        func_0016D0A8();
    }
    Unknown14 = RIVAL_RACE_FIRST;
    return tUnknown3260_2;
}
#endif

INCLUDE_ASM("main/raceprogress", addPrizes__14tAIUnknown320Ciii);
#ifdef SKIP_ASM
void tAIUnknown320C::addPrizes(int before, int after, int medal)
{
    if (medal != kMedalNone) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_MEDAL, medal);
    }
    for (int i = 0; i < 4; i++) {
        if (gGameData.isSlotUsed(i)) {
            int complete = 0;
            tRiderProgress* extra = gGameData.getProgress(gGameData.getSlotId(i));
            tRiderSetup* progress = reinterpret_cast<tRiderSetup*>(&extra->Unknown14);
            if (progress->isPageComplete(0)) {
                complete++;
                if (!(extra->Unknown5C & 0x2)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 1);
                }
            }
            if (progress->isPageComplete(1)) {
                complete++;
                if (!(extra->Unknown5C & 0x4)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 2);
                }
            }
            if (progress->isPageComplete(2)) {
                complete++;
                if (!(extra->Unknown5C & 0x8)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 3);
                }
            }
            if (progress->isPageComplete(3)) {
                complete++;
                if (!(extra->Unknown5C & 0x10)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 4);
                }
            }
            if (progress->isPageComplete(4)) {
                complete++;
                if (!(extra->Unknown5C & 0x20)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 5);
                }
            }
            if (progress->isPageComplete(5)) {
                complete++;
                if (complete == 6 && !extra->Unknown20) {
                    ADD_PRIZE(i, PRIZE_KIND_TRICK_BOOK_COMPLETED, gGameData.getRiderId(gGameData.getSlotId(i)));
                }
            }
            int count = gGameData.countNew(gGameData.getSlotId(i));
            if (count > 0) {
                ADD_PRIZE(i, PRIZE_KIND_TRICK_BOOK, count);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        if (gGameData.isSlotUsed(i)) {
            int complete = 0;
            tRiderProgress* extra = gGameData.getProgress(gGameData.getSlotId(i));
            tRiderSetup* progress = reinterpret_cast<tRiderSetup*>(&extra->Unknown14);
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
                    if (!(Slot->Progress->Unknown58 & 0x800)) {
                        Slot->Progress->Unknown58 |= 0x800;
                    }
                }
            }
        }
    }
    if (before == after) {
        return;
    }
    int rider = Slot->Info->Rider;
    int course = Roster->Course;
    if (Roster->Mode == kGameModeCircuitRace) {
        int index;
        findRaceOrder(course, &index);
        if (index < 7) {
            course = kCourseOrder[index + 1].Course;
            if (!((Options->OpenCourses >> course) & 1)) {
                Options->OpenCourses |= 1 << course;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, course);
            }
            if (!Slot->Progress->Unknown24[course].C) {
                Slot->Progress->Unknown24[course].C = 1;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_SSX_COURSE, course);
            }
        }
    } else {
        int index;
        findShowoffOrder(course, &index);
        if (index < 7) {
            course = kShowoffCourseOrder[index + 1].Course;
            if (!((Options->OpenCourses >> course) & 1)) {
                Options->OpenCourses |= 1 << course;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, course);
            }
            if (!Slot->Progress->Unknown24[course].D) {
                Slot->Progress->Unknown24[course].D = 1;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_SHOWOFF_COURSE, course);
            }
        }
    }
    int last = kCourseOrder[7].Course;
    if (Slot->Progress->Unknown24[last].B < 3) {
        int opened = kVenueUntracked;
        if (!((Options->OpenCourses >> opened) & 1)) {
            Options->OpenCourses |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, opened);
            gPrize7Given = true;
        }
    }
    if (Slot->Progress->Unknown24[last].A < 3) {
        int opened = kVenuePipedream;
        if (!((Options->OpenCourses >> opened) & 1)) {
            Options->OpenCourses |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, opened);
            gPrize6Given = true;
        }
    }
    if (medal == kMedalGold) {
        for (int i = 0; i < 12; i++) {
            int index = kFrontEndRiderOrder[i];
            if (!((Options->OpenRiders >> index) & 1)) {
                Options->OpenRiders |= 1 << index;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_CHARACTER, index);
                break;
            }
        }
    }
    for (int i = 0; i < 12; i++) {
        if (after >= riderBoard(rider, i).Unknown0C) {
            if (!((Slot->Progress->Unknown58 >> i) & 1)) {
                Slot->Progress->Unknown58 |= 1 << i;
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
        ADD_PRIZE(Slot->Id, PRIZE_KIND_STATUS_LEVEL, level);
        gGameData.Unknown370C = true;
        if (level == 0) {
            Slot->Progress->Unknown5C |= 0x40;
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", setupEntry__14tAIUnknown320Cii);
#ifdef SKIP_ASM
void tAIUnknown320C::setupEntry(int index, int rider)
{
    if (Slot->Info->Rider != rider) {
        setupComputer(&gRiderRecords[rider], &Slot->Progress->Values[rider], &Roster->Entries[index]);
    } else {
        Slot->PadConfig = Options->Settings.PadConfigs[Slot->Id];
        setupPlayer(Slot, &Roster->Entries[index]);
        Roster->Entries[index].StartBoost = Unknown18;
    }
}
#endif

void tAIUnknown320C::func_0016D0A8()
{
}

INCLUDE_ASM("main/raceprogress", checkQualified__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::checkQualified()
{
    bool result = Unknown14 != RIVAL_RACE_LAST;
    for (int i = 0; i < Roster->Count; i++) {
        int rider = Roster->Entries[Results->Order[i]].Rider;
        if (rider == Slot->Info->Rider) {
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
    if (Unknown14 == RIVAL_RACE_LAST && !gRivalChoices[Slot->Info->Rider].UnknownC) {
        saveRelations();
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", func_0016D1F8__14tAIUnknown320Ci);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016D1F8(int amount)
{
    tRiderProgress* extra = Slot->Progress;
    for (int i = 0; i < 12; i++) {
        extra->Values[i].Unknown00 += amount;
    }
}
#endif

INCLUDE_ASM("main/raceprogress", setupShowoff__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::setupShowoff()
{
    Roster->Count = 1;
    Slot->PadConfig = Options->Settings.PadConfigs[Slot->Id];
    setupPlayer(Slot, &Roster->Entries[0]);
    Unknown14 = RIVAL_RACE_LAST;
    int index;
    findShowoffOrder(Roster->Course, &index);
    Roster->Unknown330 = Unknown14 + (index << 16);
    gRaceOpening.reset();
    gRaceOpening.func_00168720(Slot->Info->Rider, Roster->Course, Roster->Mode, 3);
    gRaceOpening.func_00168B88(Roster);
}
#endif

INCLUDE_ASM("main/raceprogress", setupRace__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::setupRace()
{
    int index;
    findRaceOrder(Roster->Course, &index);
    Roster->Count = 6;
    Roster->Unknown330 = Unknown14 + (index << 16);
    if (Unknown14 == RIVAL_RACE_FIRST) {
        tRaceRivals others[3];
        for (int i = 0; i < 3; i++) {
            gRaceOpening.reset();
            gRaceOpening.func_00168720(Slot->Info->Rider, Roster->Course, Roster->Mode, i);
            others[i] = *gRaceOpening.getRivals();
        }
        for (int i = 0; i < 12; i++) {
            gRivalChoices[i].UnknownC = RIVAL_NO;
            for (int j = 0; j < 3; j++) {
                gRivalChoices[i].Unknown0[j] = RIVAL_FREE;
            }
            for (int j = 0; j < 3; j++) {
                if (gRiderRecords[i].Unknown00 == Slot->Info->Rider) {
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
    gRaceOpening.func_00168720(Slot->Info->Rider, Roster->Course, Roster->Mode, Unknown14);
    tRaceRivals* rivals = gRaceOpening.getRivals();
    tRiderId riders[6];
    for (int i = 0; i < 6; i++) {
        riders[i] = RIDER_COUNT;
    }
    int place = (BXrand() & 3) + 1;
    if (Roster->Course == kVenueAlaska && (place == 2 || place == 3)) {
        place = 1;
    }
    riders[place] = Slot->Info->Rider;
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

INCLUDE_ASM("main/raceprogress", _GLOBAL_$I$kNumRaceVenues);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "main/raceprogress.h"

tRiderId kFrontEndRiderOrder[12] = {
    (tRiderId)3, (tRiderId)4, (tRiderId)7, (tRiderId)0, (tRiderId)10, (tRiderId)5,
    (tRiderId)6, (tRiderId)1, (tRiderId)11, (tRiderId)8, (tRiderId)9, (tRiderId)2,
};
tCourseOrder kCourseOrder[8] = {
    { (tVenue)0, { 1, 2, 3 } },
    { (tVenue)1, { 1, 2, 3 } },
    { (tVenue)2, { 1, 2, 3 } },
    { (tVenue)3, { 1, 2, 3 } },
    { (tVenue)4, { 1, 2, 3 } },
    { (tVenue)8, { 1, 2, 3 } },
    { (tVenue)5, { 1, 2, 3 } },
    { (tVenue)11, { 1, 2, 3 } },
};
tCourseOrder kShowoffCourseOrder[8] = {
    { (tVenue)0, { 55000, 40000, 25000 } },
    { (tVenue)1, { 95000, 65000, 35000 } },
    { (tVenue)2, { 225000, 150000, 75000 } },
    { (tVenue)3, { 225000, 150000, 75000 } },
    { (tVenue)4, { 275000, 175000, 125000 } },
    { (tVenue)8, { 350000, 225000, 100000 } },
    { (tVenue)5, { 175000, 115000, 75000 } },
    { (tVenue)11, { 500000, 300000, 150000 } },
};

bool gPrize6Given = false;
bool gPrize7Given = false;
int gNumPrizes = 0;
tPrize gPrizes[50] = { { 0 } };
tRivalChoice gRivalChoices[12] = { { { RIVAL_NO } } };
