#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"
#include "string.h"


// Called when no free block is large enough; returns 1 to try again (SSX 3's MEM_allocfailcallback).
int (*MEM_allocfailcallback)(const char* name, int size, int flags) = 0;
#endif

INCLUDE_ASM("mem/memalloc", func_002CC9A0);
#ifdef SKIP_ASM
int func_002CC9A0(const char* name, int flags)
{
    MEMCLASS* mem = memclass[flags & 0xF];
    int length = 0;
    if (name && (mem->flags & 0x100)) {
        length = func_002FD260(name) + 1;
    }
    return mem->infosize + length;
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocaligna);
#ifdef SKIP_ASM
// Finds a free block (first fit, or with flag 0x20 the largest; flag 0x10 works from the top), places an aligned
// block in it and frees what is left over.
void* _MEM_allocaligna(const char* name, int size, int align, int offset, int flags, int arg6)
{
    MEMCLASS* mem = memclass[flags & 0xF];
    char* result = 0;
    int retry;

    if (size < 0) {
        return 0;
    }
    do {
        retry = 0;
        if (mem->mutex) {
            takeThreadLock(mem->mutex);
        }
        int alignmask = mem->defaultalign - 1;
        int blockmask;
        if (align == 0) {
            blockmask = alignmask;
            if (flags & 0x40) {
                blockmask = mem->align - 1;
            }
        } else {
            blockmask = align - 1;
        }
        int info = func_002CC9A0(name, flags);
        int header = blockmask + sizeof(MEMBLOCK);
        int length = size + info;
        if (length < 8) {
            length = 8;
        }
        int need = length + header;
        FREEBLOCK* head = &mem->freehead;
        FREEBLOCK* block;
        if (flags & 0x20) {
            int largest = need - 1;
            if (largest < 0) {
                largest = 0;
            }
            FREEBLOCK* found = 0;
            if (!(flags & 0x10)) {
                FREEBLOCK* walk = head->nextfree;
                for (;;) {
                    if (largest < walk->size - 16) {
                        if (walk->signature == 0x4253) {
                            break;
                        }
                        found = walk;
                        largest = found->size - 16;
                    }
                    walk = walk->nextfree;
                }
            } else {
                FREEBLOCK* walk = head->prevfree;
                for (;;) {
                    if (largest < walk->size - 16) {
                        if (walk->signature == 0x4253) {
                            break;
                        }
                        found = walk;
                        largest = found->size - 16;
                    }
                    walk = walk->prevfree;
                }
            }
            block = found;
        } else {
            FREEBLOCK* walk = head;
            if (!(flags & 0x10)) {
                do {
                    walk = walk->nextfree;
                } while (walk->size < need);
            } else {
                do {
                    walk = walk->prevfree;
                } while (walk->size < need);
            }
            block = walk->signature != 0x4253 ? walk : 0;
        }
        if (block) {
            FREEBLOCK* prevfree = block->prevfree;
            FREEBLOCK* nextfree = block->nextfree;
            MEMBLOCK* rest = 0;
            int blocksize = block->size;
            prevfree->nextfree = nextfree;
            nextfree->prevfree = prevfree;
            block->signature = 0x424F;
            block->type &= ~0x4000;
            MEMBLOCK save;
            save.next = block->next;
            save.prev = block->prev;
            if (flags & 0x10) {
                result = reinterpret_cast<char*>(
                    ((reinterpret_cast<int>(block) + blocksize - length + offset) & ~blockmask) - offset);
                rest = reinterpret_cast<MEMBLOCK*>(block);
            } else {
                char* start = reinterpret_cast<char*>(block) + (blockmask + sizeof(MEMBLOCK));
                result = reinterpret_cast<char*>(((reinterpret_cast<int>(start) + offset) & ~blockmask) - offset);
            }
            // The block handed out reuses block, as in SSX 3.
            block = reinterpret_cast<FREEBLOCK*>(reinterpret_cast<MEMBLOCK*>(result) - 1);
            block->next = save.next;
            block->prev = save.prev;
            if (blocksize - need > alignmask + 0x30) {
                if (flags & 0x10) {
                    rest->next->prev = reinterpret_cast<MEMBLOCK*>(block);
                    block->next = rest->next;
                    block->prev = rest;
                    MEM_initblock(rest, 0, 0, 0, 0, rest->prev, reinterpret_cast<MEMBLOCK*>(block));
                    FREE_add(mem, rest);
                } else {
                    rest = reinterpret_cast<MEMBLOCK*>(
                        (reinterpret_cast<int>(result) + length + alignmask) & ~alignmask);
                    block->next->prev = rest;
                    block->prev->next = reinterpret_cast<MEMBLOCK*>(block);
                    MEM_initblock(rest, 0, 0, 0, 0, reinterpret_cast<MEMBLOCK*>(block), block->next);
                    FREE_add(mem, rest);
                    block->next = rest;
                }
            } else {
                block->next->prev = reinterpret_cast<MEMBLOCK*>(block);
                block->prev->next = reinterpret_cast<MEMBLOCK*>(block);
            }
            flags |= mem->flags & 0x700;
            if (!name) {
                flags &= ~0x100;
            }
            MEM_initblock(reinterpret_cast<MEMBLOCK*>(result) - 1, name, size, mem->infosize, flags, block->prev,
                          block->next);
        } else if (MEM_allocfailcallback) {
            retry = MEM_allocfailcallback(name, size, flags);
        }
        if (mem->mutex) {
            releaseThreadLock(mem->mutex);
        }
    } while (retry == 1);
    return result;
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocalign);
#ifdef SKIP_ASM
void* _MEM_allocalign(const char* name, int size, int align, int offset, int flags)
{
    return _MEM_allocaligna(name, size, align, offset, flags, 1);
}
#endif

INCLUDE_ASM("mem/memalloc", REAL__MEM_alloc);
#ifdef SKIP_ASM
void* REAL__MEM_alloc(const char* name, int size, int flags)
{
    return _MEM_allocaligna(name, size, 0, 0, flags, 1);
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocz);
#ifdef SKIP_ASM
void* _MEM_allocz(const char* name, int size, int flags)
{
    return _MEM_allocaligna(name, size, 0, 0, flags, 0);
}
#endif
