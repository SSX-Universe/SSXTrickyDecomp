#include "common.h"
#include "math/eamath.h"
#ifdef SKIP_ASM
#include "bx/core/logprint.h"
// The order of the headers is the one that retail's .rodata shows.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "main/memcard.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "camera/camera.h"
#include "sound/bankmanager.h"
#endif
#include "util/debugmenu.h"

#ifdef SKIP_ASM
#include "render/ps2graphicsman.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "main/gamedata.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "stdio.h"
#include "ui/overlayman.h"
#include "ui/replayoverlay.h"
#include "ui/resultsoverlay.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// Descriptive names: the items of each menu, as onChange and onCommand get them.
enum {
    kRenderItem_SnowFall = 0,
    kRenderItem_SplitScreen = 1,
    kRenderItem_Brightness = 2,
    kRenderItem_DisplayFormat = 3,
};
enum {
    kBezierItem_WireMode = 0,
    kBezierItem_LightMaps = 1,
    kBezierItem_Shadows = 2,
    kBezierItem_NearLOD = 3,
    kBezierItem_FarLOD = 4,
};
enum {
    kGameItem_AIPaused = 0,
    kGameItem_EndRank = 1,
    kGameItem_EndGame = 2,
};
enum {
    kSoundItem_MusicVolume = 0,
    kSoundItem_SFXVolume = 1,
    kSoundItem_PAVolume = 2,
    kSoundItem_SpeechVolume = 4,
    kSoundItem_DSPVolume = 5,
    kSoundItem_BassVolume = 6,
    kSoundItem_MasterVolume = 7,
    kSoundItem_StereoMode = 8,
    kSoundItem_Preset = 9,
    kSoundItem_Language = 10,
    kSoundItem_Song = 11,
};
enum {
    kDebugItem_Exit = 0,
    kDebugItem_Restart = 1,
    kDebugItem_Replay = 2,
};

// Descriptive name: the caption of the debug menu's second line.
extern char gDebugMenuCaption[];

extern const tCFMEnumTag DisplayFormatNames[];
extern const tCFMEnumTag StereoModeNames[];
extern const tCFMEnumTag LanguageNames[];
extern const tCFMEnumTag PresetNames[];
#endif

INCLUDE_ASM("util/debugmenu", __15cResolutionMenu);
#ifdef SKIP_ASM
cResolutionMenu::cResolutionMenu()
    : Title("Resolution Menu"), Space(10)
{
    addItem(&Title, -1);
    addItem(&Space, -1);
    for (int i = 0; i < cAppMan::TheAppMan->GraphicsMan->GetNumDisplayModes(); i++) {
        cCommandMenuItem* item = &Modes[i];
        const char* name = cAppMan::TheAppMan->GraphicsMan->GetDisplayModeName(i);
        item->ID = i;
        item->setCaption(name);
        addItem(item, -1);
    }
}
#endif

INCLUDE_ASM("util/debugmenu", onGainFocus__15cResolutionMenuP8cMenuSys);
#ifdef SKIP_ASM
void cResolutionMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
    int mode = cAppMan::TheAppMan->GraphicsMan->GetDisplayMode();
    for (int i = 0; i < NumItems; i++) {
        if (Items[i]->canHaveFocus() && Items[i]->ID == mode) {
            setFocus(i);
        }
    }
}
#endif

