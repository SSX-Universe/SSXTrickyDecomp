#ifndef UTIL_DEBUGMENU_H
#define UTIL_DEBUGMENU_H

#include "util/menu.h"

// The game's debug menu and the menus it opens. The class names are from RTTI, the member names are descriptive (from
// the items' captions).

// The settings of the patch renderer.  Size 0x22C.
class cBezierOptionsMenu : public cMenu {
public:
    cBezierOptionsMenu();
    virtual void onChange(cMenuItem* item);

    /* 0x118 */ bool WireMode;
    /* 0x11C */ bool LightMaps;
    /* 0x120 */ bool Shadows;
    /* 0x124 */ float NearLOD;
    /* 0x128 */ float FarLOD;
    /* 0x12C */ cNullMenuItem Title;
    /* 0x144 */ cSpaceMenuItem Space;
    /* 0x158 */ cBoolMenuItem WireModeItem;
    /* 0x17C */ cBoolMenuItem LightMapsItem;
    /* 0x1A0 */ cBoolMenuItem ShadowsItem;
    /* 0x1C4 */ cFloatMenuItem NearLODItem;
    /* 0x1F8 */ cFloatMenuItem FarLODItem;
};

// Picks the display mode.  Size 0x1144.
class cResolutionMenu : public cMenu {
public:
    cResolutionMenu();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onGainFocus(cMenuSys* menuSys);

    /* 0x118 */ cNullMenuItem Title;
    /* 0x130 */ cSpaceMenuItem Space;
    /* 0x144 */ cCommandMenuItem Modes[128];
};

// Size 0x1590.
class cRenderOptionsMenu : public cMenu {
public:
    cRenderOptionsMenu();
    virtual void onChange(cMenuItem* item);

    /* 0x118 */ bool SnowFall;
    /* 0x11C */ bool SplitScreen;
    /* 0x120 */ float Brightness;
    /* 0x124 */ int DisplayFormat;
    /* 0x128 */ cNullMenuItem Title;
    /* 0x140 */ cSpaceMenuItem Space;
    /* 0x154 */ cBezierOptionsMenu BezierMenu;
    /* 0x380 */ cSubMenuItem BezierItem;
    /* 0x398 */ cBoolMenuItem SnowFallItem;
    /* 0x3BC */ cBoolMenuItem SplitScreenItem;
    /* 0x3E0 */ cResolutionMenu ResolutionMenu;
    /* 0x1524 */ cFloatMenuItem BrightnessItem;
    /* 0x1558 */ cEnumMenuItem DisplayFormatItem;
    /* 0x1578 */ cSubMenuItem ResolutionItem;
};

// Size 0x1C0.
class cGameOptionsMenu : public cMenu {
public:
    cGameOptionsMenu();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);

    /* 0x118 */ bool AIPaused;
    /* 0x11C */ int EndRank;
    /* 0x120 */ cNullMenuItem Title;
    /* 0x138 */ cSpaceMenuItem Space;
    /* 0x14C */ cBoolMenuItem AIPausedItem;
    /* 0x170 */ cIntMenuItem EndRankItem;
    /* 0x1A0 */ cCommandMenuItem EndGameItem;
};

// Size 0x414.
class cSoundVolumeMenu : public cMenu {
public:
    cSoundVolumeMenu();
    virtual tMIR input();
    virtual void onChange(cMenuItem* item);
    // Descriptive name: fills the menu's list of songs.
    void setupSongs(); // lists the songs

    /* 0x118 */ int MusicVolume;
    /* 0x11C */ int SFXVolume;
    /* 0x120 */ int PAVolume;
    /* 0x124 */ int SpeechVolume;
    /* 0x128 */ int DSPVolume;
    /* 0x12C */ int BassVolume;
    /* 0x130 */ int MasterVolume;
    /* 0x134 */ int Language;
    /* 0x138 */ int StereoMode;
    /* 0x13C */ int Preset;
    /* 0x140 */ int Song;
    /* 0x144 */ tCFMEnumTag Songs[32];
    /* 0x244 */ cIntMenuItem MusicVolumeItem;
    /* 0x274 */ cIntMenuItem SFXVolumeItem;
    /* 0x2A4 */ cIntMenuItem PAVolumeItem;
    /* 0x2D4 */ cIntMenuItem SpeechVolumeItem;
    /* 0x304 */ cIntMenuItem DSPVolumeItem;
    /* 0x334 */ cIntMenuItem BassVolumeItem;
    /* 0x364 */ cIntMenuItem MasterVolumeItem;
    /* 0x394 */ cEnumMenuItem StereoModeItem;
    /* 0x3B4 */ cEnumMenuItem PresetItem;
    /* 0x3D4 */ cEnumMenuItem LanguageItem;
    /* 0x3F4 */ cEnumMenuItem SongItem;
};

// Size 0x1D7C.
class cDebugMenu : public cMenu {
public:
    cDebugMenu();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
    void func_00187AD0(); // empty
    // Descriptive name: the menu of the sound volumes.
    cSoundVolumeMenu* getSoundMenu() { return &SoundMenu; }

    /* 0x118 */ cNullMenuItem Title;
    /* 0x130 */ cNullMenuItem NameItem;
    /* 0x148 */ cSpaceMenuItem Space;
    /* 0x15C */ cPopMenuItem ReturnItem;
    /* 0x170 */ cCommandMenuItem ReplayItem;
    /* 0x190 */ cCommandMenuItem RestartItem;
    /* 0x1B0 */ cSubMenuItem RenderItem;
    /* 0x1C8 */ cSubMenuItem GameItem;
    /* 0x1E0 */ cSubMenuItem SoundItem;
    /* 0x1F8 */ cCommandMenuItem ExitItem;
    /* 0x218 */ cGameOptionsMenu GameMenu;
    /* 0x3D8 */ cRenderOptionsMenu RenderMenu;
    /* 0x1968 */ cSoundVolumeMenu SoundMenu;
};

#endif /* UTIL_DEBUGMENU_H */
