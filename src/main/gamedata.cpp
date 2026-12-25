// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/gamedata.h"
#include "realmem.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "sound/bxaudio.h"
#include "ai/boarder.h"
#include "main/memcard.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "main/lessonman.h"
#include "camera/camera.h"
#include "ui/overlayman_callees.h"
#include "string.h"
#include "bx/bxutil.h"
#include "ssort.h"
#include <stdio.h>
#include "ai/aggressionmanager.h"
#include "main/raceprogress.h"
#include "main/gamedatarecords.h"
#include "main/textids.h"

// Descriptive name: the locale text with this id.
static inline const unsigned short* getText(int id)
{
    return LOCALE_getstr(cAppMan::TheAppMan->TextTable, id);
}
#endif

INCLUDE_ASM("main/gamedata", init__9cGameData);
#ifdef SKIP_ASM
void cGameData::init()
{
    if (!gpAggressionManager) {
        gpAggressionManager = new ("Aggression Manager", 0) cAggressionManager;
        gpAggressionManager->initRelations();
    }
    resetOptions();
    setupStatPoints();
    ReplayPad = 0;
    NextScreen = NEXT_INTRO;
}
#endif

INCLUDE_ASM("main/gamedata", resetRivalRace__9cGameData);
#ifdef SKIP_ASM
void cGameData::resetRivalRace()
{
    Circuit.resetRivalRace();
}
#endif

INCLUDE_ASM("main/gamedata", clearAllNew__9cGameData);
#ifdef SKIP_ASM
void cGameData::clearAllNew()
{
    Circuit.restartHeats();
    for (int i = 0; i < kNumPlayerSlots; i++) {
        clearNew(getSlotId(i));
    }
}
#endif

INCLUDE_ASM("main/gamedata", isLastCourse__9cGameData);
#ifdef SKIP_ASM
int cGameData::isLastCourse()
{
    return Circuit.isLastCourse();
}
#endif

INCLUDE_ASM("main/gamedata", hasOpenedUntracked__9cGameData);
#ifdef SKIP_ASM
int cGameData::hasOpenedUntracked()
{
    return Circuit.hasOpenedUntracked();
}
#endif

INCLUDE_ASM("main/gamedata", hasOpenedPipedream__9cGameData);
#ifdef SKIP_ASM
int cGameData::hasOpenedPipedream()
{
    return Circuit.hasOpenedPipedream();
}
#endif

