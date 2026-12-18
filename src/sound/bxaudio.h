#ifndef SOUND_BXAUDIO_H
#define SOUND_BXAUDIO_H

#include "common.h"
#include "sound/controller.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "math/vector.h"

class cBoarder;

// One volume control's levels. Tricky's layout, not SSX 3's (tSoundVolume has no ducked level here). Size 0xC.
struct tSoundVolume {
    /* 0x0 */ float setVolume;
    /* 0x4 */ float curVolume;
    /* 0x8 */ float appliedVolume;
};

// The game's audio front end (RTTI: cBXAudio : cController). SSX 3's counterpart is cSSXAudio (src/sound/ssxAudio.cpp,
// ssxSFX.cpp, ssxMusic.cpp, ssxSpeech.cpp): both sit on cController and drive the sound system for the game. Tricky's
// class is the earlier one and its layout differs from SSX 3's, so the members keep offset names until they are
// settled. Only what decompiled code uses is declared. Size 0x7DE0 as far as known.
class cBXAudio : public cController {
public:
    cBXAudio(int MaxBanks, int MaxStreams, eSOUNDDEF_MODE audioMode); // 0x0020DB18, not decompiled yet
    ~cBXAudio();
    // Slot 1 of cSoundSys, kept in the primary vtable: sets the mode, remembers it when it was applied.
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    virtual unsigned int SndRand();

