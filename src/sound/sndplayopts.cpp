#include "common.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/sndplayopts", func_00226848);

INCLUDE_ASM("sound/sndplayopts", _$_12cSndPlayOpts);
#ifdef SKIP_ASM
cSndPlayOpts::~cSndPlayOpts()
{
    if (mCurrent) {
        func_0014A040(mCurrent);
    }
    if (mPosStatic) {
        func_0014A040(mPosStatic);
    }
    if (mBaseVol) {
        func_0014A040(mBaseVol);
    }
    if (mVolControl) {
        func_0014A040(mVolControl);
    }
    if (mPtr) {
        func_0014A040(mPtr);
    }
    if (mViewport) {
        func_0014A040(mViewport);
    }
    if (mVanish) {
        func_0014A040(mVanish);
    }
    if (mRadius) {
        func_0014A040(mRadius);
    }
    if (mDelay) {
        func_0014A040(mDelay);
    }
    if (mExternalVol) {
        func_0014A040(mExternalVol);
    }
    if (mMapToMaxVol) {
        func_0014A040(mMapToMaxVol);
    }
}
#endif
