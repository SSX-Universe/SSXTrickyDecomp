#include "intersect/aifwddiff.h"
#include "realmem.h"

INCLUDE_ASM("intersect/aifwddiff", __8cBxCache);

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

INCLUDE_ASM("intersect/aifwddiff", func_00251EF8);

INCLUDE_ASM("intersect/aifwddiff", func_00251F50);

INCLUDE_ASM("intersect/aifwddiff", func_00252028);

INCLUDE_ASM("intersect/aifwddiff", func_002520A0);

INCLUDE_ASM("intersect/aifwddiff", func_002520C0);

INCLUDE_ASM("intersect/aifwddiff", __tf15cAIFwdDiffCache);

INCLUDE_ASM("intersect/aifwddiff", func_00252118);

INCLUDE_ASM("intersect/aifwddiff", func_00252120);

INCLUDE_ASM("intersect/aifwddiff", __tf8cBxCache);

INCLUDE_ASM("intersect/aifwddiff", func_00252168);

INCLUDE_ASM("intersect/aifwddiff", func_002521A8);
