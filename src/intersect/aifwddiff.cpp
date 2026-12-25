#ifdef SKIP_ASM
#pragma implementation "aifwddiff.h"
#include "gamevecdelete.h"
#endif
#include "intersect/aifwddiff.h"
#ifdef SKIP_ASM
#include "render/vu0patch.h"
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
    release();
}
#endif

INCLUDE_ASM("intersect/aifwddiff", allocate__8cBxCacheii);
#ifdef SKIP_ASM
void cBxCache::allocate(int numSlots, int slotSize)
{
    release();
    SlotSize = slotSize;
    NumSlots = numSlots;
    Data = new ("CacheBuffer", 0) char[numSlots * slotSize];
    Slots = new ("CacheHits", 0) tBxCacheSlot[numSlots];
    for (int i = 0; i < NumSlots; i++) {
        Slots[i].Hits = 0;
        Slots[i].LastHits = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", release__8cBxCache);
#ifdef SKIP_ASM
void cBxCache::release()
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

INCLUDE_ASM("intersect/aifwddiff", ageHits__8cBxCache);
#ifdef SKIP_ASM
void cBxCache::ageHits()
{
    for (int i = 0; i < NumSlots; i++) {
        int hits = Slots[i].Hits;
        Slots[i].Hits = 0;
        Slots[i].LastHits = hits - 1;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the hits of a slot are counted up to here.
enum { MAX_CACHE_HITS = 2000000000 };
#endif

INCLUDE_ASM("intersect/aifwddiff", takeSlot__8cBxCache);
#ifdef SKIP_ASM
char* cBxCache::takeSlot()
{
    int fewestHits = MAX_CACHE_HITS;
    tBxCacheSlot* slots = Slots;
    int leastUsed = 0;
    int i;
    tBxCacheSlot* slot = slots;
    for (i = 0; i < NumSlots; i++) {
        int hits = slot->LastHits + slot->Hits;
        if (hits <= 0) {
            break;
        }
        if (hits < fewestHits) {
            fewestHits = hits;
            leastUsed = i;
        }
        slot++;
    }
    if (i >= NumSlots) {
        i = leastUsed;
    }
    slots[i].Hits = 2; // enough to stay in use through the next ageHits
    return i * SlotSize + Data;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", countHit__8cBxCachei);
#ifdef SKIP_ASM
void cBxCache::countHit(int slot)
{
    if (slot >= 0 && slot < NumSlots) {
        if (Slots[slot].Hits < MAX_CACHE_HITS) {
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

INCLUDE_ASM("intersect/aifwddiff", Init__15cAIFwdDiffCachei);
#ifdef SKIP_ASM
// Makes room for count patches, all of them free.
void cAIFwdDiffCache::Init(int count)
{
    allocate(count, sizeof(tAIFwdDiff));
    tAIFwdDiff* diff = reinterpret_cast<tAIFwdDiff*>(Data);
    for (int i = 0; i < NumSlots; i++, diff++) {
        diff->mPatch = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", GetFwdDiff__15cAIFwdDiffCachePC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
// Returns the patch's cached forward differences; a patch that isn't there takes the least used slot (SSX 3's
// GetFwdDiff).
void cAIFwdDiffCache::GetFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff)
{
    tAIFwdDiff* entry = reinterpret_cast<tAIFwdDiff*>(Data);
    int i;
    for (i = 0; i < NumSlots; i++, entry++) {
        if (entry->mPatch == patch) {
            countHit(i);
            break;
        }
    }
    if (i < NumSlots) {
        *diff = entry;
        return;
    }
    entry = reinterpret_cast<tAIFwdDiff*>(takeSlot());
    entry->mPatch = patch;
    gPatchTessellator.LoadBasis(&patch->m_fBm0);
    InitializeCache(entry);
    gPatchTessellator.GetVi1(); // only to wait until the VU0 is done
    gPatchTessellator.ReadResults(entry->mVertex[0]);
    *diff = entry;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", InitializeCache__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// Marks every cell of the patch as not yet computed (SSX 3's InitializeCache).
void cAIFwdDiffCache::InitializeCache(tAIFwdDiff* diff)
{
    tAIFwdInfo* info = &diff->mInfo[0][0];
    int n = 80; // the loops run once more than n: 9 by 9 cells, then 3 by 3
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

INCLUDE_ASM("intersect/aifwddiff", takeDiff__15cAIFwdDiffCache);

INCLUDE_ASM("intersect/aifwddiff", getDiffs__15cAIFwdDiffCache);

INCLUDE_RODATA("intersect/aifwddiff", _vt$15cAIFwdDiffCache);

INCLUDE_RODATA("intersect/aifwddiff", _vt$8cBxCache);

INCLUDE_ASM("intersect/aifwddiff", __tf15cAIFwdDiffCache);

INCLUDE_ASM("intersect/aifwddiff", getNumSlots__8cBxCache);

INCLUDE_ASM("intersect/aifwddiff", getData__8cBxCache);

INCLUDE_ASM("intersect/aifwddiff", __tf8cBxCache);

INCLUDE_ASM("intersect/aifwddiff", func_00252168__FPv);

INCLUDE_ASM("intersect/aifwddiff", func_002521A8__FPv);
