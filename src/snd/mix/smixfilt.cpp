#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixfilt", MIX_filteradd);
#ifdef SKIP_ASM
// 57.8%, see doc/problematic_functions.md
// Builds a custom filter for a mixer voice from a descriptor and links it into the voice's chain.
void MIX_filteradd(int voice, int channel, SNDFILTERDEF* desc)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    SFILTERNODE* node = (SFILTERNODE*)SNDMEMI_allocz(desc->statesize);

    desc->filterinit(node, desc->id, channel);
    node->priority = desc->priority;
    node->filterfn = desc->filter;
    node->restorefn = desc->filterrestore;
    SFILTER_add(&psmv->filterhead, node);
}
#endif
