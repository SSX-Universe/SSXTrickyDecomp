#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "object/broadphasebox.h"
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", __12tOverlapPooli);
#ifdef SKIP_ASM
tOverlapPool::tOverlapPool(int count)
{
    Capacity = count;
    Used = 0;
    Items = new ("Overlaps", 0) cBroadPhasePair[count];
    Free = Items;
    for (int i = 0; i < Capacity - 1; i++) {
        Items[i].NextActive = Items + i + 1;
    }
    Items[Capacity - 1].NextActive = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", _$_12tOverlapPool);
#ifdef SKIP_ASM
tOverlapPool::~tOverlapPool()
{
    if (Items) {
        delete[] Items;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F720__12tOverlapPool);
#ifdef SKIP_ASM
cBroadPhasePair* tOverlapPool::func_0014F720()
{
    cBroadPhasePair* item = Free;
    Used++;
    Free = item->NextActive;
    return item;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F740__12tOverlapPoolP15cBroadPhasePair);
#ifdef SKIP_ASM
void tOverlapPool::func_0014F740(cBroadPhasePair* item)
{
    Used--;
    item->NextActive = Free;
    Free = item;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F760__12tOverlapPooli);
#ifdef SKIP_ASM
cBroadPhasePair* tOverlapPool::func_0014F760(int index)
{
    return &Items[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F770__12tOverlapPoolP15cBroadPhasePair);
#ifdef SKIP_ASM
int tOverlapPool::func_0014F770(cBroadPhasePair* item)
{
    return item - Items;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F780__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void tOverlapList::func_0014F780(tBroadPhaseEdge* item)
{
    if (Last) {
        Last->Next = item;
    } else {
        First = item;
    }
    item->Previous = Last;
    item->Next = 0;
    Last = item;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F7A8__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void tOverlapList::func_0014F7A8(tBroadPhaseEdge* item)
{
    if (item->Previous) {
        item->Previous->Next = item->Next;
    } else {
        First = item->Next;
    }
    if (item->Next) {
        item->Next->Previous = item->Previous;
    } else {
        Last = item->Previous;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F7E0__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void tOverlapList::func_0014F7E0(tBroadPhaseEdge* item)
{
    tBroadPhaseEdge* next = item->Next;
    if (next->Next) {
        next->Next->Previous = item;
    } else {
        Last = item;
    }
    if (item->Previous) {
        item->Previous->Next = next;
    } else {
        First = next;
    }
    item->Next = next->Next;
    next->Previous = item->Previous;
    item->Previous = next;
    next->Next = item;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", __17tOverlapIndexPooli);
#ifdef SKIP_ASM
tOverlapIndexPool::tOverlapIndexPool(int count)
{
    Capacity = count;
    Used = 0;
    Indices = new ("OverlapIndex", 0) int[Capacity];
    for (int i = 0; i < Capacity; i++) {
        Indices[i] = i;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", _$_17tOverlapIndexPool);
#ifdef SKIP_ASM
tOverlapIndexPool::~tOverlapIndexPool()
{
    if (Indices) {
        delete[] Indices;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F920__17tOverlapIndexPool);
#ifdef SKIP_ASM
int tOverlapIndexPool::func_0014F920()
{
    return Indices[Used++];
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F940__17tOverlapIndexPooli);
#ifdef SKIP_ASM
void tOverlapIndexPool::func_0014F940(int index)
{
    Indices[--Used] = index;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", __12cAIUnknown30);
#ifdef SKIP_ASM
cAIUnknown30::cAIUnknown30() : Indices(256), Pool(256)
{
    Capacity = 256;
    Overlaps = new ("OverlapFlags", 0) tBoxOverlap[256 * 255 / 2];
    MEM_fill(Overlaps, 0, 256 * 255 / 2 * sizeof(tBoxOverlap));
}
#endif
