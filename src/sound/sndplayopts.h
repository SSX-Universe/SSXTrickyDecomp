#ifndef SOUND_SNDPLAYOPTS_H
#define SOUND_SNDPLAYOPTS_H

#include "common.h"
#include "snd.h"
#include "sound/soundsys.h"

class cController;
class cBankMonitorInstance;
// Called for each monitored sound bank instance (the SSX 3 decomp's type).
typedef void (cController::*tSndPlayCallback)(cBankMonitorInstance*, float);

// Frees a block from the memory pool (unnamed).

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
    ~cSndPlayOpts();
    int OPTS_GetViewport();
    void OPTS_Open(); // pushes a level with the defaults
    // Setters of the current level (SSX 3's names).
    void OPTS_Position(const void* pos);
    void OPTS_Vol(int vol);
    void OPTS_VolControl(float* control);
    void OPTS_ExternalVol(int value);
    void OPTS_Viewport(int viewport);
    void OPTS_Close(); // pops a level
    void resetCurrent(); // gives the current level the defaults (shared with OPTS_Open in SSX 3)

    /* 0x08 */ SNDPLAYOPTS mDefault;
    /* 0x20 */ volatile int mInst; // the current level
    /* 0x24 */ SNDPLAYOPTS* mCurrent;
    /* 0x28 */ const void* mPosition[4];
    /* 0x38 */ int* mPosStatic;
    /* 0x3C */ int* mBaseVol;
    /* 0x40 */ float** mVolControl;
    /* 0x44 */ tSndPlayCallback mCallback[4];
    /* 0x64 */ void** mPtr;
    /* 0x68 */ int* mViewport;
    /* 0x6C */ float* mVanish;
    /* 0x70 */ float* mRadius;
    /* 0x74 */ cDelayOpts* mDelay;
    /* 0x78 */ int* mExternalVol;
    /* 0x7C */ int* mCloseOnEnd;
};

// Inline, as in retail: no out-of-line copy is called.
inline int cSndPlayOpts::OPTS_GetViewport()
{
    return mViewport[mInst];
}

inline void cSndPlayOpts::OPTS_Close()
{
    mInst--;
}

inline void cSndPlayOpts::resetCurrent()
{
    mCurrent[mInst] = mDefault;
    // The statement order is the one that compiled closest to retail (80% in SFX_Play2D and CROWD_Open).
    mPosition[mInst] = 0;
    mRadius[mInst] = 0.0f;
    mBaseVol[mInst] = mCurrent[mInst].vol;
    mVolControl[mInst] = 0;
    mCallback[mInst] = 0;
    mViewport[mInst] = 0;
    mVanish[mInst] = 0.0f;
    mDelay[mInst].mLevel = 50;
    mPosStatic[mInst] = 0;
    mDelay[mInst].mCount = 0;
    mDelay[mInst].mFeedback = 90;
    mCloseOnEnd[mInst] = 1;
    mPtr[mInst] = 0;
    mDelay[mInst].mTime = 100;
    mExternalVol[mInst] = 0;
}

#define SNDOPTS_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SNDOPTS_MAX(a, b) ((a) >= (b) ? (a) : (b))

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

inline void cSndPlayOpts::OPTS_ExternalVol(int value)
{
    mExternalVol[mInst] = value;
}

inline void cSndPlayOpts::OPTS_Viewport(int viewport)
{
    mViewport[mInst] = viewport;
}

inline void cSndPlayOpts::OPTS_Open()
{
    mInst++;
    resetCurrent();
}

#endif /* SOUND_SNDPLAYOPTS_H */
