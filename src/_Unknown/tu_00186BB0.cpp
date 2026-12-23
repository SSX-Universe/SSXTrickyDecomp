#include "common.h"
#include "math/eamath.h"
#include "util/debugmenu.h"

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "render/ps2bezierman.h"
#include "render/ps2graphicsman.h"
#include "sound/bxaudio.h"
#include "stdio.h"
#include "ui/overlayman.h"
#include "ui/replayoverlay.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

extern cMenuSys D_00337E08;
// Descriptive name: The caption of the debug menu's second line.
extern char gDebugMenuCaption[]; // the caption of the debug menu's second line

void bxLogPrint(char* format, ...);
void divideScreen(cGame* game);

static const tCFMEnumTag DisplayFormatNames[] = { // descriptive name
    { "FullScreen", 0 },
    { "WideScreen", 1 },
    { "Animorphic", 2 },
};
static const tCFMEnumTag StereoModeNames[] = { // descriptive name
    { "Mono", 0 },
    { "Stereo", 1 },
    { "3D", 2 },
};
static const tCFMEnumTag LanguageNames[] = { // descriptive name
    { "American", 0 },
    { "British", 1 },
    { "German", 2 },
    { "French", 3 },
    { "Japanese", 4 },
};
static const tCFMEnumTag PresetNames[] = { // descriptive name
    { "Tasty Mix", 0 },
    { "Music/SFX Only", 1 },
    { "Speech/SFX Only", 2 },
    { "SFX Only", 3 },
    { "Music Only", 4 },
    { "No Sound", 5 },
};
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", __15cResolutionMenu);
#ifdef SKIP_ASM
cResolutionMenu::cResolutionMenu()
    : Title("Resolution Menu"), Space(10)
{
    addItem(&Title, -1);
    addItem(&Space, -1);
    for (int i = 0; i < cAppMan::TheAppMan->Unknown724->GetNumDisplayModes(); i++) {
        cCommandMenuItem* item = &Modes[i];
        const char* name = cAppMan::TheAppMan->Unknown724->GetDisplayModeName(i);
        item->ID = i;
        item->setCaption(name);
        addItem(item, -1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onGainFocus__15cResolutionMenuP8cMenuSys);
#ifdef SKIP_ASM
void cResolutionMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
    int mode = cAppMan::TheAppMan->Unknown724->GetDisplayMode();
    for (int i = 0; i < NumItems; i++) {
        if (Items[i]->canHaveFocus() && Items[i]->ID == mode) {
            setFocus(i);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onCommand__15cResolutionMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cResolutionMenu::onCommand(cMenuItem* item, int command)
{
    cAppMan::TheAppMan->Unknown724->SetDisplayMode(item->ID);
    divideScreen(cAppMan::TheAppMan->Unknown730);
    cAppMan::TheAppMan->Pads->func_0017A658();
    return MIR_PopMenu;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388C70);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388C80);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388C90);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388CA0);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388CB8);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388CC8);

INCLUDE_ASM("_Unknown/tu_00186BB0", __18cRenderOptionsMenu);
#ifdef SKIP_ASM
cRenderOptionsMenu::cRenderOptionsMenu()
    : Title("Render Options"), Space(10), BezierItem(&BezierMenu, "Bezier Options"),
      SnowFallItem(0, &SnowFall, "Snow fall:", "On", "Off"),
      SplitScreenItem(1, &SplitScreen, "Split Screen Mode:", "Horz", "Vert"),
      BrightnessItem(2, &Brightness, 0.5f, 2.0f, "Screen Brightness:"),
      DisplayFormatItem(3, &DisplayFormat, "Display Mode", 3, DisplayFormatNames),
      ResolutionItem(&ResolutionMenu, "Resolution")
{
    SnowFall = cAppMan::TheAppMan->Unknown730->Unknown74;
    SplitScreen = true;
    Brightness = cAppMan::TheAppMan->Unknown724->FilterBrightness;
    DisplayFormat = cAppMan::TheAppMan->Unknown724->GetTVDisplayFormat().mDisplayFormat;
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&ResolutionItem, -1);
    addItem(&BezierItem, -1);
    addItem(&SnowFallItem, -1);
    if (cAppMan::TheAppMan->Unknown730->Unknown298 == 2) {
        addItem(&SplitScreenItem, -1);
    }
    addItem(&BrightnessItem, -1);
    addItem(&DisplayFormatItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onChange__18cRenderOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cRenderOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 0:
        cAppMan::TheAppMan->Unknown730->Unknown74 = SnowFall;
        break;
    case 1:
        cAppMan::TheAppMan->Unknown730->Unknown29C = SplitScreen;
        divideScreen(cAppMan::TheAppMan->Unknown730);
        break;
    case 2:
        cAppMan::TheAppMan->setBrightness(Brightness);
        break;
    case 3:
        cAppMan::TheAppMan->Unknown724->SetTVDisplayFormat(static_cast<GMDisplayFormat>(DisplayFormat));
        break;
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388CE8);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388CF0);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388CF8);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388D10);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388D18);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388D20);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388D38);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388D48);

