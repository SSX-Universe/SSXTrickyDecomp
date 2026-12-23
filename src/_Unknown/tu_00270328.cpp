#include "common.h"

#ifdef SKIP_ASM
#include "fe/fe3dsound.h"
#include "sound/bxaudio.h"
#include "fe/fe3dscene.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "render/ps2graphicsman.h"
// These two add the static initialiser retail has.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

extern cBXAudio* D_00343050;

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
    D_00343050->func_0020F160(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", _$_10cFE3DSound);
#ifdef SKIP_ASM
cFE3DSound::~cFE3DSound()
{
    D_00343050->func_0020F578();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002714B8__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_002714B8(int value)
{
    if (!cAppMan::TheAppMan->Unknown734 || !cAppMan::TheAppMan->Unknown734->func_00265AF8()) {
        D_00343050->SayFrontEndLine(value);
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
    D_00343050->func_0020F500();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271490__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271490()
{
    D_00343050->MUSIC_NextSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271488__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271488()
{
    D_00343050->MUSIC_PrevSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271480__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271480()
{
    D_00343050->func_002191B8();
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
        D_00343050->func_00212428();
        break;
    case 1:
        D_00343050->func_00212300();
        break;
    case 2:
        D_00343050->func_00212348();
        break;
    case 3:
        D_00343050->func_00212388();
        break;
    case 4:
        D_00343050->func_00212680();
        break;
    case 5:
        D_00343050->func_00212300();
        break;
    case 6:
        D_00343050->func_00212348();
        break;
    case 7:
        D_00343050->func_00212388();
        break;
    case 8:
        D_00343050->func_00212680();
        break;
    case 9:
        D_00343050->func_00212300();
        break;
    case 10:
        D_00343050->func_00212348();
        break;
    case 11:
        D_00343050->func_00212388();
        break;
    case 12:
        D_00343050->func_002123C8();
        break;
    case 13:
        D_00343050->func_002123F8();
        break;
    case 15:
        D_00343050->func_00212300();
        break;
    case 17:
        D_00343050->func_002129F8(-1);
        break;
    case 18:
        D_00343050->func_002129F8(0);
        break;
    case 19:
        D_00343050->func_002129F8(2);
        break;
    case 20:
        D_00343050->func_00212680();
        break;
    case 21:
        D_00343050->func_002129F8(3);
        break;
    case 22:
        D_00343050->func_002129F8(4);
        break;
    case 23:
        D_00343050->func_00212680();
        break;
    case 24:
        D_00343050->func_002129F8(1);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271470__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271470(int value)
{
    D_00343050->Unknown7DD0 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271468__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271468()
{
    D_00343050->StopAISpeech();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271460__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271460(int value)
{
    func_002714B8(-1);
    if (!value) {
        D_00343050->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271458__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271458(int value)
{
    func_002714B8(-1);
    if (value) {
        D_00343050->func_0021C808();
    } else {
        func_00271468();
        D_00343050->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271450__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271450(int value)
{
    func_002714B8(-1);
    if (value) {
        D_00343050->func_0021C868();
    } else {
        D_00343050->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271448__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271448(int value)
{
    func_002714B8(-1);
    if (value) {
        D_00343050->func_0021C8A8();
        func_00271468();
    } else {
        D_00343050->func_0021C928();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271440__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271440()
{
    D_00343050->func_0021C8E8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271438__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271438()
{
    D_00343050->func_0021C9A8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271430__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271430()
{
    D_00343050->MUSIC_Resume();
    D_00343050->func_00225A90();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271428__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271428()
{
    D_00343050->func_00225AC8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271420__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271420()
{
    D_00343050->func_00225B10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271418__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271418()
{
    D_00343050->func_00225B58();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271410__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271410()
{
    D_00343050->func_0021C960();
    D_00343050->func_00225BA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271408__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271408()
{
    D_00343050->func_00225BE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271400__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_00271400()
{
    func_002714B8(-1);
    D_00343050->fadeOutSong();
    D_00343050->func_0021C930();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713F8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713F8()
{
    D_00343050->func_002128D8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713F0__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713F0()
{
    D_00343050->func_00212960();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713E8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713E8()
{
    D_00343050->StartJukebox();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713E0__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_002713E0(int value)
{
    D_00343050->StopJukeboxSong();
    D_00343050->PlayJukeboxSong(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713D8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713D8()
{
    D_00343050->StopJukeboxSong();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713D0__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_002713D0()
{
    return D_00343050->IsJukeboxSongDone();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713C8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713C8()
{
    D_00343050->EndJukebox();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713C0__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713C0()
{
    D_00343050->func_0021E4F0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713B8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713B8()
{
    D_00343050->func_0021E520();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713B0__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713B0()
{
    if (D_0032B390.getOptions()->Unknown169C != 0) {
        D_00343050->SetMode(static_cast<eSOUNDDEF_MODE>(D_0032B390.getOptions()->Unknown1668));
        D_00343050->SetCurrVolume(0, D_0032B390.getOptions()->Unknown1650);
        D_00343050->SetCurrVolume(1, D_0032B390.getOptions()->Unknown1654);
        D_00343050->SetCurrVolume(2, D_0032B390.getOptions()->Unknown1658);
        D_00343050->func_00212210(D_0032B390.getOptions()->Unknown165C);
        D_00343050->SetCurrVolume(3, D_0032B390.getOptions()->Unknown1660);
        D_00343050->SetCurrVolume(4, D_0032B390.getOptions()->Unknown1664);
        D_00343050->func_00212270(D_0032B390.getOptions()->Unknown166C);
    }
    D_00343050->StartMenuMusic();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713A8__10cFE3DSound);
#ifdef SKIP_ASM
void cFE3DSound::func_002713A8()
{
    D_00343050->StopMusicAndSpeech();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002713A0__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_002713A0()
{
    return D_00343050->func_0020F510();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271398__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_00271398()
{
    return D_00343050->Unknown3838;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271390__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_00271390(int mode)
{
    if (D_00343050->SetMode(static_cast<eSOUNDDEF_MODE>(mode)) != keSOUNDMANAGER_SETMODE_RESTART) {
        return;
    }
    float volume0 = D_00343050->GetCurrSetVolume(0);
    float volume1 = D_00343050->GetCurrSetVolume(1);
    float volume2 = D_00343050->GetCurrSetVolume(2);
    float volume3 = D_00343050->GetCurrSetVolume(3);
    float volume4 = D_00343050->GetCurrSetVolume(4);
    D_00343050->StopMusicAndSpeech();
    updateScene();
    D_00343050->func_0020F578();
    updateScene();
    SSXAUDIO_DeInit();
    updateScene();
    SSXAUDIO_Init(mode);
    updateScene();
    D_00343050->SetCurrVolume(0, volume0);
    D_00343050->SetCurrVolume(1, volume1);
    D_00343050->SetCurrVolume(2, volume2);
    D_00343050->SetCurrVolume(3, volume3);
    D_00343050->SetCurrVolume(4, volume4);
    D_00343050->func_0020F160(Unknown04);
    updateScene();
    D_00343050->StartMenuMusic();
    updateScene();
    D_00343050->MUSIC_Resume();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", getPreset__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::getPreset()
{
    return D_00343050->mPreset;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", setPreset__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::setPreset(int value)
{
    D_00343050->SetPreset(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271370__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271370()
{
    return D_00343050->GetCurrSetVolume(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271368__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271368(float value)
{
    D_00343050->SetCurrVolume(0, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271358__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271358()
{
    return D_00343050->GetCurrSetVolume(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271350__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271350(float value)
{
    D_00343050->SetCurrVolume(1, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271340__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271340()
{
    return D_00343050->GetCurrSetVolume(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271338__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271338(float value)
{
    D_00343050->SetCurrVolume(2, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271328__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271328()
{
    return D_00343050->Unknown383C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271320__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271320(float value)
{
    D_00343050->func_00212210(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271310__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_00271310()
{
    return D_00343050->GetCurrSetVolume(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_00271308__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_00271308(float value)
{
    D_00343050->SetCurrVolume(3, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712F8__10cFE3DSound);
#ifdef SKIP_ASM
float cFE3DSound::func_002712F8()
{
    return D_00343050->GetCurrSetVolume(4);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712F0__10cFE3DSoundf);
#ifdef SKIP_ASM
void cFE3DSound::func_002712F0(float value)
{
    D_00343050->SetCurrVolume(4, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712E8__10cFE3DSound);
#ifdef SKIP_ASM
int cFE3DSound::func_002712E8()
{
    return D_00343050->func_0021E688();
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", func_002712E0__10cFE3DSoundi);
#ifdef SKIP_ASM
void cFE3DSound::func_002712E0(int value)
{
    D_00343050->func_00212270(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00270328", _GLOBAL_$I$__10cFE3DSoundi);

INCLUDE_RODATA("_Unknown/tu_00270328", _vt$10cFE3DSound);

INCLUDE_ASM("_Unknown/tu_00270328", __tf10cFE3DSound);
