#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/smixfilt", MIX_filteradd);
#ifdef SKIP_ASM
// Builds a custom filter for a mixer voice from a descriptor and links it into the voice's chain.
void MIX_filteradd(int voice, int channel, SNDFILTERDEF* desc)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    SFILTERNODE* node = static_cast<SFILTERNODE*>(SNDMEMI_allocz(desc->statesize));

    desc->filterinit(node, desc->id, channel);
    node->priority = desc->priority;
    node->filterfn = desc->filter;
    node->restorefn = desc->filterrestore;
    SFILTER_add(&psmv->filterhead, node);
}
#endif

INCLUDE_ASM("snd/mix/smixfilt", MIX_filterremove);
#ifdef SKIP_ASM
// Removes the filter of the given priority from a voice's chain: runs its restore function, unlinks it and frees it.
// The chain must not be empty.
void MIX_filterremove(int voice, int order)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    SFILTERNODE* filter = psmv->filterhead;

    do {
        if (filter->priority == order) {
            if (filter->restorefn != 0) {
                filter->restorefn(filter);
            }
            SFILTER_remove(&psmv->filterhead, filter);
            SNDMEMI_free(filter);
            return;
        }
        filter = filter->pfnnext;
    } while (filter != 0);
}
#endif
