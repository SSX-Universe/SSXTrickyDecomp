// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/textids.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"
#include "video/videoplayer.h"
#include "video/videostreamman.h"
#include "render/ps2graphicsman.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#include "fe/fe3dstates_options.h"
#include "main/memcard.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "fe3dstates_options.h"
#endif
#include "fe/fe3dstates_options.h"
#include "fe/fe3dstatemcoverlay.h"
#include "realmem.h"
#include "fe/fe3ddialog.h"
#include "fe/fe3dwlist.h"
#include "render/pictureman.h"
#include "main/gamedata.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("fe/fe3dstates_options", __17cFE3DStateOptions);
#ifdef SKIP_ASM
cFE3DStateOptions::cFE3DStateOptions()
    : Page(kOptionsPage_None)
{
    OptionsAllowed = 0;
    for (int i = 0; i < kNumOptionsPages; i++) {
        Pages[i].Menu = 0;
        Pages[i].Group = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", keepSoundSettings__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::keepSoundSettings()
{
    tFE3DStateOptionsSettings* settings = &KeptSettings;
    cList* items = &Pages[kOptionsPage_Sound].Menu->List;
    settings->Sound.Speaker =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Speaker))->Widget)->Selected->getIndex();
    settings->Sound.Preset =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Preset))->Widget)->Selected->getIndex();
    settings->Sound.Master =
        static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Master))->Widget)->Value;
    settings->Sound.MCSpeech =
        static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_MCSpeech))->Widget)->Value;
    settings->Sound.CharacterSpeech =
        static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_CharacterSpeech))->Widget)->Value;
    settings->Sound.Music =
        static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Music))->Widget)->Value;
    settings->Sound.SFX =
        static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_SFX))->Widget)->Value;
    settings->Sound.ArcadeSFX =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_ArcadeSFX))->Widget)->Selected->getIndex();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", restoreSoundSettings__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::restoreSoundSettings()
{
    tFE3DStateOptionsSettings* settings = &KeptSettings;
    cList* items = &Pages[kOptionsPage_Sound].Menu->List;
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Speaker))->Widget)->setSelectedByIndex(
        settings->Sound.Speaker);
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Preset))->Widget)->setSelectedByIndex(
        settings->Sound.Preset);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Master))->Widget)->setValue(
        settings->Sound.Master);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_MCSpeech))->Widget)->setValue(
        settings->Sound.MCSpeech);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_CharacterSpeech))->Widget)->setValue(
        settings->Sound.CharacterSpeech);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Music))->Widget)->setValue(
        settings->Sound.Music);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_SFX))->Widget)->setValue(
        settings->Sound.SFX);
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_ArcadeSFX))->Widget)->setSelectedByIndex(
        settings->Sound.ArcadeSFX);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", keepControllerSettings__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::keepControllerSettings()
{
    tFE3DStateOptionsSettings* settings = &KeptSettings;
    cList* items = &Pages[kOptionsPage_Controller].Menu->List;
    settings->Controller.Vibration[0] =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Vibration1P))->Widget)
            ->Selected->getIndex();
    settings->Controller.Controls[0] =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Controller1P))->Widget)
            ->Selected->getIndex();
    settings->Controller.Vibration[1] =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Vibration2P))->Widget)
            ->Selected->getIndex();
    settings->Controller.Controls[1] =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Controller2P))->Widget)
            ->Selected->getIndex();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", restoreControllerSettings__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::restoreControllerSettings()
{
    tFE3DStateOptionsSettings* settings = &KeptSettings;
    cList* items = &Pages[kOptionsPage_Controller].Menu->List;
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Vibration1P))->Widget)->setSelectedByIndex(
        settings->Controller.Vibration[0]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Controller1P))->Widget)
        ->setSelectedByIndex(settings->Controller.Controls[0]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Vibration2P))->Widget)->setSelectedByIndex(
        settings->Controller.Vibration[1]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kControllerOption_Controller2P))->Widget)
        ->setSelectedByIndex(settings->Controller.Controls[1]);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", keepGameSettings__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::keepGameSettings()
{
    tFE3DStateOptionsSettings* settings = &KeptSettings;
    cList* items = &Pages[kOptionsPage_Game].Menu->List;
    settings->Game.SpeedUnits =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kGameOption_SpeedUnits))->Widget)->Selected->getIndex();
    settings->Game.WideScreen =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kGameOption_WideScreen))->Widget)->Selected->getIndex();
    settings->Game.AutoLoad =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kGameOption_AutoLoad))->Widget)->Selected->getIndex();
    settings->Game.ReplayMode =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kGameOption_ReplayMode))->Widget)->Selected->getIndex();
    settings->Game.MaxBoarders =
        static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kGameOption_MaxBoarders))->Widget)->Selected->getIndex();
    settings->Game.Brightness =
        static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kGameOption_Brightness))->Widget)->Value;
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", restoreGameSettings__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 96.4%, see doc/problematic_functions.md
void cFE3DStateOptions::restoreGameSettings()
{
    tFE3DStateOptionsSettings* settings = &KeptSettings;
    cList* items = &Pages[kOptionsPage_Game].Menu->List;
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_SpeedUnits))->setSelectedByIndex(settings->Game.SpeedUnits);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_WideScreen))->setSelectedByIndex(settings->Game.WideScreen);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_AutoLoad))->setSelectedByIndex(settings->Game.AutoLoad);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_ReplayMode))->setSelectedByIndex(settings->Game.ReplayMode);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_MaxBoarders))->setSelectedByIndex(settings->Game.MaxBoarders);
    static_cast<cFE3DProgressBar*>(getItem(items, kGameOption_Brightness))->setValue(settings->Game.Brightness);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", showSoundOptions__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::showSoundOptions()
{
    cList* items = &Pages[kOptionsPage_Sound].Menu->List;
    cFE3DSoundBase* object = cAppMan::TheAppMan->FE3D->Sound;
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Speaker))->Widget)->setSelectedByIndex(
        object->getAudioMode());
    static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Preset))->Widget)->setSelectedByIndex(
        object->getPreset());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Master))->Widget)->setValue(
        object->getMasterVolume());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_MCSpeech))->Widget)->setValue(
        object->getAnnouncerVolume());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_CharacterSpeech))->Widget)->setValue(
        object->getCharSpeechVolume());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_Music))->Widget)->setValue(
        object->getMusicVolume());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_SFX))->Widget)->setValue(
        object->getSFXVolume());
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(items->getByID(kSoundOption_ArcadeSFX))->Widget);
    if (object->getArcadeSFX()) {
        menu->setSelectedByIndex(0);
    } else {
        menu->setSelectedByIndex(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", applySoundOptions__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::applySoundOptions()
{
    tGameOptions* options = gGameData.getOptions();
    cList* items = &Pages[kOptionsPage_Sound].Menu->List;
    cFE3DSoundBase* object = cAppMan::TheAppMan->FE3D->Sound;
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getItem(items, kSoundOption_Speaker));
    switch (menu->Selected->ID) {
    case kSoundOption_Mono:
        options->Settings.SoundMode = 0;
        object->setAudioMode(0);
        break;
    case kSoundOption_Stereo:
        options->Settings.SoundMode = 1;
        object->setAudioMode(1);
        break;
    case kSoundOption_Surround:
        options->Settings.SoundMode = 2;
        object->setAudioMode(2);
        break;
    case kSoundOption_DTS:
        options->Settings.SoundMode = 3;
        object->setAudioMode(3);
        break;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kSoundOption_Preset));
    object->setPreset(menu->Selected->getIndex());
    cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(getItem(items, kSoundOption_Master));
    object->setMasterVolume(bar->Value);
    options->Settings.MasterVolume = bar->Value;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, kSoundOption_MCSpeech));
    object->setAnnouncerVolume(bar->Value);
    options->Settings.PAVolume = bar->Value;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, kSoundOption_CharacterSpeech));
    object->setCharSpeechVolume(bar->Value);
    options->Settings.CharVolume = bar->Value;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, kSoundOption_Music));
    object->setMusicVolume(bar->Value);
    options->Settings.MusicVolume = bar->Value;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, kSoundOption_SFX));
    object->setSFXVolume(bar->Value);
    options->Settings.SFXVolume = bar->Value;
    menu = static_cast<cFE3DMenu*>(getItem(items, kSoundOption_ArcadeSFX));
    if (menu->Selected->ID == kSoundOption_ArcadeSFXOn) {
        object->setArcadeSFX(1);
        options->Settings.UseArcadeSFX = 1;
    } else {
        object->setArcadeSFX(0);
        options->Settings.UseArcadeSFX = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", showControllerOptions__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::showControllerOptions()
{
    tGameOptions* options = gGameData.getOptions();
    cList* items = &Pages[kOptionsPage_Controller].Menu->List;
    static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Vibration1P))
        ->setSelectedByIndex(options->Settings.Player1Vibration);
    static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Vibration2P))
        ->setSelectedByIndex(options->Settings.Player2Vibration);
    static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Controller1P))
        ->setSelectedByIndex(options->Settings.PadConfigs[0]);
    static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Controller2P))
        ->setSelectedByIndex(options->Settings.PadConfigs[1]);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", applyControllerOptions__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::applyControllerOptions()
{
    tGameOptions* options = gGameData.getOptions();
    cList* items = &Pages[kOptionsPage_Controller].Menu->List;
    cFE3DMenu* menu;
    menu = static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Vibration1P));
    if (menu->Selected->ID == kControllerOption_VibrationOn) {
        options->Settings.Player1Vibration = 1;
    } else {
        options->Settings.Player1Vibration = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Vibration2P));
    if (menu->Selected->ID == kControllerOption_VibrationOn) {
        options->Settings.Player2Vibration = 1;
    } else {
        options->Settings.Player2Vibration = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Controller1P));
    if (menu->Selected->ID == kControllerOption_Pro) {
        options->Settings.PadConfigs[0] = 1;
    } else {
        options->Settings.PadConfigs[0] = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kControllerOption_Controller2P));
    if (menu->Selected->ID == kControllerOption_Pro) {
        options->Settings.PadConfigs[1] = 1;
    } else {
        options->Settings.PadConfigs[1] = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", showGameOptions__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 94.4%, see doc/problematic_functions.md
void cFE3DStateOptions::showGameOptions()
{
    tGameOptions* options = gGameData.getOptions();
    cList* items = &Pages[kOptionsPage_Game].Menu->List;
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_SpeedUnits))->setSelectedByIndex(options->Settings.UseMph);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_WideScreen))->setSelectedByIndex(options->Settings.DisplayFormat);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_AutoLoad))->setSelectedByIndex(options->Settings.AutoLoad == 0);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_ReplayMode))->setSelectedByIndex(options->Settings.FullReplayControls);
    static_cast<cFE3DMenu*>(getItem(items, kGameOption_MaxBoarders))->setSelectedByIndex(options->Settings.MaxBoarders - 2);
    static_cast<cFE3DProgressBar*>(getItem(items, kGameOption_Brightness))
        ->setValue(cAppMan::TheAppMan->getBrightness());
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B3F70);

