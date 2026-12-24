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
    /* 0x0 */ tRivalState InHeats[3]; // per race of the three
    /* 0xC */ tRivalState InRace;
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
            return 0;
        }
        if (score >= 500000) {
            return 1;
        }
        if (score >= 250000) {
            return 2;
        }
        return 3;
    }
    int index;
    tCourseOrder* order = findShowoffOrder(course, &index);
    for (int i = 0; i < 3; i++) {
        if (score >= order->Values[i]) {
            return i;
        }
    }
    return 3;
}
#endif

INCLUDE_ASM("main/raceprogress", getRaceMedal__Fi);
#ifdef SKIP_ASM
int getRaceMedal(int value)
{
    int medal = 3;
    if (value <= 2) {
        medal = value;
    }
    return medal;
}
#endif

INCLUDE_ASM("main/raceprogress", __13cWorldCircuit);
#ifdef SKIP_ASM
cWorldCircuit::cWorldCircuit()
{
}
#endif

INCLUDE_ASM("main/raceprogress", _$_13cWorldCircuit);
#ifdef SKIP_ASM
cWorldCircuit::~cWorldCircuit()
{
}
#endif

INCLUDE_ASM("main/raceprogress", init__13cWorldCircuitP11tPlayerSlot);
#ifdef SKIP_ASM
void cWorldCircuit::init(tPlayerSlot* slot)
{
    Slot = slot;
    Heat = RIVAL_RACE_FIRST;
    Options = gGameData.getOptions();
    Roster = &gGameData.Roster;
    Results = &gGameData.Results;
    StartBoost = 0.0f;
}
#endif

INCLUDE_ASM("main/raceprogress", isLastCourse__13cWorldCircuit);
#ifdef SKIP_ASM
// Whether the course is the last one of its kind of race.
bool cWorldCircuit::isLastCourse()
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

INCLUDE_ASM("main/raceprogress", hasOpenedUntracked__13cWorldCircuit);
#ifdef SKIP_ASM
bool cWorldCircuit::hasOpenedUntracked()
{
    return gUntrackedOpened;
}
#endif

INCLUDE_ASM("main/raceprogress", hasOpenedPipedream__13cWorldCircuit);
#ifdef SKIP_ASM
bool cWorldCircuit::hasOpenedPipedream()
{
    return gPipedreamOpened;
}
#endif

