#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"
#endif

INCLUDE_ASM("mem/memfree", REAL__MEM_free);
#ifdef SKIP_ASM
// Merges the block with a free block before and after it, then links the result into its class's free list.
int REAL__MEM_free(void* ptr)
{
    if (ptr) {
        MEMCLASS* mem = memclass[static_cast<MEMBLOCK*>(ptr)[-1].type & 0xF];
        if (mem->mutex) {
            takeThreadLock(mem->mutex);
        }
        MEMBLOCK* block = static_cast<MEMBLOCK*>(ptr) - 1;
        MEMBLOCK* prev = block->prev;
        MEMBLOCK* next = block->next;
        if (prev->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(prev);
            FREEBLOCK* before = free->prevfree;
            FREEBLOCK* after = free->nextfree;
            before->nextfree = after;
            after->prevfree = before;
            prev->signature = 0x424F;
            prev->type &= ~0x4000;
            block = prev;
            prev = block->prev;
            block->next = next;
            prev->next = block;
            next->prev = block;
        }
        if (next->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(next);
            FREEBLOCK* before = free->prevfree;
            FREEBLOCK* after = free->nextfree;
            before->nextfree = after;
            after->prevfree = before;
            next->signature = 0x424F;
            next->type &= ~0x4000;
            next = next->next;
            block->prev = prev;
            block->next = next;
            next->prev = block;
        }
        FREE_add(mem, block);
        if (mem->mutex) {
            releaseThreadLock(mem->mutex);
        }
    }
    return 1;
}
#endif
