#ifndef SOUND_BANKMONITOR_H
#define SOUND_BANKMONITOR_H

#include "common.h"
#include "sound/monitor.h"

class cController;
class cBankMonitorInstance;
class cBankMonitor;

// What a monitored instance plays (the SSX 3 decomp's names).
enum eMonitorType {
    MONITOR_NONE = 0,
    MONITOR_BANK = 1,
    MONITOR_MIDI = 2,
    MONITOR_STREAM = 3,
};

// One sound a bank monitor is tracking. Size 0xB0. Only what decompiled code uses is declared.
class cBankMonitorInstance {
public:
    cBankMonitorInstance();
    ~cBankMonitorInstance();
    void Reset();
    int IsFree();
    void Pause();
    void Resume();
    void SetStream(int bank, const char* name, int unknown);
    void SetMIDI(char* data, int bank);
    void PitchUpdate(int Pitch);
    void Fade(float Duration, int Level, bool ResetMonitor);
    void func_0021E7E0(int bend); // pitch-bends the sound in mHandle inside a critical section (unnamed)
    // Whether callback is the one this instance calls.
    // Runs the instance's callback, then repositions the sound (the controller is the bank monitor).
    void Update(cController* Monitor, float Time);
    void Update3D(cBankMonitor* Monitor, float Time);
    void UpdateVol(int Vol) { mBaseVol = Vol; }
    int Calls(tSndPlayCallback Callback) { return Callback == mCallback; }

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int mHandle;
    /* 0x08 */ char Unknown08[0x5C];
    /* 0x64 */ int mBaseVol; // SSX 3's name
    /* 0x68 */ char Unknown68[0x18];
    /* 0x80 */ void* mPtr; // the user pointer the play options gave (OPTS_Ptr)
    /* 0x84 */ char Unknown84[0x18];
    /* 0x9C */ tSndPlayCallback mCallback;
    /* 0xA4 */ char UnknownA4[0xC];
};

// Monitors the sounds played from banks. Only the members used by decompiled code are declared.
class cBankMonitor : public cMonitor {
public:
    cBankMonitor(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cBankMonitor();

    // Vtable slots 5 and 6 (slot 4 is cMonitor::MONITOR_Update).
    virtual void BANKMONITOR_DestroyAll();
    virtual void BANKMONITOR_DestroyAll(tSndPlayCallback Callback); // destroys the instances that call callback
    virtual void BANKMONITOR_Update(float Time) = 0; // slot 7, overridden by cController (SSX 3's name)
    // Slot 8, overridden by cBXAudio (SSX 3's name): sets the options' azimuth and elevation, returns the distance squared.
    virtual float Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts) = 0;

    int FindFreeInstance(int SkipCount);
    cBankMonitorInstance* BANKMONITOR_Create(int handle, int vol, eMonitorType type);
    void BANKMONITOR_Pause();
    void BANKMONITOR_Resume();
    void BANKMONITOR_Destroy(int Index);
    void BANKMONITOR_FadeOut(int handle, float fadeTime, eMonitorType type);
    cBankMonitorInstance* BANKMONITOR_GetHandle(int Handle, eMonitorType type);
    void BANKMONITOR_StopHandle(int Handle, float FadeTime, eMonitorType type);
    void BANKMONITOR_CameraChange(); // clears the instances' last distances

    /* 0x8D0 */ volatile int mReEntry;
    /* 0x8D4 */ int mDopplerEnable;
    /* 0x8D8 */ int mPositionalEnable;
    /* 0x8DC */ int mPaused;
    /* 0x8E0 */ cBankMonitorInstance* mBankMonitorInstance;
};

#endif /* SOUND_BANKMONITOR_H */
