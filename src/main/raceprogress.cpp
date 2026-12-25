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

// How many venues the three tables have. Extern, as other files read it.
extern const int kNumRaceVenues = 8;
extern const int kNumShowoffVenues = 8;
extern const int kNumVenues = 10;

// Descriptive name: the venue of each index. The file's own table, as kMedalPoints.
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

// Descriptive name: how many courses the circuit has, for the races and for the showoffs alike.
enum { kNumCircuitCourses = 8 };
// Descriptive name: the points of each tMedal.

const int kMedalPoints[4] = { 15, 10, 5, 0 };

// Descriptive name: adds a prize to the list. A macro, as an inline function doesn't match.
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
    for (*index = 0; *index < kNumCircuitCourses; (*index)++) {
        if (kCourseOrder[*index].Course == course) {
            return &kCourseOrder[*index];
        }
    }
    return &kCourseOrder[kNumCircuitCourses - 1];
}
#endif

INCLUDE_ASM("main/raceprogress", findShowoffOrder__FiPi);
#ifdef SKIP_ASM
tCourseOrder* findShowoffOrder(int course, int* index)
{
    for (*index = 0; *index < kNumCircuitCourses; (*index)++) {
        if (kShowoffCourseOrder[*index].Course == course) {
            return &kShowoffCourseOrder[*index];
        }
    }
    return &kShowoffCourseOrder[kNumCircuitCourses - 1];
}
#endif

INCLUDE_ASM("main/raceprogress", getShowoffMedal__Fii);
#ifdef SKIP_ASM
int getShowoffMedal(int score, int course)
{
    // Pipedream isn't one of the circuit's courses, so that kShowoffCourseOrder has no limits for it.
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
    Heat = kHeat_QuarterFinal;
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
        return index == kNumCircuitCourses - 1;
    }
    if (Roster->Mode == kGameModeCircuitShowoff) {
        findShowoffOrder(Roster->Course, &index);
        return index == kNumCircuitCourses - 1;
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
    Heat = kHeat_QuarterFinal;
}
#endif

