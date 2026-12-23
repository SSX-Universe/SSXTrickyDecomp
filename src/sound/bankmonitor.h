#ifndef SOUND_BANKMONITOR_H
#define SOUND_BANKMONITOR_H

#include "common.h"
#include "math/vector.h"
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

    // The setters are inline in SSX 3's PSP build, and retail has no copy of them.
    void SetType(eMonitorType type) { mMonitorType = type; }
    void SetHandle(int handle) { mHandle = handle; }
    void SetVolControl(float* control) { mVolControl = control; }
    void SetBaseVol(int vol) { mBaseVol = vol; }
    void SetPosition(const t4vect* position) { mPosition = position; }
    void SetCallback(tSndPlayCallback callback) { mCallback = callback; }
    void SetPtr(void* ptr) { mPtr = ptr; }
    void SetViewport(int viewport) { mViewport = viewport; }
    void SetVanish(float vanish) { mVanish = vanish; }
    void SetRadius(float radius) { mRadius = radius; }
    void SetVolMultiplier(float multiplier) { mVolMultiplier = multiplier; }
    void SetExternalVol(bool external) { mExternalVol = external; }
    void SetActive(bool active) { mActive = active; }
    // Keeps a copy of the position, for a sound that stays where it started.
    void SetStatic()
    {
        mConstPos = *mPosition;
        mPosition = &mConstPos;
    }
    void SetCloseOnEnd(bool closeOnEnd)
    {
        if (!mCloseStateLocked) {
            mCloseOnEnd = closeOnEnd;
        }
    }
    void SetBank(int Bank, int Patch);
    void SetLastDistance(cBankMonitor* Monitor);

    // The names are SSX 3's.
    /* 0x00 */ eMonitorType mMonitorType;
    /* 0x04 */ int mHandle;
    /* 0x08 */ bool mActive;
    /* 0x0C */ int mRestartBank;
    /* 0x10 */ int mRestartPatch;
    /* 0x14 */ char Unknown14[0x44];
    /* 0x58 */ bool mCloseStateLocked;
    /* 0x5C */ float mLastDist;
    /* 0x60 */ float* mVolControl;
    /* 0x64 */ int mBaseVol;
    /* 0x68 */ const t4vect* mPosition;
    /* 0x6C */ char Unknown6C[0x4];
    /* 0x70 */ t4vect mConstPos;
    /* 0x80 */ void* mPtr; // the user pointer the play options gave (OPTS_Ptr)
    /* 0x84 */ int mViewport;
    /* 0x88 */ float mVanish;
    /* 0x8C */ float mRadius;
    /* 0x90 */ float mVolMultiplier;
    /* 0x94 */ bool mExternalVol;
    /* 0x98 */ bool mCloseOnEnd;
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
    // Tracks a sound with the current play options (SSX 3's name); 0 if no instance is free, after stopping the sound.
    cBankMonitorInstance* BANKMONITOR_Create(int Handle, int Vol, eMonitorType Type);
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