INCLUDE_ASM("_Unknown/tu_00186BB0", __18cBezierOptionsMenu);
#ifdef SKIP_ASM
cBezierOptionsMenu::cBezierOptionsMenu()
    : Title("Bezier Options"), Space(10), WireModeItem(0, &WireMode, "Wire Frame", "On", "Off"),
      LightMapsItem(1, &LightMaps, "Light Maps", "On", "Off"), ShadowsItem(2, &Shadows, "Shadows", "On", "Off"),
      NearLODItem(3, &NearLOD, 1000.0f, 3000.0f, "Near LOD"), FarLODItem(4, &FarLOD, 5000.0f, 15000.0f, "Far LOD")
{
    WireMode = cAppMan::TheAppMan->Unknown724->GetBezierMan()->IsWireModeEnabled();
    LightMaps = cAppMan::TheAppMan->Unknown724->GetBezierMan()->IsLightMapsEnabled();
    Shadows = cAppMan::TheAppMan->Unknown724->GetBezierMan()->IsShadowsEnabled();
    NearLOD = cAppMan::TheAppMan->Unknown724->GetBezierMan()->GetNearLOD();
    FarLOD = cAppMan::TheAppMan->Unknown724->GetBezierMan()->GetFarLOD();
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&WireModeItem, -1);
    addItem(&LightMapsItem, -1);
    addItem(&ShadowsItem, -1);
    addItem(&NearLODItem, -1);
    addItem(&FarLODItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onChange__18cBezierOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cBezierOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 0:
        cAppMan::TheAppMan->Unknown724->GetBezierMan()->EnableWireMode(WireMode);
        break;
    case 1:
        cAppMan::TheAppMan->Unknown724->GetBezierMan()->EnableLightMaps(LightMaps);
        break;
    case 2:
        cAppMan::TheAppMan->Unknown724->GetBezierMan()->EnableShadows(Shadows);
        break;
    case 3:
        cAppMan::TheAppMan->Unknown724->GetBezierMan()->SetNearLOD(NearLOD);
        break;
    case 4:
        cAppMan::TheAppMan->Unknown724->GetBezierMan()->SetFarLOD(FarLOD);
        break;
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388DB8);

