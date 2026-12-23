#include "intersect/aifwddiff.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00256188.h"
#include "intersect/worldline.h"
#endif
#include "realmem.h"

INCLUDE_ASM("intersect/aifwddiff", __8cBxCache);
#ifdef SKIP_ASM
cBxCache::cBxCache()
{
    NumSlots = 0;
    SlotSize = 0;
    Data = 0;
    Slots = 0;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", _$_8cBxCache);
#ifdef SKIP_ASM
cBxCache::~cBxCache()
{
    func_00251D18();
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251C20__8cBxCacheii);
#ifdef SKIP_ASM
void cBxCache::func_00251C20(int numSlots, int slotSize)
{
    func_00251D18();
    SlotSize = slotSize;
    NumSlots = numSlots;
    Data = new ("CacheBuffer", 0) char[numSlots * slotSize];
    Slots = new ("CacheHits", 0) tBxCacheSlot[numSlots];
    for (int i = 0; i < NumSlots; i++) {
        Slots[i].Hits = 0;
        Slots[i].Unknown4 = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251D18__8cBxCache);
#ifdef SKIP_ASM
void cBxCache::func_00251D18()
{
    if (Slots) {
        delete[] Slots;
    }
    if (Data) {
        delete[] Data;
    }
    NumSlots = 0;
    SlotSize = 0;
    Slots = 0;
    Data = 0;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251D70__8cBxCache);
#ifdef SKIP_ASM
void cBxCache::func_00251D70()
{
    for (int i = 0; i < NumSlots; i++) {
        int hits = Slots[i].Hits;
        Slots[i].Hits = 0;
        Slots[i].Unknown4 = hits - 1;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251DB8__8cBxCache);
#ifdef SKIP_ASM
char* cBxCache::func_00251DB8()
{
    int smallest = 2000000000;
    tBxCacheSlot* slots = Slots;
    int best = 0;
    int i;
    tBxCacheSlot* slot = slots;
    for (i = 0; i < NumSlots; i++) {
        int sum = slot->Unknown4 + slot->Hits;
        if (sum <= 0) {
            break;
        }
        if (sum < smallest) {
            smallest = sum;
            best = i;
        }
        slot++;
    }
    if (i >= NumSlots) {
        i = best;
    }
    slots[i].Hits = 2;
    return i * SlotSize + Data;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251E60__8cBxCachei);
#ifdef SKIP_ASM
void cBxCache::func_00251E60(int slot)
{
    if (slot >= 0 && slot < NumSlots) {
        if (Slots[slot].Hits <= 1999999999) {
            Slots[slot].Hits++;
        }
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", __15cAIFwdDiffCache);
#ifdef SKIP_ASM
cAIFwdDiffCache::cAIFwdDiffCache()
{
}
#endif

INCLUDE_ASM("intersect/aifwddiff", _$_15cAIFwdDiffCache);
#ifdef SKIP_ASM
cAIFwdDiffCache::~cAIFwdDiffCache()
{
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251EF8__15cAIFwdDiffCachei);
#ifdef SKIP_ASM
// Makes room for count patches, all of them free.
void cAIFwdDiffCache::func_00251EF8(int count)
{
    func_00251C20(count, sizeof(tAIFwdDiff));
    tAIFwdDiff* diff = reinterpret_cast<tAIFwdDiff*>(Data);
    for (int i = 0; i < NumSlots; i++, diff++) {
        diff->mPatch = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251F50__15cAIFwdDiffCachePC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
// Returns the patch's cached forward differences; a patch that isn't there takes the least used slot (SSX 3's
// GetFwdDiff).
void cAIFwdDiffCache::func_00251F50(const tPatchRecord* patch, tAIFwdDiff** diff)
{
    tAIFwdDiff* entry = reinterpret_cast<tAIFwdDiff*>(Data);
    int i;
    for (i = 0; i < NumSlots; i++, entry++) {
        if (entry->mPatch == patch) {
            func_00251E60(i);
            break;
        }
    }
    if (i < NumSlots) {
        *diff = entry;
        return;
    }
    entry = reinterpret_cast<tAIFwdDiff*>(func_00251DB8());
    entry->mPatch = patch;
    D_00346480.func_002576A8(&patch->m_fBm0);
    func_00252028(entry);
    D_00346480.func_00257780();
    D_00346480.func_00257708(entry->mVertex[0]);
    *diff = entry;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00252028__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// Marks every cell of the patch as not yet computed (SSX 3's InitializeCache).
void cAIFwdDiffCache::func_00252028(tAIFwdDiff* diff)
{
    tAIFwdInfo* info = &diff->mInfo[0][0];
    int n = 80;
    do {
        info->mNorm0.Vector.X = 1.0e10f;
        info->mNorm1.Vector.X = 1.0e10f;
        info->mMin.Vector.X = 1.0e10f;
        info++;
    } while (n-- > 0);
    info = &diff->mLowInfo[0][0];
    n = 8;
    do {
        info->mNorm0.Vector.X = 1.0e10f;
        info->mNorm1.Vector.X = 1.0e10f;
        info->mMin.Vector.X = 1.0e10f;
        info++;
    } while (n-- > 0);
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_002520A0__15cAIFwdDiffCache);
#ifdef SKIP_ASM
tAIFwdDiff* cAIFwdDiffCache::func_002520A0()
{
    return reinterpret_cast<tAIFwdDiff*>(func_00251DB8());
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_002520C0__15cAIFwdDiffCache);
#ifdef SKIP_ASM
tAIFwdDiff* cAIFwdDiffCache::func_002520C0()
{
    return reinterpret_cast<tAIFwdDiff*>(Data);
}
#endif

INCLUDE_RODATA("intersect/aifwddiff", _vt$15cAIFwdDiffCache);

INCLUDE_RODATA("intersect/aifwddiff", _vt$8cBxCache);

INCLUDE_ASM("intersect/aifwddiff", __tf15cAIFwdDiffCache);

INCLUDE_ASM("intersect/aifwddiff", func_00252118__8cBxCache);
#ifdef SKIP_ASM
int cBxCache::func_00252118()
{
    return NumSlots;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00252120__8cBxCache);
#ifdef SKIP_ASM
char* cBxCache::func_00252120()
{
    return Data;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", __tf8cBxCache);

INCLUDE_ASM("intersect/aifwddiff", func_00252168__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_00252168(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_002521A8__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_002521A8(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
