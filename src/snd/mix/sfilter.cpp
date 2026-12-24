#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/sfilter", SFILTER_add);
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

INCLUDE_ASM("snd/mix/sfilter", SFILTER_remove);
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