INCLUDE_ASM("_Unknown/tu_00186BB0", __16cGameOptionsMenu);
#ifdef SKIP_ASM
cGameOptionsMenu::cGameOptionsMenu()
    : Title("Game Options"), Space(10), AIPausedItem(0, &AIPaused, "AI Paused:", "On", "Off"),
      EndRankItem(1, &EndRank, 1, 6, "End Race: User Rank"), EndGameItem(2, "Force End Game", 0)
{
    AIPaused = cAppMan::TheAppMan->Unknown730->isPaused();
    EndRank = 1;
    EndRankItem.setMinMax(1, cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88);
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&AIPausedItem, -1);
    addItem(&EndRankItem, -1);
    addItem(&EndGameItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onCommand__16cGameOptionsMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cGameOptionsMenu::onCommand(cMenuItem* item, int command)
{
    if (item->ID == 2) {
        for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88; i++) {
            cAppMan::TheAppMan->Unknown730->Unknown1C->Boarders[i]->doFinishEvent();
        }
        cAppMan::TheAppMan->Unknown730->Unknown1C->finishRace(EndRank - 1);
        return MIR_ExitMenu;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onChange__16cGameOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cGameOptionsMenu::onChange(cMenuItem* item)
{
    if (item->ID == 0) {
        cAppMan::TheAppMan->Unknown730->Unknown48 = AIPaused;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", __10cDebugMenu);
#ifdef SKIP_ASM
cDebugMenu::cDebugMenu()
    : Title("BX Debug Menu"), NameItem(gDebugMenuCaption), Space(10), ReturnItem("Return To Race"),
      ReplayItem(2, "Instant Replay", 0), RestartItem(1, "Restart Race", 0), RenderItem(&RenderMenu, "Render Options"),
      GameItem(&GameMenu, "Game Options"), SoundItem(&SoundMenu, "Sound Options"), ExitItem(0, "Exit the Game", 0)
{
    sprintf(gDebugMenuCaption, "BX");
    NameItem.setCaption(gDebugMenuCaption);
    addItem(&Title, -1);
    addItem(&NameItem, -1);
    addItem(&Space, -1);
    addItem(&ReturnItem, -1);
    if (cAppMan::TheAppMan->Unknown730->Unknown40 && D_0032DE8C != 6) {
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

INCLUDE_ASM("_Unknown/tu_00186BB0", onCommand__10cDebugMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cDebugMenu::onCommand(cMenuItem* item, int command)
{
    switch (item->ID) {
    case 0:
        D_0032B390.Unknown3704 = 1;
        D_0032B390.applyOptions();
        D_0032B390.Unknown3260 = 2;
        cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
        D_0032B390.func_00161840();
        return MIR_PopMenu;
    case 1:
        cAppMan::TheAppMan->Unknown730->restart();
        return MIR_PopMenu;
    case 2:
        D_00337E08.activate(0);
        cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(9, -1);
        cAppMan::TheAppMan->Unknown730->Unknown38->getReplayOverlay()->setState(1);
        return MIR_Null;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onGainFocus__10cDebugMenuP8cMenuSys);
#ifdef SKIP_ASM
void cDebugMenu::onGainFocus(cMenuSys* menuSys)
{
    D_00343050->PauseAudio();
    D_00343050->func_00215458();
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onLoseFocus__10cDebugMenu);
#ifdef SKIP_ASM
void cDebugMenu::onLoseFocus()
{
    if (!MenuSys->MenuDepth && !cAppMan::TheAppMan->Unknown730->Unknown54) {
        bxLogPrint("Resume\n");
        D_00343050->ResumeAudio();
    }
    if (cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->Loaded) {
        cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(9, -1);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388E70);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388E78);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388E80);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388E88);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388EA0);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388EB0);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388EB8);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388EC0);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388EC8);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388ED8);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388F00);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388F10);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388F20);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388F30);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388F40);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388F50);

INCLUDE_RODATA("_Unknown/tu_00186BB0", D_00388F60);