INCLUDE_RODATA("fe/fe3dstates_options", D_003B3F80);

INCLUDE_ASM("fe/fe3dstates_options", applyGameOptions__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::applyGameOptions()
{
    tGameOptions* options = gGameData.getOptions();
    cList* items = &Pages[kOptionsPage_Game].Menu->List;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    cFE3DMenu* menu;
    menu = static_cast<cFE3DMenu*>(getItem(items, kGameOption_SpeedUnits));
    if (menu->Selected->ID == kGameOption_MilesPerHour) {
        options->Settings.UseMph = 1;
    } else {
        options->Settings.UseMph = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kGameOption_WideScreen));
    switch (menu->Selected->ID) {
    case kGameOption_WideScreenOff:
        options->Settings.DisplayFormat = 0;
        setDisplayFormat(&gGameData, 0);
        options->Settings.SplitMode = 0;
        graphics->SetTVDisplayFormat(GM_FULLSCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    case kGameOption_WideScreen169:
        options->Settings.DisplayFormat = 1;
        setDisplayFormat(&gGameData, 1);
        options->Settings.SplitMode = 0;
        graphics->SetTVDisplayFormat(GM_WIDESCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    case kGameOption_WideScreenAnamorphic:
        options->Settings.DisplayFormat = 1;
        setDisplayFormat(&gGameData, 2);
        options->Settings.SplitMode = 0;
        graphics->SetTVDisplayFormat(GM_ANIMORPHIC);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kGameOption_AutoLoad));
    if (menu->Selected->ID == kGameOption_AutoLoadOn) {
        options->Settings.AutoLoad = 1;
    } else {
        options->Settings.AutoLoad = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kGameOption_ReplayMode));
    if (menu->Selected->ID == kGameOption_ReplayAdvanced) {
        options->Settings.FullReplayControls = 1;
    } else {
        options->Settings.FullReplayControls = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, kGameOption_MaxBoarders));
    switch (menu->Selected->ID) {
    case kGameOption_Boarders2:
        options->Settings.MaxBoarders = 2;
        break;
    case kGameOption_Boarders3:
        options->Settings.MaxBoarders = 3;
        break;
    case kGameOption_Boarders4:
        options->Settings.MaxBoarders = 4;
        break;
    case kGameOption_Boarders5:
        options->Settings.MaxBoarders = 5;
        break;
    case kGameOption_Boarders6:
        options->Settings.MaxBoarders = 6;
        break;
    }
    cAppMan::TheAppMan->setBrightness(static_cast<cFE3DProgressBar*>(getItem(items, kGameOption_Brightness))->Value);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", showOptions__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::showOptions()
{
    showSoundOptions();
    showControllerOptions();
    showGameOptions();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B3FD8);

