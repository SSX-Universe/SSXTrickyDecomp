#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixhip", MIX_sethighpass);
#ifdef SKIP_ASM
// 68.7%, see doc/problematic_functions.md
// Sets a mixer voice's high-pass cutoff, adding or removing its high-pass filter.
void MIX_sethighpass(int voice, int cutoff)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    if (cutoff > 0) {
        if (psmv->phps == 0) {
            psmv->phps = (HPFSTATE*)SNDMEMI_allocz(sizeof(HPFSTATE));
            psmv->phps->sfn.restorefn = 0;
            psmv->phps->sfn.priority = 0x50;
            func_002E3E08(psmv->phps);
            SFILTER_add(&psmv->filterhead, &psmv->phps->sfn);
        }
        func_002E4238(psmv->phps, cutoff, D_00350FB8.sso.set.outputrate);
    } else if (psmv->phps != 0) {
        SFILTER_remove(&psmv->filterhead, &psmv->phps->sfn);
        SNDMEMI_free(psmv->phps);
        psmv->phps = 0;
    }
}
#endif
