#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixclip", MIX_setclip);
#ifdef SKIP_ASM
// 65.7%, see doc/problematic_functions.md
// Adds, updates or removes a mixer voice's clipping filter: a positive level creates the node on first use and sets the
// level; zero or less unlinks and frees it.
void MIX_setclip(int voice, int level)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    if (level > 0) {
        if (psmv->Unknown58 == 0) {
            psmv->Unknown58 = (CLIPSTATE*)SNDMEMI_allocz(sizeof(CLIPSTATE));
            psmv->Unknown58->sfn.restorefn = 0;
            psmv->Unknown58->sfn.priority = 0x78;
            SFILTER_clipinit(psmv->Unknown58);
            SFILTER_add(&psmv->filterhead, &psmv->Unknown58->sfn);
        }
        SFILTER_clipsetlevel(psmv->Unknown58, level);
    } else if (psmv->Unknown58 != 0) {
        SFILTER_remove(&psmv->filterhead, &psmv->Unknown58->sfn);
        SNDMEMI_free(psmv->Unknown58);
        psmv->Unknown58 = 0;
    }
}
#endif
