#ifndef SOUND_BANKMONITOR_H
#define SOUND_BANKMONITOR_H

#include "common.h"
#include "math/vector.h"
#include "snd_internal.h"
#include "sound/monitor.h"

class cController;
class cBankMonitorInstance;
class cBankMonitor;
class cStreamInstance;

// What a monitored instance plays (the SSX 3 decomp's names).
enum eMonitorType {
    MONITOR_NONE = 0,
    MONITOR_BANK = 1,
    MONITOR_MIDI = 2,
    MONITOR_STREAM = 3,
};

// One sound a bank monitor is tracking. Size 0xB0. The names are SSX 3's.
class cBankMonitorInstance {
public:
    cBankMonitorInstance();
    ~cBankMonitorInstance();
    void Reset();
    bool DonePlaying(); // whether the sound is over, asked of the library that plays this kind of sound
    bool IsFree();
    float DistSq(const t4vect& a, const t4vect& b);
    int Dist2Vol(int Vol, float Dist, float Vanish);
    float Doppler(float Delta, float Time);
    void PosUpdate(int Azimuth, int Elevation);
    void VolUpdate(int Vol);
    void StopSound();
    void RestartSound(cBankMonitor* Monitor);
    bool CheckActive(cBankMonitor* Monitor, float Dist);
    void InvalidateDoppler() { mLastDist = -1.0f; }
    void Pause();
    void Resume();
    void SetStream(cStreamInstance* stream, const char* name, int offset);
    void SetMIDI(char* data, int bank);
    void PitchUpdate(int Pitch);
    void Fade(float Duration, int Level, bool ResetMonitor);
    // Descriptive name: Sets the pitch bend of the sound.
    void SetPitchBend(int bend) // pitch-bends the sound in mHandle inside a critical section (unnamed)
    {
        SNDSYS_entercritical();
        SNDpitchbend(mHandle, bend);
        SNDSYS_leavecritical();
    }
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

    /* 0x00 */ eMonitorType mMonitorType;
    /* 0x04 */ int mHandle;
    /* 0x08 */ bool mActive;
    // What to start again, by the kind of sound.
    union {
        /* 0x0C */ int mRestartBank;
        /* 0x0C */ char* mRestartData; // a MIDI file, by SetMIDI
        /* 0x0C */ cStreamInstance* mStream;
    };
    union {
        /* 0x10 */ int mRestartPatch;
        /* 0x10 */ char mRestartName[0x40]; // a stream's file name, by SetStream
    };
    /* 0x50 */ int mRestartOffset; // descriptive name; the offset the stream was queued with, by SetStream
    /* 0x54 */ int mFading;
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
    /* 0xA4 */ int mLastPitch;
    /* 0xA8 */ int mLastVolume;
    /* 0xAC */ int mLastAzimuth;
};

// Monitors the sounds played from banks. Only the members used by decompiled code are declared.
class cBankMonitor : public cMonitor {
public:
    cBankMonitor(eSOUNDDEF_MODE audioMode);
    ~cBankMonitor();

    // Vtable slots 5 and 6 (slot 4 is cMonitor::MONITOR_Update).
    virtual void BANKMONITOR_DestroyAll();
    virtual void BANKMONITOR_DestroyAll(tSndPlayCallback Callback); // destroys the instances that call callback
    virtual void BANKMONITOR_Update(float Time) = 0; // slot 7, overridden by cController (SSX 3's name)
    // Slot 8, overridden by cBXAudio (SSX 3's name): sets the options' azimuth and elevation, returns the distance
    // squared.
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
    int BANKMONITOR_Active(); // how many instances are sounding
    int BANKMONITOR_Used();   // how many instances are not free
    void BANKMONITOR_CameraChange(); // clears the instances' last distances
    // Inline in SSX 3's header; retail has these copies in the reverse of its order.
    bool BANKMONITOR_PositionalEnabled();
    bool BANKMONITOR_DopplerEnabled();
    void BANKMONITOR_SetPositional(bool Enable);
    void BANKMONITOR_SetDoppler(bool Enable);
    int BANKMONITOR_Paused();
    cBankMonitorInstance* BANKMONITOR_GetInstance(int Index);

    /* 0x8D0 */ volatile int mReEntry;
    /* 0x8D4 */ bool mDopplerEnable;
    /* 0x8D8 */ bool mPositionalEnable;
    /* 0x8DC */ int mPaused;
    /* 0x8E0 */ cBankMonitorInstance* mBankMonitorInstance;
};

#endif /* SOUND_BANKMONITOR_H */