INCLUDE_ASM("fe/fe3dstates_options", createSoundPage__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::createSoundPage()
{
    cFE3DMenu* menu = Pages[kOptionsPage_Sound].Menu;
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlstSpeaker", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFESpeaker);
        entry->ID = kSoundOption_Speaker;
        entry->setWidget(item);
        item->ID = kSoundOption_Speaker;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlstPreset", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEPreset);
        entry->ID = kSoundOption_Preset;
        entry->setWidget(item);
        item->ID = kSoundOption_Preset;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* item = new ("f3pbarMaster", 0) cFE3DProgressBar(this, menu);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEMaster);
        entry->ID = kSoundOption_Master;
        entry->setWidget(item);
        item->ID = kSoundOption_Master;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* item = new ("f3pbarMCSpeech", 0) cFE3DProgressBar(this, menu);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEMCSpeech);
        entry->ID = kSoundOption_MCSpeech;
        entry->setWidget(item);
        item->ID = kSoundOption_MCSpeech;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* item = new ("f3pbarCharSpeech", 0) cFE3DProgressBar(this, menu);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFECharacterSpeech);
        entry->ID = kSoundOption_CharacterSpeech;
        entry->setWidget(item);
        item->ID = kSoundOption_CharacterSpeech;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* item = new ("f3pbarMusic", 0) cFE3DProgressBar(this, menu);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEMusic);
        entry->ID = kSoundOption_Music;
        entry->setWidget(item);
        item->ID = kSoundOption_Music;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* item = new ("f3pbarSFX", 0) cFE3DProgressBar(this, menu);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFESFX);
        entry->ID = kSoundOption_SFX;
        entry->setWidget(item);
        item->ID = kSoundOption_SFX;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlstArcadeSFX", 0)
            cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setSideItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEArcadeSFX);
        entry->ID = kSoundOption_ArcadeSFX;
        entry->setWidget(item);
        item->ID = kSoundOption_ArcadeSFX;
        menu->addEntry(entry);
    }
    cFE3DWTextEntry* done = new ("f3optdone", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
    static_cast<cFE3DWSingleLineText*>(done->Entry)->setUnicodeStringByID(kFEOptionsDone);
    done->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    done->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    done->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    done->EntryAlignment = kAlignTop | kAlignRight;
    done->ID = kOptionDone;
    menu->addEntry(done);
    cFE3DWList* list;
    cFE3DWSingleLineText* text;
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kSoundOption_Speaker));
    list->Alignment = kAlignLeft;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_Mono;
    text->setUnicodeStringByID(kFEMono);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_Stereo;
    text->setUnicodeStringByID(kFEStereo);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_Surround;
    text->setUnicodeStringByID(kFESurround);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_DTS;
    text->setUnicodeStringByID(kFEDTS);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kSoundOption_Preset));
    list->Alignment = kAlignLeft;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_TastyMix;
    text->setUnicodeStringByID(kFETastyMix);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_NoSpeech;
    text->setUnicodeStringByID(kFENoSpeech);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_NoMusic;
    text->setUnicodeStringByID(kFENoMusic);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_SfxOnly;
    text->setUnicodeStringByID(kFESfxOnly);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_MusicOnly;
    text->setUnicodeStringByID(kFEMusicOnly);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_NoSound;
    text->setUnicodeStringByID(kFENoSound);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kSoundOption_ArcadeSFX));
    list->Alignment = kAlignLeft;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_ArcadeSFXOn;
    text->setUnicodeStringByID(kFEOn);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kSoundOption_ArcadeSFXOff;
    text->setUnicodeStringByID(kFEOff);
    list->addEntry(text);
    for (int i = kSoundOption_Master; i <= kSoundOption_SFX; i++) {
        cFE3DWidget* item = getItem(&menu->List, i);
        if (item->isProgressBar()) {
            cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
            bar->Maximum = 1.0f;
            bar->Step = 1.0f / 11.0f;
            bar->setStatic(0);
            bar->setVisible(true);
            bar->setSize(150.0f, 15.0f, 0.0f, 0.0f);
        }
    }
    showSoundOptions();
    menu->format();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B4070);

INCLUDE_RODATA("fe/fe3dstates_options", D_003B4080);

#ifdef SKIP_ASM
// Descriptive name: fills a list with its two choices.
inline void addListChoices(cFE3DState* state, cFE3DWList* list, int firstId, int firstTextId, int secondId, int secondTextId)
{
    cFE3DWSingleLineText* text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(state, list, cAppMan::TheAppMan->MenuFont);
    text->ID = firstId;
    text->setUnicodeStringByID(firstTextId);
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(state, list, cAppMan::TheAppMan->MenuFont);
    text->ID = secondId;
    text->setUnicodeStringByID(secondTextId);
    list->addEntry(text);
    list->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", createControllerPage__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::createControllerPage()
{
    // Worked out once from the picture's width (gControllerPagePlaced is set then).
    // Descriptive name: The x of the controller page's picture.
    static float gControllerPageLeft;
    cFE3DWGroup* page = Pages[kOptionsPage_Controller].Group;
    cFE3DMenu* menu = Pages[kOptionsPage_Controller].Menu;
    if (!gControllerPagePlaced) {
        gControllerPageLeft = (640.0f - getOverlay(kFEPicture_Controller)->ScaleX * 0.8f) * 0.5f;
        gControllerPagePlaced = 1;
    }
    for (int i = 0; i < 3; i++) {
        cFE3DIcon* icon = new ("f3CtrlIcon", 0) cFE3DIcon(this, 0);
        int picture = kControllerPagePictures[i].ID;
        float width = getOverlay(picture)->ScaleX * 0.8f;
        float height = getOverlay(picture)->ScaleY * 0.8f;
        icon->Texture = picture;
        icon->setSize(width, height, 0.0f, 0.0f);
        icon->setPosition(gControllerPageLeft + kControllerPagePictures[i].X,
            kControllerPageTop + kControllerPagePictures[i].Y, 0.0f, 1.0f);
        page->addToEnd(icon);
    }
    for (int group = 0; group < 3; group++) {
        tFE3DStateOptionsLayout* table;
        int count;
        // Retail tests for the second group twice and sets the same values both times.
        if (group == 1) {
            table = kProControllerLabels;
            count = 9;
        }
        if (group == 0) {
            table = kDefaultControllerLabels;
            count = 7;
        } else if (group == 1) {
            table = kProControllerLabels;
            count = 9;
        } else if (group == 2) {
            table = kCommonControllerLabels;
            count = 7;
        }
        LabelGroups[group] = new ("f3ctrlcfggrp", 0) cFE3DWGroup(this, page);
        for (int i = 0; i < count; i++) {
            cFE3DWSingleLineText* text = new ("f3ctrlcfgtxt", 0)
                cFE3DWSingleLineText(this, LabelGroups[group], cAppMan::TheAppMan->MenuFont);
            text->DrawLayer = 0;
            text->setUnicodeStringByID(table[i].ID);
            text->setPosition(table[i].X, table[i].Y, 0.0f, 1.0f);
            text->setTextScale(0.8f);
            LabelGroups[group]->addToEnd(text);
        }
        LabelGroups[group]->setVisible(false);
        LabelGroups[group]->setPosition(gControllerPageLeft, kControllerPageTop, 0.0f, 1.0f);
        page->addToEnd(LabelGroups[group]);
    }
    LabelGroups[2]->setVisible(true);
    placeControllerLabels();
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        list->setSound(kMenuSound_Circle, kFESound_None);
        list->setSound(kMenuSound_Square, kFESound_None);
        list->setSound(kMenuSound_Select, kFESound_None);
        list->Alignment = kAlignLeft;
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEVibration1P);
        entry->ID = kControllerOption_Vibration1P;
        entry->setWidget(list);
        list->ID = kControllerOption_Vibration1P;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        list->setSound(kMenuSound_Circle, kFESound_None);
        list->setSound(kMenuSound_Square, kFESound_None);
        list->setSound(kMenuSound_Select, kFESound_None);
        list->Alignment = kAlignLeft;
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEVibration2P);
        entry->ID = kControllerOption_Vibration2P;
        entry->setWidget(list);
        list->ID = kControllerOption_Vibration2P;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        list->setSound(kMenuSound_Circle, kFESound_None);
        list->setSound(kMenuSound_Square, kFESound_None);
        list->setSound(kMenuSound_Select, kFESound_None);
        list->Alignment = kAlignLeft;
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEController1P);
        entry->ID = kControllerOption_Controller1P;
        entry->setWidget(list);
        list->ID = kControllerOption_Controller1P;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        list->setSound(kMenuSound_Circle, kFESound_None);
        list->setSound(kMenuSound_Square, kFESound_None);
        list->setSound(kMenuSound_Select, kFESound_None);
        list->Alignment = kAlignLeft;
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEController2P);
        entry->ID = kControllerOption_Controller2P;
        entry->setWidget(list);
        list->ID = kControllerOption_Controller2P;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3optdone", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEOptionsDone);
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->ID = kOptionDone;
        menu->addEntry(entry);
    }
    for (int i = 0; i < 2; i++) {
        cFE3DWList* list = static_cast<cFE3DWList*>(getItem(&menu->List, i));
        addListChoices(this, list, kControllerOption_VibrationOff, kFEOff, kControllerOption_VibrationOn, kFEOn);
    }
    for (int i = 0; i < 2; i++) {
        cFE3DWList* list = static_cast<cFE3DWList*>(getItem(&menu->List, i + 2));
        addListChoices(this, list, kControllerOption_Default, kFEDefault, kControllerOption_Pro, kFEPro);
    }
    menu->format();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B40C0);

