#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("_Unknown/tu_002E13F8", MIX_filterremove);
#ifdef SKIP_ASM
// 84.7%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_002E13F8", SFILTER_add);
#ifdef SKIP_ASM
// Inserts a node into the chain headed at *head, after the nodes of lower priority.
void SFILTER_add(SFILTERNODE** head, SFILTERNODE* node)
{
    SFILTERNODE* previous = 0;
    SFILTERNODE* next = *head;

    if (next && next->priority < node->priority) {
        previous = next;
        while ((next = previous->pfnnext) != 0 && next->priority < node->priority) {
            previous = next;
        }
    }
    node->pfnnext = next;
    if (previous == 0) {
        *head = node;
    } else {
        previous->pfnnext = node;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002E13F8", SFILTER_remove);
#ifdef SKIP_ASM
// Unlinks a node from the chain.
void SFILTER_remove(SFILTERNODE** head, SFILTERNODE* node)
{
    SFILTERNODE* previous = *head;

    if (node == previous) {
        *head = previous->pfnnext;
        return;
    }
    while (previous->pfnnext && previous->pfnnext != node) {
        previous = previous->pfnnext;
    }
    if (previous->pfnnext && previous->pfnnext == node) {
        previous->pfnnext = node->pfnnext;
    }
}
#endif
