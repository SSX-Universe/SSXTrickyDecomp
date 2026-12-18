#include "common.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/sndplayopts", func_00226848);

INCLUDE_ASM("sound/sndplayopts", _$_12cSndPlayOpts);
#ifdef SKIP_ASM
cSndPlayOpts::~cSndPlayOpts()
{
    if (mCurrent) {
        delete[] mCurrent;
    }
    if (mPosStatic) {
        delete[] mPosStatic;
    }
    if (mBaseVol) {
        delete[] mBaseVol;
    }
    if (mVolControl) {
        delete[] mVolControl;
    }
    if (mPtr) {
        delete[] mPtr;
    }
    if (mViewport) {
        delete[] mViewport;
    }
    if (mVanish) {
        delete[] mVanish;
    }
    if (mRadius) {
        delete[] mRadius;
    }
    if (mDelay) {
        delete[] mDelay;
    }
    if (mExternalVol) {
        delete[] mExternalVol;
    }
    if (mMapToMaxVol) {
        delete[] mMapToMaxVol;
    }
}
#endif
