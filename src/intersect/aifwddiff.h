#ifndef INTERSECT_AIFWDDIFF_H
#define INTERSECT_AIFWDDIFF_H

// The inline functions have out-of-line copies in intersect/aifwddiff (#pragma implementation in the .cpp).
#pragma interface

#include "common.h"
#include "math/vector.h"

struct tPatchRecord;

// One cell of the AI's forward-difference cache (SSX 3 name and layout). Size 0x40.
struct tAIFwdInfo {
    /* 0x00 */ t4Vector mNorm0;
    /* 0x10 */ t4Vector mNorm1;
    /* 0x20 */ t4Vector mMin;
    /* 0x30 */ t4Vector mMax;
};

// A patch's cached forward differences (SSX 3 name; cWorldIntersectType::IsPatchInt shows the three tables). Size
// 0x1CD0.
struct tAIFwdDiff {
    /* 0x0000 */ const tPatchRecord* mPatch; // the patch it belongs to; 0 while free (SSX 3 keeps a key here)
    /* 0x0004 */ char Unknown0004[0xC];
    /* 0x0010 */ t4Vector mVertex[10][10];
    /* 0x0650 */ tAIFwdInfo mInfo[9][9];
    /* 0x1A90 */ tAIFwdInfo mLowInfo[3][3];
};

// One slot of a cBxCache (the cache's bookkeeping; the data it describes is in the cache's buffer). Size 0x8.
struct tBxCacheSlot {
    /* 0x0 */ int Hits; // the string tag of its allocation is "CacheHits"
    /* 0x4 */ int LastHits; // descriptive name: the hits of the period before, less one
};

// A cache of fixed-size entries (the base of the AI's forward-difference cache). Size 0x14.
class cBxCache {
public:
    cBxCache();
    virtual ~cBxCache();
    // Descriptive name: Allocates the cache's slots and their data.
    void allocate(int numSlots, int slotSize);
    // Descriptive name: Frees the cache's slots and data.
    void release();
    // Descriptive name: Moves each slot's hit count to the last period's and starts counting from 0 again.
    void ageHits();
    // Descriptive name: Returns the data of an unused slot, or of the one with the fewest hits, and marks it used.
    char* takeSlot();
    // Descriptive name: Adds a hit to a slot, up to a limit.
    void countHit(int slot);
    // Descriptive name: Returns the slots' data.
    char* getData() { return Data; }
    // Descriptive name: Returns the number of slots.
    int getNumSlots() { return NumSlots; }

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
    void Init(int count);
    void GetFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff);
    void InitializeCache(tAIFwdDiff* diff);
    // Descriptive name: Returns the cache's entries.
    tAIFwdDiff* getDiffs() { return reinterpret_cast<tAIFwdDiff*>(Data); }
    // Descriptive name: Returns the entry to reuse next, as a tAIFwdDiff.
    tAIFwdDiff* takeDiff() { return reinterpret_cast<tAIFwdDiff*>(takeSlot()); }
};

#endif /* INTERSECT_AIFWDDIFF_H */