INCLUDE_ASM("main/gamedata", isSlotUsed__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isSlotUsed(int index)
{
    return getSlotId(index) >= 0;
}
#endif

INCLUDE_ASM("main/gamedata", takeSoundOptions__9cGameData);
#ifdef SKIP_ASM
// Copies the sound system's volumes and speaker mode into the options; whether anything has changed since the save.
int cGameData::takeSoundOptions()
{
    if (gpBXAudio) {
        float volume = gpBXAudio->GetCurrSetVolume(keVolumeControl_Master);
        if (volume != Options.Settings.MasterVolume) {
            Options.Settings.MasterVolume = volume;
            HasUnsavedChanges = true;
        }
        volume = gpBXAudio->GetCurrSetVolume(keVolumeControl_Music);
        if (volume != Options.Settings.MusicVolume) {
            Options.Settings.MusicVolume = volume;
            HasUnsavedChanges = true;
        }
        volume = gpBXAudio->GetCurrSetVolume(keVolumeControl_PA);
        if (volume != Options.Settings.PAVolume) {
            Options.Settings.PAVolume = volume;
            HasUnsavedChanges = true;
        }
        volume = gpBXAudio->SpeechAmount;
        if (volume != Options.Settings.SpeechAmount) {
            Options.Settings.SpeechAmount = volume;
            HasUnsavedChanges = true;
        }
        volume = gpBXAudio->GetCurrSetVolume(keVolumeControl_Character);
        if (volume != Options.Settings.CharVolume) {
            Options.Settings.CharVolume = volume;
            HasUnsavedChanges = true;
        }
        volume = gpBXAudio->GetCurrSetVolume(keVolumeControl_SFX);
        if (volume != Options.Settings.SFXVolume) {
            Options.Settings.SFXVolume = volume;
            HasUnsavedChanges = true;
        }
        int mode = gpBXAudio->GetArcadeSFX();
        if (mode != Options.Settings.UseArcadeSFX) {
            Options.Settings.UseArcadeSFX = mode;
            HasUnsavedChanges = true;
        }
    }
    return HasUnsavedChanges;
}
#endif

INCLUDE_ASM("main/gamedata", applyOptions__9cGameData);
#ifdef SKIP_ASM
void cGameData::applyOptions()
{
    if (!gpBXAudio) {
        HasUnsavedChanges = false;
    } else {
        gpBXAudio->SetCurrVolume(keVolumeControl_Master, Options.Settings.MasterVolume);
        gpBXAudio->SetCurrVolume(keVolumeControl_Music, Options.Settings.MusicVolume);
        gpBXAudio->SetCurrVolume(keVolumeControl_PA, Options.Settings.PAVolume);
        gpBXAudio->SetCurrVolume(keVolumeControl_Character, Options.Settings.CharVolume);
        gpBXAudio->SetCurrVolume(keVolumeControl_SFX, Options.Settings.SFXVolume);
        gpBXAudio->SetSpeechAmount(Options.Settings.SpeechAmount);
        gpBXAudio->SetArcadeSFX(Options.Settings.UseArcadeSFX);
        HasUnsavedChanges = false;
    }
    setupStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", resetOptions__9cGameData);
#ifdef SKIP_ASM
// Descriptive name: the race time, showoff score and timed race time at a place of a course's records, all by one
// rider.
#define SET_COURSE_RECORDS(course, place, raceTime, score, timedRaceTime, name)      \
    Options.CourseRecords[course].Race.Entries[place].Value = (raceTime);            \
    Options.CourseRecords[course].Showoff.Entries[place].Value = (score);            \
    Options.CourseRecords[course].TimedRace.Entries[place].Value = (timedRaceTime);  \
    strcpy(Options.CourseRecords[course].Race.Entries[place].Name, name);            \
    strcpy(Options.CourseRecords[course].Showoff.Entries[place].Name, name);         \
    strcpy(Options.CourseRecords[course].TimedRace.Entries[place].Name, name)

// Gives everything that is saved its starting values.
void cGameData::resetOptions()
{
    MEM_fill(&Options, 0, sizeof(Options));
    Options.Settings.SoundMode = keSOUNDDEF_MODE_DOLBYSURROUND;
    Options.Settings.Player1Vibration = 1;
    Options.Settings.Player2Vibration = 1;
    Options.Settings.UseMph = 1;
    Options.Settings.FullReplayControls = 1;
    Options.Settings.AutoLoad = 1;
    Options.Settings.Cameras[0] = 1;
    Options.Settings.Cameras[1] = 1;
    Options.Settings.Brightness = 0.5f;
    Options.Settings.MaxBoarders = 6;
    Options.Settings.Language = 5; // no tLanguage; cApplication sets it with the texts
    Options.Settings.DisplayFormat = GM_FULLSCREEN;
    Options.Settings.SplitMode = 0;
    Options.Settings.Unknown1694 = 0;
    Options.Settings.Unknown1698 = 0;
    Options.Settings.HUDDetail = 0;
    for (int i = 0; i < 4; i++) {
        Options.Settings.PadConfigs[i] = 0;
    }
    resetPlayerNames();
    for (int i = 0; i < kNumPlayerSlots; i++) {
        Slots[i].Id = -1;
        Slots[i].LastId = -1;
        Slots[i].Info = 0;
        Slots[i].Progress = 0;
        Slots[i].PadConfig = 0;
        Slots[i].Name = 0;
    }
    for (int i = 0; i < RIDER_COUNT; i++) {
        resetProgress(i);
    }
    for (int i = 0; i < kNumCourses; i++) {
        Options.CourseRecords[i].Race.init(false, true, 5);
        Options.CourseRecords[i].Showoff.init(true, false, 5);
        Options.CourseRecords[i].TimedRace.init(false, true, 1);
    }
    SET_COURSE_RECORDS(kVenueGaribaldi, 0, 22500, 150000, 24000, "SOZ");
    SET_COURSE_RECORDS(kVenueGaribaldi, 1, 24000, 125000, 24000, "PONCH");
    SET_COURSE_RECORDS(kVenueGaribaldi, 2, 25500, 100000, 24000, "CALEB");
    SET_COURSE_RECORDS(kVenueGaribaldi, 3, 27000, 75000, 24000, "ALEC");
    SET_COURSE_RECORDS(kVenueGaribaldi, 4, 30000, 50000, 24000, "JASHA");
    SET_COURSE_RECORDS(kVenueSnowdream, 0, 17500, 200000, 17500, "VIKI");
    SET_COURSE_RECORDS(kVenueSnowdream, 1, 19000, 125000, 17500, "CAT");
    SET_COURSE_RECORDS(kVenueSnowdream, 2, 21000, 100000, 17500, "NAOMI");
    SET_COURSE_RECORDS(kVenueSnowdream, 3, 23000, 75000, 17500, "AKIRA K");
    SET_COURSE_RECORDS(kVenueSnowdream, 4, 25000, 60000, 17500, "KAHN");
    SET_COURSE_RECORDS(kVenueMesablanca, 0, 20000, 250000, 22500, "EASE3");
    SET_COURSE_RECORDS(kVenueMesablanca, 1, 21000, 225000, 22500, "FRESHG");
    SET_COURSE_RECORDS(kVenueMesablanca, 2, 23500, 165000, 22500, "EVB");
    SET_COURSE_RECORDS(kVenueMesablanca, 3, 25000, 155000, 22500, "MAKAYLA");
    SET_COURSE_RECORDS(kVenueMesablanca, 4, 27000, 125000, 22500, "TRACY");
    SET_COURSE_RECORDS(kVenueAlaska, 0, 29500, 300000, 29500, "BORANATOR");
    SET_COURSE_RECORDS(kVenueAlaska, 1, 30500, 285000, 29500, "SITO");
    SET_COURSE_RECORDS(kVenueAlaska, 2, 31500, 225000, 29500, "LVT SWEET");
    SET_COURSE_RECORDS(kVenueAlaska, 3, 33000, 175000, 29500, "BUCKNER");
    SET_COURSE_RECORDS(kVenueAlaska, 4, 34500, 150000, 29500, "CHAISE");
    SET_COURSE_RECORDS(kVenuePipedream, 0, 7711, 400000, 7711, "ANNIE");
    SET_COURSE_RECORDS(kVenuePipedream, 1, 7712, 350000, 7711, "THE PLUM");
    SET_COURSE_RECORDS(kVenuePipedream, 2, 7713, 275000, 7711, "TAZ");
    SET_COURSE_RECORDS(kVenuePipedream, 3, 7714, 240000, 7711, "TBJ");
    SET_COURSE_RECORDS(kVenuePipedream, 4, 7715, 225000, 7711, "SPINTACK");
    SET_COURSE_RECORDS(kVenueTokyoMegaplex, 0, 25000, 150000, 27000, "LIL LAR");
    SET_COURSE_RECORDS(kVenueTokyoMegaplex, 1, 26500, 100000, 27000, "SPB");
    SET_COURSE_RECORDS(kVenueTokyoMegaplex, 2, 28000, 80000, 27000, "JD");
    SET_COURSE_RECORDS(kVenueTokyoMegaplex, 3, 30000, 65000, 27000, "LB");
    SET_COURSE_RECORDS(kVenueTokyoMegaplex, 4, 32000, 50000, 27000, "TBBJ");
    SET_COURSE_RECORDS(kVenueElysiumAlps, 0, 32500, 250000, 34500, "HYCO");
    SET_COURSE_RECORDS(kVenueElysiumAlps, 1, 34000, 215000, 34500, "CONOR");
    SET_COURSE_RECORDS(kVenueElysiumAlps, 2, 35500, 185000, 34500, "CHUCKY");
    SET_COURSE_RECORDS(kVenueElysiumAlps, 3, 37000, 100000, 34500, "NATZ");
    SET_COURSE_RECORDS(kVenueElysiumAlps, 4, 38500, 65000, 34500, "LUCAS");
    SET_COURSE_RECORDS(kVenueAlohaIceJam, 0, 15500, 175000, 16500, "YOURPAL");
    SET_COURSE_RECORDS(kVenueAlohaIceJam, 1, 17000, 160000, 16500, "JJ");
    SET_COURSE_RECORDS(kVenueAlohaIceJam, 2, 18000, 100000, 16500, "SMURRAY");
    SET_COURSE_RECORDS(kVenueAlohaIceJam, 3, 19500, 80000, 16500, "ABBEY");
    SET_COURSE_RECORDS(kVenueAlohaIceJam, 4, 21000, 75000, 16500, "TOAD");
    SET_COURSE_RECORDS(kVenueBigAirDome, 0, 7711, 200000, 7711, "PRETTYBOY");
    SET_COURSE_RECORDS(kVenueBigAirDome, 1, 7712, 190000, 7711, "JESTER");
    SET_COURSE_RECORDS(kVenueBigAirDome, 2, 7713, 180000, 7711, "SILVERSRF");
    SET_COURSE_RECORDS(kVenueBigAirDome, 3, 7714, 170000, 7711, "SICKBOY");
    SET_COURSE_RECORDS(kVenueBigAirDome, 4, 7715, 160000, 7711, "NEOPOLITN");
    SET_COURSE_RECORDS(kVenueMerquryCity, 0, 27000, 200000, 27500, "QUANTUM");
    SET_COURSE_RECORDS(kVenueMerquryCity, 1, 28000, 150000, 27500, "WHARGOUL");
    SET_COURSE_RECORDS(kVenueMerquryCity, 2, 29500, 120000, 27500, "JOSH");
    SET_COURSE_RECORDS(kVenueMerquryCity, 3, 30500, 75000, 27500, "PJ");
    SET_COURSE_RECORDS(kVenueMerquryCity, 4, 32000, 50000, 27500, "MADELEINE");
    SET_COURSE_RECORDS(kVenueUntracked, 0, 7711, 200000, 7711, "BOB");
    SET_COURSE_RECORDS(kVenueUntracked, 1, 7712, 160000, 7711, "AIR JER");
    SET_COURSE_RECORDS(kVenueUntracked, 2, 7713, 140000, 7711, "RIPPER");
    SET_COURSE_RECORDS(kVenueUntracked, 3, 7714, 120000, 7711, "RIDESGOOD");
    SET_COURSE_RECORDS(kVenueUntracked, 4, 7715, 100000, 7711, "YAKBAR");
    Options.OpenCourses =
        (1 << kVenueGaribaldi) | (1 << kVenueSnowdream) | (1 << kVenueElysiumAlps) | (1 << kVenueTrickTutorial);
    Options.OpenRiders = (1 << kFrontEndRiderOrder[0]) | (1 << kFrontEndRiderOrder[1]) |
                         (1 << kFrontEndRiderOrder[2]) | (1 << kFrontEndRiderOrder[3]);
    NextScreen = NEXT_FRONT_END;
    ReplayFile = 0;
    for (int i = 0; i < RIDER_COUNT; i++) {
        for (int j = 0; j < kNumCourses; j++) {
            Options.RiderProgress[i].Bests.TimesRidden[j] = 0;
            Options.RiderProgress[i].BestRaceTimes[j] = -1;
            Options.RiderProgress[i].BestShowoffScores[j] = -1;
        }
        Options.RiderProgress[i].Bests.MostFrags.Value = 0;
        Options.RiderProgress[i].Bests.MostFrags.Track = COURSE_NONE;
        Options.RiderProgress[i].Bests.MostWipeouts.Value = 0;
        Options.RiderProgress[i].Bests.MostWipeouts.Track = COURSE_NONE;
        Options.RiderProgress[i].Bests.MostTricks.Value = 0;
        Options.RiderProgress[i].Bests.MostTricks.Track = COURSE_NONE;
        Options.RiderProgress[i].Bests.MostUberTricks.Value = 0;
        Options.RiderProgress[i].Bests.MostUberTricks.Track = COURSE_NONE;
        // A loop over the three times doesn't match.
        Options.RiderProgress[i].Bests.LongestTimes[kLongestTime_Air].Value = 0.0f;
        Options.RiderProgress[i].Bests.LongestTimes[kLongestTime_Air].Track = COURSE_NONE;
        Options.RiderProgress[i].Bests.LongestTimes[kLongestTime_Grab].Value = 0.0f;
        Options.RiderProgress[i].Bests.LongestTimes[kLongestTime_Grab].Track = COURSE_NONE;
        Options.RiderProgress[i].Bests.LongestTimes[kLongestTime_Rail].Value = 0.0f;
        Options.RiderProgress[i].Bests.LongestTimes[kLongestTime_Rail].Track = COURSE_NONE;
    }
    takeSoundOptions();
    applyOptions();
    Roster.Difficulty = kDifficultyEasy;
    VideoPath[0] = 0;
    HasVideo = 0;
    resetTrickBooks();
}
#endif

INCLUDE_ASM("main/gamedata", resetPlayerNames__9cGameData);
#ifdef SKIP_ASM
void cGameData::resetPlayerNames()
{
    for (int i = 0; i < kNumPlayerSlots; i++) {
        switch (cAppMan::TheAppMan->Language) {
        case kLanguageAmerican:
        case kLanguageBritish:
        case kLanguageJapanese:
            sprintf(Options.PlayerNames[i], "PLAYER%d", i + 1);
            break;
        case kLanguageFrench:
            sprintf(Options.PlayerNames[i], "JOUEUR%d", i + 1);
            break;
        case kLanguageGerman:
            sprintf(Options.PlayerNames[i], "SPIELER%d", i + 1);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", getRecords__9cGameDataii);
#ifdef SKIP_ASM
tRecordTable* cGameData::getRecords(int list, int course)
{
    if (list == kRecordList_Race) {
        return &Options.CourseRecords[course].Race;
    }
    if (list == kRecordList_Showoff) {
        return &Options.CourseRecords[course].Showoff;
    }
    if (list == kRecordList_TimedRace) {
        return &Options.CourseRecords[course].TimedRace;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getRankName__9cGameDatai);
#ifdef SKIP_ASM
// Rank 0 is the highest.
const unsigned short* cGameData::getRankName(int rank)
{
    if (rank == 0) {
        return getText(kCharStatus0);
    }
    if (rank == 1) {
        return getText(kCharStatus1);
    }
    if (rank == 2) {
        return getText(kCharStatus2);
    }
    if (rank == 3) {
        return getText(kCharStatus3);
    }
    if (rank == 4) {
        return getText(kCharStatus4);
    }
    if (rank == 5) {
        return getText(kCharStatus5);
    }
    if (rank == 6) {
        return getText(kCharStatus6);
    }
    if (rank == 7) {
        return getText(kCharStatus7);
    }
    if (rank == 8) {
        return getText(kCharStatus8);
    }
    if (rank == 9) {
        return getText(kCharStatus9);
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getHeat__9cGameData);
#ifdef SKIP_ASM
unsigned short cGameData::getHeat()
{
    return static_cast<unsigned short>(Roster.HeatAndCourse);
}
#endif

INCLUDE_ASM("main/gamedata", setupSlot__9cGameDataiii);
#ifdef SKIP_ASM
void cGameData::setupSlot(int slot, int id, int rider)
{
    if (slot < 0) {
        slot = 0;
        while (slot < kNumPlayerSlots && Slots[slot].Id >= 0) {
            slot++;
        }
    }
    if (getLastRider(id) != rider) {
        Slots[slot].Setup = Options.Records[rider];
    } else {
        Slots[slot].Setup = Slots[slot].LastSetup;
    }
    if (id >= 0) {
        Slots[slot].Id = id;
    }
    Slots[slot].Info = &Slots[slot].Setup;
    Slots[slot].Progress = &Options.RiderProgress[rider];
    Slots[slot].PadConfig = Options.Settings.PadConfigs[id];
    Slots[slot].Name = Options.PlayerNames[slot];
    Slots[slot].NewTricks = 0;
    Circuit.init(&Slots[slot]);
    setupStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", clearSlot__9cGameDatai);
#ifdef SKIP_ASM
void cGameData::clearSlot(int index)
{
    Slots[index].Id = -1;
    Slots[index].Info = 0;
    Slots[index].Progress = 0;
}
#endif

INCLUDE_ASM("main/gamedata", saveRecords__9cGameData);
#ifdef SKIP_ASM
// Copies each rider's record from the slot of the first player using it back into the saved records.
void cGameData::saveRecords()
{
    int players[RIDER_COUNT];
    tRiderSetup* records[RIDER_COUNT];
    int i;
    for (i = 0; i < RIDER_COUNT; i++) {
        players[i] = kNumPlayerSlots; // none
        records[i] = 0;
    }
    for (i = 0; i < kNumPlayerSlots; i++) {
        if (Slots[i].Id >= 0) {
            int rider = Slots[i].Info->Rider;
            if (Slots[i].Id < players[rider]) {
                players[rider] = Slots[i].Id;
                records[rider] = &Slots[i].Setup;
            }
        }
    }
    for (i = 0; i < RIDER_COUNT; i++) {
        if (players[i] != kNumPlayerSlots) {
            if (MEM_checksum(&Options.Records[i], sizeof(tRiderSetup))
                != MEM_checksum(records[i], sizeof(tRiderSetup))) {
                Options.Records[i] = *records[i];
                HasUnsavedChanges = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupRoster__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupRoster()
{
    if (Roster.Course == kVenueTrickTutorial) {
        Roster.Mode = kGameModeLesson;
    }
    setupEvent();
    int i;
    for (i = 0; i < Roster.Count; i++) {
        Roster.Entries[i].Index = i;
    }
    for (; i < kMaxRiders; i++) {
        Roster.Entries[i].Index = -1;
    }
    saveRecords();
    for (i = 0; i < kNumPlayerSlots; i++) {
        Slots[i].LastId = Slots[i].Id;
        Slots[i].LastSetup = Slots[i].Setup;
    }
    Roster.AIRandomSeed = BXrand();
    Roster.RandomSeed = BXrand();
}
#endif

INCLUDE_ASM("main/gamedata", setupRosterOnly__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupRosterOnly()
{
    setupRoster();
}
#endif

INCLUDE_ASM("main/gamedata", chooseNextScreen__9cGameData);
#ifdef SKIP_ASM
void cGameData::chooseNextScreen()
{
    if (Roster.Mode == kGameModeCircuitRace || Roster.Mode == kGameModeCircuitShowoff) {
        NextScreen = Circuit.nextRace();
    } else {
        if (Roster.Mode == kGameModeLesson) {
            Roster.Mode = kGameModeCircuitRace;
        }
        NextScreen = NEXT_FRONT_END;
    }
    setupStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", isRiderOpen__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isRiderOpen(int rider)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (Options.OpenRiders >> rider) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseExcluded__9cGameDatai);
#ifdef SKIP_ASM
// Descriptive names: the courses that a mode doesn't offer, a bit for each.
enum tCourseMask {
    kCourses_None = 0,
    kCourses_Tutorial = 1 << kVenueTrickTutorial,
    kCourses_TutorialUntracked = kCourses_Tutorial | 1 << kVenueUntracked,
    kCourses_TutorialUntrackedPipedream = kCourses_TutorialUntracked | 1 << kVenuePipedream,
    kCourses_ToTokyoMegaplex = (1 << (kVenueTokyoMegaplex + 1)) - 1 // the first nine
};

int cGameData::isCourseExcluded(int course)
{
    int masks[10] = {
        kCourses_Tutorial,                   // kGameModePracticeKnockdown
        kCourses_Tutorial,                   // kGameModePracticeFreeride
        kCourses_TutorialUntrackedPipedream, // kGameModePracticeRace
        kCourses_TutorialUntracked,          // kGameModePracticeShowoff
        kCourses_TutorialUntrackedPipedream, // kGameModeCircuitRace
        kCourses_TutorialUntrackedPipedream, // kGameModeCircuitShowoff
        kCourses_ToTokyoMegaplex,            // kGameModeLesson
        kCourses_TutorialUntrackedPipedream, // kGameModePracticeTimedRace
        kCourses_Tutorial,                   // kGameModeDemo
        kCourses_None                        // kGameModeTest
    };
    return (masks[Roster.Mode] >> course) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseOpen__9cGameDataii);
#ifdef SKIP_ASM
bool cGameData::isCourseOpen(int mode, int course)
{
    // The courses that each mode offers: all but those of isCourseExcluded.
    int masks[10] = {
        ~kCourses_Tutorial,                   // kGameModePracticeKnockdown
        ~kCourses_Tutorial,                   // kGameModePracticeFreeride
        ~kCourses_TutorialUntrackedPipedream, // kGameModePracticeRace
        ~kCourses_TutorialUntracked,          // kGameModePracticeShowoff
        ~kCourses_TutorialUntrackedPipedream, // kGameModeCircuitRace
        ~kCourses_TutorialUntrackedPipedream, // kGameModeCircuitShowoff
        ~kCourses_ToTokyoMegaplex,            // kGameModeLesson
        ~kCourses_TutorialUntrackedPipedream, // kGameModePracticeTimedRace
        ~kCourses_Tutorial,                   // kGameModeDemo
        ~kCourses_None                        // kGameModeTest
    };
    if (gCheatUnlockAll) {
        return (masks[mode] >> course) & 1;
    }
    if (mode >= kGameModeCircuitRace && mode <= kGameModeLesson) {
        if (course == kVenueTrickTutorial) {
            return 1;
        }
        if (Slots[0].Id < 0) {
            return 0;
        }
        if (mode == kGameModeCircuitRace) {
            return Slots[0].Progress->Courses[course].IsRaceOpen;
        }
        return Slots[0].Progress->Courses[course].IsShowoffOpen;
    }
    return (Options.OpenCourses & (1 << course) & masks[mode]) != 0;
}
#endif

INCLUDE_ASM("main/gamedata", isThisCourseOpen__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isThisCourseOpen(int mode)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        if (Slots[0].Id < 0) {
            return 0;
        }
        if (mode == kGameModeCircuitRace) {
            return Slots[0].Progress->Courses[Roster.Course].IsRaceOpen;
        }
        return Slots[0].Progress->Courses[Roster.Course].IsShowoffOpen;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasBoard__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::hasBoard(int id, int board)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (Slots[findSlot(id)].Progress->OpenBoards >> board) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasOutfit__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::hasOutfit(int id, int outfit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (Slots[findSlot(id)].Progress->OpenOutfits >> outfit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isSingleEvent__9cGameData);
#ifdef SKIP_ASM
int cGameData::isSingleEvent()
{
    int mode = Roster.Mode;
    return mode != kGameModeLesson && mode != kGameModeCircuitRace && mode != kGameModeCircuitShowoff;
}
#endif

INCLUDE_ASM("main/gamedata", getMedal__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getMedal(int mode, int course)
{
    if (Slots[0].Id < 0) {
        return kMedalNone;
    }
    if (mode == kGameModeCircuitRace) {
        return Slots[0].Progress->Courses[course].RaceMedal;
    }
    if (mode != kGameModeCircuitShowoff) {
        return kMedalNone;
    }
    return Slots[0].Progress->Courses[course].ShowoffMedal;
}
#endif

INCLUDE_ASM("main/gamedata", resetRider__9cGameDatai);
#ifdef SKIP_ASM
void cGameData::resetRider(int id)
{
    int index = findSlot(id);
    resetProgress(Slots[index].Info->Rider);
    Slots[index].Setup = Options.Records[Slots[index].Info->Rider];
    setupStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", hasVideo__9cGameData);
#ifdef SKIP_ASM
int cGameData::hasVideo()
{
    return HasVideo;
}
#endif

INCLUDE_ASM("main/gamedata", setVideoPath__9cGameDataPCc);
#ifdef SKIP_ASM
void cGameData::setVideoPath(const char* name)
{
    libc__strcpy_newlib_(VideoPath, name);
}
#endif

INCLUDE_ASM("main/gamedata", getTrickBook__9cGameDatai);
#ifdef SKIP_ASM
tTrickBook* cGameData::getTrickBook(int id)
{
    return &Slots[findSlot(id)].Progress->TrickBook;
}
#endif

INCLUDE_ASM("main/gamedata", getNewTricks__9cGameDatai);
#ifdef SKIP_ASM
int* cGameData::getNewTricks(int id)
{
    return &Slots[findSlot(id)].NewTricks;
}
#endif

INCLUDE_ASM("main/gamedata", countNew__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::countNew(int id)
{
    unsigned int bits = Slots[findSlot(id)].NewTricks;
    int count = 0;
    while (bits) {
        count += bits & 1;
        bits >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("main/gamedata", getProgress__9cGameDatai);
#ifdef SKIP_ASM
tRiderProgress* cGameData::getProgress(int id)
{
    return Slots[findSlot(id)].Progress;
}
#endif

INCLUDE_ASM("main/gamedata", isPageComplete__10tTrickBooki);
#ifdef SKIP_ASM
int tTrickBook::isPageComplete(int page)
{
    return countDoneOnPage(page) == getPageSize(page);
}
#endif

INCLUDE_ASM("main/gamedata", countCompletePages__10tTrickBook);
#ifdef SKIP_ASM
int tTrickBook::countCompletePages()
{
    int page = 0;
    while (isPageComplete(page)) {
        page++;
    }
    return page;
}
#endif

INCLUDE_ASM("main/gamedata", getPage__Fi);
#ifdef SKIP_ASM
int getPage(int trick)
{
    if (trick < 5) {
        return 0;
    } else if (trick < 10) {
        return 1;
    } else if (trick < 15) {
        return 2;
    } else if (trick < 20) {
        return 3;
    } else if (trick <= 24) {
        return 4;
    }
    return 5;
}
#endif

INCLUDE_ASM("main/gamedata", getPageSize__Fi);
#ifdef SKIP_ASM
// Every page of a trick book has five tricks.
int getPageSize(int page)
{
    return 5;
}
#endif

INCLUDE_ASM("main/gamedata", getFirstOfPage__Fi);
#ifdef SKIP_ASM
int getFirstOfPage(int page)
{
    switch (page) {
    case 0:
        return 0;
    case 1:
        return 5;
    case 2:
        return 10;
    case 3:
        return 15;
    case 4:
        return 20;
    case 5:
        return 25;
    case 6:
        return 30;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("main/gamedata", countDoneOnPage__10tTrickBooki);
#ifdef SKIP_ASM
int tTrickBook::countDoneOnPage(int page)
{
    int done = 0;
    for (int i = 0; i < getPageSize(page); i++) {
        if (isDone(i + getFirstOfPage(page))) {
            done++;
        }
    }
    return done;
}
#endif

INCLUDE_ASM("main/gamedata", getFirstNotDone__10tTrickBook);
#ifdef SKIP_ASM
int tTrickBook::getFirstNotDone()
{
    for (int trick = 0; trick < 30; trick++) {
        if (!isDone(trick)) {
            return trick;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", isDone__10tTrickBooki);
#ifdef SKIP_ASM
int tTrickBook::isDone(int trick)
{
    if (!((Done >> trick) & 1) && !((Unknown04 >> trick) & 1)) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", countPlayers__9cGameData);
#ifdef SKIP_ASM
int cGameData::countPlayers()
{
    int count = 0;
    for (int i = 0; i < kNumPlayerSlots; i++) {
        int slot = findSlot(i);
        if (slot >= 0) {
            if (Slots[slot].Info) {
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("main/gamedata", getSlotIdPointer__9cGameDatai);
#ifdef SKIP_ASM
char* cGameData::getSlotIdPointer(int index)
{
    return &Slots[index].Id;
}
#endif

INCLUDE_ASM("main/gamedata", getRiderId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getRiderId(int id)
{
    return Slots[findSlot(id)].Info->Rider;
}
#endif

INCLUDE_ASM("main/gamedata", getPoints__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getPoints(int id)
{
    return AvailablePoints[findSlot(id)];
}
#endif

INCLUDE_ASM("main/gamedata", raiseStat__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::raiseStat(int id, int stat)
{
    int index = findSlot(id);
    if (AvailablePoints[index] > 0 && CurrentStats[index][stat] < MaxStats[index][stat]) {
        AvailablePoints[index]--;
        CurrentStats[index][stat]++;
        Slots[index].Progress->Stats[stat]++;
        int rider = Slots[index].Info->Rider;
        // The points left and then the stat, as parts of their maximum. Doesn't match without the name.
        float ratio = static_cast<float>(AvailablePoints[index]) / MaxPoints[index];
        Slots[index].Progress->ScaledPoints = static_cast<int>(ratio * PointScale[index]);
        ratio = static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat];
        Slots[index].Progress->ScaledStats[stat] = static_cast<int>(ratio * gRiderRecords[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", lowerStat__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::lowerStat(int id, int stat)
{
    int index = findSlot(id);
    if (CurrentStats[index][stat] > MinStats[index][stat]) {
        AvailablePoints[index]++;
        CurrentStats[index][stat]--;
        Slots[index].Progress->Stats[stat]--;
        int rider = Slots[index].Info->Rider;
        // The points left and then the stat, as parts of their maximum. Doesn't match without the name.
        float ratio = static_cast<float>(AvailablePoints[index]) / MaxPoints[index];
        Slots[index].Progress->ScaledPoints = static_cast<int>(ratio * PointScale[index]);
        ratio = static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat];
        Slots[index].Progress->ScaledStats[stat] = static_cast<int>(ratio * gRiderRecords[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

// Empty; nothing calls it.
void func_00164630()
{
}

INCLUDE_ASM("main/gamedata", getStats__9cGameDataiP10tRiderStat);
#ifdef SKIP_ASM
void cGameData::getStats(int id, tRiderStat* stats)
{
    int index = findSlot(id);
    tRiderSetup* setup = Slots[index].Info;
    fillStats(&Slots[index], &gBoardInfo[setup->Rider][setup->Board], stats);
}
#endif

INCLUDE_ASM("main/gamedata", getStatsWithBoard__9cGameDataiiP10tRiderStat);
#ifdef SKIP_ASM
void cGameData::getStatsWithBoard(int id, int board, tRiderStat* stats)
{
    int index = findSlot(id);
    fillStats(&Slots[index], &gBoardInfo[Slots[index].Info->Rider][board], stats);
}
#endif

INCLUDE_ASM("main/gamedata", getRankTextId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getRankTextId(int id)
{
    tRiderProgress* progress = Slots[findSlot(id)].Progress;
    int points = progress->RacePoints + progress->ShowoffPoints;
    if (points >= kRankPoints_0) {
        return kCharStatus0;
    }
    if (points >= kRankPoints_1) {
        return kCharStatus1;
    }
    if (points >= kRankPoints_2) {
        return kCharStatus2;
    }
    if (points >= kRankPoints_3) {
        return kCharStatus3;
    }
    if (points >= kRankPoints_4) {
        return kCharStatus4;
    }
    if (points >= kRankPoints_5) {
        return kCharStatus5;
    }
    if (points >= kRankPoints_6) {
        return kCharStatus6;
    }
    if (points >= kRankPoints_7) {
        return kCharStatus7;
    }
    if (points >= kRankPoints_8) {
        return kCharStatus8;
    }
    if (points >= kRankPoints_9) {
        return kCharStatus9;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getRankText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getRankText(int id)
{
    const void* table = cAppMan::TheAppMan->TextTable;
    return LOCALE_getstr(table, getRankTextId(id));
}
#endif

INCLUDE_ASM("main/gamedata", getRank__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getRank(int id)
{
    tRiderProgress* progress = Slots[findSlot(id)].Progress;
    int points = progress->RacePoints + progress->ShowoffPoints;
    if (points >= kRankPoints_0) {
        return 0;
    }
    if (points >= kRankPoints_1) {
        return 1;
    }
    if (points >= kRankPoints_2) {
        return 2;
    }
    if (points >= kRankPoints_3) {
        return 3;
    }
    if (points >= kRankPoints_4) {
        return 4;
    }
    if (points >= kRankPoints_5) {
        return 5;
    }
    if (points >= kRankPoints_6) {
        return 6;
    }
    if (points >= kRankPoints_7) {
        return 7;
    }
    if (points >= kRankPoints_8) {
        return 8;
    }
    if (points >= kRankPoints_9) {
        return 9;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getPlayerName__9cGameDatai);
#ifdef SKIP_ASM
char* cGameData::getPlayerName(int id)
{
    return Slots[findSlot(id)].Name;
}
#endif

INCLUDE_ASM("main/gamedata", setSlotId__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setSlotId(int index, int id)
{
    Slots[index].Id = id;
}
#endif

INCLUDE_ASM("main/gamedata", setPlayerName__9cGameDataiPCc);
#ifdef SKIP_ASM
// Gives the player with this id a new name, unless the name is empty or blank.
char* cGameData::setPlayerName(int id, const char* name)
{
    int slot = findSlot(id);
    char* dest = Slots[slot].Name;
    if (*name == 0) {
        return dest;
    }
    const char* c;
    for (c = name; *c; c++) {
        if (*c != ' ') {
            break;
        }
    }
    if (*c == 0) {
        return dest;
    }
    while (*name) {
        if (*dest != *name) {
            HasUnsavedChanges = true;
        }
        *dest = *name;
        name++;
        dest++;
    }
    *dest = 0;
    for (int i = 0; i < Roster.Count; i++) {
        if (Roster.Entries[i].SlotId == id) {
            libc__strcpy_newlib_(Roster.Entries[i].Name, Slots[slot].Name);
            break;
        }
    }
    return Slots[slot].Name;
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotBoardTextureId(int id)
{
    tRiderSetup* setup = Slots[findSlot(id)].Info;
    return getBoardTextureId(setup->Rider, setup->Board);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBoardTextureId(int id, int board)
{
    return getBoardTextureId(Slots[findSlot(id)].Info->Rider, board);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotSuitTextureId(int id)
{
    tRiderSetup* setup = Slots[findSlot(id)].Info;
    return getSuitTextureId(setup->Rider, setup->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotSuitTextureId(int id, int outfit)
{
    return getSuitTextureId(Slots[findSlot(id)].Info->Rider, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotBodyModelId(int id)
{
    tRiderSetup* setup = Slots[findSlot(id)].Info;
    return getBodyModelId(setup->Rider, setup->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBodyModelId(int id, int outfit)
{
    return getBodyModelId(Slots[findSlot(id)].Info->Rider, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotHeadTextureId(int id)
{
    tRiderSetup* setup = Slots[findSlot(id)].Info;
    return getHeadTextureId(setup->Rider, setup->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadTextureId(int id, int outfit)
{
    return getHeadTextureId(Slots[findSlot(id)].Info->Rider, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotHeadModelId(int id)
{
    tRiderSetup* setup = Slots[findSlot(id)].Info;
    return getHeadModelId(setup->Rider, setup->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadModelId(int id, int outfit)
{
    return getHeadModelId(Slots[findSlot(id)].Info->Rider, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getOutfit__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getOutfit(int id)
{
    return Slots[findSlot(id)].Info->Outfit;
}
#endif

INCLUDE_ASM("main/gamedata", setOutfit__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setOutfit(int id, int outfit)
{
    Slots[findSlot(id)].Info->Outfit = outfit;
}
#endif

INCLUDE_ASM("main/gamedata", getBoard__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getBoard(int id)
{
    return Slots[findSlot(id)].Info->Board;
}
#endif

INCLUDE_ASM("main/gamedata", setBoard__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setBoard(int id, int board)
{
    Slots[findSlot(id)].Info->Board = board;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164EC0__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::func_00164EC0(int id)
{
    return Slots[findSlot(id)].Info->Unknown08;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164EF8__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::func_00164EF8(int id, int value)
{
    Slots[findSlot(id)].Info->Unknown08 = static_cast<tEntryValue>(value);
}
#endif

INCLUDE_ASM("main/gamedata", isGoofy__9cGameDatai);
#ifdef SKIP_ASM
bool cGameData::isGoofy(int id)
{
    return Slots[findSlot(id)].Info->IsGoofy;
}
#endif

INCLUDE_ASM("main/gamedata", setGoofy__9cGameDataib);
#ifdef SKIP_ASM
void cGameData::setGoofy(int id, bool value)
{
    Slots[findSlot(id)].Info->IsGoofy = value;
}
#endif

INCLUDE_ASM("main/gamedata", endRace__9cGameData);
#ifdef SKIP_ASM
// Descriptive name: enters a player's result in a record table, and in the list of beaten records if it is one.
#define ENTER_RECORD(slotId, table, kind, value, entry, count)      \
    {                                                               \
        int slot = findSlot(slotId);                                \
        libc__strcpy_newlib_((entry).Name, getPlayerName(slotId));  \
        (entry).Rider = Slots[slot].Info->Rider;                    \
        tRecordEntry* added = insertRecord(table, value, &(entry)); \
        if (added) {                                                \
            gBeatenRecords[count].Rider = (slotId);                 \
            gBeatenRecords[count].Kind = (kind);                    \
            gBeatenRecords[count].Part = (table);                   \
            gBeatenRecords[count].Entry = added;                    \
            (count)++;                                              \
        }                                                           \
    }

// Ends a race: enters the riders of the players in the course's record lists.
void cGameData::endRace()
{
    // A showoff that a player didn't finish loses the tricks that they learnt in it.
    int i;
    if (Roster.Mode == kGameModePracticeShowoff || Roster.Mode == kGameModeCircuitShowoff) {
        for (i = 0; i < Roster.Count; i++) {
            cBoarder* rider = cAppMan::TheAppMan->Game->getRider(i);
            if (Roster.Entries[i].SlotId >= 0 && rider->FinishTime <= 0) {
                clearNew(Roster.Entries[i].SlotId);
            }
        }
    }
    Circuit.endRace();
    setupStatPoints();
    // The new tricks count as known from now on.
    for (i = 0; i < kNumPlayerSlots; i++) {
        if (Slots[i].NewTricks) {
            HasUnsavedChanges = true;
        }
        Slots[i].NewTricks = 0;
    }
    for (i = 0; i < 5; i++) {
        gBeatenRecords[i].Rider = -1; // the end of the list
    }
    // A race of the kind that keeps records: each player in turn, the best placed first.
    int count = 0;
    tRecordEntry entry;
    tCourseRecords* record = &Options.CourseRecords[Roster.Course];
    switch (Roster.Mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        for (i = 0; i < Roster.Count; i++) {
            int index = Results.Order[i];
            tRosterEntry* rider = &Roster.Entries[index];
            if (rider->SlotId >= 0) {
                ENTER_RECORD(rider->SlotId, &record->Showoff, kRecordList_Showoff, Results.Records[index].TotalPoints,
                             entry, count);
            }
        }
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        for (i = 0; i < Roster.Count; i++) {
            int index = Results.Order[i];
            tRosterEntry* rider = &Roster.Entries[index];
            if (rider->SlotId >= 0) {
                ENTER_RECORD(rider->SlotId, &record->Race, kRecordList_Race, Results.FinishTimes[index], entry, count);
            }
        }
        break;
    case kGameModePracticeTimedRace: {
        int index = Results.Order[0];
        tRosterEntry* rider = &Roster.Entries[index];
        ENTER_RECORD(rider->SlotId, &record->TimedRace, kRecordList_TimedRace, Results.FinishTimes[index], entry, count);
        break;
    }
    }
    if (count > 0) {
        HasUnsavedChanges = true;
    }
}
#endif

INCLUDE_ASM("main/gamedata", clearNew__9cGameDatai);
#ifdef SKIP_ASM
void cGameData::clearNew(int id)
{
    if (id < 0) {
        return;
    }
    int i = findSlot(id);
    if (Slots[i].Id < 0) {
        return;
    }
    Slots[i].Progress->TrickBook.Done &= ~Slots[i].NewTricks;
    Slots[i].NewTricks = 0;
}
#endif

INCLUDE_ASM("main/gamedata", fillStats__9cGameDataP11tPlayerSlotP10tBoardInfoP10tRiderStat);
#ifdef SKIP_ASM
void cGameData::fillStats(tPlayerSlot* slot, tBoardInfo* board, tRiderStat* stats)
{
    int index = findSlot(slot->Id);
    tRiderProgress* progress = slot->Progress;
    for (int i = 0; i < kNumStats; i++) {
        int bonus = static_cast<int>(board->Bonuses[i] * 0.1f);
        stats[i].Min = MinStats[index][i];
        stats[i].Current = progress->Stats[i];
        stats[i].BoardBonus = bonus;
        stats[i].Total = MaxStats[index][i] + stats[i].BoardBonus;
        if (gCheatMaxAttrib) {
            stats[i].Current = MaxStats[index][i];
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupEvent__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupEvent()
{
    MEM_fill(&Results, 0, sizeof(Results));
    switch (Roster.Mode) {
    case kGameModeCircuitRace:
    case kGameModeCircuitShowoff:
        Circuit.setup();
        break;
    case kGameModePracticeRace:
        setupRace();
        break;
    case kGameModePracticeTimedRace:
        setupTimedRace();
        break;
    case kGameModeLesson:
        setupPractice();
        break;
    case kGameModeDemo:
        setupRandomRoster();
        break;
    case kGameModeTest:
        setupComputers();
        break;
    case kGameModePracticeKnockdown:
        Roster.Count = kMaxRiders;
        setupRace();
        break;
    case kGameModePracticeShowoff:
        setupVersus();
        break;
    default:
        setupVersus();
        break;
    }
}
#endif

INCLUDE_ASM("main/gamedata", resetRecord__9cGameDataP12tRiderRecordP11tRiderSetup);
#ifdef SKIP_ASM
void cGameData::resetRecord(tRiderRecord* record, tRiderSetup* setup)
{
    setup->Rider = record->Rider;
    setup->IsGoofy = record->IsGoofy;
    setup->Unknown08 = record->Unknown30;
    setup->Board = 0;
    setup->Outfit = 0;
}
#endif

INCLUDE_ASM("main/gamedata", setupSingle__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupSingle()
{
    Roster.HeatAndCourse = kHeat_None;
    for (int i = 0; i < kNumPlayerSlots; i++) {
        if (Slots[i].Id >= 0) {
            Slots[i].PadConfig = Options.Settings.PadConfigs[Slots[i].Id];
            setupPlayer(&Slots[i], &Roster.Entries[0]);
            Roster.Count = 1;
            break;
        }
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, kHeat_None);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupPractice__9cGameData);
#ifdef SKIP_ASM
// As setupSingle, but the rider starts with middling stats and the first board.
void cGameData::setupPractice()
{
    Roster.HeatAndCourse = kHeat_None;
    for (int i = 0; i < kNumPlayerSlots; i++) {
        if (Slots[i].Id >= 0) {
            Slots[i].PadConfig = Options.Settings.PadConfigs[Slots[i].Id];
            int savedBoard = Slots[i].Info->Board;
            Slots[i].Info->Board = 0;
            tRiderProgress savedProgress = *Slots[i].Progress;
            Slots[i].Progress->ScaledStats[0] = 45;
            Slots[i].Progress->ScaledStats[1] = 45;
            Slots[i].Progress->ScaledStats[2] = 45;
            Slots[i].Progress->ScaledStats[3] = 45;
            setupPlayer(&Slots[i], &Roster.Entries[0]);
            Slots[i].Info->Board = savedBoard;
            *Slots[i].Progress = savedProgress;
            break;
        }
    }
    Roster.Count = 1;
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, kHeat_None);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupRandomRoster__9cGameData);
#ifdef SKIP_ASM
// Fills the roster with six riders in random order.
void cGameData::setupRandomRoster()
{
    int riders[RIDER_COUNT];
    int keys[RIDER_COUNT];
    int i;
    Roster.HeatAndCourse = kHeat_None;
    Roster.Count = kMaxRiders;
    for (i = 0; i < RIDER_COUNT; i++) {
        riders[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(RIDER_COUNT, keys, riders);
    for (i = 0; i < Roster.Count; i++) {
        setupComputer(&gRiderRecords[riders[i]], 0, &Roster.Entries[i]);
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, kHeat_None);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupComputers__9cGameData);
#ifdef SKIP_ASM
// The same with as many riders as the options ask for.
void cGameData::setupComputers()
{
    int riders[RIDER_COUNT];
    int keys[RIDER_COUNT];
    int i;
    Roster.HeatAndCourse = kHeat_None;
    Roster.Count = Options.Settings.MaxBoarders;
    for (i = 0; i < RIDER_COUNT; i++) {
        riders[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(RIDER_COUNT, keys, riders);
    for (i = 0; i < Roster.Count; i++) {
        setupComputer(&gRiderRecords[riders[i]], 0, &Roster.Entries[i]);
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, kHeat_None);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupRace__9cGameData);
#ifdef SKIP_ASM
// Descriptive name: swaps two places of the start, each a player's slot and a rider. Slot and rider are the caller's, as
// only that matches.
#define SWAP_PLACES(slots, riders, a, b, slot, rider) \
    {                                                 \
        (slot) = (slots)[a];                          \
        (rider) = (riders)[a];                        \
        int otherSlot = (slots)[b];                   \
        tRiderId otherRider = (riders)[b];            \
        (slots)[a] = otherSlot;                       \
        (riders)[a] = otherRider;                     \
        (slots)[b] = (slot);                          \
        (riders)[b] = (rider);                        \
    }

// Fills the roster for a race: the players' riders, then their rivals, then others at random, in a random order.
void cGameData::setupRace()
{
    tRiderId riders[kMaxRiders];
    int slots[kMaxRiders];
    tRiderProgress* progress = 0;
    int used = 0;
    int count = 0;
    Roster.HeatAndCourse = kHeat_None;
    for (int i = 0; i < kMaxRiders; i++) {
        riders[i] = RIDER_COUNT;
        slots[i] = -1;
    }
    // The players' riders. The computer's riders take their feelings from the last player's progress.
    for (int i = 0; i < kNumPlayerSlots && count != Roster.Count; i++) {
        if (Slots[i].Id >= 0) {
            riders[count] = Slots[i].Info->Rider;
            slots[count] = i;
            used |= 1 << riders[count];
            progress = Slots[i].Progress;
            count++;
        }
    }
    if (riders[0] == RIDER_COUNT) {
        riders[0] = static_cast<tRiderId>(BXrand() % RIDER_COUNT);
        used |= 1 << riders[0];
        count++;
    }
    // The rivals that the opening of the race shows.
    gRaceOpening.chooseForRace(riders[0], Roster.Course, Roster.Mode, kHeat_None);
    tRaceRivals* rivals = gRaceOpening.getRivals();
    for (int i = 0; i < kNumRaceRivals && count != Roster.Count; i++) {
        if (rivals->Riders[i] != RIDER_COUNT && !((used >> rivals->Riders[i]) & 1)) {
            riders[count] = rivals->Riders[i];
            used |= 1 << riders[count];
            count++;
        }
    }
    // The rest at random: each rider still free draws a number, and the highest ride.
    if (count < Roster.Count) {
        int weights[RIDER_COUNT];
        for (int i = 0; i < RIDER_COUNT; i++) {
            if ((used >> i) & 1) {
                weights[i] = -1;
            } else {
                weights[i] = BXrand() % 10000;
            }
        }
        while (count < Roster.Count) {
            int most = -1;
            tRiderId rider = RIDER_COUNT;
            for (int i = 0; i < RIDER_COUNT; i++) {
                if (weights[i] > most) {
                    most = weights[i];
                    rider = static_cast<tRiderId>(i);
                }
            }
            weights[rider] = -1;
            riders[count] = rider;
            count++;
        }
    }
    // The start: a random order, but the first two rivals stand on either side of the first player.
    if (Roster.Count >= 2) {
        tRiderId firstPlayer = riders[0];
        tRiderId rider;
        int slot;
        for (int i = 0; i < Roster.Count; i++) {
            int j = BXrand() % Roster.Count;
            SWAP_PLACES(slots, riders, j, i, slot, rider);
        }
        int playerPlace = 0;
        while (playerPlace < Roster.Count && riders[playerPlace] != firstPlayer) {
            playerPlace++;
        }
        if (Roster.Course == kVenueAlaska && (playerPlace == 2 || playerPlace == 3)) {
            // On Alaska the first player starts second instead of third or fourth.
            SWAP_PLACES(slots, riders, 1, playerPlace, slot, rider);
            playerPlace = 1;
        }
        if (rivals->Riders[0] != RIDER_COUNT) {
            int rivalPlace = -1;
            for (int i = 0; i < Roster.Count && rivalPlace == -1; i++) {
                if (riders[i] == rivals->Riders[0]) {
                    rivalPlace = i;
                }
            }
            if (rivalPlace >= 0) {
                if (playerPlace == 0) {
                    if (rivalPlace == 1) {
                        rivalPlace = 0;
                    }
                    // Swaps the first two places, so that the rival fits in front of the player.
                    SWAP_PLACES(slots, riders, 0, 1, slot, rider);
                    playerPlace = 1;
                }
                // Puts the first rival right in front of the player.
                SWAP_PLACES(slots, riders, playerPlace - 1, rivalPlace, slot, rider);
            }
        }
        if (rivals->Riders[1] != RIDER_COUNT) {
            int rivalPlace = -1;
            for (int i = 0; i < Roster.Count && rivalPlace == -1; i++) {
                if (riders[i] == rivals->Riders[1]) {
                    rivalPlace = i;
                }
            }
            if (rivalPlace >= 0) {
                if (playerPlace == Roster.Count - 1) {
                    if (rivalPlace == Roster.Count - 2) {
                        rivalPlace = playerPlace;
                    }
                    // Swaps the last two places, so that the rival fits behind the player.
                    SWAP_PLACES(slots, riders, playerPlace, Roster.Count - 2, slot, rider);
                    playerPlace = Roster.Count - 2;
                }
                // Puts the second rival right behind the player.
                SWAP_PLACES(slots, riders, playerPlace + 1, rivalPlace, slot, rider);
            }
        }
    }
    // Each place gets its entry in the roster.
    for (int i = 0; i < Roster.Count; i++) {
        int slot = slots[i];
        tRiderId rider = riders[i];
        if (slot < 0) {
            if (progress) {
                setupComputer(&gRiderRecords[rider], &progress->Rivals[rider], &Roster.Entries[i]);
            } else {
                setupComputer(&gRiderRecords[rider], 0, &Roster.Entries[i]);
            }
        } else {
            // An outfit that another player's same rider wears is changed for this race, and the new one is checked again.
            int savedOutfit = Slots[slot].Info->Outfit;
            int j = 0;
            while (j < kNumPlayerSlots) {
                if (j != slot && Slots[j].Id >= 0 && Slots[j].Info->Rider == rider &&
                    Slots[j].Info->Outfit == Slots[slot].Info->Outfit) {
                    Slots[slot].Info->Outfit = (Slots[j].Info->Outfit + 1) % kNumOutfits;
                } else {
                    j++;
                }
            }
            Slots[slot].PadConfig = Options.Settings.PadConfigs[Slots[slot].Id];
            setupPlayer(&Slots[slot], &Roster.Entries[i]);
            Slots[slot].Info->Outfit = savedOutfit;
        }
    }
    gRaceOpening.chooseForRoster(&Roster);
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
}
#endif

INCLUDE_ASM("main/gamedata", setupTimedRace__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupTimedRace()
{
    setupVersus();
    for (int i = 0; i < Roster.Count; i++) {
        Roster.Entries[i].StartBoost = 1.0f;
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupVersus__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupVersus()
{
    Roster.Count = 0;
    for (int i = 0; i < kNumPlayerSlots; i++) {
        if (Slots[i].Id >= 0) {
            Roster.Count++;
        }
    }
    setupRace();
}
#endif

INCLUDE_ASM("main/gamedata", getLastRider__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getLastRider(int id)
{
    if (id < 0) {
        return RIDER_COUNT;
    }
    int i = findSlot(id);
    if (Slots[i].LastId != id) {
        return -1;
    }
    return Slots[i].LastSetup.Rider;
}
#endif

INCLUDE_ASM("main/gamedata", findSlot__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::findSlot(int id)
{
    for (int i = 0; i < kNumPlayerSlots; i++) {
        if (Slots[i].Id == id) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", getSlotId__9cGameDatai);
#ifdef SKIP_ASM
char cGameData::getSlotId(int index)
{
    return Slots[index].Id;
}
#endif

INCLUDE_ASM("main/gamedata", findEntry__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::findEntry(int index)
{
    int id = getSlotId(index);
    for (int i = 0; i < Roster.Count; i++) {
        if (Roster.Entries[i].SlotId == id) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", resetProgress__9cGameDatai);
#ifdef SKIP_ASM
// Gives a rider's saved record its starting values.
void cGameData::resetProgress(int rider)
{
    resetRecord(&gRiderRecords[rider], &Options.Records[rider]);
    tRiderProgress* progress = &Options.RiderProgress[rider];
    for (int i = 0; i < kNumCourses; i++) {
        progress->Courses[i].IsRaceOpen = false;
        progress->Courses[i].IsShowoffOpen = false;
        progress->Courses[i].RaceMedal = kMedalNone;
        progress->Courses[i].ShowoffMedal = kMedalNone;
    }
    progress->Courses[kVenueGaribaldi].IsRaceOpen = true;
    progress->Courses[kVenueGaribaldi].IsShowoffOpen = true;
    progress->RacePoints = 0;
    progress->ShowoffPoints = 0;
    progress->ScaledPoints = 0;
    progress->OpenBoards = 0;
    progress->OpenOutfits = 0;
    for (int i = 0; i < kNumBoards; i++) {
        if (riderBoard(rider, i).PointsToOpen == 0) {
            progress->OpenBoards |= 1 << i;
        }
    }
    progress->OpenOutfits = 1;
    averageStats(progress->ScaledStats, gRiderRecords[rider].Stats);
    for (int i = 0; i < kNumStats; i++) {
        progress->Stats[i] = static_cast<int>(progress->ScaledStats[i] * kShownShare + 0.5f);
    }
    for (int i = 0; i < RIDER_COUNT; i++) {
        progress->Rivals[i].PointsWon = 0;
        progress->Rivals[i].Anger = gpAggressionManager->getStartAnger(i, rider);
    }
    HasUnsavedChanges = true;
}
#endif

INCLUDE_ASM("main/gamedata", allocReplayFile__9cGameData);
#ifdef SKIP_ASM
void cGameData::allocReplayFile()
{
    ReplayFileSize = kReplayFileSize;
    ReplayFile = REAL__MEM_alloc("Replay load", kReplayFileSize, MEMF_FROMTOP);
}
#endif