    // Volume controls (SSX 3's names); Tricky has seven controls and no character channels.
    float GetCurrSetVolume(int control);
    float* GetCurrAppliedVolumePtr(int control);
    float* GetCurrSetVolumePtr(int control);
    void IncCurrVolume(int control);
    void DecCurrVolume(int control);
    void SetCurrVolume(int control, float volume);
    int ReplayMode(); // whether a replay is playing back
    int GetNumViews(); // one outside the game
    t4vect* GetCameraPos(int viewport);
    // Which view's camera is within Dist (in metres) of Pos, or -1.
    int CameraInRange(const t4Vector& Pos, float Dist);
    // Whether some view's camera is within Dist (in metres) of Pos with Pos below it.
    int InCameraView(const t4Vector& Pos, float Dist);
    // The view whose camera is nearer to Pos (not decompiled: needs the vector subtraction).
    int GetClosestCamera(t4vect* Pos);
    int GetClosestCamera(const cBoarder* rider);
    // Starts easing the duck level to finalLevel over time seconds (SSX 3 also applies it at once when time is 0).
    void DuckVolume(unsigned int duck, float finalLevel, float time);
    // Sounds a rider causes (the rider is the one the sound is for).
    void func_002336B8(cBoarder* rider, cBoarder* opponent);
    void func_00233E10(cBoarder* rider);
    // Each picks one of three sounds by how big the value is (the first by 3 and 5, the second by 5 and 10).
    void func_00219D70(float value);
    void func_00219FC0(float value);
    // Monitor callbacks (SSX 3's names, in the order StopAllRiderSounds passes them).
    void HandleChatter(cBankMonitorInstance* Inst, float Time);
    void HandleGlide(cBankMonitorInstance* Inst, float Time);
    void HandleAIGlide(cBankMonitorInstance* Inst, float Time);
    void HandleCarve(cBankMonitorInstance* Inst, float Time);
    void HandleWipeoutSlide(cBankMonitorInstance* Inst, float Time);
    int TurboUseCheck(cMonitorInstance* Inst);
    void PauseAudio();
    void ResumeAudio();
    void EndWind();
    void HandleWind(cBankMonitorInstance* Inst, float Time); // empty on the PS2
    int Surface(cBoarder* rider);
    void BeginRiderSound(cBoarder* rider);
    void BeginChatter(cBoarder* rider);
    void BeginGlide(cBoarder* rider, int snow);
    void BeginCarve(cBoarder* rider, int snow);
    void WipeoutSlideEnd(cBoarder* rider);
    // Take the rider the sound system object was called for.
    void func_00218318(cBoarder* rider);
    void func_00218B68(cBoarder* rider);
    void func_0021C6C0();
    void func_0021CE78(const char* path);
    void func_0021CFA0(int index);
    void func_00218E28(cBoarder* rider);
    void func_0021A498(char* names);
    int func_0021A640(char* name);
    void func_0021CF38();
    void func_0021C9A8();
    void func_0021E4F0();
    void func_00211B18();
    void func_002151C8();
    void func_0021D5C8();
    void func_0021C808();
    void func_00212210(float value);
    void func_002122C8();
    void func_002122E0();
    int func_0020F510();
    int func_0021E640();
    void func_0021E648(int value);
    void SetRailSurface(int value);
    int GetAudioUpdateState();
    int GetAudioMode();
    int func_0021E688();
    int func_0021E690();
    float func_0021E6B0();
    int func_0021E6B8();
    void func_00212270(int value);
    void func_00212278(int value);
    void func_00214E00();
    void SetAudioUpdateState(int value);
    void func_0021D020();
    void func_0021E520();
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
    void BeginAllRiderSound();
    void StopAllRiderSounds();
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
    /* 0x3848 */ tSoundVolume mSoundVolume[7];
    /* 0x389C */ char Unknown389C[0x4];
    /* 0x38A0 */ float mWindVolume; // zeroed by EndWind
    /* 0x38A4 */ int mWindPlaying;
    /* 0x38A8 */ float mDuckLevel[7];
    /* 0x38C4 */ int mDucking; // SSX 3's names
    /* 0x38C8 */ unsigned int mCurDuck;
    /* 0x38CC */ float mDuckStep;
    /* 0x38D0 */ float mDuckFinalValue;
    /* 0x38D4 */ float mDuckCurValue;
    /* 0x38D8 */ void* Unknown38D8; // freed by func_002151C8
    /* 0x38DC */ int Unknown38DC; // how many names Unknown38E0 holds
    /* 0x38E0 */ char Unknown38E0[200][0x40];
    /* 0x6AE0 */ int Unknown6AE0[200];
    /* 0x6E00 */ int Unknown6E00;
    /* 0x6E04 */ int Unknown6E04;
    /* 0x6E08 */ char Unknown6E08[0x6E0C - 0x6E08];
    /* 0x6E0C */ int Unknown6E0C[10]; // a handle per rider (-1 for none)
    /* 0x6E34 */ int Unknown6E34;
    /* 0x6E38 */ int Unknown6E38;
    /* 0x6E3C */ int Unknown6E3C;
    /* 0x6E40 */ int Unknown6E40;
    /* 0x6E44 */ char Unknown6E44[0x6E48 - 0x6E44];
    /* 0x6E48 */ int Unknown6E48;
    /* 0x6E4C */ int Unknown6E4C;
    /* 0x6E50 */ int Unknown6E50;
    /* 0x6E54 */ int Unknown6E54;
    /* 0x6E58 */ char Unknown6E58[0x6E64 - 0x6E58];
    /* 0x6E64 */ int Unknown6E64;
    /* 0x6E68 */ char Unknown6E68[0x6E7C - 0x6E68];
    /* 0x6E7C */ int Unknown6E7C;
    /* 0x6E80 */ int Unknown6E80;
    /* 0x6E84 */ char Unknown6E84[0x4];
    /* 0x6E88 */ int Unknown6E88;
    /* 0x6E8C */ int Unknown6E8C;
    /* 0x6E90 */ int Unknown6E90;
    /* 0x6E94 */ char Unknown6E94[0x4];
    /* 0x6E98 */ int Unknown6E98; // how many names Unknown6E9C holds
    /* 0x6E9C */ char Unknown6E9C[22][0x40];
    /* 0x741C */ char Unknown741C[0x4];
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
    /* 0x7458 */ char Unknown7458[0x7DCC - 0x7458];
    /* 0x7DCC */ int Unknown7DCC;
    /* 0x7DD0 */ int Unknown7DD0;
    /* 0x7DD4 */ char Unknown7DD4[0x7DE0 - 0x7DD4];
};

// Creates the audio system object (D_00343050) in a speaker mode, if it doesn't exist (SSX 3's name).
void SSXAUDIO_Init(int mode);
// Deletes the audio system object (SSX 3's name).
void SSXAUDIO_DeInit();

#endif /* SOUND_BXAUDIO_H */
