#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "memvars.h"
#include "realthread.h"
#include "stdio.h"
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_init);
#ifdef SKIP_ASM
void MEMCLASS_init(void)
{
    MEM_fill(memclass, 0, sizeof(memclass));
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_create);
#ifdef SKIP_ASM
// Lays out a class over the memory: a low block holding the class, one free block and a high end block. Returns the
// free block's size.
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int defaultalign, int alignment, int infosize,
                  int endmarks, int, int names, int lock, int (*callback)(void))
{
    char buf[256];
    int flags = classID;
    if (endmarks) {
        flags |= MEMF_ENDMARK;
    }
    if (names) {
        flags |= MEMF_NAME;
    }
    MEMBLOCK* bottom = static_cast<MEMBLOCK*>(memory);
    MEMCLASS* mem = reinterpret_cast<MEMCLASS*>(bottom + 1);
    // The free block's data starts at a multiple of alignment. The 48 bytes in front of it hold what
    // MEM_initblock writes behind the low block (its name) and the free block's header; those at the end hold the high
    // block's header and its name.
    char* start = reinterpret_cast<char*>(bottom) + (infosize + sizeof(MEMBLOCK) + sizeof(MEMCLASS));
    MEMBLOCK* block = reinterpret_cast<MEMBLOCK*>(
        ((reinterpret_cast<int>(start) + 48 + (alignment - 1)) & -alignment) - MEMBLOCKSIZE);
    MEMBLOCK* top = reinterpret_cast<MEMBLOCK*>(reinterpret_cast<char*>(bottom) + size - (infosize + 48));
    sprintf(buf, "%s LOW", name);
    MEM_initblock(bottom, buf, sizeof(MEMCLASS), infosize, flags | MEMTYPE_SENTINEL, 0, block);
    MEM_initblock(block, 0, reinterpret_cast<char*>(top) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK), infosize,
                  flags, bottom, top);
    sprintf(buf, "%s HIGH", name);
    MEM_initblock(top, buf, 0, infosize, flags | MEMTYPE_SENTINEL | MEMF_FROMTOP, block, 0);
    memclass[classID & MEMF_CLASS] = mem;
    MEM_fill(mem, 0, sizeof(MEMCLASS));
    libc__strcpy_newlib_(mem->name, name);
    mem->bottomblock = bottom;
    mem->topblock = top;
    mem->bottomblock->signature = MEMSIG_SENTINEL;
    mem->topblock->signature = MEMSIG_SENTINEL;
    mem->freehead.signature = MEMSIG_SENTINEL;
    mem->freehead.nextfree = &mem->freehead;
    mem->freehead.prevfree = &mem->freehead;
    mem->freehead.size = 0x7FFFFFFF;
    mem->defaultalign = defaultalign;
    mem->align = alignment;
    mem->infosize = infosize;
    mem->flags = flags;
    mem->Unknown3C = callback;
    mem->mutex = 0;
    FREE_add(mem, block);
    if (lock) {
        mem->mutex = createThreadLock();
    }
    return block->size;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_remove);
#ifdef SKIP_ASM
// Removes a memory class and frees its class id.
int MEMCLASS_remove(int classID)
{
    MEMCLASS* mem;
    int result = 0;
    classID &= MEMF_CLASS;
    mem = memclass[classID];
    if (mem) {
        if (mem->mutex) {
            deleteThreadLock(mem->mutex);
        }
        MEM_fill(mem, 0, sizeof(MEMCLASS));
        memclass[classID] = 0;
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_purge);
#ifdef SKIP_ASM
// Frees every block of a class but its end blocks.
void MEMCLASS_purge(int classID)
{
    MEMBLOCK* block = memclass[classID & MEMF_CLASS]->bottomblock;
    while (block) {
        if (!(block->type & MEMTYPE_SENTINEL)) {
            REAL__MEM_free(block + 1);
        }
        block = block->next;
    }
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_getfree);
#ifdef SKIP_ASM
// The first unused class id from 3 up.
int MEMCLASS_getfree(void)
{
    int i;
    for (i = 3; i < NUMMEMCLASSES && memclass[i] != 0; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("mem/memclass", MEM_largestunused);
#ifdef SKIP_ASM
// The size of the default class's largest free block with its header, or 0. The list's head has the largest
// size of all, so it ends the walk.
int MEM_largestunused(void)
{
    FREEBLOCK* block = memclass[mb_default & MEMF_CLASS]->freehead.nextfree;
    FREEBLOCK* found = 0;
    int largest = 0;
    for (;;) {
        if (block->size - MEMBLOCKSIZE > largest) {
            if (block->signature == MEMSIG_SENTINEL) {
                break;
            }
            found = block;
            largest = found->size - MEMBLOCKSIZE;
        }
        block = block->nextfree;
    }
    int size = 0;
    if (found) {
        size = found->size;
    }
    // Matches only with this: a macro that is empty in this build, as in SSX 3.
    do {
    } while (0);
    return size;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_largestunused);
#ifdef SKIP_ASM
// The same for a class.
int MEMCLASS_largestunused(int classID)
{
    FREEBLOCK* block = memclass[classID & MEMF_CLASS]->freehead.nextfree;
    FREEBLOCK* found = 0;
    int largest = 0;
    for (;;) {
        if (block->size - MEMBLOCKSIZE > largest) {
            if (block->signature == MEMSIG_SENTINEL) {
                break;
            }
            found = block;
            largest = found->size - MEMBLOCKSIZE;
        }
        block = block->nextfree;
    }
    int size = 0;
    if (found) {
        size = found->size;
    }
    // Matches only with this: a macro that is empty in this build, as in SSX 3.
    do {
    } while (0);
    return size;
}
#endif

INCLUDE_ASM("mem/memclass", MEM_totalunused);
#ifdef SKIP_ASM
// The total free memory of the default class.
int MEM_totalunused(void)
{
    FREEBLOCK* block = memclass[mb_default & MEMF_CLASS]->freehead.nextfree;
    int total;
    for (total = 0; block->signature != MEMSIG_SENTINEL; block = block->nextfree) {
        // Matches only with this: a macro that is empty in this build, as in SSX 3.
        do {
        } while (0);
        total += block->size - MEMBLOCKSIZE;
    }
    return total;
}
#endif

INCLUDE_ASM("mem/memclass", func_002CD790);
#ifdef SKIP_ASM
// MEM_init passes it to MEMCLASS_create; nothing calls it.
int func_002CD790(void)
{
    return 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "memclass.h"

MEMCLASS* memclass[NUMMEMCLASSES] = { 0 };
