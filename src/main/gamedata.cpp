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
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), id);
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
    for (int i = 0; i < 4; i++) {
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
        float volume = gpBXAudio->GetCurrSetVolume(0);
        if (volume != Options.Settings.MasterVolume) {
            Options.Settings.MasterVolume = volume;
            HasUnsavedChanges = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(1);
        if (volume != Options.Settings.MusicVolume) {
            Options.Settings.MusicVolume = volume;
            HasUnsavedChanges = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(2);
        if (volume != Options.Settings.PAVolume) {
            Options.Settings.PAVolume = volume;
            HasUnsavedChanges = 1;
        }
        volume = gpBXAudio->SpeechAmount;
        if (volume != Options.Settings.SpeechAmount) {
            Options.Settings.SpeechAmount = volume;
            HasUnsavedChanges = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(3);
        if (volume != Options.Settings.CharVolume) {
            Options.Settings.CharVolume = volume;
            HasUnsavedChanges = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(4);
        if (volume != Options.Settings.SFXVolume) {
            Options.Settings.SFXVolume = volume;
            HasUnsavedChanges = 1;
        }
        int mode = gpBXAudio->GetArcadeSFX();
        if (mode != Options.Settings.UseArcadeSFX) {
            Options.Settings.UseArcadeSFX = mode;
            HasUnsavedChanges = 1;
        }
    }
    return HasUnsavedChanges;
}
#endif

INCLUDE_ASM("main/gamedata", applyOptions__9cGameData);
#ifdef SKIP_ASM
void cGameData::applyOptions()
{
    if (gpBXAudio == 0) {
        HasUnsavedChanges = 0;
    } else {
        gpBXAudio->SetCurrVolume(0, Options.Settings.MasterVolume);
        gpBXAudio->SetCurrVolume(1, Options.Settings.MusicVolume);
        gpBXAudio->SetCurrVolume(2, Options.Settings.PAVolume);
        gpBXAudio->SetCurrVolume(3, Options.Settings.CharVolume);
        gpBXAudio->SetCurrVolume(4, Options.Settings.SFXVolume);
        gpBXAudio->SetSpeechAmount(Options.Settings.SpeechAmount);
        gpBXAudio->SetArcadeSFX(Options.Settings.UseArcadeSFX);
        HasUnsavedChanges = 0;
    }
    setupStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", resetOptions__9cGameData);
#ifdef SKIP_ASM
// Gives everything that is saved its starting values.
void cGameData::resetOptions()
{
    MEM_fill(&Options, 0, sizeof(Options));
    Options.Settings.SoundMode = 2;
    Options.Settings.Player1Vibration = 1;
    Options.Settings.Player2Vibration = 1;
    Options.Settings.UseMph = 1;
    Options.Settings.FullReplayControls = 1;
    Options.Settings.AutoLoad = 1;
    Options.Settings.Cameras[0] = 1;
    Options.Settings.Cameras[1] = 1;
    Options.Settings.Brightness = 0.5f;
    Options.Settings.MaxBoarders = 6;
    Options.Settings.Language = 5;
    Options.Settings.DisplayFormat = 0;
    Options.Settings.SplitMode = 0;
    Options.Settings.Unknown1694 = 0;
    Options.Settings.Unknown1698 = 0;
    Options.Settings.HUDDetail = 0;
    for (int i = 0; i < 4; i++) {
        Options.Settings.PadConfigs[i] = 0;
    }
    resetPlayerNames();
    for (int i = 0; i < 4; i++) {
        Slots[i].Id = -1;
        Slots[i].LastId = -1;
        Slots[i].Info = 0;
        Slots[i].Progress = 0;
        Slots[i].PadConfig = 0;
        Slots[i].Name = 0;
    }
    for (int i = 0; i < 12; i++) {
        resetProgress(i);
    }
    for (int i = 0; i < 13; i++) {
        Options.CourseRecords[i].Race.init(0, 1, 5);
        Options.CourseRecords[i].Showoff.init(1, 0, 5);
        Options.CourseRecords[i].TimedRace.init(0, 1, 1);
    }
    Options.CourseRecords[0].Race.Entries[0].Value = 22500;
    Options.CourseRecords[0].Showoff.Entries[0].Value = 150000;
    Options.CourseRecords[0].TimedRace.Entries[0].Value = 24000;
    strcpy(Options.CourseRecords[0].Race.Entries[0].Name, "SOZ");
    strcpy(Options.CourseRecords[0].Showoff.Entries[0].Name, "SOZ");
    strcpy(Options.CourseRecords[0].TimedRace.Entries[0].Name, "SOZ");
    Options.CourseRecords[0].Race.Entries[1].Value = 24000;
    Options.CourseRecords[0].Showoff.Entries[1].Value = 125000;
    Options.CourseRecords[0].TimedRace.Entries[1].Value = 24000;
    strcpy(Options.CourseRecords[0].Race.Entries[1].Name, "PONCH");
    strcpy(Options.CourseRecords[0].Showoff.Entries[1].Name, "PONCH");
    strcpy(Options.CourseRecords[0].TimedRace.Entries[1].Name, "PONCH");
    Options.CourseRecords[0].Race.Entries[2].Value = 25500;
    Options.CourseRecords[0].Showoff.Entries[2].Value = 100000;
    Options.CourseRecords[0].TimedRace.Entries[2].Value = 24000;
    strcpy(Options.CourseRecords[0].Race.Entries[2].Name, "CALEB");
    strcpy(Options.CourseRecords[0].Showoff.Entries[2].Name, "CALEB");
    strcpy(Options.CourseRecords[0].TimedRace.Entries[2].Name, "CALEB");
    Options.CourseRecords[0].Race.Entries[3].Value = 27000;
    Options.CourseRecords[0].Showoff.Entries[3].Value = 75000;
    Options.CourseRecords[0].TimedRace.Entries[3].Value = 24000;
    strcpy(Options.CourseRecords[0].Race.Entries[3].Name, "ALEC");
    strcpy(Options.CourseRecords[0].Showoff.Entries[3].Name, "ALEC");
    strcpy(Options.CourseRecords[0].TimedRace.Entries[3].Name, "ALEC");
    Options.CourseRecords[0].Race.Entries[4].Value = 30000;
    Options.CourseRecords[0].Showoff.Entries[4].Value = 50000;
    Options.CourseRecords[0].TimedRace.Entries[4].Value = 24000;
    strcpy(Options.CourseRecords[0].Race.Entries[4].Name, "JASHA");
    strcpy(Options.CourseRecords[0].Showoff.Entries[4].Name, "JASHA");
    strcpy(Options.CourseRecords[0].TimedRace.Entries[4].Name, "JASHA");
    Options.CourseRecords[1].Race.Entries[0].Value = 17500;
    Options.CourseRecords[1].Showoff.Entries[0].Value = 200000;
    Options.CourseRecords[1].TimedRace.Entries[0].Value = 17500;
    strcpy(Options.CourseRecords[1].Race.Entries[0].Name, "VIKI");
    strcpy(Options.CourseRecords[1].Showoff.Entries[0].Name, "VIKI");
    strcpy(Options.CourseRecords[1].TimedRace.Entries[0].Name, "VIKI");
    Options.CourseRecords[1].Race.Entries[1].Value = 19000;
    Options.CourseRecords[1].Showoff.Entries[1].Value = 125000;
    Options.CourseRecords[1].TimedRace.Entries[1].Value = 17500;
    strcpy(Options.CourseRecords[1].Race.Entries[1].Name, "CAT");
    strcpy(Options.CourseRecords[1].Showoff.Entries[1].Name, "CAT");
    strcpy(Options.CourseRecords[1].TimedRace.Entries[1].Name, "CAT");
    Options.CourseRecords[1].Race.Entries[2].Value = 21000;
    Options.CourseRecords[1].Showoff.Entries[2].Value = 100000;
    Options.CourseRecords[1].TimedRace.Entries[2].Value = 17500;
    strcpy(Options.CourseRecords[1].Race.Entries[2].Name, "NAOMI");
    strcpy(Options.CourseRecords[1].Showoff.Entries[2].Name, "NAOMI");
    strcpy(Options.CourseRecords[1].TimedRace.Entries[2].Name, "NAOMI");
    Options.CourseRecords[1].Race.Entries[3].Value = 23000;
    Options.CourseRecords[1].Showoff.Entries[3].Value = 75000;
    Options.CourseRecords[1].TimedRace.Entries[3].Value = 17500;
    strcpy(Options.CourseRecords[1].Race.Entries[3].Name, "AKIRA K");
    strcpy(Options.CourseRecords[1].Showoff.Entries[3].Name, "AKIRA K");
    strcpy(Options.CourseRecords[1].TimedRace.Entries[3].Name, "AKIRA K");
    Options.CourseRecords[1].Race.Entries[4].Value = 25000;
    Options.CourseRecords[1].Showoff.Entries[4].Value = 60000;
    Options.CourseRecords[1].TimedRace.Entries[4].Value = 17500;
    strcpy(Options.CourseRecords[1].Race.Entries[4].Name, "KAHN");
    strcpy(Options.CourseRecords[1].Showoff.Entries[4].Name, "KAHN");
    strcpy(Options.CourseRecords[1].TimedRace.Entries[4].Name, "KAHN");
    Options.CourseRecords[3].Race.Entries[0].Value = 20000;
    Options.CourseRecords[3].Showoff.Entries[0].Value = 250000;
    Options.CourseRecords[3].TimedRace.Entries[0].Value = 22500;
    strcpy(Options.CourseRecords[3].Race.Entries[0].Name, "EASE3");
    strcpy(Options.CourseRecords[3].Showoff.Entries[0].Name, "EASE3");
    strcpy(Options.CourseRecords[3].TimedRace.Entries[0].Name, "EASE3");
    Options.CourseRecords[3].Race.Entries[1].Value = 21000;
    Options.CourseRecords[3].Showoff.Entries[1].Value = 225000;
    Options.CourseRecords[3].TimedRace.Entries[1].Value = 22500;
    strcpy(Options.CourseRecords[3].Race.Entries[1].Name, "FRESHG");
    strcpy(Options.CourseRecords[3].Showoff.Entries[1].Name, "FRESHG");
    strcpy(Options.CourseRecords[3].TimedRace.Entries[1].Name, "FRESHG");
    Options.CourseRecords[3].Race.Entries[2].Value = 23500;
    Options.CourseRecords[3].Showoff.Entries[2].Value = 165000;
    Options.CourseRecords[3].TimedRace.Entries[2].Value = 22500;
    strcpy(Options.CourseRecords[3].Race.Entries[2].Name, "EVB");
    strcpy(Options.CourseRecords[3].Showoff.Entries[2].Name, "EVB");
    strcpy(Options.CourseRecords[3].TimedRace.Entries[2].Name, "EVB");
    Options.CourseRecords[3].Race.Entries[3].Value = 25000;
    Options.CourseRecords[3].Showoff.Entries[3].Value = 155000;
    Options.CourseRecords[3].TimedRace.Entries[3].Value = 22500;
    strcpy(Options.CourseRecords[3].Race.Entries[3].Name, "MAKAYLA");
    strcpy(Options.CourseRecords[3].Showoff.Entries[3].Name, "MAKAYLA");
    strcpy(Options.CourseRecords[3].TimedRace.Entries[3].Name, "MAKAYLA");
    Options.CourseRecords[3].Race.Entries[4].Value = 27000;
    Options.CourseRecords[3].Showoff.Entries[4].Value = 125000;
    Options.CourseRecords[3].TimedRace.Entries[4].Value = 22500;
    strcpy(Options.CourseRecords[3].Race.Entries[4].Name, "TRACY");
    strcpy(Options.CourseRecords[3].Showoff.Entries[4].Name, "TRACY");
    strcpy(Options.CourseRecords[3].TimedRace.Entries[4].Name, "TRACY");
    Options.CourseRecords[11].Race.Entries[0].Value = 29500;
    Options.CourseRecords[11].Showoff.Entries[0].Value = 300000;
    Options.CourseRecords[11].TimedRace.Entries[0].Value = 29500;
    strcpy(Options.CourseRecords[11].Race.Entries[0].Name, "BORANATOR");
    strcpy(Options.CourseRecords[11].Showoff.Entries[0].Name, "BORANATOR");
    strcpy(Options.CourseRecords[11].TimedRace.Entries[0].Name, "BORANATOR");
    Options.CourseRecords[11].Race.Entries[1].Value = 30500;
    Options.CourseRecords[11].Showoff.Entries[1].Value = 285000;
    Options.CourseRecords[11].TimedRace.Entries[1].Value = 29500;
    strcpy(Options.CourseRecords[11].Race.Entries[1].Name, "SITO");
    strcpy(Options.CourseRecords[11].Showoff.Entries[1].Name, "SITO");
    strcpy(Options.CourseRecords[11].TimedRace.Entries[1].Name, "SITO");
    Options.CourseRecords[11].Race.Entries[2].Value = 31500;
    Options.CourseRecords[11].Showoff.Entries[2].Value = 225000;
    Options.CourseRecords[11].TimedRace.Entries[2].Value = 29500;
    strcpy(Options.CourseRecords[11].Race.Entries[2].Name, "LVT SWEET");
    strcpy(Options.CourseRecords[11].Showoff.Entries[2].Name, "LVT SWEET");
    strcpy(Options.CourseRecords[11].TimedRace.Entries[2].Name, "LVT SWEET");
    Options.CourseRecords[11].Race.Entries[3].Value = 33000;
    Options.CourseRecords[11].Showoff.Entries[3].Value = 175000;
    Options.CourseRecords[11].TimedRace.Entries[3].Value = 29500;
    strcpy(Options.CourseRecords[11].Race.Entries[3].Name, "BUCKNER");
    strcpy(Options.CourseRecords[11].Showoff.Entries[3].Name, "BUCKNER");
    strcpy(Options.CourseRecords[11].TimedRace.Entries[3].Name, "BUCKNER");
    Options.CourseRecords[11].Race.Entries[4].Value = 34500;
    Options.CourseRecords[11].Showoff.Entries[4].Value = 150000;
    Options.CourseRecords[11].TimedRace.Entries[4].Value = 29500;
    strcpy(Options.CourseRecords[11].Race.Entries[4].Name, "CHAISE");
    strcpy(Options.CourseRecords[11].Showoff.Entries[4].Name, "CHAISE");
    strcpy(Options.CourseRecords[11].TimedRace.Entries[4].Name, "CHAISE");
    Options.CourseRecords[6].Race.Entries[0].Value = 7711;
    Options.CourseRecords[6].Showoff.Entries[0].Value = 400000;
    Options.CourseRecords[6].TimedRace.Entries[0].Value = 7711;
    strcpy(Options.CourseRecords[6].Race.Entries[0].Name, "ANNIE");
    strcpy(Options.CourseRecords[6].Showoff.Entries[0].Name, "ANNIE");
    strcpy(Options.CourseRecords[6].TimedRace.Entries[0].Name, "ANNIE");
    Options.CourseRecords[6].Race.Entries[1].Value = 7712;
    Options.CourseRecords[6].Showoff.Entries[1].Value = 350000;
    Options.CourseRecords[6].TimedRace.Entries[1].Value = 7711;
    strcpy(Options.CourseRecords[6].Race.Entries[1].Name, "THE PLUM");
    strcpy(Options.CourseRecords[6].Showoff.Entries[1].Name, "THE PLUM");
    strcpy(Options.CourseRecords[6].TimedRace.Entries[1].Name, "THE PLUM");
    Options.CourseRecords[6].Race.Entries[2].Value = 7713;
    Options.CourseRecords[6].Showoff.Entries[2].Value = 275000;
    Options.CourseRecords[6].TimedRace.Entries[2].Value = 7711;
    strcpy(Options.CourseRecords[6].Race.Entries[2].Name, "TAZ");
    strcpy(Options.CourseRecords[6].Showoff.Entries[2].Name, "TAZ");
    strcpy(Options.CourseRecords[6].TimedRace.Entries[2].Name, "TAZ");
    Options.CourseRecords[6].Race.Entries[3].Value = 7714;
    Options.CourseRecords[6].Showoff.Entries[3].Value = 240000;
    Options.CourseRecords[6].TimedRace.Entries[3].Value = 7711;
    strcpy(Options.CourseRecords[6].Race.Entries[3].Name, "TBJ");
    strcpy(Options.CourseRecords[6].Showoff.Entries[3].Name, "TBJ");
    strcpy(Options.CourseRecords[6].TimedRace.Entries[3].Name, "TBJ");
    Options.CourseRecords[6].Race.Entries[4].Value = 7715;
    Options.CourseRecords[6].Showoff.Entries[4].Value = 225000;
    Options.CourseRecords[6].TimedRace.Entries[4].Value = 7711;
    strcpy(Options.CourseRecords[6].Race.Entries[4].Name, "SPINTACK");
    strcpy(Options.CourseRecords[6].Showoff.Entries[4].Name, "SPINTACK");
    strcpy(Options.CourseRecords[6].TimedRace.Entries[4].Name, "SPINTACK");
    Options.CourseRecords[8].Race.Entries[0].Value = 25000;
    Options.CourseRecords[8].Showoff.Entries[0].Value = 150000;
    Options.CourseRecords[8].TimedRace.Entries[0].Value = 27000;
    strcpy(Options.CourseRecords[8].Race.Entries[0].Name, "LIL LAR");
    strcpy(Options.CourseRecords[8].Showoff.Entries[0].Name, "LIL LAR");
    strcpy(Options.CourseRecords[8].TimedRace.Entries[0].Name, "LIL LAR");
    Options.CourseRecords[8].Race.Entries[1].Value = 26500;
    Options.CourseRecords[8].Showoff.Entries[1].Value = 100000;
    Options.CourseRecords[8].TimedRace.Entries[1].Value = 27000;
    strcpy(Options.CourseRecords[8].Race.Entries[1].Name, "SPB");
    strcpy(Options.CourseRecords[8].Showoff.Entries[1].Name, "SPB");
    strcpy(Options.CourseRecords[8].TimedRace.Entries[1].Name, "SPB");
    Options.CourseRecords[8].Race.Entries[2].Value = 28000;
    Options.CourseRecords[8].Showoff.Entries[2].Value = 80000;
    Options.CourseRecords[8].TimedRace.Entries[2].Value = 27000;
    strcpy(Options.CourseRecords[8].Race.Entries[2].Name, "JD");
    strcpy(Options.CourseRecords[8].Showoff.Entries[2].Name, "JD");
    strcpy(Options.CourseRecords[8].TimedRace.Entries[2].Name, "JD");
    Options.CourseRecords[8].Race.Entries[3].Value = 30000;
    Options.CourseRecords[8].Showoff.Entries[3].Value = 65000;
    Options.CourseRecords[8].TimedRace.Entries[3].Value = 27000;
    strcpy(Options.CourseRecords[8].Race.Entries[3].Name, "LB");
    strcpy(Options.CourseRecords[8].Showoff.Entries[3].Name, "LB");
    strcpy(Options.CourseRecords[8].TimedRace.Entries[3].Name, "LB");
    Options.CourseRecords[8].Race.Entries[4].Value = 32000;
    Options.CourseRecords[8].Showoff.Entries[4].Value = 50000;
    Options.CourseRecords[8].TimedRace.Entries[4].Value = 27000;
    strcpy(Options.CourseRecords[8].Race.Entries[4].Name, "TBBJ");
    strcpy(Options.CourseRecords[8].Showoff.Entries[4].Name, "TBBJ");
    strcpy(Options.CourseRecords[8].TimedRace.Entries[4].Name, "TBBJ");
    Options.CourseRecords[2].Race.Entries[0].Value = 32500;
    Options.CourseRecords[2].Showoff.Entries[0].Value = 250000;
    Options.CourseRecords[2].TimedRace.Entries[0].Value = 34500;
    strcpy(Options.CourseRecords[2].Race.Entries[0].Name, "HYCO");
    strcpy(Options.CourseRecords[2].Showoff.Entries[0].Name, "HYCO");
    strcpy(Options.CourseRecords[2].TimedRace.Entries[0].Name, "HYCO");
    Options.CourseRecords[2].Race.Entries[1].Value = 34000;
    Options.CourseRecords[2].Showoff.Entries[1].Value = 215000;
    Options.CourseRecords[2].TimedRace.Entries[1].Value = 34500;
    strcpy(Options.CourseRecords[2].Race.Entries[1].Name, "CONOR");
    strcpy(Options.CourseRecords[2].Showoff.Entries[1].Name, "CONOR");
    strcpy(Options.CourseRecords[2].TimedRace.Entries[1].Name, "CONOR");
    Options.CourseRecords[2].Race.Entries[2].Value = 35500;
    Options.CourseRecords[2].Showoff.Entries[2].Value = 185000;
    Options.CourseRecords[2].TimedRace.Entries[2].Value = 34500;
    strcpy(Options.CourseRecords[2].Race.Entries[2].Name, "CHUCKY");
    strcpy(Options.CourseRecords[2].Showoff.Entries[2].Name, "CHUCKY");
    strcpy(Options.CourseRecords[2].TimedRace.Entries[2].Name, "CHUCKY");
    Options.CourseRecords[2].Race.Entries[3].Value = 37000;
    Options.CourseRecords[2].Showoff.Entries[3].Value = 100000;
    Options.CourseRecords[2].TimedRace.Entries[3].Value = 34500;
    strcpy(Options.CourseRecords[2].Race.Entries[3].Name, "NATZ");
    strcpy(Options.CourseRecords[2].Showoff.Entries[3].Name, "NATZ");
    strcpy(Options.CourseRecords[2].TimedRace.Entries[3].Name, "NATZ");
    Options.CourseRecords[2].Race.Entries[4].Value = 38500;
    Options.CourseRecords[2].Showoff.Entries[4].Value = 65000;
    Options.CourseRecords[2].TimedRace.Entries[4].Value = 34500;
    strcpy(Options.CourseRecords[2].Race.Entries[4].Name, "LUCAS");
    strcpy(Options.CourseRecords[2].Showoff.Entries[4].Name, "LUCAS");
    strcpy(Options.CourseRecords[2].TimedRace.Entries[4].Name, "LUCAS");
    Options.CourseRecords[5].Race.Entries[0].Value = 15500;
    Options.CourseRecords[5].Showoff.Entries[0].Value = 175000;
    Options.CourseRecords[5].TimedRace.Entries[0].Value = 16500;
    strcpy(Options.CourseRecords[5].Race.Entries[0].Name, "YOURPAL");
    strcpy(Options.CourseRecords[5].Showoff.Entries[0].Name, "YOURPAL");
    strcpy(Options.CourseRecords[5].TimedRace.Entries[0].Name, "YOURPAL");
    Options.CourseRecords[5].Race.Entries[1].Value = 17000;
    Options.CourseRecords[5].Showoff.Entries[1].Value = 160000;
    Options.CourseRecords[5].TimedRace.Entries[1].Value = 16500;
    strcpy(Options.CourseRecords[5].Race.Entries[1].Name, "JJ");
    strcpy(Options.CourseRecords[5].Showoff.Entries[1].Name, "JJ");
    strcpy(Options.CourseRecords[5].TimedRace.Entries[1].Name, "JJ");
    Options.CourseRecords[5].Race.Entries[2].Value = 18000;
    Options.CourseRecords[5].Showoff.Entries[2].Value = 100000;
    Options.CourseRecords[5].TimedRace.Entries[2].Value = 16500;
    strcpy(Options.CourseRecords[5].Race.Entries[2].Name, "SMURRAY");
    strcpy(Options.CourseRecords[5].Showoff.Entries[2].Name, "SMURRAY");
    strcpy(Options.CourseRecords[5].TimedRace.Entries[2].Name, "SMURRAY");
    Options.CourseRecords[5].Race.Entries[3].Value = 19500;
    Options.CourseRecords[5].Showoff.Entries[3].Value = 80000;
    Options.CourseRecords[5].TimedRace.Entries[3].Value = 16500;
    strcpy(Options.CourseRecords[5].Race.Entries[3].Name, "ABBEY");
    strcpy(Options.CourseRecords[5].Showoff.Entries[3].Name, "ABBEY");
    strcpy(Options.CourseRecords[5].TimedRace.Entries[3].Name, "ABBEY");
    Options.CourseRecords[5].Race.Entries[4].Value = 21000;
    Options.CourseRecords[5].Showoff.Entries[4].Value = 75000;
    Options.CourseRecords[5].TimedRace.Entries[4].Value = 16500;
    strcpy(Options.CourseRecords[5].Race.Entries[4].Name, "TOAD");
    strcpy(Options.CourseRecords[5].Showoff.Entries[4].Name, "TOAD");
    strcpy(Options.CourseRecords[5].TimedRace.Entries[4].Name, "TOAD");
    Options.CourseRecords[9].Race.Entries[0].Value = 7711;
    Options.CourseRecords[9].Showoff.Entries[0].Value = 200000;
    Options.CourseRecords[9].TimedRace.Entries[0].Value = 7711;
    strcpy(Options.CourseRecords[9].Race.Entries[0].Name, "PRETTYBOY");
    strcpy(Options.CourseRecords[9].Showoff.Entries[0].Name, "PRETTYBOY");
    strcpy(Options.CourseRecords[9].TimedRace.Entries[0].Name, "PRETTYBOY");
    Options.CourseRecords[9].Race.Entries[1].Value = 7712;
    Options.CourseRecords[9].Showoff.Entries[1].Value = 190000;
    Options.CourseRecords[9].TimedRace.Entries[1].Value = 7711;
    strcpy(Options.CourseRecords[9].Race.Entries[1].Name, "JESTER");
    strcpy(Options.CourseRecords[9].Showoff.Entries[1].Name, "JESTER");
    strcpy(Options.CourseRecords[9].TimedRace.Entries[1].Name, "JESTER");
    Options.CourseRecords[9].Race.Entries[2].Value = 7713;
    Options.CourseRecords[9].Showoff.Entries[2].Value = 180000;
    Options.CourseRecords[9].TimedRace.Entries[2].Value = 7711;
    strcpy(Options.CourseRecords[9].Race.Entries[2].Name, "SILVERSRF");
    strcpy(Options.CourseRecords[9].Showoff.Entries[2].Name, "SILVERSRF");
    strcpy(Options.CourseRecords[9].TimedRace.Entries[2].Name, "SILVERSRF");
    Options.CourseRecords[9].Race.Entries[3].Value = 7714;
    Options.CourseRecords[9].Showoff.Entries[3].Value = 170000;
    Options.CourseRecords[9].TimedRace.Entries[3].Value = 7711;
    strcpy(Options.CourseRecords[9].Race.Entries[3].Name, "SICKBOY");
    strcpy(Options.CourseRecords[9].Showoff.Entries[3].Name, "SICKBOY");
    strcpy(Options.CourseRecords[9].TimedRace.Entries[3].Name, "SICKBOY");
    Options.CourseRecords[9].Race.Entries[4].Value = 7715;
    Options.CourseRecords[9].Showoff.Entries[4].Value = 160000;
    Options.CourseRecords[9].TimedRace.Entries[4].Value = 7711;
    strcpy(Options.CourseRecords[9].Race.Entries[4].Name, "NEOPOLITN");
    strcpy(Options.CourseRecords[9].Showoff.Entries[4].Name, "NEOPOLITN");
    strcpy(Options.CourseRecords[9].TimedRace.Entries[4].Name, "NEOPOLITN");
    Options.CourseRecords[4].Race.Entries[0].Value = 27000;
    Options.CourseRecords[4].Showoff.Entries[0].Value = 200000;
    Options.CourseRecords[4].TimedRace.Entries[0].Value = 27500;
    strcpy(Options.CourseRecords[4].Race.Entries[0].Name, "QUANTUM");
    strcpy(Options.CourseRecords[4].Showoff.Entries[0].Name, "QUANTUM");
    strcpy(Options.CourseRecords[4].TimedRace.Entries[0].Name, "QUANTUM");
    Options.CourseRecords[4].Race.Entries[1].Value = 28000;
    Options.CourseRecords[4].Showoff.Entries[1].Value = 150000;
    Options.CourseRecords[4].TimedRace.Entries[1].Value = 27500;
    strcpy(Options.CourseRecords[4].Race.Entries[1].Name, "WHARGOUL");
    strcpy(Options.CourseRecords[4].Showoff.Entries[1].Name, "WHARGOUL");
    strcpy(Options.CourseRecords[4].TimedRace.Entries[1].Name, "WHARGOUL");
    Options.CourseRecords[4].Race.Entries[2].Value = 29500;
    Options.CourseRecords[4].Showoff.Entries[2].Value = 120000;
    Options.CourseRecords[4].TimedRace.Entries[2].Value = 27500;
    strcpy(Options.CourseRecords[4].Race.Entries[2].Name, "JOSH");
    strcpy(Options.CourseRecords[4].Showoff.Entries[2].Name, "JOSH");
    strcpy(Options.CourseRecords[4].TimedRace.Entries[2].Name, "JOSH");
    Options.CourseRecords[4].Race.Entries[3].Value = 30500;
    Options.CourseRecords[4].Showoff.Entries[3].Value = 75000;
    Options.CourseRecords[4].TimedRace.Entries[3].Value = 27500;
    strcpy(Options.CourseRecords[4].Race.Entries[3].Name, "PJ");
    strcpy(Options.CourseRecords[4].Showoff.Entries[3].Name, "PJ");
    strcpy(Options.CourseRecords[4].TimedRace.Entries[3].Name, "PJ");
    Options.CourseRecords[4].Race.Entries[4].Value = 32000;
    Options.CourseRecords[4].Showoff.Entries[4].Value = 50000;
    Options.CourseRecords[4].TimedRace.Entries[4].Value = 27500;
    strcpy(Options.CourseRecords[4].Race.Entries[4].Name, "MADELEINE");
    strcpy(Options.CourseRecords[4].Showoff.Entries[4].Name, "MADELEINE");
    strcpy(Options.CourseRecords[4].TimedRace.Entries[4].Name, "MADELEINE");
    Options.CourseRecords[7].Race.Entries[0].Value = 7711;
    Options.CourseRecords[7].Showoff.Entries[0].Value = 200000;
    Options.CourseRecords[7].TimedRace.Entries[0].Value = 7711;
    strcpy(Options.CourseRecords[7].Race.Entries[0].Name, "BOB");
    strcpy(Options.CourseRecords[7].Showoff.Entries[0].Name, "BOB");
    strcpy(Options.CourseRecords[7].TimedRace.Entries[0].Name, "BOB");
    Options.CourseRecords[7].Race.Entries[1].Value = 7712;
    Options.CourseRecords[7].Showoff.Entries[1].Value = 160000;
    Options.CourseRecords[7].TimedRace.Entries[1].Value = 7711;
    strcpy(Options.CourseRecords[7].Race.Entries[1].Name, "AIR JER");
    strcpy(Options.CourseRecords[7].Showoff.Entries[1].Name, "AIR JER");
    strcpy(Options.CourseRecords[7].TimedRace.Entries[1].Name, "AIR JER");
    Options.CourseRecords[7].Race.Entries[2].Value = 7713;
    Options.CourseRecords[7].Showoff.Entries[2].Value = 140000;
    Options.CourseRecords[7].TimedRace.Entries[2].Value = 7711;
    strcpy(Options.CourseRecords[7].Race.Entries[2].Name, "RIPPER");
    strcpy(Options.CourseRecords[7].Showoff.Entries[2].Name, "RIPPER");
    strcpy(Options.CourseRecords[7].TimedRace.Entries[2].Name, "RIPPER");
    Options.CourseRecords[7].Race.Entries[3].Value = 7714;
    Options.CourseRecords[7].Showoff.Entries[3].Value = 120000;
    Options.CourseRecords[7].TimedRace.Entries[3].Value = 7711;
    strcpy(Options.CourseRecords[7].Race.Entries[3].Name, "RIDESGOOD");
    strcpy(Options.CourseRecords[7].Showoff.Entries[3].Name, "RIDESGOOD");
    strcpy(Options.CourseRecords[7].TimedRace.Entries[3].Name, "RIDESGOOD");
    Options.CourseRecords[7].Race.Entries[4].Value = 7715;
    Options.CourseRecords[7].Showoff.Entries[4].Value = 100000;
    Options.CourseRecords[7].TimedRace.Entries[4].Value = 7711;
    strcpy(Options.CourseRecords[7].Race.Entries[4].Name, "YAKBAR");
    strcpy(Options.CourseRecords[7].Showoff.Entries[4].Name, "YAKBAR");
    strcpy(Options.CourseRecords[7].TimedRace.Entries[4].Name, "YAKBAR");
    Options.OpenCourses = 0x407;
    Options.OpenRiders =
        (1 << kFrontEndRiderOrder[0]) | (1 << kFrontEndRiderOrder[1]) | (1 << kFrontEndRiderOrder[2]) | (
            1 << kFrontEndRiderOrder[3]);
    NextScreen = NEXT_FRONT_END;
    ReplayFile = 0;
    for (int i = 0; i < 12; i++) {
        for (int j = 0; j < 13; j++) {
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
        Options.RiderProgress[i].Bests.LongestTimes[0].Value = 0.0f;
        Options.RiderProgress[i].Bests.LongestTimes[0].Track = COURSE_NONE;
        Options.RiderProgress[i].Bests.LongestTimes[1].Value = 0.0f;
        Options.RiderProgress[i].Bests.LongestTimes[1].Track = COURSE_NONE;
        Options.RiderProgress[i].Bests.LongestTimes[2].Value = 0.0f;
        Options.RiderProgress[i].Bests.LongestTimes[2].Track = COURSE_NONE;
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
    for (int i = 0; i < 4; i++) {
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
tRecordTable* cGameData::getRecords(int which, int index)
{
    if (which == kRecordList_Race) {
        return &Options.CourseRecords[index].Race;
    }
    if (which == kRecordList_Showoff) {
        return &Options.CourseRecords[index].Showoff;
    }
    if (which == kRecordList_TimedRace) {
        return &Options.CourseRecords[index].TimedRace;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getRankName__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getRankName(int n)
{
    if (n == 0) {
        return getText(kCharStatus0);
    }
    if (n == 1) {
        return getText(kCharStatus1);
    }
    if (n == 2) {
        return getText(kCharStatus2);
    }
    if (n == 3) {
        return getText(kCharStatus3);
    }
    if (n == 4) {
        return getText(kCharStatus4);
    }
    if (n == 5) {
        return getText(kCharStatus5);
    }
    if (n == 6) {
        return getText(kCharStatus6);
    }
    if (n == 7) {
        return getText(kCharStatus7);
    }
    if (n == 8) {
        return getText(kCharStatus8);
    }
    if (n == 9) {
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
        while (slot < 4 && Slots[slot].Id >= 0) {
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
    int players[12];
    tRiderSetup* records[12];
    int i;
    for (i = 0; i < 12; i++) {
        players[i] = 4;
        records[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            int rider = Slots[i].Info->Rider;
            if (Slots[i].Id < players[rider]) {
                players[rider] = Slots[i].Id;
                records[rider] = &Slots[i].Setup;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (players[i] != 4) {
            if (func_002CE04C(&Options.Records[i], sizeof(tRiderSetup))
                != func_002CE04C(records[i], sizeof(tRiderSetup))) {
                Options.Records[i] = *records[i];
                HasUnsavedChanges = 1;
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
    for (; i < 6; i++) {
        Roster.Entries[i].Index = -1;
    }
    saveRecords();
    for (i = 0; i < 4; i++) {
        Slots[i].LastId = Slots[i].Id;
        Slots[i].LastSetup = Slots[i].Setup;
    }
    Roster.AIRandomSeed = BXrand();
    Roster.RandomSeed = BXrand();
}
#endif

INCLUDE_ASM("main/gamedata", func_00163AA8__9cGameData);
#ifdef SKIP_ASM
void cGameData::func_00163AA8()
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
int cGameData::isRiderOpen(int bit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (Options.OpenRiders >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseExcluded__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isCourseExcluded(int bit)
{
    int masks[10] = {0x400, 0x400, 0x4C0, 0x480, 0x4C0, 0x4C0, 0x1FF, 0x4C0, 0x400, 0};
    return (masks[Roster.Mode] >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseOpen__9cGameDataii);
#ifdef SKIP_ASM
bool cGameData::isCourseOpen(int mode, int index)
{
    int masks[10] = {0xFFFFFBFF, 0xFFFFFBFF, 0xFFFFFB3F, 0xFFFFFB7F, 0xFFFFFB3F,
                     0xFFFFFB3F, 0xFFFFFE00, 0xFFFFFB3F, 0xFFFFFBFF, 0xFFFFFFFF};
    if (gCheatUnlockAll) {
        return (masks[mode] >> index) & 1;
    }
    if (mode - 4 < 3U) {
        if (index == 10) {
            return 1;
        }
        if (Slots[0].Id < 0) {
            return 0;
        }
        if (mode == kGameModeCircuitRace) {
            return Slots[0].Progress->Courses[index].IsRaceOpen;
        }
        return Slots[0].Progress->Courses[index].IsShowoffOpen;
    }
    return (Options.OpenCourses & (1 << index) & masks[mode]) != 0;
}
#endif

INCLUDE_ASM("main/gamedata", isThisCourseOpen__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isThisCourseOpen(int which)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    if (which - 4 < 2U) {
        if (Slots[0].Id < 0) {
            return 0;
        }
        if (which == 4) {
            return Slots[0].Progress->Courses[Roster.Course].IsRaceOpen;
        }
        return Slots[0].Progress->Courses[Roster.Course].IsShowoffOpen;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasBoard__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::hasBoard(int id, int bit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (Slots[findSlot(id)].Progress->OpenBoards >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasBody__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::hasBody(int id, int bit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (Slots[findSlot(id)].Progress->OpenOutfits >> bit) & 1;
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
int cGameData::getMedal(int mode, int index)
{
    if (Slots[0].Id < 0) {
        return 3;
    }
    if (mode == kGameModeCircuitRace) {
        return Slots[0].Progress->Courses[index].RaceMedal;
    }
    if (mode != kGameModeCircuitShowoff) {
        return 3;
    }
    return Slots[0].Progress->Courses[index].ShowoffMedal;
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
int tTrickBook::isPageComplete(int count)
{
    return countDoneOnPage(count) == getPageSize(count);
}
#endif

INCLUDE_ASM("main/gamedata", countCompletePages__10tTrickBook);
#ifdef SKIP_ASM
int tTrickBook::countCompletePages()
{
    int i = 0;
    while (isPageComplete(i)) {
        i++;
    }
    return i;
}
#endif

INCLUDE_ASM("main/gamedata", getPage__Fi);
#ifdef SKIP_ASM
int getPage(int count)
{
    if (count < 5) {
        return 0;
    } else if (count < 10) {
        return 1;
    } else if (count < 15) {
        return 2;
    } else if (count < 20) {
        return 3;
    } else if (count <= 24) {
        return 4;
    }
    return 5;
}
#endif

INCLUDE_ASM("main/gamedata", getPageSize__Fi);
#ifdef SKIP_ASM
int getPageSize(int count)
{
    return 5;
}
#endif

INCLUDE_ASM("main/gamedata", getFirstOfPage__Fi);
#ifdef SKIP_ASM
int getFirstOfPage(int count)
{
    switch (count) {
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
int tTrickBook::countDoneOnPage(int count)
{
    int n = 0;
    for (int i = 0; i < getPageSize(count); i++) {
        if (isDone(i + getFirstOfPage(count))) {
            n++;
        }
    }
    return n;
}
#endif

INCLUDE_ASM("main/gamedata", getFirstNotDone__10tTrickBook);
#ifdef SKIP_ASM
int tTrickBook::getFirstNotDone()
{
    int i = 0;
    do {
        if (!isDone(i)) {
            return i;
        }
        i++;
    } while (i < 30);
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", isDone__10tTrickBooki);
#ifdef SKIP_ASM
int tTrickBook::isDone(int bit)
{
    if (!((Done >> bit) & 1) && !((Unknown04 >> bit) & 1)) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", countPlayers__9cGameData);
#ifdef SKIP_ASM
int cGameData::countPlayers()
{
    int n = 0;
    for (int i = 0; i < 4; i++) {
        int slot = findSlot(i);
        if (slot >= 0) {
            if (Slots[slot].Info) {
                n++;
            }
        }
    }
    return n;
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
        // The points left and then the stat, as parts of their maximum; the match needs the name (97.1% without).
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
        // The points left and then the stat, as parts of their maximum; the match needs the name (98.3% without).
        float ratio = static_cast<float>(AvailablePoints[index]) / MaxPoints[index];
        Slots[index].Progress->ScaledPoints = static_cast<int>(ratio * PointScale[index]);
        ratio = static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat];
        Slots[index].Progress->ScaledStats[stat] = static_cast<int>(ratio * gRiderRecords[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

void func_00164630()
{
}

INCLUDE_ASM("main/gamedata", getStats__9cGameDataiP10tRiderStat);
#ifdef SKIP_ASM
void cGameData::getStats(int id, tRiderStat* stats)
{
    int index = findSlot(id);
    tRiderSetup* info = Slots[index].Info;
    fillStats(&Slots[index], &gBoardInfo[info->Rider][info->Board], stats);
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
    tRiderProgress* extra = Slots[findSlot(id)].Progress;
    int total = extra->RacePoints + extra->ShowoffPoints;
    if (total >= 240) {
        return kCharStatus0;
    }
    if (total >= 200) {
        return kCharStatus1;
    }
    if (total >= 160) {
        return kCharStatus2;
    }
    if (total >= 120) {
        return kCharStatus3;
    }
    if (total >= 90) {
        return kCharStatus4;
    }
    if (total >= 60) {
        return kCharStatus5;
    }
    if (total >= 35) {
        return kCharStatus6;
    }
    if (total >= 20) {
        return kCharStatus7;
    }
    if (total >= 5) {
        return kCharStatus8;
    }
    if (total >= 0) {
        return kCharStatus9;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getRankText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getRankText(int id)
{
    cUnknownTextTable* table = static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable);
    return LOCALE_getstr(table, getRankTextId(id));
}
#endif

INCLUDE_ASM("main/gamedata", getRank__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getRank(int id)
{
    tRiderProgress* extra = Slots[findSlot(id)].Progress;
    int total = extra->RacePoints + extra->ShowoffPoints;
    if (total >= 240) {
        return 0;
    }
    if (total >= 200) {
        return 1;
    }
    if (total >= 160) {
        return 2;
    }
    if (total >= 120) {
        return 3;
    }
    if (total >= 90) {
        return 4;
    }
    if (total >= 60) {
        return 5;
    }
    if (total >= 35) {
        return 6;
    }
    if (total >= 20) {
        return 7;
    }
    if (total >= 5) {
        return 8;
    }
    if (total >= 0) {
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
            HasUnsavedChanges = 1;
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
    tRiderSetup* info = Slots[findSlot(id)].Info;
    return getBoardTextureId(info->Rider, info->Board);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBoardTextureId(int id, int value)
{
    return getBoardTextureId(Slots[findSlot(id)].Info->Rider, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotSuitTextureId(int id)
{
    tRiderSetup* info = Slots[findSlot(id)].Info;
    return getSuitTextureId(info->Rider, info->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotSuitTextureId(int id, int value)
{
    return getSuitTextureId(Slots[findSlot(id)].Info->Rider, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotBodyModelId(int id)
{
    tRiderSetup* info = Slots[findSlot(id)].Info;
    return getBodyModelId(info->Rider, info->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBodyModelId(int id, int value)
{
    return getBodyModelId(Slots[findSlot(id)].Info->Rider, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotHeadTextureId(int id)
{
    tRiderSetup* info = Slots[findSlot(id)].Info;
    return getHeadTextureId(info->Rider, info->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadTextureId(int id, int value)
{
    return getHeadTextureId(Slots[findSlot(id)].Info->Rider, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotHeadModelId(int id)
{
    tRiderSetup* info = Slots[findSlot(id)].Info;
    return getHeadModelId(info->Rider, info->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadModelId(int id, int value)
{
    return getHeadModelId(Slots[findSlot(id)].Info->Rider, value);
}
#endif

INCLUDE_ASM("main/gamedata", getBody__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getBody(int id)
{
    return Slots[findSlot(id)].Info->Outfit;
}
#endif

INCLUDE_ASM("main/gamedata", setBody__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setBody(int id, int value)
{
    Slots[findSlot(id)].Info->Outfit = value;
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
void cGameData::setBoard(int id, int value)
{
    Slots[findSlot(id)].Info->Board = value;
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
// Ends a race: enters the riders of the players in the course's record lists.
void cGameData::endRace()
{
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
    for (i = 0; i < 4; i++) {
        if (Slots[i].NewTricks) {
            HasUnsavedChanges = 1;
        }
        Slots[i].NewTricks = 0;
    }
    for (i = 0; i < 5; i++) {
        gBeatenRecords[i].Rider = -1;
    }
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
                int slot = findSlot(rider->SlotId);
                libc__strcpy_newlib_(entry.Name, getPlayerName(rider->SlotId));
                entry.Rider = Slots[slot].Info->Rider;
                tRecordEntry* added =
                    insertRecord(&record->Showoff, Results.Records[index].TotalPoints, &entry);
                if (added) {
                    gBeatenRecords[count].Rider = rider->SlotId;
                    gBeatenRecords[count].Kind = kRecordList_Showoff;
                    gBeatenRecords[count].Part = &record->Showoff;
                    gBeatenRecords[count].Entry = added;
                    count++;
                }
            }
        }
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        for (i = 0; i < Roster.Count; i++) {
            int index = Results.Order[i];
            tRosterEntry* rider = &Roster.Entries[index];
            if (rider->SlotId >= 0) {
                int slot = findSlot(rider->SlotId);
                libc__strcpy_newlib_(entry.Name, getPlayerName(rider->SlotId));
                entry.Rider = Slots[slot].Info->Rider;
                tRecordEntry* added = insertRecord(&record->Race, Results.FinishTimes[index], &entry);
                if (added) {
                    gBeatenRecords[count].Rider = rider->SlotId;
                    gBeatenRecords[count].Kind = kRecordList_Race;
                    gBeatenRecords[count].Part = &record->Race;
                    gBeatenRecords[count].Entry = added;
                    count++;
                }
            }
        }
        break;
    case kGameModePracticeTimedRace: {
        int index = Results.Order[0];
        tRosterEntry* rider = &Roster.Entries[index];
        int slot = findSlot(rider->SlotId);
        libc__strcpy_newlib_(entry.Name, getPlayerName(rider->SlotId));
        entry.Rider = Slots[slot].Info->Rider;
        tRecordEntry* added = insertRecord(&record->TimedRace, Results.FinishTimes[index], &entry);
        if (added) {
            gBeatenRecords[count].Rider = rider->SlotId;
            gBeatenRecords[count].Kind = kRecordList_TimedRace;
            gBeatenRecords[count].Part = &record->TimedRace;
            gBeatenRecords[count].Entry = added;
            count++;
        }
        break;
    }
    }
    if (count > 0) {
        HasUnsavedChanges = 1;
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
    tRiderProgress* extra = slot->Progress;
    for (int i = 0; i < 4; i++) {
        int bonus = static_cast<int>(board->Bonuses[i] * 0.1f);
        stats[i].Min = MinStats[index][i];
        stats[i].Current = extra->Stats[i];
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
        Roster.Count = 6;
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
void cGameData::resetRecord(tRiderRecord* src, tRiderSetup* out)
{
    out->Rider = src->Rider;
    out->IsGoofy = src->IsGoofy;
    out->Unknown08 = src->Unknown30;
    out->Board = 0;
    out->Outfit = 0;
}
#endif

INCLUDE_ASM("main/gamedata", setupSingle__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupSingle()
{
    Roster.HeatAndCourse = 3;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            Slots[i].PadConfig = Options.Settings.PadConfigs[Slots[i].Id];
            setupPlayer(&Slots[i], &Roster.Entries[0]);
            Roster.Count = 1;
            break;
        }
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, 3);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupPractice__9cGameData);
#ifdef SKIP_ASM
// As setupSingle, but the rider starts with middling stats and none of his unlocked record.
void cGameData::setupPractice()
{
    Roster.HeatAndCourse = 3;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            Slots[i].PadConfig = Options.Settings.PadConfigs[Slots[i].Id];
            int saved = Slots[i].Info->Board;
            Slots[i].Info->Board = 0;
            tRiderProgress extra = *Slots[i].Progress;
            Slots[i].Progress->ScaledStats[0] = 45;
            Slots[i].Progress->ScaledStats[1] = 45;
            Slots[i].Progress->ScaledStats[2] = 45;
            Slots[i].Progress->ScaledStats[3] = 45;
            setupPlayer(&Slots[i], &Roster.Entries[0]);
            Slots[i].Info->Board = saved;
            *Slots[i].Progress = extra;
            break;
        }
    }
    Roster.Count = 1;
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, 3);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupRandomRoster__9cGameData);
#ifdef SKIP_ASM
// Fills the roster with six riders in random order.
void cGameData::setupRandomRoster()
{
    int riders[12];
    int keys[12];
    int i;
    Roster.HeatAndCourse = 3;
    Roster.Count = 6;
    for (i = 0; i < 12; i++) {
        riders[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(12, keys, riders);
    for (i = 0; i < Roster.Count; i++) {
        setupComputer(&gRiderRecords[riders[i]], 0, &Roster.Entries[i]);
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, 3);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupComputers__9cGameData);
#ifdef SKIP_ASM
// The same with as many riders as the options ask for.
void cGameData::setupComputers()
{
    int riders[12];
    int keys[12];
    int i;
    Roster.HeatAndCourse = 3;
    Roster.Count = Options.Settings.MaxBoarders;
    for (i = 0; i < 12; i++) {
        riders[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(12, keys, riders);
    for (i = 0; i < Roster.Count; i++) {
        setupComputer(&gRiderRecords[riders[i]], 0, &Roster.Entries[i]);
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    gRaceOpening.chooseForRace(Roster.Entries[0].Rider, Roster.Course, Roster.Mode, 3);
    gRaceOpening.chooseForRoster(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupRace__9cGameData);
#ifdef SKIP_ASM
// Fills the roster for a race: the players' riders, then their rivals, then others at random, in a random order.
void cGameData::setupRace()
{
    tRiderId riders[6];
    int slots[6];
    tRiderProgress* extra = 0;
    int used = 0;
    int count = 0;
    Roster.HeatAndCourse = 3;
    for (int i = 0; i < 6; i++) {
        riders[i] = RIDER_COUNT;
        slots[i] = -1;
    }
    for (int i = 0; i < 4 && count != Roster.Count; i++) {
        if (Slots[i].Id >= 0) {
            riders[count] = Slots[i].Info->Rider;
            slots[count] = i;
            used |= 1 << riders[count];
            extra = Slots[i].Progress;
            count++;
        }
    }
    if (riders[0] == 12) {
        riders[0] = static_cast<tRiderId>(BXrand() % 12);
        used |= 1 << riders[0];
        count++;
    }
    gRaceOpening.chooseForRace(riders[0], Roster.Course, Roster.Mode, 3);
    tRaceRivals* rivals = gRaceOpening.getRivals();
    for (int i = 0; i < 5 && count != Roster.Count; i++) {
        if (rivals->Riders[i] != 12 && !((used >> rivals->Riders[i]) & 1)) {
            riders[count] = rivals->Riders[i];
            used |= 1 << riders[count];
            count++;
        }
    }
    if (count < Roster.Count) {
        int weights[12];
        for (int i = 0; i < 12; i++) {
            if ((used >> i) & 1) {
                weights[i] = -1;
            } else {
                weights[i] = BXrand() % 10000;
            }
        }
        while (count < Roster.Count) {
            int most = -1;
            tRiderId rider = RIDER_COUNT;
            for (int i = 0; i < 12; i++) {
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
    if (Roster.Count >= 2) {
        tRiderId first = riders[0];
        tRiderId rider;
        int slot;
        for (int i = 0; i < Roster.Count; i++) {
            int j = BXrand() % Roster.Count;
            {
                slot = slots[j];
                rider = riders[j];
                int otherSlot = slots[i];
                tRiderId otherRider = riders[i];
                slots[j] = otherSlot;
                riders[j] = otherRider;
                slots[i] = slot;
                riders[i] = rider;
            }
        }
        int place = 0;
        while (place < Roster.Count && riders[place] != first) {
            place++;
        }
        if (Roster.Course == kVenueAlaska && (place == 2 || place == 3)) {
            {
                slot = slots[1];
                rider = riders[1];
                int otherSlot = slots[place];
                tRiderId otherRider = riders[place];
                slots[1] = otherSlot;
                riders[1] = otherRider;
                slots[place] = slot;
                riders[place] = rider;
            }
            place = 1;
        }
        if (rivals->Riders[0] != 12) {
            int other = -1;
            for (int i = 0; i < Roster.Count && other == -1; i++) {
                if (riders[i] == rivals->Riders[0]) {
                    other = i;
                }
            }
            if (other >= 0) {
                if (place == 0) {
                    if (other == 1) {
                        other = 0;
                    }
                    {
                        slot = slots[0];
                        rider = riders[0];
                        int otherSlot = slots[1];
                        tRiderId otherRider = riders[1];
                        slots[0] = otherSlot;
                        riders[0] = otherRider;
                        slots[1] = slot;
                        riders[1] = rider;
                    }
                    place = 1;
                }
                {
                    slot = slots[place - 1];
                    rider = riders[place - 1];
                    int otherSlot = slots[other];
                    tRiderId otherRider = riders[other];
                    slots[place - 1] = otherSlot;
                    riders[place - 1] = otherRider;
                    slots[other] = slot;
                    riders[other] = rider;
                }
            }
        }
        if (rivals->Riders[1] != 12) {
            int other = -1;
            for (int i = 0; i < Roster.Count && other == -1; i++) {
                if (riders[i] == rivals->Riders[1]) {
                    other = i;
                }
            }
            if (other >= 0) {
                if (place == Roster.Count - 1) {
                    if (other == Roster.Count - 2) {
                        other = place;
                    }
                    {
                        slot = slots[place];
                        rider = riders[place];
                        int otherSlot = slots[Roster.Count - 2];
                        tRiderId otherRider = riders[Roster.Count - 2];
                        slots[place] = otherSlot;
                        riders[place] = otherRider;
                        slots[Roster.Count - 2] = slot;
                        riders[Roster.Count - 2] = rider;
                    }
                    place = Roster.Count - 2;
                }
                {
                    slot = slots[place + 1];
                    rider = riders[place + 1];
                    int otherSlot = slots[other];
                    tRiderId otherRider = riders[other];
                    slots[place + 1] = otherSlot;
                    riders[place + 1] = otherRider;
                    slots[other] = slot;
                    riders[other] = rider;
                }
            }
        }
    }
    for (int i = 0; i < Roster.Count; i++) {
        int slot = slots[i];
        tRiderId rider = riders[i];
        if (slot < 0) {
            if (extra) {
                setupComputer(&gRiderRecords[rider], &extra->Rivals[rider], &Roster.Entries[i]);
            } else {
                setupComputer(&gRiderRecords[rider], 0, &Roster.Entries[i]);
            }
        } else {
            int outfit = Slots[slot].Info->Outfit;
            // An outfit that another player's same rider wears is changed, and the new one is checked again.
            int j = 0;
            while (j < 4) {
                if (j != slot && Slots[j].Id >= 0 && Slots[j].Info->Rider == rider &&
                    Slots[j].Info->Outfit == Slots[slot].Info->Outfit) {
                    Slots[slot].Info->Outfit = (Slots[j].Info->Outfit + 1) % 7;
                } else {
                    j++;
                }
            }
            Slots[slot].PadConfig = Options.Settings.PadConfigs[Slots[slot].Id];
            setupPlayer(&Slots[slot], &Roster.Entries[i]);
            Slots[slot].Info->Outfit = outfit;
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
    int count = Roster.Count;
    int i = 0;
    if (count > 0) {
        do {
            Roster.Entries[i].StartBoost = 1.0f;
            i++;
        } while (i < count);
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupVersus__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupVersus()
{
    Roster.Count = 0;
    for (int i = 0; i < 4; i++) {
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
        return 12;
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
    for (int i = 0; i < 4; i++) {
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
void cGameData::resetProgress(int index)
{
    resetRecord(&gRiderRecords[index], &Options.Records[index]);
    tRiderProgress* extra = &Options.RiderProgress[index];
    for (int i = 0; i < 13; i++) {
        extra->Courses[i].IsRaceOpen = 0;
        extra->Courses[i].IsShowoffOpen = 0;
        extra->Courses[i].RaceMedal = 3;
        extra->Courses[i].ShowoffMedal = 3;
    }
    extra->Courses[0].IsRaceOpen = 1;
    extra->Courses[0].IsShowoffOpen = 1;
    extra->RacePoints = 0;
    extra->ShowoffPoints = 0;
    extra->ScaledPoints = 0;
    extra->OpenBoards = 0;
    extra->OpenOutfits = 0;
    for (int i = 0; i < 12; i++) {
        if (riderBoard(index, i).PointsToOpen == 0) {
            extra->OpenBoards |= 1 << i;
        }
    }
    extra->OpenOutfits = 1;
    averageStats(extra->ScaledStats, gRiderRecords[index].Stats);
    for (int i = 0; i < 4; i++) {
        extra->Stats[i] = static_cast<int>(extra->ScaledStats[i] * 0.4f + 0.5f);
    }
    for (int i = 0; i < 12; i++) {
        extra->Rivals[i].PointsWon = 0;
        extra->Rivals[i].Anger = gpAggressionManager->getStartAnger(i, index);
    }
    HasUnsavedChanges = 1;
}
#endif

INCLUDE_ASM("main/gamedata", allocReplayFile__9cGameData);
#ifdef SKIP_ASM
void cGameData::allocReplayFile()
{
    ReplayFileSize = 0x80000;
    ReplayFile = REAL__MEM_alloc("Replay load", 0x80000, 0x10);
}
#endif