INCLUDE_ASM("util/debugmenu", onCommand__15cResolutionMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cResolutionMenu::onCommand(cMenuItem* item, int command)
{
    cAppMan::TheAppMan->GraphicsMan->SetDisplayMode(item->ID);
    divideScreen(cAppMan::TheAppMan->Game);
    cAppMan::TheAppMan->Pads->flush();
    return MIR_PopMenu;
}
#endif

INCLUDE_RODATA("util/debugmenu", D_00388C70);

INCLUDE_RODATA("util/debugmenu", D_00388C80);

INCLUDE_RODATA("util/debugmenu", D_00388C90);

INCLUDE_RODATA("util/debugmenu", D_00388CA0);

INCLUDE_RODATA("util/debugmenu", D_00388CB8);

INCLUDE_RODATA("util/debugmenu", D_00388CC8);

INCLUDE_ASM("util/debugmenu", __18cRenderOptionsMenu);
#ifdef SKIP_ASM
const tCFMEnumTag DisplayFormatNames[] = { // descriptive name
    { "FullScreen", 0 },
    { "WideScreen", 1 },
    { "Animorphic", 2 },
};

cRenderOptionsMenu::cRenderOptionsMenu()
    : Title("Render Options"), Space(10), BezierItem(&BezierMenu, "Bezier Options"),
      SnowFallItem(kRenderItem_SnowFall, &SnowFall, "Snow fall:", "On", "Off"),
      SplitScreenItem(kRenderItem_SplitScreen, &SplitScreen, "Split Screen Mode:", "Horz", "Vert"),
      BrightnessItem(kRenderItem_Brightness, &Brightness, 0.5f, 2.0f, "Screen Brightness:"),
      DisplayFormatItem(kRenderItem_DisplayFormat, &DisplayFormat, "Display Mode", 3, DisplayFormatNames),
      ResolutionItem(&ResolutionMenu, "Resolution")
{
    SnowFall = cAppMan::TheAppMan->Game->IsSnowing;
    SplitScreen = true;
    Brightness = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->FilterBrightness;
    DisplayFormat = cAppMan::TheAppMan->GraphicsMan->GetTVDisplayFormat().mDisplayFormat;
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&ResolutionItem, -1);
    addItem(&BezierItem, -1);
    addItem(&SnowFallItem, -1);
    if (cAppMan::TheAppMan->Game->NumViews == 2) {
        addItem(&SplitScreenItem, -1);
    }
    addItem(&BrightnessItem, -1);
    addItem(&DisplayFormatItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__18cRenderOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cRenderOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case kRenderItem_SnowFall:
        cAppMan::TheAppMan->Game->IsSnowing = SnowFall;
        break;
    case kRenderItem_SplitScreen:
        cAppMan::TheAppMan->Game->Unknown29C = SplitScreen;
        divideScreen(cAppMan::TheAppMan->Game);
        break;
    case kRenderItem_Brightness:
        cAppMan::TheAppMan->setBrightness(Brightness);
        break;
    case kRenderItem_DisplayFormat:
        cAppMan::TheAppMan->GraphicsMan->SetTVDisplayFormat(static_cast<GMDisplayFormat>(DisplayFormat));
        break;
    }
}
#endif

INCLUDE_RODATA("util/debugmenu", D_00388CE8);

INCLUDE_RODATA("util/debugmenu", D_00388CF0);

INCLUDE_RODATA("util/debugmenu", D_00388CF8);

INCLUDE_RODATA("util/debugmenu", D_00388D10);

INCLUDE_RODATA("util/debugmenu", D_00388D18);

INCLUDE_RODATA("util/debugmenu", D_00388D20);

INCLUDE_RODATA("util/debugmenu", D_00388D38);

INCLUDE_RODATA("util/debugmenu", D_00388D48);

INCLUDE_ASM("util/debugmenu", __18cBezierOptionsMenu);
#ifdef SKIP_ASM
cBezierOptionsMenu::cBezierOptionsMenu()
    : Title("Bezier Options"), Space(10), WireModeItem(kBezierItem_WireMode, &WireMode, "Wire Frame", "On", "Off"),
      LightMapsItem(kBezierItem_LightMaps, &LightMaps, "Light Maps", "On", "Off"),
      ShadowsItem(kBezierItem_Shadows, &Shadows, "Shadows", "On", "Off"),
      NearLODItem(kBezierItem_NearLOD, &NearLOD, 1000.0f, 3000.0f, "Near LOD"),
      FarLODItem(kBezierItem_FarLOD, &FarLOD, 5000.0f, 15000.0f, "Far LOD")
{
    WireMode = cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->IsWireModeEnabled();
    LightMaps = cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->IsLightMapsEnabled();
    Shadows = cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->IsShadowsEnabled();
    NearLOD = cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->GetNearLOD();
    FarLOD = cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->GetFarLOD();
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&WireModeItem, -1);
    addItem(&LightMapsItem, -1);
    addItem(&ShadowsItem, -1);
    addItem(&NearLODItem, -1);
    addItem(&FarLODItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__18cBezierOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cBezierOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case kBezierItem_WireMode:
        cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->EnableWireMode(WireMode);
        break;
    case kBezierItem_LightMaps:
        cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->EnableLightMaps(LightMaps);
        break;
    case kBezierItem_Shadows:
        cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->EnableShadows(Shadows);
        break;
    case kBezierItem_NearLOD:
        cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->SetNearLOD(NearLOD);
        break;
    case kBezierItem_FarLOD:
        cAppMan::TheAppMan->GraphicsMan->GetBezierMan()->SetFarLOD(FarLOD);
        break;
    }
}
#endif

