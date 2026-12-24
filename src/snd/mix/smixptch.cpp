#include "common.h"
#include "sndmix.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_setpitch);
#ifdef SKIP_ASM
// Sets a mixer voice's pitch (16.16 fixed point, 4.0 at most), creating its resampler on first use.
void MIX_setpitch(int voice, int pitch)
{
    SNDMIXVOICE* psmv;

    if (pitch > 4 << 16) {
        pitch = 4 << 16;
    }
    psmv = &sndmix.smv[voice];
    if (psmv->prss == 0) {
        int method;

        psmv->prss = static_cast<RSFSTATE*>(SNDMEMI_allocz(sizeof(RSFSTATE)));
        method = sndmix.resamplequality > 24; // linear interpolation above that
        psmv->prss->sfn.restorefn = 0;
        psmv->prss->sfn.priority = FILTERPRIORITY_RESAMPLE;
        SFILTER_rsfinit(psmv->prss, sndgs.cputypes, method);
        SFILTER_add(&psmv->filterhead, &psmv->prss->sfn);
    }
    SFILTER_rsfsetpitch(psmv->prss, pitch);
}
#endif

// Would set the time stretching, which this version of the mixer has none of.
void MIX_settimemult(int voice, int timemult)
{
}
