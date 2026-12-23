#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("_Unknown/tu_002E12A0", MIX_setlowpass);
#ifdef SKIP_ASM
// 69.0%, see doc/problematic_functions.md
// Sets a mixer voice's low pass ratio (1.0 or more removes the filter).
void MIX_setlowpass(int voice, float ratio)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    if (ratio < 1.0f) {
        if (psmv->plps == 0) {
            psmv->plps = (LPFRCSTATE*)SNDMEMI_allocz(sizeof(LPFRCSTATE));
            psmv->plps->sfn.restorefn = 0;
            psmv->plps->sfn.priority = 0x28;
            func_002E3CC0(psmv->plps);
            SFILTER_add(&psmv->filterhead, &psmv->plps->sfn);
        }
        func_002E3C90(psmv->plps, ratio);
    } else if (psmv->plps != 0) {
        SFILTER_remove(&psmv->filterhead, &psmv->plps->sfn);
        SNDMEMI_free(psmv->plps);
        psmv->plps = 0;
    }
}
#endif
