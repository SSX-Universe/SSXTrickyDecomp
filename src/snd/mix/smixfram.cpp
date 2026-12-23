#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixfram", MIX_getframe);
#ifdef SKIP_ASM
// 62.2%, see doc/problematic_functions.md
int MIX_getframe(int voice)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    if (psmv->unpackgetframe != 0) {
        return psmv->unpackgetframe(psmv->pups);
    }
    return -1;
}
#endif
