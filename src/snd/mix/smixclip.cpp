#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixclip", MIX_setclip);
#ifdef SKIP_ASM
// Adds, updates or removes a mixer voice's clipping filter: a positive level creates the node on first use and sets the
// level; zero or less unlinks and frees it.
void MIX_setclip(int voice, int level)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    if (level > 0) {
        if (psmv->pcs == 0) {
            psmv->pcs = static_cast<CLIPSTATE*>(SNDMEMI_allocz(sizeof(CLIPSTATE)));
            psmv->pcs->sfn.restorefn = 0;
            psmv->pcs->sfn.priority = FILTERPRIORITY_CLIP;
            SFILTER_clipinit(psmv->pcs);
            SFILTER_add(&psmv->filterhead, &psmv->pcs->sfn);
        }
        SFILTER_clipsetlevel(psmv->pcs, level);
    } else if (psmv->pcs != 0) {
        SFILTER_remove(&psmv->filterhead, &psmv->pcs->sfn);
        SNDMEMI_free(psmv->pcs);
        psmv->pcs = 0;
    }
}
#endif
