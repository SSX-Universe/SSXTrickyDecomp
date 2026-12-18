#include "intersect/aifwddiff.h"
#include "realmem.h"

INCLUDE_ASM("intersect/aifwddiff", _$_8cBxCache);
#ifdef SKIP_ASM
cBxCache::~cBxCache()
{
    func_00251D18();
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251C20__8cBxCacheii);
#ifdef SKIP_ASM
// 89%, see doc/problematic_functions.md
void cBxCache::func_00251C20(int numSlots, int slotSize)
{
    func_00251D18();
    SlotSize = slotSize;
    NumSlots = numSlots;
    Data = new ("CacheBuffer", 0) char[numSlots * slotSize];
    Slots = new ("CacheHits", 0) tBxCacheSlot[numSlots];
    for (int i = 0; i < NumSlots; i++) {
        Slots[i].Unknown4 = 0;
        Slots[i].Hits = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251D18__8cBxCache);
#ifdef SKIP_ASM
void cBxCache::func_00251D18()
{
    if (Slots) {
        func_0014A040(Slots);
    }
    if (Data) {
        func_0014A040(Data);
    }
    NumSlots = 0;
    SlotSize = 0;
    Slots = 0;
    Data = 0;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_00251D70__8cBxCache);
#ifdef SKIP_ASM
// 74%, see doc/problematic_functions.md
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
// Picks the entry to reuse: the first free one (hits + unknown <= 0), else the one with the smallest sum. Marks it
// used and returns its data.
// 79%, see doc/problematic_functions.md
char* cBxCache::func_00251DB8()
{
    tBxCacheSlot* slots = Slots;
    int count = NumSlots;
    char* data = Data;
    int best = 0;
    int smallest = 2000000000;
    int i;
    for (i = 0; i < count; i++) {
        int sum = slots[i].Unknown4 + slots[i].Hits;
        if (sum <= 0) {
            break;
        }
        if (sum < smallest) {
            smallest = sum;
            best = i;
        }
    }
    if (i >= count) {
        i = best;
    }
    slots[i].Hits = 2;
    return i * SlotSize + data;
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
