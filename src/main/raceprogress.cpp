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

// Descriptive name: the venue of each index. The file's own table, as kMedalPoints: retail has both behind the type
// names, where GCC writes constants that no other file sees.
const tVenue kVenues[10] = {
    kVenueGaribaldi, kVenueSnowdream, kVenueElysiumAlps, kVenueMesablanca, kVenueMerquryCity,
    kVenueTokyoMegaplex, kVenueAlohaIceJam, kVenueAlaska, kVenueUntracked, kVenuePipedream,
};
#endif

// Descriptive names: whether a rider can still be picked at random as a rival, for each of the three heats and for the
// whole race.
enum tRivalState { RIVAL_NO, RIVAL_TAKEN, RIVAL_FREE };
struct tRivalChoice {
    /* 0x0 */ tRivalState InHeats[3];
    /* 0xC */ tRivalState InRace;
};

#ifdef SKIP_ASM
// Descriptive name: Which riders can still be chosen as rivals.
extern tRivalChoice gRivalChoices[RIDER_COUNT];

// Descriptive name: the points of each tMedal.
const int kMedalPoints[4] = { 15, 10, 5, 0 };

// Descriptive name: adds a prize to the list. A macro: as an inline function it gives other code where the arguments
// are constants.
#define ADD_PRIZE(player, kind, index)     \
    gPrizes[gNumPrizes].Player = (player); \
    gPrizes[gNumPrizes].Kind = (kind);     \
    gPrizes[gNumPrizes].Index = (index);   \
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
        if (score >= order->MedalLimits[i]) {
            return i;
        }
    }
    return kMedalNone;
}
#endif

