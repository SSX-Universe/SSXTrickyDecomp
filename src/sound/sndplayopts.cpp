#include "common.h"
#include "realmem.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/sndplayopts", __12cSndPlayOpts14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// 99.6%, see doc/problematic_functions.md
cSndPlayOpts::cSndPlayOpts(eSOUNDDEF_MODE mode)
    : cSoundSys(mode)
{
    mInst = -1;
    mCurrent = new ("mCurrent", 0) SNDPLAYOPTS[4];
    mPosStatic = new ("mPosStatic", 0) bool[4];
    mBaseVol = new ("mBaseVol", 0) int[4];
    mVolControl = new ("mVolControl", 0) float*[4];
    mPtr = new ("mPtr", 0) void*[4];
    mViewport = new ("mViewport", 0) int[4];
    mVanish = new ("mVanish", 0) float[4];
    mRadius = new ("mRadius", 0) float[4];
    mDelay = new ("mDelay", 0) cDelayOpts[4];
    mExternalVol = new ("mExternalVol", 0) bool[4];
    mCloseOnEnd = new ("mCloseOnEnd", 0) bool[4];
    OPTS_Open();
    OPTS_LibDefault();
    OPTS_SetDefault();
    OPTS_Close();
}
#endif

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
    if (mCloseOnEnd) {
        delete[] mCloseOnEnd;
    }
}
#endif
