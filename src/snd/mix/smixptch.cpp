#include "common.h"
#include "sndmix.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_setpitch);
#ifdef SKIP_ASM
// 60.2%, see doc/problematic_functions.md
// Sets a mixer voice's pitch (capped at 0x40000), creating its resampler on first use.
void MIX_setpitch(int voice, int pitch)
{
    SNDMIXVOICE* psmv;

    if (pitch > 0x40000) {
        pitch = 0x40000;
    }
    psmv = &sndmix.smv[voice];
    if (psmv->prss == 0) {
        int method;
        psmv->prss = (RSFSTATE*)SNDMEMI_allocz(sizeof(RSFSTATE));
        method = sndmix.resamplequality > 0x18;
        psmv->prss->sfn.restorefn = 0;
        psmv->prss->sfn.priority = 0xA0;
        SFILTER_rsfinit(psmv->prss, D_00350FB8.Unknown1DF, method);
        SFILTER_add(&psmv->filterhead, &psmv->prss->sfn);
    }
    SFILTER_rsfsetpitch(psmv->prss, pitch);
}
#endif

void MIX_settimemult(int voice, int timemult)
{
}
