#ifndef SOUND_SNDPLAYOPTS_H
#define SOUND_SNDPLAYOPTS_H

// The inline functions have out-of-line copies in sound/sndplayopts (#pragma implementation in the .cpp), in the reverse
// of the declaration order.
#pragma interface

#include "common.h"
#include "snd.h"
#include "sound/soundsys.h"

class cController;
class cBankMonitorInstance;
// Called for each monitored sound bank instance (the SSX 3 decomp's type).
typedef void (cController::*tSndPlayCallback)(cBankMonitorInstance*, float);

// The delay effect's settings, one per level (SSX 3's cDelayOpts). Size 0x10.
struct cDelayOpts {
    /* 0x0 */ int mTime;
    /* 0x4 */ int mCount;
    /* 0x8 */ int mFeedback;
    /* 0xC */ int mLevel;
};

// A stack of play options. Tricky's sound classes derive from each other in a plain chain (cSoundSys, which
// introduces the virtuals, sits at 0x0 and its vtable pointer at 0x4), so the members start at 0x8. The
// members are those of SSX 3's cSndPlayOpts at 4 bytes further on, and end at 0x80: Tricky has no
// mCloseOnEnd and no two-player members. Only the members used by decompiled code are named.
class cSndPlayOpts : public cSoundSys {
public:
    cSndPlayOpts(eSOUNDDEF_MODE mode);
    ~cSndPlayOpts();
    // The members from here to OPTS_CloseOnEnd are inline and work on the current level (SSX 3's names and order).
    int OPTS_Instance() { return mInst; }
    SNDPLAYOPTS* OPTS_Current() { return &mCurrent[mInst]; }
    const void* OPTS_GetPos() { return mPosition[mInst]; }
    bool OPTS_GetStaticPos() { return mPosStatic[mInst]; }
    int OPTS_GetVol() { return mBaseVol[mInst]; }
    float* OPTS_GetVolControl() { return mVolControl[mInst]; }
    tSndPlayCallback OPTS_GetCallback() { return mCallback[mInst]; }
    unsigned short OPTS_GetAzimuth() { return mCurrent[mInst].azimuth; }
    short OPTS_GetElevation() { return mCurrent[mInst].elevation; }
    cDelayOpts* OPTS_GetDelay() { return &mDelay[mInst]; }
    void* OPTS_GetPtr() { return mPtr[mInst]; }
    int OPTS_GetViewport() { return mViewport[mInst]; }
    float OPTS_GetVanish() { return mVanish[mInst]; }
    float OPTS_GetRadius() { return mRadius[mInst]; }
    bool OPTS_GetExternalVol() { return mExternalVol[mInst]; }
    bool OPTS_GetCloseOnEnd() { return mCloseOnEnd[mInst]; }
    void OPTS_LibDefault(); // the sound library's defaults for the current level
    void OPTS_SetDefault(); // makes the current level the defaults
    void OPTS_Reset();      // gives the current level the defaults
    void OPTS_Open();       // pushes a level with the defaults
    void OPTS_Close();      // pops a level
    void OPTS_Key(signed char key);
    void OPTS_Velocity(signed char velocity);
    void OPTS_Vol(int vol);
    void OPTS_ScaleVol(float scale);
    void OPTS_ScaleVol(int scale);
    void OPTS_Bend(signed char bend);
    void OPTS_DelayCount(int count);
    void OPTS_DelayTime(int time);
    void OPTS_DelayFeedback(int feedback);
    void OPTS_DelayLevel(int level);
    void OPTS_Azimuth(unsigned short azimuth);
    void OPTS_Elevation(short elevation);
    void OPTS_Position(const void* pos);
    void OPTS_StaticPos();
    void OPTS_Viewport(int viewport);
    void OPTS_LowPassCutOffFrequency(int frequency); // retail has no copy of this one here
    void OPTS_Ptr(void* ptr);
    void OPTS_VolControl(float* control);
    void OPTS_Callback(tSndPlayCallback callback);
    void OPTS_ExternalVol(bool external);
    void OPTS_CloseOnEnd(bool close);
    // Sets mRadius, and mVanish to vanish or, when that is negative, to radius (descriptive name, from SSX 3).
    void OPTS_Radius(float radius, float vanish);

    /* 0x08 */ SNDPLAYOPTS mDefault;
    /* 0x20 */ volatile int mInst; // the current level
    /* 0x24 */ SNDPLAYOPTS* mCurrent;
    /* 0x28 */ const void* mPosition[4];
    /* 0x38 */ bool* mPosStatic;
    /* 0x3C */ int* mBaseVol;
    /* 0x40 */ float** mVolControl;
    /* 0x44 */ tSndPlayCallback mCallback[4];
    /* 0x64 */ void** mPtr;
    /* 0x68 */ int* mViewport;
    /* 0x6C */ float* mVanish;
    /* 0x70 */ float* mRadius;
    /* 0x74 */ cDelayOpts* mDelay;
    /* 0x78 */ bool* mExternalVol;
    /* 0x7C */ bool* mCloseOnEnd;
};

