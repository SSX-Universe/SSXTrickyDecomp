#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "memvars.h"
#include "realthread.h"
#include "stdio.h"

#endif

INCLUDE_ASM("mem/memclass", func_002CD250);
#ifdef SKIP_ASM
void func_002CD250(void)
{
    MEM_fill(memclass, 0, sizeof(memclass));
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_create);
#ifdef SKIP_ASM
// Lays out a class over the memory: a low block holding the class, one free block and a high end block. Returns the
// free block's size.
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int minBlock, int alignment, int infosize,
                  int endmarks, int arg9, int names, int lock, int (*arg12)(void))
{
    char buf[256];
    int flags = classID;
    if (endmarks) {
        flags |= 0x200;
    }
    if (names) {
        flags |= 0x100;
    }
    MEMBLOCK* bottom = static_cast<MEMBLOCK*>(memory);
    MEMCLASS* mem = reinterpret_cast<MEMCLASS*>(bottom + 1);
    MEMBLOCK* block = reinterpret_cast<MEMBLOCK*>(
        ((reinterpret_cast<int>(reinterpret_cast<char*>(bottom) + (infosize + 0x54)) + 0x30 + (alignment - 1)) &
         -alignment) -
        0x10);
    MEMBLOCK* top = reinterpret_cast<MEMBLOCK*>(reinterpret_cast<char*>(bottom) + size - (infosize + 0x30));
    sprintf(buf, "%s LOW", name);
    MEM_initblock(bottom, buf, sizeof(MEMCLASS), infosize, flags | 0x8000, 0, block);
    MEM_initblock(block, 0, reinterpret_cast<char*>(top) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK), infosize,
                  flags, bottom, top);
    sprintf(buf, "%s HIGH", name);
    MEM_initblock(top, buf, 0, infosize, flags | 0x8010, block, 0);
    memclass[classID & 0xF] = mem;
    MEM_fill(mem, 0, sizeof(MEMCLASS));
    libc__strcpy_newlib_(mem->name, name);
    mem->bottomblock = bottom;
    mem->topblock = top;
    mem->bottomblock->signature = 0x4253;
    mem->topblock->signature = 0x4253;
    mem->freehead.signature = 0x4253;
    mem->freehead.nextfree = &mem->freehead;
    mem->freehead.prevfree = &mem->freehead;
    mem->freehead.size = 0x7FFFFFFF;
    mem->defaultalign = minBlock;
    mem->align = alignment;
    mem->infosize = infosize;
    mem->flags = flags;
    mem->Unknown3C = arg12;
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
    classID &= 0xF;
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
    MEMBLOCK* block = memclass[classID & 0xF]->bottomblock;
    while (block) {
        if (!(block->type & 0x8000)) {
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
    for (i = 3; i < 16 && memclass[i] != 0; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("mem/memclass", func_002CD620);
#ifdef SKIP_ASM
// The size of the default class's largest free block with its header, or 0. The list's head (signature 0x4253) has
// the largest size of all, so it ends the walk.
int func_002CD620(void)
{
    FREEBLOCK* block = memclass[mb_default & 0xF]->freehead.nextfree;
    FREEBLOCK* found = 0;
    int largest = 0;
    for (;;) {
        if (block->size - 16 > largest) {
            if (block->signature == 0x4253) {
                break;
            }
            found = block;
            largest = found->size - 16;
        }
        block = block->nextfree;
    }
    int size = 0;
    if (found) {
        size = found->size;
    }
    // Empty as in SSX 3's copy of this function: retail has a nop before the return.
    do {
    } while (0);
    return size;
}
#endif

INCLUDE_ASM("mem/memclass", func_002CD6B0);
#ifdef SKIP_ASM
// func_002CD620 for the class of classID.
int func_002CD6B0(int classID)
{
    FREEBLOCK* block = memclass[classID & 0xF]->freehead.nextfree;
    FREEBLOCK* found = 0;
    int largest = 0;
    for (;;) {
        if (block->size - 16 > largest) {
            if (block->signature == 0x4253) {
                break;
            }
            found = block;
            largest = found->size - 16;
        }
        block = block->nextfree;
    }
    int size = 0;
    if (found) {
        size = found->size;
    }
    // Empty as in SSX 3's copy of this function: retail has a nop before the return.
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
    FREEBLOCK* block = memclass[mb_default & 0xF]->freehead.nextfree;
    int total;
    for (total = 0; block->signature != 0x4253; block = block->nextfree) {
        // Empty as in SSX 3's copy of this function: retail has a nop in the loop.
        do {
        } while (0);
        total += block->size - 16;
    }
    return total;
}
#endif

INCLUDE_ASM("mem/memclass", func_002CD790);
#ifdef SKIP_ASM
int func_002CD790(void)
{
    return 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "memclass.h"

MEMCLASS* memclass[16] = { 0 };