INCLUDE_ASM("main/raceprogress", getRaceMedal__Fi);
#ifdef SKIP_ASM
int getRaceMedal(int place)
{
    int medal = kMedalNone;
    if (place <= kMedalBronze) {
        medal = place;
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
    for (int i = 0; i < RIDER_COUNT; i++) {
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
inline void cWorldCircuit::givePrizes(int oldPoints, int newPoints, int medal)
{
    addPrizes(oldPoints, newPoints, medal);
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
        givePrizes(0, 0, kMedalNone);
    } else {
        int oldMedal;
        int medal = kMedalNone;
        if (Roster->Mode == kGameModeCircuitShowoff) {
            oldMedal = Slot->Progress->Courses[Roster->Course].ShowoffMedal;
            medal = getShowoffMedal(Results->Records[0].TotalPoints, Roster->Course);
        } else {
            oldMedal = Slot->Progress->Courses[Roster->Course].RaceMedal;
            for (int i = 0; i < Roster->Count; i++) {
                if (Roster->Entries[Results->Order[i]].SlotId >= 0) {
                    medal = getRaceMedal(i);
                    break;
                }
            }
        }
        int gain = kMedalPoints[medal] - kMedalPoints[oldMedal];
        int oldPoints = Slot->Progress->RacePoints + Slot->Progress->ShowoffPoints;
        if (medal < oldMedal) {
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
            // Never more points than the stats can still take; just as many once every medal is gold.
            int pointsToMax = 0;
            for (int i = 0; i < 4; i++) {
                pointsToMax += gRiderRecords[Slot->Info->Rider].StatScale[i] - Slot->Progress->ScaledStats[i];
            }
            if (pointsToMax < Slot->Progress->ScaledPoints) {
                Slot->Progress->ScaledPoints = pointsToMax;
            } else {
                bool allGold = true;
                for (int i = 0; i < 8; i++) {
                    if (Slot->Progress->Courses[kCourseOrder[i].Course].RaceMedal != kMedalGold) {
                        allGold = false;
                        break;
                    }
                }
                if (allGold) {
                    for (int i = 0; i < 8; i++) {
                        if (Slot->Progress->Courses[kShowoffCourseOrder[i].Course].ShowoffMedal != kMedalGold) {
                            allGold = false;
                            break;
                        }
                    }
                    if (allGold) {
                        Slot->Progress->ScaledPoints = pointsToMax;
                    }
                }
            }
        }
        givePrizes(oldPoints, Slot->Progress->RacePoints + Slot->Progress->ShowoffPoints, medal);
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
            int otherSlotId = entries[j].SlotId;
            if (otherSlotId >= 0) {
                if (Heat != RIVAL_RACE_FIRST && RivalAnger[rider] >= 0) {
                    entry->Opinions[j].Anger = RivalAnger[rider];
                } else {
                    entry->Opinions[j].Anger = slots[gGameData.findSlot(otherSlotId)].Progress->Rivals[rider].Anger;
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
void keepRelations(cWorldCircuit* circuit, int count, tRosterEntry* entries)
{
    int player = -1;
    int i;
    for (i = 0; i < count; i++) {
        tRosterEntry* entry = &entries[i];
        if (entry->SlotId >= 0) {
            player = i;
        }
    }
    gGameData.findSlot(entries[player].SlotId);
    for (i = 0; i < count; i++) {
        if (i != player) {
            circuit->RivalAnger[entries[i].Rider] = cAppMan::TheAppMan->Game->AI->Boarders[i]->Slots[player].Unknown10;
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", saveRelations__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::saveRelations()
{
    int slot = gGameData.findSlot(Slot->Id);
    for (int i = 0; i < RIDER_COUNT; i++) {
        if (RivalAnger[i] >= 0) {
            gGameData.Slots[slot].Progress->Rivals[i].Anger = RivalAnger[i];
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
void cWorldCircuit::addPrizes(int oldPoints, int newPoints, int medal)
{
    if (medal != kMedalNone) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_MEDAL, medal);
    }
    // Each page of the trick book opens an outfit, and the whole book the last board. First the prizes are listed...
    for (int i = 0; i < 4; i++) {
        if (gGameData.isSlotUsed(i)) {
            int completePages = 0;
            tRiderProgress* progress = gGameData.getProgress(gGameData.getSlotId(i));
            tTrickBook* trickBook = &progress->TrickBook;
            if (trickBook->isPageComplete(0)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 1))) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 1);
                }
            }
            if (trickBook->isPageComplete(1)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 2))) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 2);
                }
            }
            if (trickBook->isPageComplete(2)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 3))) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 3);
                }
            }
            if (trickBook->isPageComplete(3)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 4))) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 4);
                }
            }
            if (trickBook->isPageComplete(4)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 5))) {
                    ADD_PRIZE(i, PRIZE_KIND_OUTFIT, 5);
                }
            }
            if (trickBook->isPageComplete(5)) {
                completePages++;
                if (completePages == 6 && !progress->TrickBook.IsComplete) {
                    ADD_PRIZE(i, PRIZE_KIND_TRICK_BOOK_COMPLETED, gGameData.getRiderId(gGameData.getSlotId(i)));
                }
            }
            int newTricks = gGameData.countNew(gGameData.getSlotId(i));
            if (newTricks > 0) {
                ADD_PRIZE(i, PRIZE_KIND_TRICK_BOOK, newTricks);
            }
        }
    }
    // ... then they are opened.
    for (int i = 0; i < 4; i++) {
        if (gGameData.isSlotUsed(i)) {
            int completePages = 0;
            tRiderProgress* progress = gGameData.getProgress(gGameData.getSlotId(i));
            tTrickBook* trickBook = &progress->TrickBook;
            if (trickBook->isPageComplete(0)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 1))) {
                    progress->OpenOutfits |= 1 << 1;
                }
            }
            if (trickBook->isPageComplete(1)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 2))) {
                    progress->OpenOutfits |= 1 << 2;
                }
            }
            if (trickBook->isPageComplete(2)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 3))) {
                    progress->OpenOutfits |= 1 << 3;
                }
            }
            if (trickBook->isPageComplete(3)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 4))) {
                    progress->OpenOutfits |= 1 << 4;
                }
            }
            if (trickBook->isPageComplete(4)) {
                completePages++;
                if (!(progress->OpenOutfits & (1 << 5))) {
                    progress->OpenOutfits |= 1 << 5;
                }
            }
            if (trickBook->isPageComplete(5)) {
                completePages++;
                if (completePages == 6) {
                    progress->TrickBook.IsComplete = 1;
                    if (!(Slot->Progress->OpenBoards & (1 << 11))) {
                        Slot->Progress->OpenBoards |= 1 << 11;
                    }
                }
            }
        }
    }
    if (oldPoints == newPoints) {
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
    if (Slot->Progress->Courses[last].RaceMedal < kMedalNone) {
        int opened = kVenueUntracked;
        if (!((Options->OpenCourses >> opened) & 1)) {
            Options->OpenCourses |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, opened);
            gUntrackedOpened = true;
        }
    }
    if (Slot->Progress->Courses[last].ShowoffMedal < kMedalNone) {
        int opened = kVenuePipedream;
        if (!((Options->OpenCourses >> opened) & 1)) {
            Options->OpenCourses |= 1 << opened;
            ADD_PRIZE(Slot->Id, PRIZE_KIND_COURSE, opened);
            gPipedreamOpened = true;
        }
    }
    if (medal == kMedalGold) {
        for (int i = 0; i < RIDER_COUNT; i++) {
            int opened = kFrontEndRiderOrder[i];
            if (!((Options->OpenRiders >> opened) & 1)) {
                Options->OpenRiders |= 1 << opened;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_CHARACTER, opened);
                break;
            }
        }
    }
    for (int i = 0; i < RIDER_COUNT; i++) {
        if (newPoints >= riderBoard(rider, i).PointsToOpen) {
            if (!((Slot->Progress->OpenBoards >> i) & 1)) {
                Slot->Progress->OpenBoards |= 1 << i;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_BOARD, i);
            }
        }
    }
    int rank = -1;
    if (newPoints >= 240 && oldPoints < 240) {
        rank = 0;
    }
    if (newPoints >= 200 && oldPoints < 200) {
        rank = 1;
    }
    if (newPoints >= 160 && oldPoints < 160) {
        rank = 2;
    }
    if (newPoints >= 120 && oldPoints < 120) {
        rank = 3;
    }
    if (newPoints >= 90 && oldPoints < 90) {
        rank = 4;
    }
    if (newPoints >= 60 && oldPoints < 60) {
        rank = 5;
    }
    if (newPoints >= 35 && oldPoints < 35) {
        rank = 6;
    }
    if (newPoints >= 20 && oldPoints < 20) {
        rank = 7;
    }
    if (newPoints >= 5 && oldPoints < 5) {
        rank = 8;
    }
    if (newPoints >= 0 && oldPoints < 0) {
        rank = 9;
    }
    if (rank >= 0) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_STATUS_LEVEL, rank);
        gGameData.HasNewRank = true;
        if (rank == 0) {
            Slot->Progress->OpenOutfits |= 1 << 6;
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
    for (int i = 0; i < RIDER_COUNT; i++) {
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
    gRaceOpening.chooseForRace(Slot->Info->Rider, Roster->Course, Roster->Mode, RIVAL_RACE_NONE);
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
        tRaceRivals heatRivals[3];
        for (int i = 0; i < 3; i++) {
            gRaceOpening.reset();
            gRaceOpening.chooseForRace(Slot->Info->Rider, Roster->Course, Roster->Mode, i);
            heatRivals[i] = *gRaceOpening.getRivals();
        }
        for (int i = 0; i < RIDER_COUNT; i++) {
            gRivalChoices[i].InRace = RIVAL_NO;
            for (int j = 0; j < 3; j++) {
                gRivalChoices[i].InHeats[j] = RIVAL_FREE;
            }
            for (int j = 0; j < 3; j++) {
                if (gRiderRecords[i].Rider == Slot->Info->Rider) {
                    gRivalChoices[i].InHeats[j] = RIVAL_NO;
                } else {
                    for (int k = 0; k < 5; k++) {
                        if (gRiderRecords[i].Rider == heatRivals[j].Riders[k]) {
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
    int weights[RIDER_COUNT];
    for (int i = 0; i < RIDER_COUNT; i++) {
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
            for (int j = 0; j < RIDER_COUNT; j++) {
                if (weights[j] > most) {
                    most = weights[j];
                    rider = static_cast<tRiderId>(j);
                }
            }
            if (rider == RIDER_COUNT) {
                for (int j = 0; j < RIDER_COUNT; j++) {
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

#include "main/raceprogress.h"

tRiderId kFrontEndRiderOrder[RIDER_COUNT] = {
    RIDER_MAC, RIDER_MOBY, RIDER_ELISE, RIDER_EDDIE, RIDER_BRODI, RIDER_ZOE,
    RIDER_JP, RIDER_KAORI, RIDER_MARISOL, RIDER_PSYMON, RIDER_SEEIAH, RIDER_LUTHER,
};
tCourseOrder kCourseOrder[8] = {
    { kVenueGaribaldi, { 1, 2, 3 } },
    { kVenueSnowdream, { 1, 2, 3 } },
    { kVenueElysiumAlps, { 1, 2, 3 } },
    { kVenueMesablanca, { 1, 2, 3 } },
    { kVenueMerquryCity, { 1, 2, 3 } },
    { kVenueTokyoMegaplex, { 1, 2, 3 } },
    { kVenueAlohaIceJam, { 1, 2, 3 } },
    { kVenueAlaska, { 1, 2, 3 } },
};
tCourseOrder kShowoffCourseOrder[8] = {
    { kVenueGaribaldi, { 55000, 40000, 25000 } },
    { kVenueSnowdream, { 95000, 65000, 35000 } },
    { kVenueElysiumAlps, { 225000, 150000, 75000 } },
    { kVenueMesablanca, { 225000, 150000, 75000 } },
    { kVenueMerquryCity, { 275000, 175000, 125000 } },
    { kVenueTokyoMegaplex, { 350000, 225000, 100000 } },
    { kVenueAlohaIceJam, { 175000, 115000, 75000 } },
    { kVenueAlaska, { 500000, 300000, 150000 } },
};

bool gPipedreamOpened = false;
bool gUntrackedOpened = false;
int gNumPrizes = 0;
tPrize gPrizes[50] = { { 0 } };
tRivalChoice gRivalChoices[RIDER_COUNT] = { { { RIVAL_NO } } };
