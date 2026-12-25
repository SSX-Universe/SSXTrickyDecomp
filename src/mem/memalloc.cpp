#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"
#include "string.h"

// Called when no free block is large enough; returns 1 to try again.
int (*MEM_allocfailcallback)(const char* name, int size, int flags) = 0;
#endif

INCLUDE_ASM("mem/memalloc", MEM_infosize);
#ifdef SKIP_ASM
int MEM_infosize(const char* name, int flags)
{
    MEMCLASS* mem = memclass[flags & MEMF_CLASS];
    int length = 0;
    if (name && (mem->flags & MEMF_NAME)) {
        length = libc__strlen(name) + 1;
    }
    return mem->infosize + length;
}
#endif

INCLUDE_ASM("mem/memalloc", _MEM_allocaligna);
#ifdef SKIP_ASM
// Finds a free block, places an aligned block in it and frees what is left over. offset is the place in the data that gets
// the alignment. Returns 0 when there is no room.
void* _MEM_allocaligna(const char* name, int size, int align, int offset, int flags, int)
{
    MEMCLASS* mem = memclass[flags & MEMF_CLASS];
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
        // What to align to, and the bytes the block needs with its header and the class's extra bytes.
        int alignmask = mem->defaultalign - 1;
        int blockmask;
        if (align == 0) {
            blockmask = alignmask;
            if (flags & MEMF_CLASSALIGN) {
                blockmask = mem->align - 1;
            }
        } else {
            blockmask = align - 1;
        }
        int info = MEM_infosize(name, flags);
        int header = blockmask + sizeof(MEMBLOCK);
        int length = size + info;
        if (length < 8) {
            length = 8;
        }
        int need = length + header;
        // Find a free block: the largest one, or the first one that is big enough.
        FREEBLOCK* head = &mem->freehead;
        FREEBLOCK* block;
        if (flags & MEMF_LARGEST) {
            int largest = need - 1;
            if (largest < 0) {
                largest = 0;
            }
            FREEBLOCK* found = 0;
            if (!(flags & MEMF_FROMTOP)) {
                FREEBLOCK* walk = head->nextfree;
                for (;;) {
                    if (largest < walk->size - MEMBLOCKSIZE) {
                        if (walk->signature == MEMSIG_SENTINEL) {
                            break;
                        }
                        found = walk;
                        largest = found->size - MEMBLOCKSIZE;
                    }
                    walk = walk->nextfree;
                }
            } else {
                FREEBLOCK* walk = head->prevfree;
                for (;;) {
                    if (largest < walk->size - MEMBLOCKSIZE) {
                        if (walk->signature == MEMSIG_SENTINEL) {
                            break;
                        }
                        found = walk;
                        largest = found->size - MEMBLOCKSIZE;
                    }
                    walk = walk->prevfree;
                }
            }
            block = found;
        } else {
            FREEBLOCK* walk = head;
            if (!(flags & MEMF_FROMTOP)) {
                do {
                    walk = walk->nextfree;
                } while (walk->size < need);
            } else {
                do {
                    walk = walk->prevfree;
                } while (walk->size < need);
            }
            block = walk->signature != MEMSIG_SENTINEL ? walk : 0;
        }
        if (block) {
            // Take it out of the free list and place the aligned data in it, at its start or at its end.
            FREEBLOCK* prevfree = block->prevfree;
            FREEBLOCK* nextfree = block->nextfree;
            MEMBLOCK* rest = 0;
            int blocksize = block->size;
            prevfree->nextfree = nextfree;
            nextfree->prevfree = prevfree;
            block->signature = MEMSIG_USED;
            block->type &= ~MEMTYPE_FREE;
            MEMBLOCK save;
            save.next = block->next;
            save.prev = block->prev;
            if (flags & MEMF_FROMTOP) {
                result = reinterpret_cast<char*>(
                    ((reinterpret_cast<int>(block) + blocksize - length + offset) & ~blockmask) - offset);
                rest = reinterpret_cast<MEMBLOCK*>(block);
            } else {
                char* start = reinterpret_cast<char*>(block) + (blockmask + sizeof(MEMBLOCK));
                result = reinterpret_cast<char*>(((reinterpret_cast<int>(start) + offset) & ~blockmask) - offset);
            }
            // From here on, block is the one that is handed out.
            block = reinterpret_cast<FREEBLOCK*>(reinterpret_cast<MEMBLOCK*>(result) - 1);
            block->next = save.next;
            block->prev = save.prev;
            // The smallest rest worth keeping as a free block: it has to hold a FREEBLOCK.
            if (blocksize - need > alignmask + 48) {
                if (flags & MEMF_FROMTOP) {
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
            // Nothing shows what 0x400 is.
            flags |= mem->flags & (0x400 | MEMF_ENDMARK | MEMF_NAME);
            if (!name) {
                flags &= ~MEMF_NAME;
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
