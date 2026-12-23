#include "common.h"
#include "realmem.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/sndplayopts", __12cSndPlayOpts14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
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

INCLUDE_ASM("sound/sndplayopts", OPTS_Radius__12cSndPlayOptsff);

INCLUDE_ASM("sound/sndplayopts", func_00226E28);

INCLUDE_ASM("sound/sndplayopts", func_00226E40);

INCLUDE_ASM("sound/sndplayopts", func_00226E58);

INCLUDE_ASM("sound/sndplayopts", func_00226E88);

INCLUDE_ASM("sound/sndplayopts", func_00226EA0);

INCLUDE_ASM("sound/sndplayopts", func_00226EB8);

INCLUDE_ASM("sound/sndplayopts", func_00226ED0);

INCLUDE_ASM("sound/sndplayopts", func_00226EF0);

INCLUDE_ASM("sound/sndplayopts", func_00226F08);

INCLUDE_ASM("sound/sndplayopts", func_00226F28);

INCLUDE_ASM("sound/sndplayopts", func_00226F48);

INCLUDE_ASM("sound/sndplayopts", func_00226F60);

INCLUDE_ASM("sound/sndplayopts", func_00226F78);

INCLUDE_ASM("sound/sndplayopts", func_00226F90);

INCLUDE_ASM("sound/sndplayopts", func_00226FA8);

INCLUDE_ASM("sound/sndplayopts", func_00226FC8);

INCLUDE_ASM("sound/sndplayopts", func_00227128);

INCLUDE_ASM("sound/sndplayopts", func_00227268);

INCLUDE_ASM("sound/sndplayopts", func_002272F8);

INCLUDE_ASM("sound/sndplayopts", func_00227318);

INCLUDE_ASM("sound/sndplayopts", func_00227338);

INCLUDE_ASM("sound/sndplayopts", func_00227350);

INCLUDE_ASM("sound/sndplayopts", func_00227508);

INCLUDE_ASM("sound/sndplayopts", func_002276B8);

INCLUDE_ASM("sound/sndplayopts", OPTS_LibDefault__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", func_00227720);

INCLUDE_ASM("sound/sndplayopts", func_00227738);

INCLUDE_ASM("sound/sndplayopts", func_00227750);

INCLUDE_ASM("sound/sndplayopts", func_00227768);

INCLUDE_ASM("sound/sndplayopts", func_00227780);

INCLUDE_ASM("sound/sndplayopts", func_00227798);

INCLUDE_ASM("sound/sndplayopts", func_002277B0);

INCLUDE_ASM("sound/sndplayopts", func_002277C8);

INCLUDE_ASM("sound/sndplayopts", func_002277E8);

INCLUDE_ASM("sound/sndplayopts", func_00227808);

INCLUDE_ASM("sound/sndplayopts", func_00227848);

INCLUDE_ASM("sound/sndplayopts", func_00227860);

INCLUDE_ASM("sound/sndplayopts", func_00227878);

INCLUDE_ASM("sound/sndplayopts", func_00227890);

INCLUDE_ASM("sound/sndplayopts", func_002278A8);

INCLUDE_ASM("sound/sndplayopts", func_002278C0);

INCLUDE_ASM("sound/sndplayopts", __tf12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", func_00227920);