INCLUDE_RODATA("util/debugmenu", D_00388DB8);

INCLUDE_ASM("util/debugmenu", __16cGameOptionsMenu);
#ifdef SKIP_ASM
cGameOptionsMenu::cGameOptionsMenu()
    : Title("Game Options"), Space(10), AIPausedItem(kGameItem_AIPaused, &AIPaused, "AI Paused:", "On", "Off"),
      EndRankItem(kGameItem_EndRank, &EndRank, 1, 6, "End Race: User Rank"), EndGameItem(kGameItem_EndGame, "Force End Game", 0)
{
    AIPaused = cAppMan::TheAppMan->Game->isPaused();
    EndRank = 1;
    EndRankItem.setMinMax(1, cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated);
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&AIPausedItem, -1);
    addItem(&EndRankItem, -1);
    addItem(&EndGameItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", onCommand__16cGameOptionsMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cGameOptionsMenu::onCommand(cMenuItem* item, int command)
{
    if (item->ID == kGameItem_EndGame) {
        for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
            cAppMan::TheAppMan->Game->AI->Boarders[i]->doFinishEvent();
        }
        cAppMan::TheAppMan->Game->AI->finishRace(EndRank - 1);
        return MIR_ExitMenu;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__16cGameOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cGameOptionsMenu::onChange(cMenuItem* item)
{
    if (item->ID == kGameItem_AIPaused) {
        cAppMan::TheAppMan->Game->Unknown48 = AIPaused;
    }
}
#endif

INCLUDE_ASM("util/debugmenu", __10cDebugMenu);
#ifdef SKIP_ASM
cDebugMenu::cDebugMenu()
    : Title("BX Debug Menu"), NameItem(gDebugMenuCaption), Space(10), ReturnItem("Return To Race"),
      ReplayItem(kDebugItem_Replay, "Instant Replay", 0), RestartItem(kDebugItem_Restart, "Restart Race", 0),
      RenderItem(&RenderMenu, "Render Options"),
      GameItem(&GameMenu, "Game Options"), SoundItem(&SoundMenu, "Sound Options"), ExitItem(kDebugItem_Exit, "Exit the Game", 0)
{
    sprintf(gDebugMenuCaption, "BX");
    NameItem.setCaption(gDebugMenuCaption);
    addItem(&Title, -1);
    addItem(&NameItem, -1);
    addItem(&Space, -1);
    addItem(&ReturnItem, -1);
    if (cAppMan::TheAppMan->Game->Replay && gGameData.Roster.Mode != kGameModeLesson) {
        addItem(&ReplayItem, -1);
    }
    addItem(&RestartItem, -1);
    addItem(&RenderItem, -1);
    addItem(&GameItem, -1);
    addItem(&SoundItem, -1);
    addItem(&ExitItem, -1);
    func_00187AD0();
}
#endif

void cDebugMenu::func_00187AD0()
{
}

INCLUDE_ASM("util/debugmenu", onCommand__10cDebugMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cDebugMenu::onCommand(cMenuItem* item, int command)
{
    switch (item->ID) {
    case kDebugItem_Exit:
        gGameData.Unknown3704 = 1;
        gGameData.applyOptions();
        gGameData.Unknown3260 = tUnknown3260_2;
        cAppMan::TheAppMan->Game->Unknown54 = 1;
        gGameData.clearAllNew();
        return MIR_PopMenu;
    case kDebugItem_Restart:
        cAppMan::TheAppMan->Game->restart();
        return MIR_PopMenu;
    case kDebugItem_Replay:
        gMenuSystem.activate(0);
        cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayReplay, -1);
        cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->setState(1);
        return MIR_Null;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/debugmenu", onGainFocus__10cDebugMenuP8cMenuSys);
#ifdef SKIP_ASM
void cDebugMenu::onGainFocus(cMenuSys* menuSys)
{
    gpBXAudio->PauseAudio();
    gpBXAudio->PlayPauseSound();
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("util/debugmenu", onLoseFocus__10cDebugMenu);
#ifdef SKIP_ASM
void cDebugMenu::onLoseFocus()
{
    if (!MenuSys->MenuDepth && !cAppMan::TheAppMan->Game->Unknown54) {
        bxLogPrint("Resume\n");
        gpBXAudio->ResumeAudio();
    }
    if (cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->Loaded) {
        cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayReplay, -1);
    }
}
#endif

INCLUDE_RODATA("util/debugmenu", D_00388E70);

INCLUDE_RODATA("util/debugmenu", D_00388E78);

INCLUDE_RODATA("util/debugmenu", D_00388E80);

INCLUDE_RODATA("util/debugmenu", D_00388E88);

INCLUDE_RODATA("util/debugmenu", D_00388EA0);

INCLUDE_RODATA("util/debugmenu", D_00388EB0);

INCLUDE_RODATA("util/debugmenu", D_00388EB8);

INCLUDE_RODATA("util/debugmenu", D_00388EC0);

INCLUDE_RODATA("util/debugmenu", D_00388EC8);

INCLUDE_RODATA("util/debugmenu", D_00388ED8);

INCLUDE_RODATA("util/debugmenu", D_00388F00);

INCLUDE_RODATA("util/debugmenu", D_00388F10);

INCLUDE_RODATA("util/debugmenu", D_00388F20);

INCLUDE_RODATA("util/debugmenu", D_00388F30);

INCLUDE_RODATA("util/debugmenu", D_00388F40);

INCLUDE_RODATA("util/debugmenu", D_00388F50);

INCLUDE_RODATA("util/debugmenu", D_00388F60);

INCLUDE_ASM("util/debugmenu", __16cSoundVolumeMenu);
#ifdef SKIP_ASM
const tCFMEnumTag StereoModeNames[] = { // descriptive name
    { "Mono", 0 },
    { "Stereo", 1 },
    { "3D", 2 },
};
const tCFMEnumTag LanguageNames[] = { // descriptive name
    { "American", 0 },
    { "British", 1 },
    { "German", 2 },
    { "French", 3 },
    { "Japanese", 4 },
};
const tCFMEnumTag PresetNames[] = { // descriptive name
    { "Tasty Mix", 0 },
    { "Music/SFX Only", 1 },
    { "Speech/SFX Only", 2 },
    { "SFX Only", 3 },
    { "Music Only", 4 },
    { "No Sound", 5 },
};

cSoundVolumeMenu::cSoundVolumeMenu()
    : MusicVolumeItem(kSoundItem_MusicVolume, &MusicVolume, 0, 11, "Music Volume"),
      SFXVolumeItem(kSoundItem_SFXVolume, &SFXVolume, 0, 11, "SFX Volume"),
      PAVolumeItem(kSoundItem_PAVolume, &PAVolume, 0, 11, "PA Volume"),
      SpeechVolumeItem(kSoundItem_SpeechVolume, &SpeechVolume, 0, 11, "Character Speech Volume"),
      DSPVolumeItem(kSoundItem_DSPVolume, &DSPVolume, 0, 11, "DSP Volume"),
      BassVolumeItem(kSoundItem_BassVolume, &BassVolume, 0, 11, "Bass Volume"),
      MasterVolumeItem(kSoundItem_MasterVolume, &MasterVolume, 0, 11, "Master Volume"),
      StereoModeItem(kSoundItem_StereoMode, &StereoMode, "Stereo Mode", 3, StereoModeNames),
      PresetItem(kSoundItem_Preset, &Preset, "Presets", 6, PresetNames),
      LanguageItem(kSoundItem_Language, &Language, "Language", 5, LanguageNames),
      SongItem(kSoundItem_Song)
{
    Preset = gpBXAudio->mPreset;
    MasterVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_Master));
    MusicVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_Music));
    SFXVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_SFX));
    PAVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_PA));
    setupSongs();
    addItem(&MasterVolumeItem, -1);
    addItem(&MusicVolumeItem, -1);
    addItem(&SFXVolumeItem, -1);
    addItem(&PAVolumeItem, -1);
    addItem(&PresetItem, -1);
    addItem(&SongItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", setupSongs__16cSoundVolumeMenu);
#ifdef SKIP_ASM
void cSoundVolumeMenu::setupSongs()
{
    int count = gpBXAudio->getNumActiveSongs();
    for (int i = 0; i < count; i++) {
        Songs[i].Text = gpBXAudio->SongNames[gpBXAudio->CurrentSong];
        Songs[i].Value = i;
        gpBXAudio->MUSIC_NextSong();
    }
    Song = 0;
    gpBXAudio->MUSIC_SelectSong(0);
    SongItem.setEnumTags(count, Songs);
    SongItem.setEnum(&Song);
    SongItem.setCaption("Music Selection");
}
#endif

INCLUDE_ASM("util/debugmenu", input__16cSoundVolumeMenu);
#ifdef SKIP_ASM
tMIR cSoundVolumeMenu::input()
{
    tMIR result = cMenu::input();
    return result;
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__16cSoundVolumeMenuP9cMenuItem);
#ifdef SKIP_ASM
void cSoundVolumeMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case kSoundItem_MasterVolume:
        gpBXAudio->SetCurrVolume(keVolumeControl_Master, bracket(0.0f, MasterVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_MusicVolume:
        gpBXAudio->SetCurrVolume(keVolumeControl_Music, bracket(0.0f, MusicVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_SFXVolume:
        gpBXAudio->SetCurrVolume(keVolumeControl_SFX, bracket(0.0f, SFXVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_PAVolume:
        gpBXAudio->SetCurrVolume(keVolumeControl_PA, bracket(0.0f, PAVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_Preset:
        gpBXAudio->SetPreset(Preset);
        MasterVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_Master));
        MusicVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_Music));
        SFXVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_SFX));
        PAVolume = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_PA));
        break;
    case kSoundItem_Song:
        gpBXAudio->MUSIC_SelectSong(Song);
        gpBXAudio->PlayReplayMusic();
        break;
    }
}
#endif

