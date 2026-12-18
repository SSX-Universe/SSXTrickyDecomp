#ifndef SOUND_SNDPLAYOPTS_H
#define SOUND_SNDPLAYOPTS_H

#include "common.h"
#include "sound/soundsys.h"

// Frees a block from the memory pool (unnamed).
void func_0014A040(void* block);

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
    void OPTS_Close(); // pops a level

    /* 0x08 */ char Unknown08[0x18];
    /* 0x20 */ volatile int mInst; // the current level
    /* 0x24 */ void* mCurrent;
    /* 0x28 */ void* Unknown28[4];
    /* 0x38 */ void* mPosStatic;
    /* 0x3C */ void* mBaseVol;
    /* 0x40 */ void* mVolControl;
    /* 0x44 */ void* Unknown44[8];
    /* 0x64 */ void* mPtr;
    /* 0x68 */ int* mViewport;
    /* 0x6C */ void* mVanish;
    /* 0x70 */ void* mRadius;
    /* 0x74 */ cDelayOpts* mDelay;
    /* 0x78 */ void* mExternalVol;
    /* 0x7C */ void* mMapToMaxVol;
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

#endif /* SOUND_SNDPLAYOPTS_H */
