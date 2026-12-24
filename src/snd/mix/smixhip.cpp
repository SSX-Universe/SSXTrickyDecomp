#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixhip", MIX_sethighpass);
#ifdef SKIP_ASM
// Sets a mixer voice's high-pass cutoff, adding or removing its high-pass filter.
void MIX_sethighpass(int voice, int cutoff)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    if (cutoff > 0) {
        if (psmv->phps == 0) {
            psmv->phps = static_cast<HPFSTATE*>(SNDMEMI_allocz(sizeof(HPFSTATE)));
            psmv->phps->sfn.restorefn = 0;
            psmv->phps->sfn.priority = FILTERPRIORITY_HIGHPASS;
            SFILTER_createHPFFIR8(psmv->phps);
            SFILTER_add(&psmv->filterhead, &psmv->phps->sfn);
        }
        SFILTER_modifyHPFFIR8(psmv->phps, cutoff, sndgs.sso.set.outputrate);
    } else if (psmv->phps != 0) {
        SFILTER_remove(&psmv->filterhead, &psmv->phps->sfn);
        SNDMEMI_free(psmv->phps);
        psmv->phps = 0;
    }
}
#endif
