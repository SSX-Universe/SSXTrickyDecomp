#ifndef REALMEM_H
#define REALMEM_H

// Memory functions of EA's REAL library (plain C).
#ifdef __cplusplus
extern "C" {
#endif
int func_002CE2C0(const void* data, int size, int flags);
int func_002CD790(void);
int MEM_tailsize(int type);
int func_002CD9B0(void* data);
int func_002CDA10(void* data);

// Allocates size bytes from the pool; name is the debug name for the memory tracker.
void* REAL__MEM_alloc(const char* name, int size, int flags);
int REAL__MEM_free(void* block);

// The pool the game's own allocator hands blocks out of (D_00345E48, 0x1C0 bytes of its header unknown). Only the
// start and size of the pool's range are known.
struct tMemPool {
    /* 0x0 */ int Start;
    /* 0x4 */ int Size;
};
extern struct tMemPool D_00345E48;

// Allocates from the pool (unnamed in the pool's header; 0x0023D3B0).
void* MemPool_Alloc(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);

// Returns a block to the pool (unnamed; 0x0023D420).
void func_0023D420(struct tMemPool* pool, void* block);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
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
// (gamedelete.h). Through a shared helper cFE3DState::func_002719C0 falls from a match to 94.0%, the only function that tells the
// two apart, and only for new: nothing shows it for new[], which follows delete[] here.
inline void* operator new(unsigned int size, const char* name, int flags)
{
    void* block;
    if (flags & 0x40000000) {
        block = MemPool_Alloc(&D_00345E48, size, flags, name, 0, 0);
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
        block = MemPool_Alloc(&D_00345E48, size, flags, name, 0, 0);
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
