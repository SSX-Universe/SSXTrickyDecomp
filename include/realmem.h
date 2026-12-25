#ifndef REALMEM_H
#define REALMEM_H

// The game's side of memory: its pool, and operator new. EA's own functions are in realmemlib.h.
#include "realmemlib.h"

#ifdef __cplusplus
extern "C" {
#endif
// The pool the game's own allocator hands blocks out of (gBlockMan, a cBlockMan: bx/blockman.h).
struct tMemPool;

// Allocates from the pool. Returns 0 when it has no block left that is big enough. Descriptive name. Every caller gives
// 0 for the file and the line, which are named after SSX 3's PSP version.
void* MemPool_Alloc(struct tMemPool* pool, int size, int flags, const char* name, const char* file,
                    int line);

// Returns a block to the pool. Descriptive name.
void MemPool_Free(struct tMemPool* pool, void* memory);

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

// The flags that operator new adds to the library's (MEMF_... in realmemlib.h). Descriptive names. 0x10000000 is also
// passed once (MeshAnimFrames), but nothing reads it.
#define MEMF_LIBRARY 0x3FFFFFF  // the bits that REAL__MEM_alloc gets
#define MEMF_MAYFAIL 0x20000000 // the caller goes on without the block; read by CreateGridMesh only
#define MEMF_POOL 0x40000000    // from the game's pool, not from the library
#define MEMF_ZERO 0x80000000    // filled with zeros, not with 0xDEADC0DE

// Both forms allocate from the game's pool (MEMF_POOL) or from REAL, and fill the block:
// with zeros (MEMF_ZERO), otherwise with 0xDEADC0DE (new) or 0xDEADC0ED (new[]), so
// uninitialised reads show up. Inline, as in retail. Each has the code itself, as the two forms of delete have
// (gamedelete.h). Through a shared helper cFE3DState::createButtons falls from a match to 94.0%, the only function that
// tells the two apart, and only for new: nothing shows it for new[], which follows delete[] here.
inline void* operator new(unsigned int size, const char* name, int flags)
{
    void* block;
    if (flags & MEMF_POOL) {
        block = MemPool_Alloc(&gBlockMan, size, flags, name, 0, 0);
    } else {
        block = REAL__MEM_alloc(name, size, flags & MEMF_LIBRARY);
    }
    if (block) {
        if (flags & MEMF_ZERO) {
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
    if (flags & MEMF_POOL) {
        block = MemPool_Alloc(&gBlockMan, size, flags, name, 0, 0);
    } else {
        block = REAL__MEM_alloc(name, size, flags & MEMF_LIBRARY);
    }
    if (block) {
        if (flags & MEMF_ZERO) {
            MEM_fill(block, 0, size);
        } else {
            MEM_fill(block, 0xDEADC0ED, size);
        }
    }
    return block;
}
#endif

#endif /* REALMEM_H */