inline void cSndPlayOpts::OPTS_LibDefault()
{
    SNDplaysetdef(&mCurrent[mInst]);
}

inline void cSndPlayOpts::OPTS_SetDefault()
{
    mDefault = mCurrent[mInst];
}

inline void cSndPlayOpts::OPTS_Close()
{
    mInst--;
}

inline void cSndPlayOpts::OPTS_Reset()
{
    mCurrent[mInst] = mDefault;
    mPosition[mInst] = 0;
    mPosStatic[mInst] = false;
    mBaseVol[mInst] = mCurrent[mInst].vol;
    mVolControl[mInst] = 0;
    mCallback[mInst] = 0;
    mPtr[mInst] = 0;
    mViewport[mInst] = 0;
    mVanish[mInst] = 0.0f;
    mRadius[mInst] = 0.0f;
    mDelay[mInst].mCount = 0;
    mDelay[mInst].mTime = 100;
    mDelay[mInst].mFeedback = 90;
    mDelay[mInst].mLevel = 50;
    mExternalVol[mInst] = false;
    mCloseOnEnd[mInst] = true;
}

#define SNDOPTS_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SNDOPTS_MAX(a, b) ((a) >= (b) ? (a) : (b))
#define SNDOPTS_FMAX(a, b) ((a) < (b) ? (b) : (a))

inline void cSndPlayOpts::OPTS_Position(const void* pos)
{
    mPosition[mInst] = pos;
}

inline void cSndPlayOpts::OPTS_Vol(int vol)
{
    mBaseVol[mInst] = vol;
    mCurrent[mInst].vol = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst], 127), 0);
}

inline void cSndPlayOpts::OPTS_VolControl(float* control)
{
    mVolControl[mInst] = control;
}

inline void cSndPlayOpts::OPTS_ScaleVol(float scale)
{
    mBaseVol[mInst] = static_cast<int>(SNDOPTS_FMAX(SNDOPTS_MIN(mBaseVol[mInst] * scale, 127.0f), 0.0f));
    mCurrent[mInst].vol = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst], 127), 0);
}

inline void cSndPlayOpts::OPTS_ScaleVol(int scale)
{
    mBaseVol[mInst] = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst] * scale / 127, 127), 0);
    mCurrent[mInst].vol = SNDOPTS_MAX(SNDOPTS_MIN(mBaseVol[mInst], 127), 0);
}

inline void cSndPlayOpts::OPTS_Bend(signed char bend)
{
    mCurrent[mInst].bend = bend;
}

inline void cSndPlayOpts::OPTS_Key(signed char key)
{
    mCurrent[mInst].keynum = key;
}

inline void cSndPlayOpts::OPTS_Velocity(signed char velocity)
{
    mCurrent[mInst].velocity = velocity;
}

inline void cSndPlayOpts::OPTS_DelayLevel(int level)
{
    mDelay[mInst].mLevel = level;
}

inline void cSndPlayOpts::OPTS_Azimuth(unsigned short azimuth)
{
    mCurrent[mInst].azimuth = azimuth;
}

inline void cSndPlayOpts::OPTS_Elevation(short elevation)
{
    mCurrent[mInst].elevation = elevation;
}

inline void cSndPlayOpts::OPTS_DelayCount(int count)
{
    mDelay[mInst].mCount = count;
}

inline void cSndPlayOpts::OPTS_DelayTime(int time)
{
    mDelay[mInst].mTime = time;
}

inline void cSndPlayOpts::OPTS_DelayFeedback(int feedback)
{
    mDelay[mInst].mFeedback = feedback;
}

inline void cSndPlayOpts::OPTS_StaticPos()
{
    mPosStatic[mInst] = true;
}

inline void cSndPlayOpts::OPTS_LowPassCutOffFrequency(int frequency)
{
    mCurrent[mInst].lowpasscutoff = SNDOPTS_MAX(SNDOPTS_MIN(frequency, 0xFFFF), 0);
}

inline void cSndPlayOpts::OPTS_Ptr(void* ptr)
{
    mPtr[mInst] = ptr;
}

inline void cSndPlayOpts::OPTS_Callback(tSndPlayCallback callback)
{
    mCallback[mInst] = callback;
}

inline void cSndPlayOpts::OPTS_ExternalVol(bool external)
{
    mExternalVol[mInst] = external;
}

inline void cSndPlayOpts::OPTS_CloseOnEnd(bool close)
{
    mCloseOnEnd[mInst] = close;
}

inline void cSndPlayOpts::OPTS_Viewport(int viewport)
{
    mViewport[mInst] = viewport;
}

inline void cSndPlayOpts::OPTS_Open()
{
    mInst++;
    OPTS_Reset();
}

#endif /* SOUND_SNDPLAYOPTS_H */
