#ifndef INTERSECT_AIFWDDIFF_H
#define INTERSECT_AIFWDDIFF_H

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
    int func_00252118();
    char* func_00252120();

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
    void func_00251EF8(int count);
    void func_00251F50(const tPatchRecord* patch, tAIFwdDiff** diff);
    void func_00252028(tAIFwdDiff* diff);
    tAIFwdDiff* func_002520A0();
    tAIFwdDiff* func_002520C0();
};

#endif /* INTERSECT_AIFWDDIFF_H */
