#ifndef REALMEM_H
#define REALMEM_H

// The game's side of memory: its pool, and operator new. EA's own functions are in realmemlib.h.
#include "realmemlib.h"

#ifdef __cplusplus
extern "C" {
#endif
// The pool the game's own allocator hands blocks out of (gBlockMan, a cBlockMan: bx/blockman.h).
struct tMemPool;

// Allocates from the pool. Returns 0 when it has no block left that is big enough. Descriptive name.
void* MemPool_Alloc(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);

// Returns a block to the pool. Descriptive name.
void MemPool_Free(struct tMemPool* pool, void* block);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "bx/blockman.h"
#include "string.h"

// Whether the block lies in the pool.
// Descriptive name: isInPool.
static inline int isInPool(const tMemPool* pool, const void* block)
{
    int offset = reinterpret_cast<int>(block) - pool->Start;
    return offset > 0 && offset < pool->Size;
}

// Both forms allocate from the game's pool (bit 0x40000000 of flags) or from REAL (the low 26 bits are its flags), and fill
// the block: with zeros if the sign bit of flags is set, otherwise with 0xDEADC0DE (new) or 0xDEADC0ED (new[]), so
// uninitialised reads show up. Inline, as in retail. Each has the code itself, as the two forms of delete have
// (gamedelete.h). Through a shared helper cFE3DState::createButtons falls from a match to 94.0%, the only function that
// tells the two apart, and only for new: nothing shows it for new[], which follows delete[] here.
inline void* operator new(unsigned int size, const char* name, int flags)
{
    void* block;
    if (flags & 0x40000000) {
        block = MemPool_Alloc(&gBlockMan, size, flags, name, 0, 0);
    } else {
        block = REAL__MEM_alloc(name, size, flags & 0x3FFFFFF);
    }
    if (block) {
        if (flags & 0x80000000) {
            MEM_fill(block, 0, size);
        } else {
            MEM_fill(block, 0xDEADC0DE, size);
        }
    }
    return block;
}

inline void* operator new[](unsigned int size, const char* name, int flags)
{
    void* block;
    if (flags & 0x40000000) {
        block = MemPool_Alloc(&gBlockMan, size, flags, name, 0, 0);
    } else {
        block = REAL__MEM_alloc(name, size, flags & 0x3FFFFFF);
    }
    if (block) {
        if (flags & 0x80000000) {
            MEM_fill(block, 0, size);
        } else {
            MEM_fill(block, 0xDEADC0ED, size);
        }
    }
    return block;
}
#endif

#endif /* REALMEM_H */
