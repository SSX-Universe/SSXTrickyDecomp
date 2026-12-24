#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "realmem.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/sndplayopts", __12cSndPlayOpts14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSndPlayOpts::cSndPlayOpts(eSOUNDDEF_MODE mode)
    : cSoundSys(mode)
{
    mInst = -1;
    mCurrent = new ("mCurrent", 0) SNDPLAYOPTS[MAX_OPTS_LEVELS];
    mPosStatic = new ("mPosStatic", 0) bool[MAX_OPTS_LEVELS];
    mBaseVol = new ("mBaseVol", 0) int[MAX_OPTS_LEVELS];
    mVolControl = new ("mVolControl", 0) float*[MAX_OPTS_LEVELS];
    mPtr = new ("mPtr", 0) void*[MAX_OPTS_LEVELS];
    mViewport = new ("mViewport", 0) int[MAX_OPTS_LEVELS];
    mVanish = new ("mVanish", 0) float[MAX_OPTS_LEVELS];
    mRadius = new ("mRadius", 0) float[MAX_OPTS_LEVELS];
    mDelay = new ("mDelay", 0) cDelayOpts[MAX_OPTS_LEVELS];
    mExternalVol = new ("mExternalVol", 0) bool[MAX_OPTS_LEVELS];
    mCloseOnEnd = new ("mCloseOnEnd", 0) bool[MAX_OPTS_LEVELS];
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
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Radius(float radius, float vanish)
{
    mRadius[mInst] = radius;
    if (vanish < 0.0f) {
        mVanish[mInst] = radius;
    } else {
        mVanish[mInst] = vanish;
    }
}
#endif

// The rest, up to the type info, are the copies of the header's inline functions.
INCLUDE_ASM("sound/sndplayopts", OPTS_CloseOnEnd__12cSndPlayOptsb);

INCLUDE_ASM("sound/sndplayopts", OPTS_ExternalVol__12cSndPlayOptsb);

INCLUDE_ASM("sound/sndplayopts", OPTS_Callback__12cSndPlayOptsPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);

INCLUDE_ASM("sound/sndplayopts", OPTS_VolControl__12cSndPlayOptsPf);

INCLUDE_ASM("sound/sndplayopts", OPTS_Ptr__12cSndPlayOptsPv);

INCLUDE_ASM("sound/sndplayopts", OPTS_Viewport__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_StaticPos__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Position__12cSndPlayOptsPCv);

INCLUDE_ASM("sound/sndplayopts", OPTS_Elevation__12cSndPlayOptss);

INCLUDE_ASM("sound/sndplayopts", OPTS_Azimuth__12cSndPlayOptsUs);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayLevel__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayFeedback__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayTime__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayCount__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_Bend__12cSndPlayOptsSc);

INCLUDE_ASM("sound/sndplayopts", OPTS_ScaleVol__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_ScaleVol__12cSndPlayOptsf);

INCLUDE_ASM("sound/sndplayopts", OPTS_Vol__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_Velocity__12cSndPlayOptsSc);

INCLUDE_ASM("sound/sndplayopts", OPTS_Key__12cSndPlayOptsSc);

INCLUDE_ASM("sound/sndplayopts", OPTS_Close__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Open__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Reset__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_SetDefault__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_LibDefault__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetCloseOnEnd__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetExternalVol__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetRadius__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVanish__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetViewport__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetPtr__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetDelay__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetElevation__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetAzimuth__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetCallback__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVolControl__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVol__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetStaticPos__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetPos__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Current__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Instance__12cSndPlayOpts);

INCLUDE_RODATA("sound/sndplayopts", _vt$12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", __tf12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", func_00227920__FPv);
