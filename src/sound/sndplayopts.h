#ifndef SOUND_SNDPLAYOPTS_H
#define SOUND_SNDPLAYOPTS_H

#include "common.h"
#include "sound/soundsys.h"

// Frees a block from the memory pool (unnamed).
void func_0014A040(void* block);

// A stack of play options. Tricky's sound classes derive from each other in a plain chain (cSoundSys, which
// introduces the virtuals, sits at 0x0 and its vtable pointer at 0x4), so the members start at 0x8. The
// members are those of SSX 3's cSndPlayOpts at 4 bytes further on, and end at 0x80: Tricky has no
// mCloseOnEnd and no two-player members. Only the members used by decompiled code are named.
class cSndPlayOpts : public cSoundSys {
public:
    ~cSndPlayOpts();

    /* 0x08 */ char Unknown08[0x18];
    /* 0x20 */ int Unknown20;
    /* 0x24 */ void* mCurrent;
    /* 0x28 */ void* Unknown28[4];
    /* 0x38 */ void* mPosStatic;
    /* 0x3C */ void* mBaseVol;
    /* 0x40 */ void* mVolControl;
    /* 0x44 */ void* Unknown44[8];
    /* 0x64 */ void* mPtr;
    /* 0x68 */ void* mViewport;
    /* 0x6C */ void* mVanish;
    /* 0x70 */ void* mRadius;
    /* 0x74 */ void* mDelay;
    /* 0x78 */ void* mExternalVol;
    /* 0x7C */ void* mMapToMaxVol;
};

#endif /* SOUND_SNDPLAYOPTS_H */
