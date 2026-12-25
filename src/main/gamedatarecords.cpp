#include "common.h"
#ifdef SKIP_ASM
#include "main/game.h"
#include "ai/boarder.h"
#include "main/gamedata.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "replay/replay.h"
#include "ui/overlaycolours.h"
#include "main/gamedatarecords.h"
#endif

INCLUDE_ASM("main/gamedatarecords", freeReplayFile__9cGameData);
#ifdef SKIP_ASM
void cGameData::freeReplayFile()
{
    REAL__MEM_free(ReplayFile);
    ReplayFile = 0;
}
#endif

INCLUDE_ASM("main/gamedatarecords", useReplayRoster__9cGameData);
#ifdef SKIP_ASM
// Descriptive name: copies memory and returns the destination, as memcpy. useReplayRoster doesn't match without the result.
inline void* copyMemory(void* dest, const void* source, unsigned int size)
{
    MEM_copy(dest, source, size);
    return dest;
}

void cGameData::useReplayRoster()
{
    IsReplayLoaded = true;
    copyMemory(&Roster, ReplayFile, sizeof(Roster));
}
#endif

INCLUDE_ASM("main/gamedatarecords", loadReplay__9cGameData);
#ifdef SKIP_ASM
// Loads the replay, which follows the roster in its file, and frees the file.
void cGameData::loadReplay()
{
    if (ReplayFile) {
        char* savedReplay = static_cast<char*>(ReplayFile) + sizeof(Roster);
        cAppMan::TheAppMan->Game->Replay->load(&savedReplay);
        freeReplayFile();
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", init__12tRecordTableibi);
#ifdef SKIP_ASM
void tRecordTable::init(int highestIsBest, bool areTimes, int count)
{
    HighestIsBest = highestIsBest;
    AreTimes = areTimes;
    Count = count;
    for (int i = 0; i < 5; i++) {
        tRecordEntry* entry = &Entries[i];
        entry->Name[0] = 0;
        entry->Value = 0;
        entry->Rider = BXrand() % RIDER_COUNT;
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", insertRecord__FP12tRecordTableiPC12tRecordEntry);
#ifdef SKIP_ASM
// Descriptive name: puts an entry in its place by its value; returns where, or 0 if it isn't good enough.
tRecordEntry* insertRecord(tRecordTable* table, int value, const tRecordEntry* entry)
{
    for (int i = 0; i < table->Count; i++) {
        tRecordEntry* place = &table->Entries[i];
        if (table->HighestIsBest ? place->Value < value : value < place->Value) {
            for (int j = table->Count - 2; j >= i; j--) {
                table->Entries[j + 1] = table->Entries[j];
            }
            *place = *entry;
            place->Value = value;
            return place;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedatarecords", setupStatPoints__9cGameData);
#ifdef SKIP_ASM
// The points of the pads' riders, their stats and what these can be raised to.
void cGameData::setupStatPoints()
{
    for (int i = 0; i < kNumPlayerSlots; i++) {
        if (Slots[i].Id >= 0) {
            tRiderProgress* progress = Slots[i].Progress;
            PointScale[i] = progress->ScaledPoints;
            AvailablePoints[i] = static_cast<int>(PointScale[i] * kShownShare + 0.5f);
            MaxPoints[i] = AvailablePoints[i];
            if (gCheatMaxAttrib) {
                AvailablePoints[i] = 0;
                MaxPoints[i] = 0;
            }
            // The stats start from what the rider has. The most is given by the rider's record.
            int total = 0;
            for (int j = 0; j < kNumStats; j++) {
                MinStats[i][j] = progress->Stats[j];
                CurrentStats[i][j] = MinStats[i][j];
                MaxStats[i][j] = static_cast<int>(gRiderRecords[Slots[i].Info->Rider].StatScale[j] * kShownShare + 0.5f);
                if (gCheatMaxAttrib) {
                    CurrentStats[i][j] = MaxStats[i][j];
                    MinStats[i][j] = MaxStats[i][j];
                }
                total += MaxStats[i][j] - CurrentStats[i][j];
            }
            // Never more points than the stats can still take.
            if (total < MaxPoints[i]) {
                MaxPoints[i] = total;
                AvailablePoints[i] = total;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", resetTrickBooks__9cGameData);
#ifdef SKIP_ASM
void cGameData::resetTrickBooks()
{
    // A mistake of the original: there are only 12 riders, so that this also writes into the third player's name.
    for (int i = 0; i < 13; i++) {
        Options.RiderProgress[i].TrickBook.Rider = i;
        Options.RiderProgress[i].TrickBook.Unknown04 = 0;
        Options.RiderProgress[i].TrickBook.Done = 0;
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", updateRiderRecords__9cGameDataiG12tRiderResulti);
#ifdef SKIP_ASM
// Keeps a rider's bests, and the course each was made on.
void cGameData::updateRiderRecords(int rider, tRiderResult results, int course)
{
    if (Options.RiderProgress[rider].Bests.MostFrags.Value < results.NumFrags) {
        Options.RiderProgress[rider].Bests.MostFrags.Value = results.NumFrags;
        Options.RiderProgress[rider].Bests.MostFrags.Track = static_cast<tCourseId>(course);
    }
    if (Options.RiderProgress[rider].Bests.MostWipeouts.Value < results.NumWipeouts) {
        Options.RiderProgress[rider].Bests.MostWipeouts.Value = results.NumWipeouts;
        Options.RiderProgress[rider].Bests.MostWipeouts.Track = static_cast<tCourseId>(course);
    }
    if (Options.RiderProgress[rider].Bests.MostTricks.Value < results.NumTricksLanded) {
        Options.RiderProgress[rider].Bests.MostTricks.Value = results.NumTricksLanded;
        Options.RiderProgress[rider].Bests.MostTricks.Track = static_cast<tCourseId>(course);
    }
    if (Options.RiderProgress[rider].Bests.MostUberTricks.Value < results.NumUberTricks) {
        Options.RiderProgress[rider].Bests.MostUberTricks.Value = results.NumUberTricks;
        Options.RiderProgress[rider].Bests.MostUberTricks.Track = static_cast<tCourseId>(course);
    }
    if (Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Air].Value < results.BiggestAirTime) {
        Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Air].Value = results.BiggestAirTime;
        Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Air].Track = static_cast<tCourseId>(course);
    }
    if (Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Grab].Value < results.BiggestGrabTime) {
        Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Grab].Value = results.BiggestGrabTime;
        Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Grab].Track = static_cast<tCourseId>(course);
    }
    if (Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Rail].Value < results.BiggestRailTime) {
        Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Rail].Value = results.BiggestRailTime;
        Options.RiderProgress[rider].Bests.LongestTimes[kLongestTime_Rail].Track = static_cast<tCourseId>(course);
    }
    for (int i = 0; i < 6; i++) {
        if (results.TricksAtLevel[i] > Options.RiderProgress[rider].Bests.MostTricksAtLevel[i].Value) {
            Options.RiderProgress[rider].Bests.MostTricksAtLevel[i].Value = results.TricksAtLevel[i];
            Options.RiderProgress[rider].Bests.MostTricksAtLevel[i].Track = static_cast<tCourseId>(course);
        }
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", addRaceTime__9cGameDataiii);
#ifdef SKIP_ASM
void cGameData::addRaceTime(int rider, int course, int time)
{
    if (time < Options.RiderProgress[rider].BestRaceTimes[course] ||
        Options.RiderProgress[rider].BestRaceTimes[course] == -1) {
        Options.RiderProgress[rider].BestRaceTimes[course] = time;
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", addShowoffScore__9cGameDataiii);
#ifdef SKIP_ASM
void cGameData::addShowoffScore(int rider, int course, int score)
{
    if (Options.RiderProgress[rider].BestShowoffScores[course] < score) {
        Options.RiderProgress[rider].BestShowoffScores[course] = score;
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", countRide__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::countRide(int rider, int course)
{
    Options.RiderProgress[rider].Bests.TimesRidden[course]++;
}
#endif

INCLUDE_ASM("main/gamedatarecords", hasLastOutfit__9cGameDatai);
#ifdef SKIP_ASM
bool cGameData::hasLastOutfit(int id)
{
    return getOutfit(id) == kNumOutfits - 1;
}
#endif

INCLUDE_ASM("main/gamedatarecords", setSinglePad__9cGameDatai);
#ifdef SKIP_ASM
void cGameData::setSinglePad(int pad)
{
    int i;
    for (i = 0; i < kNumPlayerSlots; i++) {
        gGameData.clearSlot(i);
    }
    gGameData.setupSlot(0, pad, 0);
    // Unless the pad has a rider in the race already, the players' riders are given to it and to a second pad.
    for (i = 0; i < gGameData.getRoster()->Count; i++) {
        if (gGameData.getRoster()->Entries[i].SlotId == pad) {
            break;
        }
    }
    if (i >= gGameData.getRoster()->Count) {
        int pads[2];
        pads[0] = pad;
        pads[1] = 0;
        if (pad == 0) {
            pads[1] = 1;
        }
        int next = 0;
        for (i = 0; i < gGameData.getRoster()->Count; i++) {
            if (gGameData.getRoster()->Entries[i].SlotId != -1) {
                gGameData.getRoster()->Entries[i].SlotId = pads[next++];
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedatarecords", _GLOBAL_$D$freeReplayFile__9cGameData);

INCLUDE_ASM("main/gamedatarecords", _GLOBAL_$I$freeReplayFile__9cGameData);
#ifdef SKIP_ASM
cGameData gGameData; // its constructor and the colours make the initialiser
tHiScoreRecord gBeatenRecords[5] = { { 0 } };
#endif
