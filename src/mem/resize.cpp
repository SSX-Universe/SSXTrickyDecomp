#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "memmove.h"
#include "realthread.h"
#endif

INCLUDE_ASM("mem/resize", MEM_tailsize);
#ifdef SKIP_ASM
// How many bytes the class adds after a block's data, without the name.
int MEM_tailsize(int type)
{
    return memclass[type & MEMF_CLASS]->infosize;
}
#endif

INCLUDE_ASM("mem/resize", MEM_size);
#ifdef SKIP_ASM
int MEM_size(void* data)
{
    return (static_cast<MEMBLOCK*>(data) - 1)->size;
}
#endif

INCLUDE_ASM("mem/resize", MEM_name);
#ifdef SKIP_ASM
// The name stored after a block's data, or 0.
const char* MEM_name(void* data)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(data) - 1;
    int type = block->type;
    const char* name = 0;
    if (type & MEMF_NAME) {
        name = static_cast<char*>(data) + block->size + MEM_tailsize(type);
    }
    return name;
}
#endif

INCLUDE_ASM("mem/resize", MEM_type);
#ifdef SKIP_ASM
// A block's class id and flags.
int MEM_type(void* data)
{
    return (static_cast<MEMBLOCK*>(data) - 1)->type;
}
#endif

INCLUDE_ASM("mem/resize", _MEM_resize);
#ifdef SKIP_ASM
// Absorbs a free block that follows, moves the info after the data to the new end and frees what is left over. A size of
// -1 takes all there is.
void* _MEM_resize(void* data, int size)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(data) - 1;
    int type = block->type;
    MEMCLASS* mem = memclass[type & MEMF_CLASS];

    if (mem->mutex) {
        takeThreadLock(mem->mutex);
    }
    MEMBLOCK* next = block->next;
    if (next->type & MEMTYPE_FREE) {
        FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(next);
        FREEBLOCK* prevfree = free->prevfree;
        FREEBLOCK* nextfree = free->nextfree;
        prevfree->nextfree = nextfree;
        nextfree->prevfree = prevfree;
        free->signature = MEMSIG_USED;
        free->type &= ~MEMTYPE_FREE;
        next = next->next;
        block->next = next;
        next->prev = block;
    }
    int used = size;
    if (used < 8) {
        if (used == -1) {
            used = 0x40000000; // more than there can be
        } else if (used >= 0) {
            used = 8;
        }
    }
    int info = MEM_infosize(MEM_name(data), type);
    int largest = reinterpret_cast<char*>(next) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK);
    used = ((used + info + 15 + mem->defaultalign) & -mem->defaultalign) - sizeof(MEMBLOCK);
    if (largest < used) {
        used = largest;
        size = largest - info;
    }
    MEM_move(static_cast<char*>(data) + size, static_cast<char*>(data) + block->size, info);
    block->size = size;
    // Is the rest worth a block of its own?
    if (largest - used > 64) {
        MEMBLOCK* rest = reinterpret_cast<MEMBLOCK*>(static_cast<char*>(data) + (used + sizeof(MEMBLOCK)));
        MEM_initblock(rest, 0, 0, 0, 0, block, next);
        FREE_add(mem, rest);
        next->prev = rest;
        block->next = rest;
    }
    if (mem->mutex) {
        releaseThreadLock(mem->mutex);
    }
    return data;
}
#endif
