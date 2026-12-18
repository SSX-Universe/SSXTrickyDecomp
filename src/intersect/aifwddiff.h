#ifndef INTERSECT_AIFWDDIFF_H
#define INTERSECT_AIFWDDIFF_H

#include "common.h"

// Frees a block from the game's allocator (unnamed; 0x0014A040, what `delete[]` of a plain array calls).
void func_0014A040(void* block);

// One slot of a cBxCache (the cache's bookkeeping; the data it describes is in the cache's buffer). Size 0x8.
struct tBxCacheSlot {
    /* 0x0 */ int Hits; // the string tag of its allocation is "CacheHits"
    /* 0x4 */ int Unknown4;
};

// A cache of fixed-size entries (the base of the AI's forward-difference cache). Size 0x14.
class cBxCache {
public:
    cBxCache();
    virtual ~cBxCache();
    void func_00251C20(int numSlots, int slotSize);
    void func_00251D18();
    void func_00251D70();
    char* func_00251DB8();
    void func_00251E60(int slot);

    /* 0x00 */ int NumSlots;
    /* 0x04 */ int SlotSize;
    /* 0x08 */ tBxCacheSlot* Slots;
    /* 0x0C */ char* Data;
    // vtable pointer at 0x10
};

// The cache of the AI's forward differences (SSX 3 name). Tricky's holds no members of its own.
class cAIFwdDiffCache : public cBxCache {
public:
    cAIFwdDiffCache();
    virtual ~cAIFwdDiffCache();
};

#endif /* INTERSECT_AIFWDDIFF_H */
