#include "common.h"

#ifdef SKIP_ASM
#include "gamedelete.h"
#include "fe/fe3dsound.h"
#include "sound/bxaudio.h"
#include "fe/fe3dscene.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "render/ps2graphicsman.h"
// These two add the static initialiser retail has.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

static inline void updateScene()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    cAppMan::TheAppMan->Unknown734->Scene.update();
    while (!graphics->IsRenderReady()) {
    }
    cAppMan::TheAppMan->Unknown734->unknownSlot6();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", __10cFE3DSoundi);
#ifdef SKIP_ASM
cFE3DSound::cFE3DSound(int value)
    : Unknown04(value)
{
    gpBXAudio->func_0020F160(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", _$_10cFE3DSound);
#ifdef SKIP_ASM
cFE3DSound::~cFE3DSound()
{
    gpBXAudio->func_0020F578();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002714B8__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_002714B8(int value)
{
    if (!cAppMan::TheAppMan->Unknown734 || !cAppMan::TheAppMan->Unknown734->func_00265AF8()) {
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
        func_002714B8(21);
        break;
    case 1:
        func_002714B8(19);
        break;
    case 2:
        func_002714B8(20);
        break;
    case 3:
        func_002714B8(17);
        break;
    case 4:
        func_002714B8(18);
        break;
    case 5:
        func_002714B8(25);
        break;
    case 6:
        func_002714B8(22);
        break;
    case 7:
        func_002714B8(24);
        break;
    case 8:
        func_002714B8(26);
        break;
    case 9:
        func_002714B8(27);
        break;
    case 10:
        func_002714B8(28);
        break;
    case 11:
        func_002714B8(23);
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
        func_002714B8(48);
        break;
    case 1:
        func_002714B8(49);
        break;
    case 2:
        func_002714B8(50);
        break;
    case 3:
        func_002714B8(51);
        break;
    case 4:
        func_002714B8(52);
        break;
    case 5:
        func_002714B8(54);
        break;
    case 6:
        func_002714B8(57);
        break;
    case 7:
        func_002714B8(56);
        break;
    case 8:
        func_002714B8(53);
        break;
    case 11:
        func_002714B8(55);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271498__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271498()
{
    gpBXAudio->func_0020F500();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271490__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271490()
{
    gpBXAudio->MUSIC_NextSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271488__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271488()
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

INCLUDE_ASM("_Unknown/tu_00270328", func_00271478__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271478(int value)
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

INCLUDE_ASM("_Unknown/tu_00270328", func_00271470__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271470(int value)
{
    gpBXAudio->Unknown7DD0 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271468__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271468()
{
    gpBXAudio->StopAISpeech();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271460__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271460(int value)
{
    func_002714B8(-1);
    if (!value) {
        gpBXAudio->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271458__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271458(int value)
{
    func_002714B8(-1);
    if (value) {
        gpBXAudio->func_0021C808();
    } else {
        func_00271468();
        gpBXAudio->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271450__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271450(int value)
{
    func_002714B8(-1);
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
    func_002714B8(-1);
    if (value) {
        gpBXAudio->func_0021C8A8();
        func_00271468();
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
    func_002714B8(-1);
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

INCLUDE_ASM("_Unknown/tu_00270328", func_002713E8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713E8()
{
    gpBXAudio->StartJukebox();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713E0__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_002713E0(int value)
{
    gpBXAudio->StopJukeboxSong();
    gpBXAudio->PlayJukeboxSong(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713D8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713D8()
{
    gpBXAudio->StopJukeboxSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713D0__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_002713D0()
{
    return gpBXAudio->IsJukeboxSongDone();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713C8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713C8()
{
    gpBXAudio->EndJukebox();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713C0__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713C0()
{
    gpBXAudio->func_0021E4F0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713B8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713B8()
{
    gpBXAudio->func_0021E520();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713B0__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713B0()
{
    if (D_0032B390.getOptions()->Unknown169C != 0) {
        gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(D_0032B390.getOptions()->Unknown1668));
        gpBXAudio->SetCurrVolume(0, D_0032B390.getOptions()->Unknown1650);
        gpBXAudio->SetCurrVolume(1, D_0032B390.getOptions()->Unknown1654);
        gpBXAudio->SetCurrVolume(2, D_0032B390.getOptions()->Unknown1658);
        gpBXAudio->func_00212210(D_0032B390.getOptions()->Unknown165C);
        gpBXAudio->SetCurrVolume(3, D_0032B390.getOptions()->Unknown1660);
        gpBXAudio->SetCurrVolume(4, D_0032B390.getOptions()->Unknown1664);
        gpBXAudio->func_00212270(D_0032B390.getOptions()->Unknown166C);
    }
    gpBXAudio->StartMenuMusic();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713A8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713A8()
{
    gpBXAudio->StopMusicAndSpeech();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713A0__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_002713A0()
{
    return gpBXAudio->func_0020F510();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271398__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_00271398()
{
    return gpBXAudio->Unknown3838;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271390__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271390(int mode)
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
    gpBXAudio->func_0020F578();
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
    gpBXAudio->func_0020F160(Unknown04);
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

INCLUDE_ASM("_Unknown/tu_00270328", func_00271370__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271370()
{
    return gpBXAudio->GetCurrSetVolume(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271368__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271368(float value)
{
    gpBXAudio->SetCurrVolume(0, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271358__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271358()
{
    return gpBXAudio->GetCurrSetVolume(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271350__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271350(float value)
{
    gpBXAudio->SetCurrVolume(1, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271340__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271340()
{
    return gpBXAudio->GetCurrSetVolume(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271338__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271338(float value)
{
    gpBXAudio->SetCurrVolume(2, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271328__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271328()
{
    return gpBXAudio->Unknown383C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271320__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271320(float value)
{
    gpBXAudio->func_00212210(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271310__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271310()
{
    return gpBXAudio->GetCurrSetVolume(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271308__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271308(float value)
{
    gpBXAudio->SetCurrVolume(3, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712F8__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_002712F8()
{
    return gpBXAudio->GetCurrSetVolume(4);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712F0__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_002712F0(float value)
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

INCLUDE_ASM("_Unknown/tu_00270328", func_002712F0__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", func_002712F8__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271308__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271310__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271320__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271328__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271338__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271340__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271350__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271358__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271368__14cFE3DSoundBasef);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271370__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", setPreset__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", getPreset__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271390__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271398__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713A0__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713A8__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713B0__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713B8__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713C0__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713C8__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713D0__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713D8__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713E0__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_002713E8__14cFE3DSoundBase);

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

INCLUDE_ASM("_Unknown/tu_00270328", func_00271468__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271470__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271478__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271480__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271488__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271490__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_00271498__14cFE3DSoundBase);

INCLUDE_ASM("_Unknown/tu_00270328", func_002714A0__14cFE3DSoundBaseSc);

INCLUDE_ASM("_Unknown/tu_00270328", func_002714A8__14cFE3DSoundBasei);

INCLUDE_ASM("_Unknown/tu_00270328", func_002714B0__14cFE3DSoundBaseSc);

INCLUDE_ASM("_Unknown/tu_00270328", func_002714B8__14cFE3DSoundBasei);

INCLUDE_RODATA("_Unknown/tu_00270328", _vt$14cFE3DSoundBase);