INCLUDE_ASM("_Unknown/tu_00186BB0", __16cSoundVolumeMenu);
#ifdef SKIP_ASM
cSoundVolumeMenu::cSoundVolumeMenu()
    : MusicVolumeItem(0, &MusicVolume, 0, 11, "Music Volume"), SFXVolumeItem(1, &SFXVolume, 0, 11, "SFX Volume"),
      PAVolumeItem(2, &PAVolume, 0, 11, "PA Volume"),
      SpeechVolumeItem(4, &SpeechVolume, 0, 11, "Character Speech Volume"),
      DSPVolumeItem(5, &DSPVolume, 0, 11, "DSP Volume"), BassVolumeItem(6, &BassVolume, 0, 11, "Bass Volume"),
      MasterVolumeItem(7, &MasterVolume, 0, 11, "Master Volume"),
      StereoModeItem(8, &StereoMode, "Stereo Mode", 3, StereoModeNames),
      PresetItem(9, &Preset, "Presets", 6, PresetNames), LanguageItem(10, &Language, "Language", 5, LanguageNames),
      SongItem(11)
{
    Preset = D_00343050->mPreset;
    MasterVolume = static_cast<int>(D_00343050->GetCurrSetVolume(0));
    MusicVolume = static_cast<int>(D_00343050->GetCurrSetVolume(1));
    SFXVolume = static_cast<int>(D_00343050->GetCurrSetVolume(4));
    PAVolume = static_cast<int>(D_00343050->GetCurrSetVolume(2));
    setupSongs();
    addItem(&MasterVolumeItem, -1);
    addItem(&MusicVolumeItem, -1);
    addItem(&SFXVolumeItem, -1);
    addItem(&PAVolumeItem, -1);
    addItem(&PresetItem, -1);
    addItem(&SongItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", setupSongs__16cSoundVolumeMenu);
#ifdef SKIP_ASM
void cSoundVolumeMenu::setupSongs()
{
    int count = D_00343050->getNumActiveSongs();
    for (int i = 0; i < count; i++) {
        Songs[i].Text = D_00343050->SongNames[D_00343050->CurrentSong];
        Songs[i].Value = i;
        D_00343050->MUSIC_NextSong();
    }
    Song = 0;
    D_00343050->MUSIC_SelectSong(0);
    SongItem.setEnumTags(count, Songs);
    SongItem.setEnum(&Song);
    SongItem.setCaption("Music Selection");
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", input__16cSoundVolumeMenu);
#ifdef SKIP_ASM
tMIR cSoundVolumeMenu::input()
{
    tMIR result = cMenu::input();
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", onChange__16cSoundVolumeMenuP9cMenuItem);
#ifdef SKIP_ASM
void cSoundVolumeMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 7:
        D_00343050->SetCurrVolume(0, bracket(0.0f, MasterVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 0:
        D_00343050->SetCurrVolume(1, bracket(0.0f, MusicVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 1:
        D_00343050->SetCurrVolume(4, bracket(0.0f, SFXVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 2:
        D_00343050->SetCurrVolume(2, bracket(0.0f, PAVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 9:
        D_00343050->SetPreset(Preset);
        MasterVolume = static_cast<int>(D_00343050->GetCurrSetVolume(0));
        MusicVolume = static_cast<int>(D_00343050->GetCurrSetVolume(1));
        SFXVolume = static_cast<int>(D_00343050->GetCurrSetVolume(4));
        PAVolume = static_cast<int>(D_00343050->GetCurrSetVolume(2));
        break;
    case 11:
        D_00343050->MUSIC_SelectSong(Song);
        D_00343050->PlayReplayMusic();
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186BB0", _GLOBAL_$I$__15cResolutionMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", getSoundMenu__10cDebugMenu);
#ifdef SKIP_ASM
cSoundVolumeMenu* cDebugMenu::getSoundMenu()
{
    return &SoundMenu;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00186BB0", _vt$10cDebugMenu);

INCLUDE_RODATA("_Unknown/tu_00186BB0", _vt$16cSoundVolumeMenu);

INCLUDE_RODATA("_Unknown/tu_00186BB0", _vt$16cGameOptionsMenu);

INCLUDE_RODATA("_Unknown/tu_00186BB0", _vt$18cRenderOptionsMenu);

INCLUDE_RODATA("_Unknown/tu_00186BB0", _vt$15cResolutionMenu);

INCLUDE_RODATA("_Unknown/tu_00186BB0", _vt$18cBezierOptionsMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", __tf10cDebugMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", _$_10cDebugMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", __tf16cSoundVolumeMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", _$_16cSoundVolumeMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", __tf16cGameOptionsMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", _$_16cGameOptionsMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", __tf18cRenderOptionsMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", _$_18cRenderOptionsMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", __tf15cResolutionMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", _$_15cResolutionMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", __tf18cBezierOptionsMenu);

INCLUDE_ASM("_Unknown/tu_00186BB0", _$_18cBezierOptionsMenu);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
char gDebugMenuCaption[] = "0123456789012345678901234567890"; // the caption of the debug menu's second line