INCLUDE_ASM("fe/fe3dstates_options", createGamePage__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::createGamePage()
{
    cFE3DMenu* menu = Pages[kOptionsPage_Game].Menu;
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFESpeedUnits);
        entry->ID = kGameOption_SpeedUnits;
        entry->setWidget(item);
        item->ID = kGameOption_SpeedUnits;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEWideScreen);
        entry->ID = kGameOption_WideScreen;
        entry->setWidget(item);
        item->ID = kGameOption_WideScreen;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEAutoLoadOptions);
        entry->ID = kGameOption_AutoLoad;
        entry->setWidget(item);
        item->ID = kGameOption_AutoLoad;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEReplayMode);
        entry->ID = kGameOption_ReplayMode;
        entry->setWidget(item);
        item->ID = kGameOption_ReplayMode;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        setItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEMaxBoarders);
        entry->ID = kGameOption_MaxBoarders;
        entry->setWidget(item);
        item->ID = kGameOption_MaxBoarders;
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* item = new ("f3pbar", 0) cFE3DProgressBar(this, menu);
        setItemLook(item);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBrightness);
        entry->ID = kGameOption_Brightness;
        entry->setWidget(item);
        item->ID = kGameOption_Brightness;
        menu->addEntry(entry);
    }
    cFE3DWTextEntry* done = new ("f3optdone", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
    static_cast<cFE3DWSingleLineText*>(done->Entry)->setUnicodeStringByID(kFEOptionsDone);
    done->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    done->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    done->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    done->EntryAlignment = kAlignTop | kAlignRight;
    done->ID = kOptionDone;
    menu->addEntry(done);
    cFE3DWList* list;
    cFE3DWSingleLineText* text;
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_SpeedUnits));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_KmPerHour;
    text->setUnicodeStringByID(kFEKmPerHour);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_SpeedUnits));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_MilesPerHour;
    text->setUnicodeStringByID(kFEMilesPerHour);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_WideScreen));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_WideScreenOff;
    text->setUnicodeStringByID(kFEOff);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_WideScreen));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_WideScreen169;
    text->setUnicodeStringByID(kFEWideScreen169);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_WideScreen));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_WideScreenAnamorphic;
    text->setUnicodeStringByID(kFEWideScreenAnimorphic);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_ReplayMode));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_ReplayNormal;
    text->setUnicodeStringByID(kFENormal);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_ReplayMode));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_ReplayAdvanced;
    text->setUnicodeStringByID(kFEAdvanced);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_AutoLoad));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_AutoLoadOn;
    text->setUnicodeStringByID(kFEOn);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_AutoLoad));
    list->Alignment = kAlignLeft;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_AutoLoadOff;
    text->setUnicodeStringByID(kFEOff);
    list->addEntry(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, kGameOption_MaxBoarders));
    list->Alignment = kAlignLeft;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_Boarders2;
    text->setAsciiString("2");
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_Boarders3;
    text->setAsciiString("3");
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_Boarders4;
    text->setAsciiString("4");
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_Boarders5;
    text->setAsciiString("5");
    list->addEntry(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
    text->ID = kGameOption_Boarders6;
    text->setAsciiString("6");
    list->addEntry(text);
    getItem(&menu->List, kGameOption_SpeedUnits)->format();
    getItem(&menu->List, kGameOption_WideScreen)->format();
    getItem(&menu->List, kGameOption_AutoLoad)->format();
    getItem(&menu->List, kGameOption_ReplayMode)->format();
    getItem(&menu->List, kGameOption_MaxBoarders)->format();
    cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(getItem(&menu->List, kGameOption_Brightness));
    bar->setStatic(0);
    bar->setSize(bar->Size.Vector.X, 15.0f, 0.0f, 0.0f);
    bar->Maximum = 1.0f;
    bar->Minimum = 0.0f;
    bar->Step = 0.02f;
    bar->setValue(cAppMan::TheAppMan->getBrightness());
    menu->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", createMemoryCardPage__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 92.1%, see doc/problematic_functions.md
void cFE3DStateOptions::createMemoryCardPage()
{
    cFE3DMenu* menu = Pages[kOptionsPage_MemoryCard].Menu;
    menu->Alignment = kAlignCentre;
    cFE3DWSingleLineText* item = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->MenuFont);
    item->ID = kMemoryOption_SaveGameOptions;
    item->setUnicodeStringByID(kFESaveGameOptions);
    item->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    item->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    item->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    menu->addEntry(item);
    item = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->MenuFont);
    item->ID = kMemoryOption_LoadGameOptions;
    item->setUnicodeStringByID(kFELoadGameOptions);
    item->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    item->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    item->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    menu->addEntry(item);
    item = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->MenuFont);
    item->ID = kMemoryOption_LoadReplay;
    item->setUnicodeStringByID(kFELoadReplay);
    item->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    item->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    item->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    menu->addEntry(item);
    menu->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", createCreditsPage__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::createCreditsPage()
{
    cFE3DMenu* menu = Pages[kOptionsPage_Credits].Menu;
    cFE3DScrollingText* text = new ("f3crdts", 0)
        cFE3DScrollingText(this, menu, cAppMan::TheAppMan->MenuFont);
    text->setFirstString(kCreditsLineFirst);
    text->setLastString(kCreditsLineLast);
    text->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    text->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    text->setSize(t4Vector(0.0f, 300.0f, 0.0f, 0.0f));
    menu->addEntry(text);
    menu->format();
    menu->Sounds[kMenuSound_Select] = kFESound_None;
    Pages[kOptionsPage_Credits].Group->setActive(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", createArrows__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::createArrows()
{
    cFE3DIcon* icon = new ("f3stopsmlar", 0) cFE3DIcon(this, 0);
    icon->showPreviousArrow();
    icon->setSize(t4Vector(9.0f, 9.0f, 0.0f, 0.0f));
    icon->DrawLayer = 1;
    icon->setVisible(false);
    LeftArrow = icon;
    addWidgetToEnd(icon);
    icon = new ("f3stopsmlar", 0) cFE3DIcon(this, 0);
    icon->showNextArrow();
    icon->setSize(t4Vector(9.0f, 9.0f, 0.0f, 0.0f));
    icon->DrawLayer = 1;
    icon->setVisible(false);
    RightArrow = icon;
    addWidgetToEnd(icon);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onCreateScreen__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::onCreateScreen()
{
    createMenuScreen(450.0f, kFETitleOptions, kCommand_Select | kCommand_Previous);
    getMenuPanel()->setColour(tARGB(0.88f, 0.1f, 0.1f, 0.1f));
    createArrows();
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getMenu());
    Pages[kOptionsPage_Sound].TitleID = kFESound;
    Pages[kOptionsPage_Controller].TitleID = kFEConfigureController;
    Pages[kOptionsPage_Game].TitleID = kFEGameOptions;
    Pages[kOptionsPage_MemoryCard].TitleID = kFEMemoryCard;
    Pages[kOptionsPage_Credits].TitleID = kFECredits;
    menu->Sounds[kMenuSound_Circle] = kFESound_None;
    menu->Sounds[kMenuSound_Square] = kFESound_None;
    for (int i = 0; i < kNumOptionsPages; i++) {
        cFE3DWSingleLineText* item = new ("f3stopname", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(Pages[i].TitleID);
        item->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        item->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        item->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        item->ID = i;
        menu->addEntry(item);

        cFE3DWGroup* group = new ("f3stopwgrp", 0) cFE3DWGroup(this, 0);
        cFE3DWSingleLineText* title = new ("controller options title", MEMF_FROMTOP)
            cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->TitleFont);
        title->setUnicodeStringByID(Pages[i].TitleID);
        t4Vector size;
        title->getSize(&size);
        title->setPosition(320.0f - size.Vector.X * 0.5f, 60.0f, 0.0f, 1.0f);
        group->addToEnd(title);
        group->DrawLayer = 1;
        group->ID = i;
        Pages[i].Group = group;
        group->setVisible(false);
        Pages[i].Menu = new ("f3stopmnu", 0) cFE3DMenu(this, group, kMenu_Vertical, kAlignLeft, 0);
        Pages[i].Menu->Sounds[kMenuSound_Circle] = kFESound_None;
        Pages[i].Menu->Sounds[kMenuSound_Square] = kFESound_None;
        if (i == kOptionsPage_MemoryCard) {
            Pages[kOptionsPage_MemoryCard].Menu->Alignment = kAlignCentre;
        }
        Pages[i].Menu->Wrap = 1;
        group->addToEnd(Pages[i].Menu);
        group->setActive(1);
        static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(group);
    }
    createSoundPage();
    createControllerPage();
    createGamePage();
    createMemoryCardPage();
    createCreditsPage();
    for (int i = 0; i < kNumOptionsPages; i++) {
        t4Vector low;
        t4Vector high;
        t4Vector size;
        t4Vector boxSize;
        Pages[i].Menu->getSize(&size);
        getTitlePanel()->getExtent(&low, &high);
        float y = high.Vector.Y;
        y -= low.Vector.Y;
        getMenuPanel()->getSize(&boxSize);
        y -= 70.0f;
        float height = 450.0f - static_cast<cFE3DDialog*>(getMenuPanel())->EdgeHeight;
        if (Pages[i].Menu) {
            float x = 320.0f;
            y += (height - size.Vector.Y) * 0.5f;
            Pages[i].Menu->setSpacing(6.0f);
            if (i == kOptionsPage_MemoryCard) {
                x -= size.Vector.X * 0.5f;
            } else if (i == kOptionsPage_Credits) {
                y = 105.0f;
            } else if (i == kOptionsPage_Controller) {
                y = 290.0f;
                Pages[kOptionsPage_Controller].Menu->setSpacing(2.0f);
            }
            Pages[i].Menu->moveBy(t4Vector(x, y, 0.0f, 0.0f));
            Pages[i].Menu->format();
        }
        Pages[i].Group->setVisible(false);
    }
    finishList();
    BackFade = kFade_None;
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onDestroyScreen__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::onDestroyScreen()
{
    cFE3DState::onDestroyScreen();
    for (int i = 0; i < kNumOptionsPages; i++) {
        Pages[i].Menu = 0;
        Pages[i].Group = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onGainFocus__17cFE3DStateOptionsP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateOptions::onGainFocus(cFE3DState* other)
{
    if (cAppMan::TheAppMan->FE3D->Leaving == 0) {
        cFE3DState::onGainFocus(other);
        if (Page != kOptionsPage_None) {
            Pages[Page].Group->setVisible(true);
        }
        showOptions();
        if (other->getStateType() == kScreen_MemoryCard) {
            skipTransition();
        } else {
            enterOptions(&cAppMan::TheAppMan->FE3D->Stage);
        }
        showControllerLabels(Pages[kOptionsPage_Controller].Menu->Selected);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", showControllerLabels__17cFE3DStateOptionsP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateOptions::showControllerLabels(cListNode* selection)
{
    cFE3DWEntry* item = 0;
    int value = selection->ID;
    cFE3DMenu* menu = Pages[kOptionsPage_Controller].Menu;
    if (value == kOptionDone) {
        return;
    }
    if (value <= kControllerOption_Pro) {
        if (value >= kControllerOption_VibrationOff) {
            value = menu->Selected->ID;
        }
    }
    switch (value) {
    case kControllerOption_Vibration1P:
    case kControllerOption_Controller1P:
        item = static_cast<cFE3DWEntry*>(menu->List.getByID(kControllerOption_Controller1P));
        break;
    case kControllerOption_Vibration2P:
    case kControllerOption_Controller2P:
        item = static_cast<cFE3DWEntry*>(menu->List.getByID(kControllerOption_Controller2P));
        break;
    }
    if (static_cast<cFE3DMenu*>(item->Widget)->Selected->ID == kControllerOption_Default) {
        LabelGroups[0]->setVisible(true);
        LabelGroups[1]->setVisible(false);
    } else {
        LabelGroups[0]->setVisible(false);
        LabelGroups[1]->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", placeControllerLabels__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::placeControllerLabels()
{
    for (int group = 0; group < 3; group++) {
        int count;
        tFE3DStateOptionsLayout* table;
        if (group == 0) {
            count = 7;
            table = kDefaultControllerLabels;
        } else if (group == 1) {
            count = 9;
            table = kProControllerLabels;
        } else if (group == 2) {
            count = 7;
            table = kCommonControllerLabels;
        }
        float baseX = LabelGroups[group]->Position.Vector.X;
        float baseY = LabelGroups[group]->Position.Vector.Y;
        for (int i = 0; i < count; i++) {
            cFE3DWidget* node = static_cast<cFE3DWidget*>(LabelGroups[group]->List.getByIndex(i));
            node->format();
            node->setPosition(baseX + table[i].X, baseY + table[i].Y, 0.0f, 1.0f);
            int flags = table[i].Flags;
            if (flags & (PICTURE_FROM_RIGHT | PICTURE_CENTRED_X | PICTURE_CENTRED_Y)) {
                t4Vector size;
                node->getSize(&size);
                if (flags & PICTURE_FROM_RIGHT) {
                    node->moveBy(t4Vector(-size.Vector.X, 0.0f, 0.0f, 0.0f));
                } else if (flags & PICTURE_CENTRED_X) {
                    node->moveBy(t4Vector(-size.Vector.X * 0.5f, 0.0f, 0.0f, 0.0f));
                }
                if (flags & PICTURE_FROM_BOTTOM) {
                    node->moveBy(t4Vector(0.0f, -size.Vector.Y, 0.0f, 0.0f));
                } else if (flags & PICTURE_CENTRED_Y) {
                    node->moveBy(t4Vector(0.0f, -size.Vector.Y * 0.5f, 0.0f, 0.0f));
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onSoundChange__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::onSoundChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DSoundBase* object = cAppMan::TheAppMan->FE3D->Sound;
    switch (next->ID) {
    case kSoundOption_Speaker:
    case kSoundOption_Preset:
    case kSoundOption_Master:
    case kSoundOption_MCSpeech:
    case kSoundOption_CharacterSpeech:
    case kSoundOption_Music:
    case kSoundOption_SFX:
    case kSoundOption_ArcadeSFX:
        break;
    case kSoundOption_Mono:
    case kSoundOption_Stereo:
    case kSoundOption_Surround:
    case kSoundOption_DTS:
        object->setAudioMode(next->getIndex());
        object->playSound(kFESound_SpeakerMode);
        break;
    case kSoundOption_TastyMix:
    case kSoundOption_NoSpeech:
    case kSoundOption_NoMusic:
    case kSoundOption_SfxOnly:
    case kSoundOption_MusicOnly:
    case kSoundOption_NoSound:
        object->setPreset(next->getIndex());
        showSoundOptions();
        object->playSound(kFESound_SoundPreset);
        break;
    case kSoundOption_ArcadeSFXOn:
    case kSoundOption_ArcadeSFXOff:
        object->setArcadeSFX(next->ID == kSoundOption_ArcadeSFXOn);
        object->playSound(kFESound_ArcadeSFX);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onControllerChange__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::onControllerChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    switch (next->ID) {
    case kControllerOption_Vibration1P:
    case kControllerOption_Vibration2P:
    case kControllerOption_Controller1P:
    case kControllerOption_Controller2P:
    case kControllerOption_VibrationOff:
        break;
    case kControllerOption_VibrationOn:
        if (next->Parent->ID == kControllerOption_Vibration1P) {
            cAppMan::TheAppMan->FE3D->Inputs[0]->setVibration(1);
            cAppMan::TheAppMan->FE3D->Inputs[0]->vibrate();
            cAppMan::TheAppMan->FE3D->Inputs[0]->setVibration(0);
        } else {
            cAppMan::TheAppMan->FE3D->Inputs[1]->setVibration(1);
            cAppMan::TheAppMan->FE3D->Inputs[1]->vibrate();
            cAppMan::TheAppMan->FE3D->Inputs[1]->setVibration(0);
        }
        break;
    case kControllerOption_Default:
        LabelGroups[0]->setVisible(true);
        LabelGroups[1]->setVisible(false);
        break;
    case kControllerOption_Pro:
        LabelGroups[0]->setVisible(false);
        LabelGroups[1]->setVisible(true);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onGameChange__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::onGameChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    switch (next->ID) {
    case kGameOption_SpeedUnits:
    case kGameOption_WideScreen:
    case kGameOption_AutoLoad:
    case kGameOption_ReplayMode:
    case kGameOption_MaxBoarders:
    case kGameOption_Brightness:
    case 6:
        break;
    // Retail has these two the wrong way round; applyGameOptions sets the right one when the page is left.
    case kGameOption_KmPerHour:
        gGameData.Options.Settings.UseMph = 1;
        break;
    case kGameOption_MilesPerHour:
        gGameData.Options.Settings.UseMph = 0;
        break;
    case kGameOption_WideScreenOff: {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        gGameData.Options.Settings.DisplayFormat = 0;
        graphics->SetTVDisplayFormat(GM_FULLSCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    case kGameOption_WideScreen169: {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        gGameData.Options.Settings.DisplayFormat = 1;
        graphics->SetTVDisplayFormat(GM_WIDESCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    case kGameOption_WideScreenAnamorphic: {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        gGameData.Options.Settings.DisplayFormat = 2;
        graphics->SetTVDisplayFormat(GM_ANIMORPHIC);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    case kGameOption_AutoLoadOn:
        gGameData.Options.Settings.AutoLoad = 1;
        break;
    case kGameOption_AutoLoadOff:
        gGameData.Options.Settings.AutoLoad = 0;
        break;
    case kGameOption_ReplayNormal:
        gGameData.Options.Settings.FullReplayControls = 0;
        break;
    case kGameOption_ReplayAdvanced:
        gGameData.Options.Settings.FullReplayControls = 1;
        break;
    case kGameOption_Boarders2:
    case kGameOption_Boarders3:
    case kGameOption_Boarders4:
    case kGameOption_Boarders5:
    case kGameOption_Boarders6:
        gGameData.Options.Settings.MaxBoarders = next->ID - kGameOption_Boarders2 + 2;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onMemoryCardChange__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::onMemoryCardChange(cFE3DWidget* previous, cFE3DWidget* next)
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", createNextState__17cFE3DStateOptions);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateOptions::createNextState()
{
    if (Page != kOptionsPage_MemoryCard) {
        return 0;
    }
    int second = 0;
    int first = 0;
    switch (Pages[kOptionsPage_MemoryCard].Menu->Selected->ID) {
    case kMemoryOption_SaveGameOptions:
        second = 1; // and the first too
    case kMemoryOption_LoadGameOptions:
        first = 1;
        break;
    case kMemoryOption_LoadReplay:
        first = 0;
        break;
    }
    return new ("cFEStateMCOverlay", MEMF_FROMTOP) cFEStateMCOverlay(first, second);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onSelectionChange__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous && previous->isEntry() && static_cast<cFE3DWEntry*>(previous)->Widget) {
        if (static_cast<cFE3DWEntry*>(previous)->Widget->isList()) {
            cFE3DMenu* menu = static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(previous)->Widget);
            setMenuArrows(menu, 0, 0);
            LeftArrow->setVisible(false);
            RightArrow->setVisible(false);
        } else if (static_cast<cFE3DWEntry*>(previous)->Widget->isProgressBar()) {
            cFE3DProgressBar* bar =
                static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(previous)->Widget);
            setBarArrows(bar, 0, 0);
            LeftArrow->setVisible(false);
            RightArrow->setVisible(false);
        }
    }
    if (next && next->isEntry() && static_cast<cFE3DWEntry*>(next)->Widget) {
        if (static_cast<cFE3DWEntry*>(next)->Widget->isList()) {
            cFE3DMenu* menu = static_cast<cFE3DMenu*>(static_cast<cFE3DWEntry*>(next)->Widget);
            setMenuArrows(menu, LeftArrow, RightArrow);
            menu->placeArrows();
        } else if (static_cast<cFE3DWEntry*>(next)->Widget->isProgressBar()) {
            cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(next)->Widget);
            setBarArrows(bar, LeftArrow, RightArrow);
            bar->placeArrows();
        }
    }
    showHelpText(next);
    if (next->ID == kOptionDone) {
        static_cast<cFE3DWidget*>(getButton(kCommand_Select))->setEnabled(1);
    } else {
        if (Page == kOptionsPage_None || Page == kOptionsPage_MemoryCard) {
            static_cast<cFE3DWidget*>(getButton(kCommand_Select))->setEnabled(1);
        } else {
            static_cast<cFE3DWidget*>(getButton(kCommand_Select))->setEnabled(0);
        }
        if (Page == kOptionsPage_None) {
            return;
        }
        if (!previous || next->isEntry()) {
            if (Page == kOptionsPage_Controller) {
                showControllerLabels(next);
            }
            return;
        }
        switch (Page) {
        case kOptionsPage_Sound:
            onSoundChange(previous, next);
            break;
        case kOptionsPage_Controller:
            onControllerChange(previous, next);
            break;
        case kOptionsPage_Game:
            onGameChange(previous, next);
            break;
        case kOptionsPage_MemoryCard:
            onMemoryCardChange(previous, next);
            break;
        case kOptionsPage_Credits:
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onValueChange__17cFE3DStateOptionsPCi);
#ifdef SKIP_ASM
void cFE3DStateOptions::onValueChange(const int* bar)
{
    switch (Page) {
    case kOptionsPage_Sound: {
        cFE3DSoundBase* object = cAppMan::TheAppMan->FE3D->Sound;
        switch (bar[0]) {
        case kSoundOption_Master:
            object->setMasterVolume(getBarValue(bar));
            object->playSound(kFESound_MasterVolume);
            break;
        case kSoundOption_MCSpeech:
            object->setAnnouncerVolume(getBarValue(bar));
            object->playSound(kFESound_MCSpeechVolume);
            break;
        case kSoundOption_CharacterSpeech:
            object->setCharSpeechVolume(getBarValue(bar));
            object->playSound(kFESound_CharacterSpeechVolume);
            break;
        case kSoundOption_SFX:
            object->setSFXVolume(getBarValue(bar));
            object->playSound(kFESound_SFXVolume);
            break;
        case kSoundOption_Music:
            object->setMusicVolume(getBarValue(bar));
            break;
        }
        break;
    }
    case kOptionsPage_Game:
        if (bar[0] == kGameOption_Brightness) {
            cAppMan::TheAppMan->setBrightness(getBarValue(bar));
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onSelect__17cFE3DStateOptionsP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateOptions::onSelect(cFE3DWidget* widget)
{
    if (Page == kOptionsPage_None) {
        Page = widget->ID;
        cFE3DMenu* menu = Pages[Page].Menu;
        setFocusedWidget(menu);
        switch (Page) {
        case kOptionsPage_Sound:
            saySoundOptionsLine(&cAppMan::TheAppMan->FE3D->Stage);
            keepSoundSettings();
            break;
        case kOptionsPage_Controller: {
            sayControllerOptionsLine(&cAppMan::TheAppMan->FE3D->Stage);
            keepControllerSettings();
            cListNode* selection = menu->Selected;
            if (selection->ID == kOptionDone) {
                selection = menu->List.getByID(kControllerOption_Controller1P);
            }
            showControllerLabels(selection);
            break;
        }
        case kOptionsPage_Game:
            sayGameOptionsLine(&cAppMan::TheAppMan->FE3D->Stage);
            keepGameSettings();
            break;
        case kOptionsPage_Credits:
            Pages[kOptionsPage_Credits].Group->setActive(1);
            sayCreditsLine(&cAppMan::TheAppMan->FE3D->Stage);
            static_cast<cFE3DWidget*>(getButton(kCommand_Select))->setEnabled(0);
            break;
        case kOptionsPage_MemoryCard:
            stopLine(&cAppMan::TheAppMan->FE3D->Stage);
            break;
        }
        Menu->setVisible(false);
        Pages[Page].Group->setVisible(true);
    } else if (Page == kOptionsPage_MemoryCard) {
        startClosingForward();
        skipTransition();
    } else if (widget->ID == kOptionDone) {
        switch (Page) {
        case kOptionsPage_Sound:
            applySoundOptions();
            break;
        case kOptionsPage_Controller:
            applyControllerOptions();
            break;
        case kOptionsPage_Game:
            applyGameOptions();
            break;
        case kOptionsPage_Credits:
            return;
        }
        if (widget != getMenu()) {
            if (widget->Parent && widget->Parent->isList()) {
                cFE3DMenu* menu = static_cast<cFE3DMenu*>(widget->Parent);
                menu->PreviousArrow = 0;
                menu->NextArrow = 0;
                LeftArrow->setVisible(false);
                RightArrow->setVisible(false);
            } else if (widget->isEntry() && static_cast<cFE3DWEntry*>(widget)->Entry->isProgressBar()) {
                cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(widget)->Entry);
                bar->DecreaseArrow = 0;
                bar->IncreaseArrow = 0;
                LeftArrow->setVisible(false);
                RightArrow->setVisible(false);
            }
        }
        if (Page != kOptionsPage_None) {
            getMenu()->setVisible(true);
            Pages[Page].Group->setVisible(false);
        }
        Page = kOptionsPage_None;
        setFocusedWidget(getMenu());
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", onBack__17cFE3DStateOptionsP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateOptions::onBack(cFE3DWidget* widget)
{
    switch (Page) {
    case kOptionsPage_None:
        cFE3DState::onBack(widget);
        return;
    case kOptionsPage_Sound:
        restoreSoundSettings();
        applySoundOptions();
        break;
    case kOptionsPage_Controller:
        restoreControllerSettings();
        applyControllerOptions();
        break;
    case kOptionsPage_Game:
        restoreGameSettings();
        applyGameOptions();
        break;
    case kOptionsPage_Credits:
        Pages[kOptionsPage_Credits].Group->setActive(0);
        static_cast<cFE3DWidget*>(getButton(kCommand_Select))->setEnabled(0);
        break;
    case kOptionsPage_MemoryCard:
        break;
    }
    if (widget != getMenu()) {
        if (widget->Parent && widget->Parent->isList()) {
            cFE3DMenu* menu = static_cast<cFE3DMenu*>(widget->Parent);
            menu->PreviousArrow = 0;
            menu->NextArrow = 0;
            LeftArrow->setVisible(false);
            RightArrow->setVisible(false);
        } else if (widget->isEntry() && static_cast<cFE3DWEntry*>(widget)->Widget &&
            static_cast<cFE3DWEntry*>(widget)->Widget->isProgressBar()) {
            cFE3DProgressBar* bar =
                static_cast<cFE3DProgressBar*>(static_cast<cFE3DWEntry*>(widget)->Widget);
            bar->DecreaseArrow = 0;
            bar->IncreaseArrow = 0;
            LeftArrow->setVisible(false);
            RightArrow->setVisible(false);
        }
    }
    if (Page != kOptionsPage_None) {
        getMenu()->setVisible(true);
        Pages[Page].Group->setVisible(false);
        cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Options);
    }
    Page = kOptionsPage_None;
    setFocusedWidget(getMenu());
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", formatWidgets__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::formatWidgets()
{
    cFE3DState::formatWidgets();
    for (int i = 0; i < kNumOptionsPages; i++) {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(Pages[i].Group->List.getByIndex(0));
        t4Vector size;
        widget->getSize(&size);
        widget->setPosition((640.0f - size.Vector.X) * 0.5f, widget->Position.Vector.Y, 0.0f, 1.0f);
    }
    placeControllerLabels();
    cFE3DMenu* menu = Pages[kOptionsPage_MemoryCard].Menu;
    t4Vector low;
    t4Vector high;
    menu->getExtent(&low, &high);
    menu->setPosition((640.0f - (high.Vector.X - low.Vector.X)) * 0.5f, menu->Position.Vector.Y, 0.0f, 1.0f);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B42C8);

INCLUDE_ASM("fe/fe3dstates_options", showHelpText__17cFE3DStateOptionsP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateOptions::showHelpText(cListNode* widget)
{
    int id = widget->ID;
    if (id == kOptionDone) {
        setTextByID(HelpText, kFEHelp_Done);
        HelpText->format();
    } else {
        switch (Page) {
        case kOptionsPage_None:
            setTextByID(HelpText, kOptionsHelpTexts[id]);
            break;
        case kOptionsPage_Sound:
            setTextByID(HelpText, kSoundHelpTexts[id]);
            break;
        case kOptionsPage_Controller:
            setTextByID(HelpText, kControllerHelpTexts[id]);
            break;
        case kOptionsPage_Game:
            setTextByID(HelpText, kGameHelpTexts[id]);
            break;
        case kOptionsPage_MemoryCard:
            setTextByID(HelpText, kMemoryCardHelpTexts[id]);
            break;
        case kOptionsPage_Credits:
            setText(HelpText, "");
            break;
        }
        HelpText->format();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", _GLOBAL_$I$__17cFE3DStateOptions);

INCLUDE_ASM("fe/fe3dstates_options", _$_17cFE3DStateOptions);

INCLUDE_RODATA("fe/fe3dstates_options", _vt$17cFE3DStateOptions);

INCLUDE_ASM("fe/fe3dstates_options", __tf17cFE3DStateOptions);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABC0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABC8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABD0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABE8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAC38);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAC40);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAC90);

INCLUDE_ASM("fe/fe3dstates_options", func_002AACE0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAD30);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAD90);

INCLUDE_ASM("fe/fe3dstates_options", func_002AADF0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAEB8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAF90);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAFC8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAFF8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB070);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB0E8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB0F0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB140);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB190);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB198);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1A0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1A8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1B0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1B8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1C8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1D0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1D8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1E0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB208);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB248);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB330);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB380);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB3C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB410);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB440);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB490);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB4C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB510);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB540);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB590);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB5C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB610);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB648);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB698);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB6C8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB718);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB748);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB798);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB7D0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB820);

int kOptionsHelpTexts[5] = {
    kFEHelp_OptionSound, kFEHelp_OptionController, kFEHelp_OptionGame, kFEHelp_OptionMemoryCard,
    kFEHelp_OptionCredits,
};
int kSoundHelpTexts[20] = {
    kFEHelp_SoundSpeaker, kFEHelp_SoundPreset, kFEHelp_SoundMaster, kFEHelp_SoundMCSpeech,
    kFEHelp_SoundCharacterSpeech, kFEHelp_SoundMusic, kFEHelp_SoundSFX, kFEHelp_SoundArcadeSFX, kFEHelp_SoundSpeaker,
    kFEHelp_SoundSpeaker, kFEHelp_SoundSpeaker, kFEHelp_SoundSpeaker, kFEHelp_SoundPreset, kFEHelp_SoundPreset,
    kFEHelp_SoundPreset, kFEHelp_SoundPreset, kFEHelp_SoundPreset, kFEHelp_SoundPreset, kFEHelp_SoundArcadeSFX,
    kFEHelp_SoundArcadeSFX,
};
int kControllerHelpTexts[8] = {
    kFEHelp_Vibration1, kFEHelp_Vibration2, kFEHelp_Controller1, kFEHelp_Controller2, kFEHelp_Vibration1,
    kFEHelp_Vibration1, kFEHelp_Controller1, kFEHelp_Controller1,
};
tFE3DStateOptionsLayout kCommonControllerLabels[7] = {
    { 118.0f, 125.0f, 0, kLD_DC_start },
    { 75.0f, 145.0f, PICTURE_CENTRED_X, kLD_DC_select },
    { 40.0f, -20.0f, PICTURE_FROM_RIGHT, kLD_DC_trigger },
    { 160.0f, -20.0f, 0, kLD_DC_trigger },
    { 210.0f, 64.0f, 0, kLD_PS2DC_buttoncross },
    { 210.0f, 88.0f, 0, kLD_PS2DC_buttonsquare },
    { 210.0f, 107.0f, 0, kLD_DC_ra },
};
tFE3DStateOptionsLayout kDefaultControllerLabels[7] = {
    { 210.0f, 24.0f, 0, kLD_PS2DC_buttonnofunction },
    { -10.0f, 10.0f, PICTURE_FROM_RIGHT, kLD_DC_ud1 },
    { -10.0f, 26.0f, PICTURE_FROM_RIGHT, kLD_DC_ud2 },
    { -10.0f, 48.0f, PICTURE_FROM_RIGHT, kLD_DC_lr1 },
    { -10.0f, 64.0f, PICTURE_FROM_RIGHT, kLD_DC_lr2 },
    { -45.0f, 91.0f, PICTURE_FROM_RIGHT, kLD_PRO_la_ud1 },
    { -36.0f, 127.0f, PICTURE_FROM_RIGHT, kLD_PRO_la_lr1 },
};
tFE3DStateOptionsLayout kProControllerLabels[9] = {
    { 210.0f, 24.0f, 0, kLD_PS2DC_buttontri },
    { -10.0f, 10.0f, PICTURE_FROM_RIGHT, kLD_DC_ud1 },
    { -10.0f, 26.0f, PICTURE_FROM_RIGHT, kLD_DC_ud2 },
    { -10.0f, 48.0f, PICTURE_FROM_RIGHT, kLD_DC_lr1 },
    { -10.0f, 64.0f, PICTURE_FROM_RIGHT, kLD_DC_lr2 },
    { -45.0f, 85.0f, PICTURE_FROM_RIGHT, kLD_DC_la_ud1 },
    { -45.0f, 101.0f, PICTURE_FROM_RIGHT, kLD_DC_la_ud2 },
    { -36.0f, 120.0f, PICTURE_FROM_RIGHT, kLD_DC_la_lr1 },
    { -36.0f, 136.0f, PICTURE_FROM_RIGHT, kLD_DC_la_lr2 },
};
tFE3DStateOptionsLayout kControllerPagePictures[3] = {
    { 0.0f, 0.0f, 0, kFEPicture_Controller },
    { -25.0f, 122.0f, 0, 38 },
    { -35.0f, 80.0f, 0, 39 },
};
int kGameHelpTexts[22] = {
    kFEHelp_Speed, kFEHelp_WideScreen, kFEHelp_AutoLoad, kFEHelp_ReplayMode, kFEHelp_MaxBoarders, kFEHelp_Brightness,
    kFEHelp_Language, kFEHelp_Speed, kFEHelp_Speed, kFEHelp_WideScreen, kFEHelp_WideScreen, kFEHelp_WideScreen,
    kFEHelp_AutoLoad, kFEHelp_AutoLoad, kFEHelp_ReplayMode, kFEHelp_ReplayMode, kFEHelp_MaxBoarders,
    kFEHelp_MaxBoarders, kFEHelp_MaxBoarders, kFEHelp_MaxBoarders, kFEHelp_MaxBoarders,
};
int kMemoryCardHelpTexts[3] = { kFEHelp_SaveOptions, kFEHelp_LoadOptions, kFEHelp_LoadReplay };
float kControllerPageTop = 115.0f;
int gControllerPagePlaced = 0;
float kNameEntryCellSize = 30.0f;