INCLUDE_ASM("main/raceprogress", setup__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::setup()
{
    for (int i = 0; i < 12; i++) {
        RivalAnger[i] = -1;
    }
    StartBoost = 0.0f;
    if (Roster->Mode == kGameModeCircuitRace) {
        setupRace();
    } else {
        setupShowoff();
    }
}
#endif

INCLUDE_ASM("main/raceprogress", resetRivalRace__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::resetRivalRace()
{
    Heat = RIVAL_RACE_FIRST;
}
#endif

INCLUDE_ASM("main/raceprogress", restartHeats__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::restartHeats()
{
    Heat = RIVAL_RACE_FIRST;
}
#endif

INCLUDE_ASM("main/raceprogress", endRace__13cWorldCircuit);
#ifdef SKIP_ASM
// Descriptive name: gives the prizes and notes whether there were any. An inline: retail's two calls of addPrizes end
// in one shared tail, which our compiler only makes if both have the test after them.
inline void cWorldCircuit::givePrizes(int before, int after, int medal)
{
    addPrizes(before, after, medal);
    if (gNumPrizes) {
        gGameData.HasUnsavedChanges = 1;
    }
}

void cWorldCircuit::endRace()
{
    gUntrackedOpened = false;
    gPipedreamOpened = false;
    gNumPrizes = 0;
    if ((Roster->Mode != kGameModeCircuitRace && Roster->Mode != kGameModeCircuitShowoff) ||
        (Roster->Mode == kGameModeCircuitRace && Heat != RIVAL_RACE_LAST)) {
        givePrizes(0, 0, 3);
    } else {
        int old;
        int medal = 3;
        if (Roster->Mode == kGameModeCircuitShowoff) {
            old = Slot->Progress->Courses[Roster->Course].ShowoffMedal;
            medal = getShowoffMedal(Results->Records[0].TotalPoints, Roster->Course);
        } else {
            old = Slot->Progress->Courses[Roster->Course].RaceMedal;
            for (int i = 0; i < Roster->Count; i++) {
                if (Roster->Entries[Results->Order[i]].SlotId >= 0) {
                    medal = getRaceMedal(i);
                    break;
                }
            }
        }
        int gain = kMedalPoints[medal] - kMedalPoints[old];
        int before = Slot->Progress->RacePoints + Slot->Progress->ShowoffPoints;
        if (medal < old) {
            if (Roster->Mode == kGameModeCircuitShowoff) {
                int course = Roster->Course;
                Slot->Progress->ShowoffPoints += gain;
                Slot->Progress->Courses[course].ShowoffMedal = medal;
            } else {
                int course = Roster->Course;
                Slot->Progress->RacePoints += gain;
                Slot->Progress->Courses[course].RaceMedal = medal;
            }
            Slot->Progress->ScaledPoints += gain;
            addRivalPoints(gain);
            int most = 0;
            for (int i = 0; i < 4; i++) {
                most += gRiderRecords[Slot->Info->Rider].StatScale[i] - Slot->Progress->ScaledStats[i];
            }
            if (most < Slot->Progress->ScaledPoints) {
                Slot->Progress->ScaledPoints = most;
            } else {
                bool all = true;
                for (int i = 0; i < 8; i++) {
                    if (Slot->Progress->Courses[kCourseOrder[i].Course].RaceMedal != 0) {
                        all = false;
                        break;
                    }
                }
                if (all) {
                    for (int i = 0; i < 8; i++) {
                        if (Slot->Progress->Courses[kShowoffCourseOrder[i].Course].ShowoffMedal != 0) {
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
        givePrizes(before, Slot->Progress->RacePoints + Slot->Progress->ShowoffPoints, medal);
    }
}
#endif

INCLUDE_ASM("main/raceprogress", setupRelations__13cWorldCircuitiP12tRosterEntryP11tPlayerSlot);
#ifdef SKIP_ASM
void cWorldCircuit::setupRelations(int count, tRosterEntry* entries, tPlayerSlot* slots)
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            tRosterEntry* entry = &entries[i];
            int rider = entry->Rider;
            int other = entries[j].Rider;
            int id = entries[j].SlotId;
            if (id >= 0) {
                if (Heat != RIVAL_RACE_FIRST && RivalAnger[rider] >= 0) {
                    entry->Opinions[j].Anger = RivalAnger[rider];
                } else {
                    entry->Opinions[j].Anger =
                        slots[gGameData.findSlot(id)].Progress->Rivals[rider].Anger;
                }
            } else {
                entry->Opinions[j].Anger = gpAggressionManager->getStartAnger(rider, other);
            }
            entries[i].Opinions[j].MaxAnger = gpAggressionManager->getMaxAnger(rider, other);
            entries[i].Opinions[j].AngerLimit = gpAggressionManager->getAngerLimit(rider, other);
            entries[i].Opinions[j].Relation = gpAggressionManager->getRelation(rider, other);
        }
    }
    if (Heat == RIVAL_RACE_FIRST) {
        gpAggressionManager->coolRosterFirstRace(count, entries);
    } else {
        gpAggressionManager->coolRoster(count, entries);
    }
}
#endif

INCLUDE_ASM("main/raceprogress", keepRelations__FP13cWorldCircuitiP12tRosterEntry);
#ifdef SKIP_ASM
void keepRelations(cWorldCircuit* out, int count, tRosterEntry* entries)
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
            out->RivalAnger[entries[i].Rider] = cAppMan::TheAppMan->Game->AI->Boarders[i]->Slots[found].Unknown10;
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", saveRelations__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::saveRelations()
{
    int index = gGameData.findSlot(Slot->Id);
    for (int i = 0; i < 12; i++) {
        if (RivalAnger[i] >= 0) {
            gGameData.Slots[index].Progress->Rivals[i].Anger = RivalAnger[i];
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", nextRace__13cWorldCircuit);
#ifdef SKIP_ASM
tNextScreen cWorldCircuit::nextRace()
{
    if (Roster->Mode == kGameModeCircuitRace) {
        if (checkQualified()) {
            Heat = static_cast<tRivalRace>(Heat + 1);
            setupRace();
            return NEXT_RACE;
        }
    } else {
        func_0016D0A8();
    }
    Heat = RIVAL_RACE_FIRST;
    return NEXT_FRONT_END;
}
#endif

INCLUDE_ASM("main/raceprogress", addPrizes__13cWorldCircuitiii);
#ifdef SKIP_ASM
void cWorldCircuit::addPrizes(int before, int after, int medal)
{
    if (medal != 3) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_MEDAL, medal);
    }
    for (int i = 0; i < 4; i++) {
        if (gGameData.isSlotUsed(i)) {
            int complete = 0;
            tRiderProgress* extra = gGameData.getProgress(gGameData.getSlotId(i));
            tTrickBook* progress = &extra->TrickBook;
            if (progress->isPageComplete(0)) {
                complete++;
                if (!(extra->OpenOutfits & 0x2)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 1);
                }
            }
            if (progress->isPageComplete(1)) {
                complete++;
                if (!(extra->OpenOutfits & 0x4)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 2);
                }
            }
            if (progress->isPageComplete(2)) {
                complete++;
                if (!(extra->OpenOutfits & 0x8)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 3);
                }
            }
            if (progress->isPageComplete(3)) {
                complete++;
                if (!(extra->OpenOutfits & 0x10)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 4);
                }
            }
            if (progress->isPageComplete(4)) {
                complete++;
                if (!(extra->OpenOutfits & 0x20)) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 5);
                }
            }
            if (progress->isPageComplete(5)) {
                complete++;
                if (complete == 6 && !extra->TrickBook.IsComplete) {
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
            tTrickBook* progress = &extra->TrickBook;
            if (progress->isPageComplete(0)) {
                complete++;
                if (!(extra->OpenOutfits & 0x2)) {
                    extra->OpenOutfits |= 0x2;
                }
            }
            if (progress->isPageComplete(1)) {
                complete++;
                if (!(extra->OpenOutfits & 0x4)) {
                    extra->OpenOutfits |= 0x4;
                }
            }
            if (progress->isPageComplete(2)) {
                complete++;
                if (!(extra->OpenOutfits & 0x8)) {
                    extra->OpenOutfits |= 0x8;
                }
            }
            if (progress->isPageComplete(3)) {
                complete++;
                if (!(extra->OpenOutfits & 0x10)) {
                    extra->OpenOutfits |= 0x10;
                }
            }
            if (progress->isPageComplete(4)) {
                complete++;
                if (!(extra->OpenOutfits & 0x20)) {
                    extra->OpenOutfits |= 0x20;
                }
            }
            if (progress->isPageComplete(5)) {
                complete++;
                if (complete == 6) {
                    extra->TrickBook.IsComplete = 1;
                    if (!(Slot->Progress->OpenBoards & 0x800)) {
                        Slot->Progress->OpenBoards |= 0x800;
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
            if (!Slot->Progress->Courses[course].IsRaceOpen) {
                Slot->Progress->Courses[course].IsRaceOpen = 1;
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
            if (!Slot->Progress->Courses[course].IsShowoffOpen) {
                Slot->Progress->Courses[course].IsShowoffOpen = 1;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_SHOWOFF_COURSE, course);
            }
        }
    }
    int last = kCourseOrder[7].Course;
    if (Slot->Progress->Courses[last].RaceMedal < 3) {
        int opened = kVenueUntracked;
        if (!((Options->OpenCourses >> opened) & 1)) {
            Options->OpenCourses |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, opened);
            gUntrackedOpened = true;
        }
    }
    if (Slot->Progress->Courses[last].ShowoffMedal < 3) {
        int opened = kVenuePipedream;
        if (!((Options->OpenCourses >> opened) & 1)) {
            Options->OpenCourses |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, opened);
            gPipedreamOpened = true;
        }
    }
    if (medal == 0) {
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
        if (after >= riderBoard(rider, i).PointsToOpen) {
            if (!((Slot->Progress->OpenBoards >> i) & 1)) {
                Slot->Progress->OpenBoards |= 1 << i;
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
        gGameData.HasNewRank = true;
        if (level == 0) {
            Slot->Progress->OpenOutfits |= 0x40;
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", setupEntry__13cWorldCircuitii);
#ifdef SKIP_ASM
void cWorldCircuit::setupEntry(int index, int rider)
{
    if (Slot->Info->Rider != rider) {
        setupComputer(&gRiderRecords[rider], &Slot->Progress->Rivals[rider], &Roster->Entries[index]);
    } else {
        Slot->PadConfig = Options->Settings.PadConfigs[Slot->Id];
        setupPlayer(Slot, &Roster->Entries[index]);
        Roster->Entries[index].StartBoost = StartBoost;
    }
}
#endif

void cWorldCircuit::func_0016D0A8()
{
}

INCLUDE_ASM("main/raceprogress", checkQualified__13cWorldCircuit);
#ifdef SKIP_ASM
bool cWorldCircuit::checkQualified()
{
    bool result = Heat != RIVAL_RACE_LAST;
    for (int i = 0; i < Roster->Count; i++) {
        int rider = Roster->Entries[Results->Order[i]].Rider;
        if (rider == Slot->Info->Rider) {
            if (i == 0) {
                StartBoost = 0.83299613f;
            } else if (i == 1) {
                StartBoost = 0.33362994f;
            } else if (i == 2) {
                StartBoost = 0.16681497f;
            } else {
                result = false;
            }
        }
        if (i >= 3) {
            gRivalChoices[rider].InRace = RIVAL_TAKEN;
        }
    }
    if (Heat == RIVAL_RACE_LAST && !gRivalChoices[Slot->Info->Rider].InRace) {
        saveRelations();
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", addRivalPoints__13cWorldCircuiti);
#ifdef SKIP_ASM
void cWorldCircuit::addRivalPoints(int amount)
{
    tRiderProgress* extra = Slot->Progress;
    for (int i = 0; i < 12; i++) {
        extra->Rivals[i].PointsWon += amount;
    }
}
#endif

INCLUDE_ASM("main/raceprogress", setupShowoff__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::setupShowoff()
{
    Roster->Count = 1;
    Slot->PadConfig = Options->Settings.PadConfigs[Slot->Id];
    setupPlayer(Slot, &Roster->Entries[0]);
    Heat = RIVAL_RACE_LAST;
    int index;
    findShowoffOrder(Roster->Course, &index);
    Roster->HeatAndCourse = Heat + (index << 16);
    gRaceOpening.reset();
    gRaceOpening.chooseForRace(Slot->Info->Rider, Roster->Course, Roster->Mode, 3);
    gRaceOpening.chooseForRoster(Roster);
}
#endif

INCLUDE_ASM("main/raceprogress", setupRace__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::setupRace()
{
    int index;
    findRaceOrder(Roster->Course, &index);
    Roster->Count = 6;
    Roster->HeatAndCourse = Heat + (index << 16);
    if (Heat == RIVAL_RACE_FIRST) {
        tRaceRivals others[3];
        for (int i = 0; i < 3; i++) {
            gRaceOpening.reset();
            gRaceOpening.chooseForRace(Slot->Info->Rider, Roster->Course, Roster->Mode, i);
            others[i] = *gRaceOpening.getRivals();
        }
        for (int i = 0; i < 12; i++) {
            gRivalChoices[i].InRace = RIVAL_NO;
            for (int j = 0; j < 3; j++) {
                gRivalChoices[i].InHeats[j] = RIVAL_FREE;
            }
            for (int j = 0; j < 3; j++) {
                if (gRiderRecords[i].Rider == Slot->Info->Rider) {
                    gRivalChoices[i].InHeats[j] = RIVAL_NO;
                } else {
                    for (int k = 0; k < 5; k++) {
                        if (gRiderRecords[i].Rider == others[j].Riders[k]) {
                            gRivalChoices[i].InHeats[j] = RIVAL_NO;
                            for (int l = 0; l < j; l++) {
                                gRivalChoices[i].InHeats[l] = RIVAL_TAKEN;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    gRaceOpening.reset();
    gRaceOpening.chooseForRace(Slot->Info->Rider, Roster->Course, Roster->Mode, Heat);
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
        gRivalChoices[rivals->Riders[0]].InRace = RIVAL_NO;
        gRivalChoices[rivals->Riders[0]].InHeats[Heat] = RIVAL_NO;
    }
    if (rivals->Riders[1] != RIDER_COUNT) {
        riders[place + 1] = rivals->Riders[1];
        gRivalChoices[rivals->Riders[1]].InRace = RIVAL_NO;
        gRivalChoices[rivals->Riders[1]].InHeats[Heat] = RIVAL_NO;
    }
    for (int i = 0; i < 5; i++) {
        if (i != 0 && i != 1) {
            tRiderId rival = rivals->Riders[i];
            if (rival != RIDER_COUNT) {
                for (int j = 0; j < 6; j++) {
                    if (riders[j] == RIDER_COUNT) {
                        riders[j] = rival;
                        gRivalChoices[rival].InRace = RIVAL_NO;
                        gRivalChoices[rival].InHeats[Heat] = RIVAL_NO;
                        break;
                    }
                }
            }
        }
    }
    int weights[12];
    for (int i = 0; i < 12; i++) {
        if (!gRivalChoices[i].InRace && gRivalChoices[i].InHeats[Heat] == RIVAL_FREE) {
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
    gRaceOpening.chooseForRoster(Roster);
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

// Descriptive name: Set when the last showoff opened the course Pipedream..
bool gPipedreamOpened = false;
// Descriptive name: Set when the last race opened the course Untracked..
bool gUntrackedOpened = false;
int gNumPrizes = 0;
tPrize gPrizes[50] = { { 0 } };
tRivalChoice gRivalChoices[12] = { { { RIVAL_NO } } };
