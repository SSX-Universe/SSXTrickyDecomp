#include "common.h"

#ifdef SKIP_ASM
#include "string.h"
#include "snd.h"
#include "snd_internal.h"
#include "snddrv.h"

extern int gotcaps;   // whether SNDSYS_getopts has set the defaults yet
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_getopts);
#ifdef SKIP_ASM
// Fills options with the current settings, setting the defaults up on the first call. Returns the output capabilities then.
int SNDSYS_getopts(SNDSYSOPTS* options)
{
    int result = 0;
    if (gotcaps == 0) {
        result = SNDPLATFORM_outputcaps();
        gotcaps = 1;
        getSndGlobals()->sso.set.maxbanks = 16;
        getSndGlobals()->prevset = getSndGlobals()->sso.set;
    }
    *options = getSndGlobals()->sso;
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_setopts);
#ifdef SKIP_ASM
// Applies the caller's settings and callbacks, sets the output up from them, and keeps a copy of the settings.
int SNDSYS_setopts(SNDSYSOPTS* options)
{
    getSndGlobals()->sso.set = options->set;
    getSndGlobals()->sso.vec = options->vec;
    SNDPLATFORM_outputset();
    getSndGlobals()->prevset = getSndGlobals()->sso.set;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYSI_init__FPvii);
#ifdef SKIP_ASM
// Starts the library on a heap of size bytes. 0, or the platform's negative error. The flags are not used.
int SNDSYSI_init(void* heap, int size, int)
{
    int result;

    sndlibauthor[0] = 'S';
    if (getSndGlobals()->installed) {
        return 0;
    }
    memset(heap, 0, size);
    SNDMEMI_init(heap, size);
    if (getSndGlobals()->voicestotal == 0) {
        result = SNDSYS_getopts(&getSndGlobals()->sso);
        if (result < 0) {
            return result;
        }
        SNDSYS_setopts(&getSndGlobals()->sso);
    }
    SNDI_mutexalloc();
    SNDSYS_entercritical();
    getSndGlobals()->chan = static_cast<CHANPUB*>(SNDMEMI_allocz(getSndGlobals()->voicestotal * sizeof(CHANPUB)));
    getSndGlobals()->banklist = static_cast<BANKLIST*>(SNDMEMI_allocz(getSndGlobals()->sso.set.maxbanks * sizeof(BANKLIST)));
    SNDSYS_leavecritical();
    if (getSndGlobals()->server100hz == 0) {
        getSndGlobals()->server100hz = SNDSYSI_100hzserver;
    }
    getSndGlobals()->servertick = 0;
    getSndGlobals()->mastervol = 127;
    getSndGlobals()->audiotick = 0;
    getSndGlobals()->numuserdataclients = 0;
    getSndGlobals()->numserverclients100hz = 0;
    getSndGlobals()->numserverclients = 0;
    result = SNDPLATFORM_init();
    if (result < 0) {
        SNDPLATFORM_restore();
        SNDI_mutexfree();
        return result;
    }
    getSndGlobals()->installed = 1;
    if (getSndGlobals()->sso.set.outputchannels == 2) {
        getSndGlobals()->srcchancfg3d[1][0] = AZIMUTH(270);
        getSndGlobals()->srcchancfg3d[1][1] = AZIMUTH(90);
    } else {
        getSndGlobals()->srcchancfg3d[1][0] = AZIMUTH(315);
        getSndGlobals()->srcchancfg3d[1][1] = AZIMUTH(45);
    }
    getSndGlobals()->srcchancfg3d[2][0] = AZIMUTH(300);
    getSndGlobals()->srcchancfg3d[2][1] = AZIMUTH(60);
    getSndGlobals()->srcchancfg3d[2][2] = AZIMUTH(180);
    getSndGlobals()->srcchancfg3d[3][0] = AZIMUTH(315);
    getSndGlobals()->srcchancfg3d[3][1] = AZIMUTH(45);
    getSndGlobals()->srcchancfg3d[3][2] = AZIMUTH(225);
    getSndGlobals()->srcchancfg3d[3][3] = AZIMUTH(135);
    getSndGlobals()->srcchancfg3d[4][0] = AZIMUTH(315);
    getSndGlobals()->srcchancfg3d[4][1] = AZIMUTH(0);
    getSndGlobals()->srcchancfg3d[4][2] = AZIMUTH(45);
    getSndGlobals()->srcchancfg3d[4][3] = AZIMUTH(225);
    getSndGlobals()->srcchancfg3d[4][4] = AZIMUTH(135);
    getSndGlobals()->srcchancfg3d[5][0] = AZIMUTH(315);
    getSndGlobals()->srcchancfg3d[5][1] = AZIMUTH(0);
    getSndGlobals()->srcchancfg3d[5][2] = AZIMUTH(45);
    getSndGlobals()->srcchancfg3d[5][3] = AZIMUTH(225);
    getSndGlobals()->srcchancfg3d[5][4] = AZIMUTH(135);
    getSndGlobals()->srcchancfg3d[5][5] = AZIMUTH(0);
    SNDI_precalcaztospkrvol();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_restore);
#ifdef SKIP_ASM
// Shuts the library down. Returns the most of its heap that was in use, in percent.
int SNDSYS_restore()
{
    SNDI_fxrestore(0, 0, 0, -1, -1);
    if (getSndGlobals()->aemsrestore) {
        getSndGlobals()->aemsrestore();
    }
    if (getSndGlobals()->aemsstreamrestore) {
        getSndGlobals()->aemsstreamrestore();
    }
    if (getSndGlobals()->streamrestore) {
        getSndGlobals()->streamrestore();
    }
    if (getSndGlobals()->midirestore) {
        getSndGlobals()->midirestore();
    }
    SNDstopall();
    if (getSndGlobals()->bankremove) {
        getSndGlobals()->bankremove(-1);
    }
    SNDPLATFORM_restore();
    SNDSYS_entercritical();
    SNDMEMI_free(getSndGlobals()->chan);
    SNDMEMI_free(getSndGlobals()->banklist);
    SNDSYS_leavecritical();
    getSndGlobals()->installed = 0;
    SNDI_mutexfree();
    return SNDMEMI_percentused();
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
int gotcaps = 0;
int systaskadded = 0;
