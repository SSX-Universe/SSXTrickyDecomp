#ifndef SOUND_BXAUDIO_H
#define SOUND_BXAUDIO_H

#include "common.h"
#include "sound/controller.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

// The game's audio front end (RTTI: cBXAudio : cController). SSX 3's counterpart is cSSXAudio (src/sound/ssxAudio.cpp,
// ssxSFX.cpp, ssxMusic.cpp, ssxSpeech.cpp): both sit on cController and drive the sound system for the game. Tricky's
// class is the earlier one and its layout differs from SSX 3's, so the members keep offset names until they are
// settled. Only what decompiled code uses is declared. Size 0x7DE0 as far as known.
class cBXAudio : public cController {
public:
    cBXAudio(int MaxBanks, int MaxStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet
    ~cBXAudio();
    // Slot 1 of cSoundSys, kept in the primary vtable: sets the mode, remembers it when it was applied.
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    virtual unsigned int SndRand();

    int func_0021E640();
    void func_0021E648(int value);
    void func_0021E670(int value);
    int func_0021E678();
    int func_0021E680();
    int func_0021E688();
    int func_0021E690();
    float func_0021E6B0();
    int func_0021E6B8();
    void func_00212270(int value);
    void func_00212278(int value);
    void func_00214E00();
    void func_0020F998(int value);
    void func_0021D020();
    void func_0021E520();
    void func_00215488();
    // Each plays one sound of bank 0 (or the bank given) on volume control 5 through slot 12.
    void func_00212348();
    void func_00212388();
    void func_002123C8();
    void func_002123F8();
    void func_00214DD0();
    void func_00215458();
    void func_00216930();
    void func_0021C930();
    void func_0021C868();
    void func_0021C8A8();
    void func_0021C8E8();
    void func_00212300();
    void func_0021A468();
    void func_0020F500();
    void func_00212378();
    // The loading screen's bank (bank 13) and its sounds.
    void func_00214878();
    int func_002148C8();
    void func_00214910(int flag);
    void func_00214D10(int flag);
    void func_00214D78();
    void func_00214E08();
    void func_00215288();
    void func_00210A38();
    void func_00210B50();
    void func_0021BC68();
    void func_0021BC88();
    void func_0021BCA8(int value);
    void func_0021C4D0();
    void func_0021D078();
    int func_0021D028();
    void func_0021D0B0(int value);
    void func_0021E650(int value);
    void func_0021E660();
    int func_0021C5F0(int a, int b, int c);
    void func_0021C960();
    void func_00212680();
    void func_00212960();
    // Called from the AI and the lessons with the sound system object.
    void func_00235B70();
    void func_002356A0();
    void func_002355C8();
    void func_002356F0(int value);
    void func_00231398(int value);
    // Called by the in-game overlays with the sound system object.
    void func_002138F0();
    void func_00213B38();
    void func_00213D60();
    void func_00213F88();
    void func_002141D0();
    void func_00228D10(int value);

    /* 0x382C */ char Unknown382C[0x4];
    /* 0x3830 */ int Unknown3830;
    /* 0x3834 */ int Unknown3834;
    /* 0x3838 */ int Unknown3838;
    /* 0x383C */ float Unknown383C;
    /* 0x3840 */ int Unknown3840;
    /* 0x3844 */ int Unknown3844;
    /* 0x3848 */ char Unknown3848[0x6AE0 - 0x3848];
    /* 0x6AE0 */ int Unknown6AE0[200];
    /* 0x6E00 */ int Unknown6E00;
    /* 0x6E04 */ int Unknown6E04;
    /* 0x6E08 */ char Unknown6E08[0x6E34 - 0x6E08];
    /* 0x6E34 */ int Unknown6E34;
    /* 0x6E38 */ char Unknown6E38[0x6E40 - 0x6E38];
    /* 0x6E40 */ int Unknown6E40;
    /* 0x6E44 */ char Unknown6E44[0x6E4C - 0x6E44];
    /* 0x6E4C */ int Unknown6E4C;
    /* 0x6E50 */ int Unknown6E50;
    /* 0x6E54 */ int Unknown6E54;
    /* 0x6E58 */ char Unknown6E58[0x7420 - 0x6E58];
    /* 0x7420 */ int Unknown7420;
    /* 0x7424 */ int Unknown7424;
    /* 0x7428 */ int Unknown7428;
    /* 0x742C */ char Unknown742C[0x7434 - 0x742C];
    /* 0x7434 */ int Unknown7434;
    /* 0x7438 */ char Unknown7438[0x7448 - 0x7438];
    /* 0x7448 */ int Unknown7448;
    /* 0x744C */ int Unknown744C;
    /* 0x7450 */ int Unknown7450;
    /* 0x7454 */ int Unknown7454;
};

#endif /* SOUND_BXAUDIO_H */
