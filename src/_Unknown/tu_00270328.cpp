#include "common.h"

#ifdef SKIP_ASM
#include "gamedelete.h"
#include "fe/fe3dsound.h"
#include "sound/bxaudio.h"
#include "fe/fe3dscene.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "render/graphicsman.h"
// These two add the static initialiser retail has.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

static inline void updateScene()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    cAppMan::TheAppMan->FE3D->Scene.update();
    while (!graphics->IsRenderReady()) {
    }
    cAppMan::TheAppMan->FE3D->unknownSlot6();
}
#endif

INCLUDE_RODATA("_Unknown/tu_00270328", D_003AD900);

INCLUDE_ASM("_Unknown/tu_00270328", __10cFE3DSoundi);
#ifdef SKIP_ASM
cFE3DSound::cFE3DSound(int value)
    : Unknown04(value)
{
    gpBXAudio->FrontEndLoad(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", _$_10cFE3DSound);
#ifdef SKIP_ASM
cFE3DSound::~cFE3DSound()
{
    gpBXAudio->FrontEndPurge();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", sayLine__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::sayLine(int value)
{
    if (!cAppMan::TheAppMan->FE3D || !cAppMan::TheAppMan->FE3D->func_00265AF8()) {
        gpBXAudio->SayFrontEndLine(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002714B0__10cFE3DSoundSc);
#ifdef SKIP_ASM
void cFE3DSound::func_002714B0(signed char value)
{
    switch (value) {
    case 0:
        sayLine(21);
        break;
    case 1:
        sayLine(19);
        break;
    case 2:
        sayLine(20);
        break;
    case 3:
        sayLine(17);
        break;
    case 4:
        sayLine(18);
        break;
    case 5:
        sayLine(25);
        break;
    case 6:
        sayLine(22);
        break;
    case 7:
        sayLine(24);
        break;
    case 8:
        sayLine(26);
        break;
    case 9:
        sayLine(27);
        break;
    case 10:
        sayLine(28);
        break;
    case 11:
        sayLine(23);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002714A8__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_002714A8(int)
{
    func_00271400();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002714A0__10cFE3DSoundSc);
#ifdef SKIP_ASM
void cFE3DSound::func_002714A0(signed char value)
{
    switch (value) {
    case 0:
        sayLine(48);
        break;
    case 1:
        sayLine(49);
        break;
    case 2:
        sayLine(50);
        break;
    case 3:
        sayLine(51);
        break;
    case 4:
        sayLine(52);
        break;
    case 5:
        sayLine(54);
        break;
    case 6:
        sayLine(57);
        break;
    case 7:
        sayLine(56);
        break;
    case 8:
        sayLine(53);
        break;
    case 11:
        sayLine(55);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", fadeOutMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::fadeOutMusic()
{
    gpBXAudio->fadeOutMusic();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", nextSong__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::nextSong()
{
    gpBXAudio->MUSIC_NextSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", prevSong__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::prevSong()
{
    gpBXAudio->MUSIC_PrevSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271480__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271480()
{
    gpBXAudio->func_002191B8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", playSound__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playSound(int value)
{
    switch (value) {
    case -1:
        break;
    case 0:
        gpBXAudio->func_00212428();
        break;
    case 1:
        gpBXAudio->func_00212300();
        break;
    case 2:
        gpBXAudio->func_00212348();
        break;
    case 3:
        gpBXAudio->func_00212388();
        break;
    case 4:
        gpBXAudio->func_00212680();
        break;
    case 5:
        gpBXAudio->func_00212300();
        break;
    case 6:
        gpBXAudio->func_00212348();
        break;
    case 7:
        gpBXAudio->func_00212388();
        break;
    case 8:
        gpBXAudio->func_00212680();
        break;
    case 9:
        gpBXAudio->func_00212300();
        break;
    case 10:
        gpBXAudio->func_00212348();
        break;
    case 11:
        gpBXAudio->func_00212388();
        break;
    case 12:
        gpBXAudio->func_002123C8();
        break;
    case 13:
        gpBXAudio->func_002123F8();
        break;
    case 15:
        gpBXAudio->func_00212300();
        break;
    case 17:
        gpBXAudio->func_002129F8(-1);
        break;
    case 18:
        gpBXAudio->func_002129F8(0);
        break;
    case 19:
        gpBXAudio->func_002129F8(2);
        break;
    case 20:
        gpBXAudio->func_00212680();
        break;
    case 21:
        gpBXAudio->func_002129F8(3);
        break;
    case 22:
        gpBXAudio->func_002129F8(4);
        break;
    case 23:
        gpBXAudio->func_00212680();
        break;
    case 24:
        gpBXAudio->func_002129F8(1);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", enableScriptEvents__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::enableScriptEvents(int value)
{
    gpBXAudio->Unknown7DD0 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", stopSpeech__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::stopSpeech()
{
    gpBXAudio->StopAISpeech();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271460__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271460(int value)
{
    sayLine(-1);
    if (!value) {
        gpBXAudio->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271458__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271458(int value)
{
    sayLine(-1);
    if (value) {
        gpBXAudio->func_0021C808();
    } else {
        stopSpeech();
        gpBXAudio->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271450__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271450(int value)
{
    sayLine(-1);
    if (value) {
        gpBXAudio->func_0021C868();
    } else {
        gpBXAudio->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271448__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271448(int value)
{
    sayLine(-1);
    if (value) {
        gpBXAudio->func_0021C8A8();
        stopSpeech();
    } else {
        gpBXAudio->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271440__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271440()
{
    gpBXAudio->func_0021C8E8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271438__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271438()
{
    gpBXAudio->func_0021C9A8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271430__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271430()
{
    gpBXAudio->MUSIC_Resume();
    gpBXAudio->func_00225A90();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271428__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271428()
{
    gpBXAudio->func_00225AC8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271420__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271420()
{
    gpBXAudio->func_00225B10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271418__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271418()
{
    gpBXAudio->func_00225B58();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271410__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271410()
{
    gpBXAudio->func_0021C960();
    gpBXAudio->func_00225BA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271408__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271408()
{
    gpBXAudio->func_00225BE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271400__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271400()
{
    sayLine(-1);
    gpBXAudio->fadeOutSong();
    gpBXAudio->func_0021C930();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713F8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713F8()
{
    gpBXAudio->func_002128D8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713F0__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713F0()
{
    gpBXAudio->func_00212960();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", startJukebox__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::startJukebox()
{
    gpBXAudio->StartJukebox();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", playJukeboxSong__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playJukeboxSong(int value)
{
    gpBXAudio->StopJukeboxSong();
    gpBXAudio->PlayJukeboxSong(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", stopJukeboxSong__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::stopJukeboxSong()
{
    gpBXAudio->StopJukeboxSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", isJukeboxSongDone__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::isJukeboxSongDone()
{
    return gpBXAudio->IsJukeboxSongDone();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", endJukebox__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::endJukebox()
{
    gpBXAudio->EndJukebox();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", pauseSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::pauseSound()
{
    gpBXAudio->PauseMusicAndSounds();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", resumeSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::resumeSound()
{
    gpBXAudio->ResumeMusicAndSounds();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", startMenuMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::startMenuMusic()
{
    if (gGameData.getOptions()->Unknown169C != 0) {
        gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(gGameData.getOptions()->SoundMode));
        gpBXAudio->SetCurrVolume(0, gGameData.getOptions()->MasterVolume);
        gpBXAudio->SetCurrVolume(1, gGameData.getOptions()->MusicVolume);
        gpBXAudio->SetCurrVolume(2, gGameData.getOptions()->PAVolume);
        gpBXAudio->SetSpeechAmount(gGameData.getOptions()->Unknown165C);
        gpBXAudio->SetCurrVolume(3, gGameData.getOptions()->SpeechVolume);
        gpBXAudio->SetCurrVolume(4, gGameData.getOptions()->SFXVolume);
        gpBXAudio->func_00212270(gGameData.getOptions()->Unknown166C);
    }
    gpBXAudio->StartMenuMusic();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", stopMusicAndSpeech__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::stopMusicAndSpeech()
{
    gpBXAudio->StopMusicAndSpeech();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", isMusicDone__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::isMusicDone()
{
    return gpBXAudio->isMusicDone();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getAudioMode__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::getAudioMode()
{
    return gpBXAudio->Unknown3838;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setAudioMode__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::setAudioMode(int mode)
{
    if (gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(mode)) != keSOUNDMANAGER_SETMODE_RESTART) {
        return;
    }
    float volume0 = gpBXAudio->GetCurrSetVolume(0);
    float volume1 = gpBXAudio->GetCurrSetVolume(1);
    float volume2 = gpBXAudio->GetCurrSetVolume(2);
    float volume3 = gpBXAudio->GetCurrSetVolume(3);
    float volume4 = gpBXAudio->GetCurrSetVolume(4);
    gpBXAudio->StopMusicAndSpeech();
    updateScene();
    gpBXAudio->FrontEndPurge();
    updateScene();
    SSXAUDIO_DeInit();
    updateScene();
    SSXAUDIO_Init(mode);
    updateScene();
    gpBXAudio->SetCurrVolume(0, volume0);
    gpBXAudio->SetCurrVolume(1, volume1);
    gpBXAudio->SetCurrVolume(2, volume2);
    gpBXAudio->SetCurrVolume(3, volume3);
    gpBXAudio->SetCurrVolume(4, volume4);
    gpBXAudio->FrontEndLoad(Unknown04);
    updateScene();
    gpBXAudio->StartMenuMusic();
    updateScene();
    gpBXAudio->MUSIC_Resume();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getPreset__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::getPreset()
{
    return gpBXAudio->mPreset;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setPreset__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::setPreset(int value)
{
    gpBXAudio->SetPreset(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getMasterVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getMasterVolume()
{
    return gpBXAudio->GetCurrSetVolume(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setMasterVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setMasterVolume(float value)
{
    gpBXAudio->SetCurrVolume(0, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getMusicVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getMusicVolume()
{
    return gpBXAudio->GetCurrSetVolume(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setMusicVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setMusicVolume(float value)
{
    gpBXAudio->SetCurrVolume(1, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getAnnouncerVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getAnnouncerVolume()
{
    return gpBXAudio->GetCurrSetVolume(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setAnnouncerVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setAnnouncerVolume(float value)
{
    gpBXAudio->SetCurrVolume(2, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getSpeechAmount__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getSpeechAmount()
{
    return gpBXAudio->Unknown383C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setSpeechAmount__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setSpeechAmount(float value)
{
    gpBXAudio->SetSpeechAmount(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getCharSpeechVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getCharSpeechVolume()
{
    return gpBXAudio->GetCurrSetVolume(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setCharSpeechVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setCharSpeechVolume(float value)
{
    gpBXAudio->SetCurrVolume(3, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getSFXVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getSFXVolume()
{
    return gpBXAudio->GetCurrSetVolume(4);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setSFXVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setSFXVolume(float value)
{
    gpBXAudio->SetCurrVolume(4, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712E8__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_002712E8()
{
    return gpBXAudio->func_0021E690();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712E0__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_002712E0(int value)
{
    gpBXAudio->func_00212270(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", _GLOBAL_$I$__10cFE3DSoundi);

INCLUDE_RODATA("_Unknown/tu_00270328", _vt$10cFE3DSound);

INCLUDE_ASM("_Unknown/tu_00270328", __tf10cFE3DSound);

INCLUDE_ASM("_Unknown/tu_00270328", _$_14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", __tf14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002712A0);

INCLUDE_ASM("_Unknown/tu_00270328", func_002712E0__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_002712E8__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setSFXVolume__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", getSFXVolume__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setCharSpeechVolume__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", getCharSpeechVolume__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setSpeechAmount__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", getSpeechAmount__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setAnnouncerVolume__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", getAnnouncerVolume__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setMusicVolume__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", getMusicVolume__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setMasterVolume__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", getMasterVolume__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setPreset__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", getPreset__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setAudioMode__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", getAudioMode__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", isMusicDone__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", stopMusicAndSpeech__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", startMenuMusic__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", resumeSound__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", pauseSound__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", endJukebox__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", isJukeboxSongDone__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", stopJukeboxSong__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", playJukeboxSong__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", startJukebox__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713F0__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713F8__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271400__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271408__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271410__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271418__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271420__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271428__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271430__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271438__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271440__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271448__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271450__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271458__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271460__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", stopSpeech__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", enableScriptEvents__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", playSound__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271480__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", prevSong__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", nextSong__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", fadeOutMusic__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002714A0__14cFE3DSoundBaseSc);

INCLUDE_ASM("_Unknown/tu_00270328", func_002714A8__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_002714B0__14cFE3DSoundBaseSc);

INCLUDE_ASM("_Unknown/tu_00270328", sayLine__14cFE3DSoundBasei);

INCLUDE_RODATA("_Unknown/tu_00270328", _vt$14cFE3DSoundBase);