INCLUDE_ASM("util/debugmenu", _GLOBAL_$I$__15cResolutionMenu);

INCLUDE_ASM("util/debugmenu", getSoundMenu__10cDebugMenu);

INCLUDE_RODATA("util/debugmenu", _vt$10cDebugMenu);

INCLUDE_RODATA("util/debugmenu", _vt$16cSoundVolumeMenu);

INCLUDE_RODATA("util/debugmenu", _vt$16cGameOptionsMenu);

INCLUDE_RODATA("util/debugmenu", _vt$18cRenderOptionsMenu);

INCLUDE_RODATA("util/debugmenu", _vt$15cResolutionMenu);

INCLUDE_RODATA("util/debugmenu", _vt$18cBezierOptionsMenu);

INCLUDE_ASM("util/debugmenu", __tf10cDebugMenu);

INCLUDE_ASM("util/debugmenu", _$_10cDebugMenu);

INCLUDE_ASM("util/debugmenu", __tf16cSoundVolumeMenu);

INCLUDE_ASM("util/debugmenu", _$_16cSoundVolumeMenu);

INCLUDE_ASM("util/debugmenu", __tf16cGameOptionsMenu);

INCLUDE_ASM("util/debugmenu", _$_16cGameOptionsMenu);

INCLUDE_ASM("util/debugmenu", __tf18cRenderOptionsMenu);

INCLUDE_ASM("util/debugmenu", _$_18cRenderOptionsMenu);

INCLUDE_ASM("util/debugmenu", __tf15cResolutionMenu);

INCLUDE_ASM("util/debugmenu", _$_15cResolutionMenu);

INCLUDE_ASM("util/debugmenu", __tf18cBezierOptionsMenu);

INCLUDE_ASM("util/debugmenu", _$_18cBezierOptionsMenu);

// The copy of the inline function in bx/core/logprint.h.
INCLUDE_ASM("util/debugmenu", bxLogPrint__FPce);

char gDebugMenuCaption[] = "0123456789012345678901234567890";
