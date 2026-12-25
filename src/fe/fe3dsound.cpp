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
    cAppMan::TheAppMan->FE3D->render();
}
#endif

INCLUDE_RODATA("fe/fe3dsound", D_003AD900);

INCLUDE_ASM("fe/fe3dsound", __10cFE3DSoundi);
#ifdef SKIP_ASM
cFE3DSound::cFE3DSound(int soundSet)
    : SoundSet(soundSet)
{
    gpBXAudio->FrontEndLoad(soundSet);
}
#endif

INCLUDE_ASM("fe/fe3dsound", _$_10cFE3DSound);
#ifdef SKIP_ASM
cFE3DSound::~cFE3DSound()
{
    gpBXAudio->FrontEndPurge();
}
#endif

INCLUDE_ASM("fe/fe3dsound", sayLine__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::sayLine(int line)
{
    if (!cAppMan::TheAppMan->FE3D || !cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        gpBXAudio->SayFrontEndLine(line);
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", sayCharacterName__10cFE3DSoundSc);
#ifdef SKIP_ASM
void cFE3DSound::sayCharacterName(signed char rider)
{
    switch (rider) {
    case RIDER_EDDIE:
        sayLine(kFELine_Eddie);
        break;
    case RIDER_KAORI:
        sayLine(kFELine_Kaori);
        break;
    case RIDER_LUTHER:
        sayLine(kFELine_Luther);
        break;
    case RIDER_MAC:
        sayLine(kFELine_Mac);
        break;
    case RIDER_MOBY:
        sayLine(kFELine_Moby);
        break;
    case RIDER_ZOE:
        sayLine(kFELine_Zoe);
        break;
    case RIDER_JP:
        sayLine(kFELine_JP);
        break;
    case RIDER_ELISE:
        sayLine(kFELine_Elise);
        break;
    case RIDER_PSYMON:
        sayLine(kFELine_Psymon);
        break;
    case RIDER_SEEIAH:
        sayLine(kFELine_Seeiah);
        break;
    case RIDER_BRODI:
        sayLine(kFELine_Brodi);
        break;
    case RIDER_MARISOL:
        sayLine(kFELine_Marisol);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", playVenueChosen__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playVenueChosen(int)
{
    fadeOutWithSound();
}
#endif

INCLUDE_ASM("fe/fe3dsound", sayVenueName__10cFE3DSoundSc);
#ifdef SKIP_ASM
void cFE3DSound::sayVenueName(signed char venue)
{
    switch (venue) {
    case kVenueGaribaldi:
        sayLine(kFELine_Garibaldi);
        break;
    case kVenueSnowdream:
        sayLine(kFELine_Snowdream);
        break;
    case kVenueElysiumAlps:
        sayLine(kFELine_ElysiumAlps);
        break;
    case kVenueMesablanca:
        sayLine(kFELine_Mesablanca);
        break;
    case kVenueMerquryCity:
        sayLine(kFELine_MerquryCity);
        break;
    case kVenueAlohaIceJam:
        sayLine(kFELine_AlohaIceJam);
        break;
    case kVenuePipedream:
        sayLine(kFELine_Pipedream);
        break;
    case kVenueUntracked:
        sayLine(kFELine_Untracked);
        break;
    case kVenueTokyoMegaplex:
        sayLine(kFELine_TokyoMegaplex);
        break;
    case kVenueAlaska:
        sayLine(kFELine_Alaska);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", fadeOutMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::fadeOutMusic()
{
    gpBXAudio->fadeOutMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", nextSong__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::nextSong()
{
    gpBXAudio->MUSIC_NextSong();
}
#endif

INCLUDE_ASM("fe/fe3dsound", prevSong__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::prevSong()
{
    gpBXAudio->MUSIC_PrevSong();
}
#endif

INCLUDE_ASM("fe/fe3dsound", func_00271480__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271480()
{
    gpBXAudio->func_002191B8();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playSound__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playSound(int sound)
{
    switch (sound) {
    case kFESound_None:
        break;
    case kFESound_StageMove:
        gpBXAudio->PlayCharacterMove();
        break;
    case kFESound_StageSelect:
        gpBXAudio->PlayFrontEndSelect();
        break;
    case kFESound_StageBack:
        gpBXAudio->PlayFrontEndBack();
        break;
    case kFESound_StageRefused:
        gpBXAudio->PlayFrontEndRefused();
        break;
    case kFESound_Move:
        gpBXAudio->PlayFrontEndMove();
        break;
    case kFESound_Select:
        gpBXAudio->PlayFrontEndSelect();
        break;
    case kFESound_Back:
        gpBXAudio->PlayFrontEndBack();
        break;
    case kFESound_Refused:
        gpBXAudio->PlayFrontEndRefused();
        break;
    case kFESound_UnusedMove:
        gpBXAudio->PlayFrontEndMove();
        break;
    case kFESound_UnusedSelect:
        gpBXAudio->PlayFrontEndSelect();
        break;
    case kFESound_UnusedBack:
        gpBXAudio->PlayFrontEndBack();
        break;
    case kFESound_UnusedRefused:
        gpBXAudio->PlayFrontEndRefused();
        break;
    case kFESound_LetterMove:
        gpBXAudio->PlayLetterMove();
        break;
    case kFESound_LetterChosen:
        gpBXAudio->PlayLetterChosen();
        break;
    case 15: // nothing plays it
        gpBXAudio->PlayFrontEndSelect();
        break;
    case kFESound_SoundPreset:
        gpBXAudio->PlayVolumeSample(-1);
        break;
    case kFESound_MasterVolume:
        gpBXAudio->PlayVolumeSample(keVolumeControl_Master);
        break;
    case kFESound_MCSpeechVolume:
        gpBXAudio->PlayVolumeSample(keVolumeControl_PA);
        break;
    case 20: // nothing plays it
        gpBXAudio->PlayFrontEndMove();
        break;
    case kFESound_CharacterSpeechVolume:
        gpBXAudio->PlayVolumeSample(keVolumeControl_Character);
        break;
    case kFESound_SFXVolume:
        gpBXAudio->PlayVolumeSample(keVolumeControl_SFX);
        break;
    case kFESound_ArcadeSFX:
        gpBXAudio->PlayFrontEndMove();
        break;
    case kFESound_MusicVolume:
        gpBXAudio->PlayVolumeSample(keVolumeControl_Music);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", enableScriptEvents__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::enableScriptEvents(int on)
{
    gpBXAudio->ScriptEventsOn = on;
}
#endif

INCLUDE_ASM("fe/fe3dsound", stopSpeech__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::stopSpeech()
{
    gpBXAudio->StopAISpeech();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playReturnToTitle__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playReturnToTitle(int forward)
{
    sayLine(kFELine_None);
    if (!forward) {
        gpBXAudio->PlayTransitionBack();
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", playTitleTransition__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playTitleTransition(int forward)
{
    sayLine(kFELine_None);
    if (forward) {
        gpBXAudio->PlayTitleTransition();
    } else {
        stopSpeech();
        gpBXAudio->PlayTransitionBack();
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", playCharacterTransition__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playCharacterTransition(int forward)
{
    sayLine(kFELine_None);
    if (forward) {
        gpBXAudio->PlayCharacterTransition();
    } else {
        gpBXAudio->PlayTransitionBack();
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", playVenueTransition__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playVenueTransition(int forward)
{
    sayLine(kFELine_None);
    if (forward) {
        gpBXAudio->PlayVenueTransition();
        stopSpeech();
    } else {
        gpBXAudio->PlayTransitionBack();
    }
}
#endif

INCLUDE_ASM("fe/fe3dsound", playDVDContentTransition__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playDVDContentTransition()
{
    gpBXAudio->PlayDVDContentTransition();
}
#endif

INCLUDE_ASM("fe/fe3dsound", stopTransitionSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::stopTransitionSound()
{
    gpBXAudio->StopTransitionSound();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playTitleMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playTitleMusic()
{
    gpBXAudio->MUSIC_Resume();
    gpBXAudio->playTitleMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playModeSelectMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playModeSelectMusic()
{
    gpBXAudio->playModeSelectMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playCharacterMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playCharacterMusic()
{
    gpBXAudio->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playEventMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playEventMusic()
{
    gpBXAudio->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playOptionsMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playOptionsMusic()
{
    gpBXAudio->PlayOptionsTransition();
    gpBXAudio->playOptionsMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playDVDContentMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playDVDContentMusic()
{
    gpBXAudio->playDVDContentMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", fadeOutWithSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::fadeOutWithSound()
{
    sayLine(kFELine_None);
    gpBXAudio->fadeOutSong();
    gpBXAudio->PlaySongFadeSound();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playPanelCloseSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playPanelCloseSound()
{
    gpBXAudio->PlayPanelClose();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playPanelOpenSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::playPanelOpenSound()
{
    gpBXAudio->PlayPanelOpen();
}
#endif

INCLUDE_ASM("fe/fe3dsound", startJukebox__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::startJukebox()
{
    gpBXAudio->StartJukebox();
}
#endif

INCLUDE_ASM("fe/fe3dsound", playJukeboxSong__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::playJukeboxSong(int song)
{
    gpBXAudio->StopJukeboxSong();
    gpBXAudio->PlayJukeboxSong(song);
}
#endif

INCLUDE_ASM("fe/fe3dsound", stopJukeboxSong__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::stopJukeboxSong()
{
    gpBXAudio->StopJukeboxSong();
}
#endif

INCLUDE_ASM("fe/fe3dsound", isJukeboxSongDone__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::isJukeboxSongDone()
{
    return gpBXAudio->IsJukeboxSongDone();
}
#endif

INCLUDE_ASM("fe/fe3dsound", endJukebox__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::endJukebox()
{
    gpBXAudio->EndJukebox();
}
#endif

INCLUDE_ASM("fe/fe3dsound", pauseSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::pauseSound()
{
    gpBXAudio->PauseMusicAndSounds();
}
#endif

INCLUDE_ASM("fe/fe3dsound", resumeSound__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::resumeSound()
{
    gpBXAudio->ResumeMusicAndSounds();
}
#endif

INCLUDE_ASM("fe/fe3dsound", startMenuMusic__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::startMenuMusic()
{
    if (gGameData.getOptions()->Settings.AutoLoad) {
        gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(gGameData.getOptions()->Settings.SoundMode));
        gpBXAudio->SetCurrVolume(keVolumeControl_Master, gGameData.getOptions()->Settings.MasterVolume);
        gpBXAudio->SetCurrVolume(keVolumeControl_Music, gGameData.getOptions()->Settings.MusicVolume);
        gpBXAudio->SetCurrVolume(keVolumeControl_PA, gGameData.getOptions()->Settings.PAVolume);
        gpBXAudio->SetSpeechAmount(gGameData.getOptions()->Settings.SpeechAmount);
        gpBXAudio->SetCurrVolume(keVolumeControl_Character, gGameData.getOptions()->Settings.CharVolume);
        gpBXAudio->SetCurrVolume(keVolumeControl_SFX, gGameData.getOptions()->Settings.SFXVolume);
        gpBXAudio->SetArcadeSFX(gGameData.getOptions()->Settings.UseArcadeSFX);
    }
    gpBXAudio->StartMenuMusic();
}
#endif

INCLUDE_ASM("fe/fe3dsound", stopMusicAndSpeech__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::stopMusicAndSpeech()
{
    gpBXAudio->StopMusicAndSpeech();
}
#endif

INCLUDE_ASM("fe/fe3dsound", isNarratorDone__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::isNarratorDone()
{
    return gpBXAudio->isNarratorDone();
}
#endif

INCLUDE_ASM("fe/fe3dsound", getAudioMode__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::getAudioMode()
{
    return gpBXAudio->mAudioMode;
}
#endif

INCLUDE_ASM("fe/fe3dsound", setAudioMode__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::setAudioMode(int mode)
{
    if (gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(mode)) != keSOUNDMANAGER_SETMODE_RESTART) {
        return;
    }
    float masterVolume = gpBXAudio->GetCurrSetVolume(keVolumeControl_Master);
    float musicVolume = gpBXAudio->GetCurrSetVolume(keVolumeControl_Music);
    float announcerVolume = gpBXAudio->GetCurrSetVolume(keVolumeControl_PA);
    float characterVolume = gpBXAudio->GetCurrSetVolume(keVolumeControl_Character);
    float sfxVolume = gpBXAudio->GetCurrSetVolume(keVolumeControl_SFX);
    gpBXAudio->StopMusicAndSpeech();
    updateScene();
    gpBXAudio->FrontEndPurge();
    updateScene();
    SSXAUDIO_DeInit();
    updateScene();
    SSXAUDIO_Init(mode);
    updateScene();
    gpBXAudio->SetCurrVolume(keVolumeControl_Master, masterVolume);
    gpBXAudio->SetCurrVolume(keVolumeControl_Music, musicVolume);
    gpBXAudio->SetCurrVolume(keVolumeControl_PA, announcerVolume);
    gpBXAudio->SetCurrVolume(keVolumeControl_Character, characterVolume);
    gpBXAudio->SetCurrVolume(keVolumeControl_SFX, sfxVolume);
    gpBXAudio->FrontEndLoad(SoundSet);
    updateScene();
    gpBXAudio->StartMenuMusic();
    updateScene();
    gpBXAudio->MUSIC_Resume();
}
#endif

INCLUDE_ASM("fe/fe3dsound", getPreset__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::getPreset()
{
    return gpBXAudio->mPreset;
}
#endif

INCLUDE_ASM("fe/fe3dsound", setPreset__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::setPreset(int preset)
{
    gpBXAudio->SetPreset(preset);
}
#endif

INCLUDE_ASM("fe/fe3dsound", getMasterVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getMasterVolume()
{
    return gpBXAudio->GetCurrSetVolume(keVolumeControl_Master);
}
#endif

INCLUDE_ASM("fe/fe3dsound", setMasterVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setMasterVolume(float volume)
{
    gpBXAudio->SetCurrVolume(keVolumeControl_Master, volume);
}
#endif

INCLUDE_ASM("fe/fe3dsound", getMusicVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getMusicVolume()
{
    return gpBXAudio->GetCurrSetVolume(keVolumeControl_Music);
}
#endif

INCLUDE_ASM("fe/fe3dsound", setMusicVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setMusicVolume(float volume)
{
    gpBXAudio->SetCurrVolume(keVolumeControl_Music, volume);
}
#endif

INCLUDE_ASM("fe/fe3dsound", getAnnouncerVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getAnnouncerVolume()
{
    return gpBXAudio->GetCurrSetVolume(keVolumeControl_PA);
}
#endif

INCLUDE_ASM("fe/fe3dsound", setAnnouncerVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setAnnouncerVolume(float volume)
{
    gpBXAudio->SetCurrVolume(keVolumeControl_PA, volume);
}
#endif

INCLUDE_ASM("fe/fe3dsound", getSpeechAmount__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getSpeechAmount()
{
    return gpBXAudio->SpeechAmount;
}
#endif

INCLUDE_ASM("fe/fe3dsound", setSpeechAmount__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setSpeechAmount(float amount)
{
    gpBXAudio->SetSpeechAmount(amount);
}
#endif

INCLUDE_ASM("fe/fe3dsound", getCharSpeechVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getCharSpeechVolume()
{
    return gpBXAudio->GetCurrSetVolume(keVolumeControl_Character);
}
#endif

INCLUDE_ASM("fe/fe3dsound", setCharSpeechVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setCharSpeechVolume(float volume)
{
    gpBXAudio->SetCurrVolume(keVolumeControl_Character, volume);
}
#endif

INCLUDE_ASM("fe/fe3dsound", getSFXVolume__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::getSFXVolume()
{
    return gpBXAudio->GetCurrSetVolume(keVolumeControl_SFX);
}
#endif

INCLUDE_ASM("fe/fe3dsound", setSFXVolume__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::setSFXVolume(float volume)
{
    gpBXAudio->SetCurrVolume(keVolumeControl_SFX, volume);
}
#endif

INCLUDE_ASM("fe/fe3dsound", getArcadeSFX__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::getArcadeSFX()
{
    return gpBXAudio->GetArcadeSFX();
}
#endif

INCLUDE_ASM("fe/fe3dsound", setArcadeSFX__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::setArcadeSFX(int on)
{
    gpBXAudio->SetArcadeSFX(on);
}
#endif

INCLUDE_ASM("fe/fe3dsound", _GLOBAL_$I$__10cFE3DSoundi);

INCLUDE_RODATA("fe/fe3dsound", _vt$10cFE3DSound);

INCLUDE_ASM("fe/fe3dsound", __tf10cFE3DSound);

INCLUDE_ASM("fe/fe3dsound", _$_14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", __tf14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", func_002712A0);

INCLUDE_ASM("fe/fe3dsound", setArcadeSFX__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", getArcadeSFX__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setSFXVolume__14cFE3DSoundBasef);

INCLUDE_ASM("fe/fe3dsound", getSFXVolume__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setCharSpeechVolume__14cFE3DSoundBasef);

INCLUDE_ASM("fe/fe3dsound", getCharSpeechVolume__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setSpeechAmount__14cFE3DSoundBasef);

INCLUDE_ASM("fe/fe3dsound", getSpeechAmount__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setAnnouncerVolume__14cFE3DSoundBasef);

INCLUDE_ASM("fe/fe3dsound", getAnnouncerVolume__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setMusicVolume__14cFE3DSoundBasef);

INCLUDE_ASM("fe/fe3dsound", getMusicVolume__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setMasterVolume__14cFE3DSoundBasef);

INCLUDE_ASM("fe/fe3dsound", getMasterVolume__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setPreset__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", getPreset__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", setAudioMode__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", getAudioMode__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", isNarratorDone__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", stopMusicAndSpeech__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", startMenuMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", resumeSound__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", pauseSound__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", endJukebox__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", isJukeboxSongDone__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", stopJukeboxSong__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playJukeboxSong__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", startJukebox__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playPanelOpenSound__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playPanelCloseSound__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", fadeOutWithSound__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playDVDContentMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playOptionsMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playEventMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playCharacterMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playModeSelectMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playTitleMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", stopTransitionSound__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playDVDContentTransition__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", playVenueTransition__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", playCharacterTransition__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", playTitleTransition__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", playReturnToTitle__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", stopSpeech__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", enableScriptEvents__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", playSound__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", func_00271480__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", prevSong__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", nextSong__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", fadeOutMusic__14cFE3DSoundBase);

INCLUDE_ASM("fe/fe3dsound", sayVenueName__14cFE3DSoundBaseSc);

INCLUDE_ASM("fe/fe3dsound", playVenueChosen__14cFE3DSoundBasei);

INCLUDE_ASM("fe/fe3dsound", sayCharacterName__14cFE3DSoundBaseSc);

INCLUDE_ASM("fe/fe3dsound", sayLine__14cFE3DSoundBasei);

INCLUDE_RODATA("fe/fe3dsound", _vt$14cFE3DSoundBase);