INCLUDE_ASM("main/raceprogress", restartHeats__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::restartHeats()
{
    Heat = kHeat_QuarterFinal;
}
#endif

INCLUDE_ASM("main/raceprogress", endRace__13cWorldCircuit);
#ifdef SKIP_ASM
// Descriptive name: gives the prizes and notes whether there were any.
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
        (Roster->Mode == kGameModeCircuitRace && Heat != kHeat_Final)) {
        givePrizes(0, 0, kMedalNone);
    } else {
        // The medal of this race and the one the player had. A better one gives the points between the two.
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
            for (int i = 0; i < kNumStats; i++) {
                pointsToMax += gRiderRecords[Slot->Info->Rider].StatScale[i] - Slot->Progress->ScaledStats[i];
            }
            if (pointsToMax < Slot->Progress->ScaledPoints) {
                Slot->Progress->ScaledPoints = pointsToMax;
            } else {
                bool allGold = true;
                for (int i = 0; i < kNumCircuitCourses; i++) {
                    if (Slot->Progress->Courses[kCourseOrder[i].Course].RaceMedal != kMedalGold) {
                        allGold = false;
                        break;
                    }
                }
                if (allGold) {
                    for (int i = 0; i < kNumCircuitCourses; i++) {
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
                if (Heat != kHeat_QuarterFinal && RivalAnger[rider] >= 0) {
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
    if (Heat == kHeat_QuarterFinal) {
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
    gGameData.findSlot(entries[player].SlotId); // the original doesn't use the result
    for (i = 0; i < count; i++) {
        if (i != player) {
            circuit->RivalAnger[entries[i].Rider] = cAppMan::TheAppMan->Game->AI->Boarders[i]->Slots[player].Anger;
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
            Heat = static_cast<tHeat>(Heat + 1);
            setupRace();
            return NEXT_RACE;
        }
    } else {
        func_0016D0A8();
    }
    Heat = kHeat_QuarterFinal;
    return NEXT_FRONT_END;
}
#endif

INCLUDE_ASM("main/raceprogress", addPrizes__13cWorldCircuitiii);
#ifdef SKIP_ASM
// Descriptive names: a page of the trick book opens the outfit after its own number. The first notes it as a prize, the
// second opens it.
#define LIST_PAGE_OUTFIT(player, book, page, progress, completePages) \
    if ((book)->isPageComplete(page)) {                               \
        completePages++;                                              \
        if (!((progress)->OpenOutfits & (1 << ((page) + 1)))) {       \
            ADD_PRIZE(player, PRIZE_KIND_OUTFIT, (page) + 1);         \
        }                                                             \
    }
#define OPEN_PAGE_OUTFIT(book, page, progress, completePages)   \
    if ((book)->isPageComplete(page)) {                         \
        completePages++;                                        \
        if (!((progress)->OpenOutfits & (1 << ((page) + 1)))) { \
            (progress)->OpenOutfits |= 1 << ((page) + 1);       \
        }                                                       \
    }

// Descriptive name: whether the points went from below a limit to it or past it.
#define IS_REACHED(limit, oldPoints, newPoints) ((newPoints) >= (limit) && (oldPoints) < (limit))

// Lists what the race has given and opens it. The trick books count for every player, the rest for the circuit's own.
void cWorldCircuit::addPrizes(int oldPoints, int newPoints, int medal)
{
    if (medal != kMedalNone) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_MEDAL, medal);
    }
    // Each of the trick book's first five pages opens an outfit, and the whole book a board. First these prizes are listed.
    for (int i = 0; i < kNumPlayerSlots; i++) {
        if (gGameData.isSlotUsed(i)) {
            int completePages = 0;
            tRiderProgress* progress = gGameData.getProgress(gGameData.getSlotId(i));
            tTrickBook* trickBook = &progress->TrickBook;
            LIST_PAGE_OUTFIT(i, trickBook, 0, progress, completePages);
            LIST_PAGE_OUTFIT(i, trickBook, 1, progress, completePages);
            LIST_PAGE_OUTFIT(i, trickBook, 2, progress, completePages);
            LIST_PAGE_OUTFIT(i, trickBook, 3, progress, completePages);
            LIST_PAGE_OUTFIT(i, trickBook, 4, progress, completePages);
            if (trickBook->isPageComplete(kNumTrickBookPages - 1)) {
                completePages++;
                if (completePages == kNumTrickBookPages && !progress->TrickBook.IsComplete) {
                    ADD_PRIZE(i, PRIZE_KIND_TRICK_BOOK_COMPLETED, gGameData.getRiderId(gGameData.getSlotId(i)));
                }
            }
            int newTricks = gGameData.countNew(gGameData.getSlotId(i));
            if (newTricks > 0) {
                ADD_PRIZE(i, PRIZE_KIND_TRICK_BOOK, newTricks);
            }
        }
    }
    // Then what they stand for is opened.
    for (int i = 0; i < kNumPlayerSlots; i++) {
        if (gGameData.isSlotUsed(i)) {
            int completePages = 0;
            tRiderProgress* progress = gGameData.getProgress(gGameData.getSlotId(i));
            tTrickBook* trickBook = &progress->TrickBook;
            OPEN_PAGE_OUTFIT(trickBook, 0, progress, completePages);
            OPEN_PAGE_OUTFIT(trickBook, 1, progress, completePages);
            OPEN_PAGE_OUTFIT(trickBook, 2, progress, completePages);
            OPEN_PAGE_OUTFIT(trickBook, 3, progress, completePages);
            OPEN_PAGE_OUTFIT(trickBook, 4, progress, completePages);
            if (trickBook->isPageComplete(kNumTrickBookPages - 1)) {
                completePages++;
                if (completePages == kNumTrickBookPages) {
                    progress->TrickBook.IsComplete = 1;
                    if (!(Slot->Progress->OpenBoards & (1 << kTrickBookBoard))) {
                        Slot->Progress->OpenBoards |= 1 << kTrickBookBoard;
                    }
                }
            }
        }
    }
    if (oldPoints == newPoints) {
        return;
    }
    // New points: the next course opens, in the list of the race's kind.
    int rider = Slot->Info->Rider;
    int course = Roster->Course;
    if (Roster->Mode == kGameModeCircuitRace) {
        int index;
        findRaceOrder(course, &index);
        if (index < kNumRaceVenues - 1) {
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
        if (index < kNumShowoffVenues - 1) {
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
    // A medal on the last course opens Untracked in a race and Pipedream in a showoff.
    int last = kCourseOrder[kNumRaceVenues - 1].Course;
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
    // A gold medal opens the next rider.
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
    // The points open the rider's boards.
    for (int i = 0; i < kNumBoards; i++) {
        if (newPoints >= riderBoard(rider, i).PointsToOpen) {
            if (!((Slot->Progress->OpenBoards >> i) & 1)) {
                Slot->Progress->OpenBoards |= 1 << i;
                ADD_PRIZE(Slot->Id, PRIZE_KIND_BOARD, i);
            }
        }
    }
    // The rank that the new points reach, if any.
    int rank = -1;
    if (IS_REACHED(kRankPoints_0, oldPoints, newPoints)) {
        rank = 0;
    }
    if (IS_REACHED(kRankPoints_1, oldPoints, newPoints)) {
        rank = 1;
    }
    if (IS_REACHED(kRankPoints_2, oldPoints, newPoints)) {
        rank = 2;
    }
    if (IS_REACHED(kRankPoints_3, oldPoints, newPoints)) {
        rank = 3;
    }
    if (IS_REACHED(kRankPoints_4, oldPoints, newPoints)) {
        rank = 4;
    }
    if (IS_REACHED(kRankPoints_5, oldPoints, newPoints)) {
        rank = 5;
    }
    if (IS_REACHED(kRankPoints_6, oldPoints, newPoints)) {
        rank = 6;
    }
    if (IS_REACHED(kRankPoints_7, oldPoints, newPoints)) {
        rank = 7;
    }
    if (IS_REACHED(kRankPoints_8, oldPoints, newPoints)) {
        rank = 8;
    }
    if (IS_REACHED(kRankPoints_9, oldPoints, newPoints)) {
        rank = 9;
    }
    if (rank >= 0) {
        ADD_PRIZE(Slot->Id, PRIZE_KIND_STATUS_LEVEL, rank);
        gGameData.HasNewRank = true;
        if (rank == 0) {
            Slot->Progress->OpenOutfits |= 1 << kTopRankOutfit;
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
    bool qualified = Heat != kHeat_Final;
    for (int i = 0; i < Roster->Count; i++) {
        int rider = Roster->Entries[Results->Order[i]].Rider;
        if (rider == Slot->Info->Rider) {
            // The first starts in the middle of the bar's top level, the second at the medium one, the third halfway to it.
            if (i == 0) {
                StartBoost = (kBoostLevelHigh + 1.0f) / 2.0f;
            } else if (i == 1) {
                StartBoost = kBoostLevelMedium;
            } else if (i == 2) {
                StartBoost = kBoostLevelMedium / 2.0f;
            } else {
                qualified = false;
            }
        }
        if (i >= 3) {
            gRivalChoices[rider].InRace = RIVAL_TAKEN;
        }
    }
    if (Heat == kHeat_Final && !gRivalChoices[Slot->Info->Rider].InRace) {
        saveRelations();
    }
    return qualified;
}
#endif

INCLUDE_ASM("main/raceprogress", addRivalPoints__13cWorldCircuiti);
#ifdef SKIP_ASM
void cWorldCircuit::addRivalPoints(int amount)
{
    tRiderProgress* progress = Slot->Progress;
    for (int i = 0; i < RIDER_COUNT; i++) {
        progress->Rivals[i].PointsWon += amount;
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
    Heat = kHeat_Final;
    int index;
    findShowoffOrder(Roster->Course, &index);
    Roster->HeatAndCourse = Heat + (index << 16);
    gRaceOpening.reset();
    gRaceOpening.chooseForRace(Slot->Info->Rider, Roster->Course, Roster->Mode, kHeat_None);
    gRaceOpening.chooseForRoster(Roster);
}
#endif

INCLUDE_ASM("main/raceprogress", setupRace__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::setupRace()
{
    int index;
    findRaceOrder(Roster->Course, &index);
    Roster->Count = kMaxRiders;
    Roster->HeatAndCourse = Heat + (index << 16);
    // Before the first heat: the riders that a heat's opening asks for can't be picked at random, there or in an earlier heat.
    if (Heat == kHeat_QuarterFinal) {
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
                    for (int k = 0; k < kNumRaceRivals; k++) {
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
    // The rivals that this heat's opening asks for.
    gRaceOpening.reset();
    gRaceOpening.chooseForRace(Slot->Info->Rider, Roster->Course, Roster->Mode, Heat);
    tRaceRivals* rivals = gRaceOpening.getRivals();
    tRiderId riders[kMaxRiders];
    for (int i = 0; i < kMaxRiders; i++) {
        riders[i] = RIDER_COUNT;
    }
    // The player starts between the first two rivals, and never third or fourth on Alaska.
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
    // The other rivals take the first places that are free.
    for (int i = 0; i < kNumRaceRivals; i++) {
        if (i != 0 && i != 1) {
            tRiderId rival = rivals->Riders[i];
            if (rival != RIDER_COUNT) {
                for (int j = 0; j < kMaxRiders; j++) {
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
    // The rest at random: each rider still free draws a number, and the highest ride.
    int weights[RIDER_COUNT];
    for (int i = 0; i < RIDER_COUNT; i++) {
        if (!gRivalChoices[i].InRace && gRivalChoices[i].InHeats[Heat] == RIVAL_FREE) {
            weights[i] = BXrand() % 10000;
        } else {
            weights[i] = -1;
        }
    }
    int used = 0;
    for (int i = 0; i < kMaxRiders; i++) {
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
            // With nobody left to draw from: the first rider who isn't in this race yet.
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
    for (int i = 0; i < kMaxRiders; i++) {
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
