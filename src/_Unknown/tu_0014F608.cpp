#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"

// Placeholder types based on the allocation labels and the three independent link fields.
// descriptive name
struct tOverlap {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ tOverlap* Next;
    /* 0x10 */ tOverlap* Previous;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ tOverlap* NextFree;
    /* 0x1C */ int Unknown1C;
};

// descriptive name
class tOverlapPool {
public:
    tOverlapPool(int count);
    ~tOverlapPool();
    tOverlap* func_0014F720();
    void func_0014F740(tOverlap* item);
    tOverlap* func_0014F760(int index);
    int func_0014F770(tOverlap* item);

    /* 0x00 */ int Capacity;
    /* 0x04 */ int Used;
    /* 0x08 */ tOverlap* Items;
    /* 0x0C */ tOverlap* Free;
};

// descriptive name
class tOverlapList {
public:
    void func_0014F780(tOverlap* item);
    void func_0014F7A8(tOverlap* item);
    void func_0014F7E0(tOverlap* item);

    /* 0x00 */ tOverlap* First;
    /* 0x04 */ tOverlap* Last;
};

// descriptive name
class tOverlapIndexPool {
public:
    tOverlapIndexPool(int count);
    ~tOverlapIndexPool();
    int func_0014F920();
    void func_0014F940(int index);

    /* 0x00 */ int Capacity;
    /* 0x04 */ int Used;
    /* 0x08 */ int* Indices;
};

// descriptive name
class tOverlapManager {
public:
    tOverlapManager();

    /* 0x00 */ int Capacity;
    /* 0x04 */ tOverlapIndexPool Indices;
    /* 0x10 */ tOverlapPool Pool;
    /* 0x20 */ char Unknown20[8];
    /* 0x28 */ unsigned char* Flags;
};
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", __12tOverlapPooli);
#ifdef SKIP_ASM
tOverlapPool::tOverlapPool(int count)
{
    Capacity = count;
    Used = 0;
    Items = new ("Overlaps", 0) tOverlap[count];
    Free = Items;
    for (int i = 0; i < Capacity - 1; i++) {
        Items[i].NextFree = Items + i + 1;
    }
    Items[Capacity - 1].NextFree = 0;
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
tOverlap* tOverlapPool::func_0014F720()
{
    tOverlap* item = Free;
    Used++;
    Free = item->NextFree;
    return item;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F740__12tOverlapPoolP8tOverlap);
#ifdef SKIP_ASM
void tOverlapPool::func_0014F740(tOverlap* item)
{
    Used--;
    item->NextFree = Free;
    Free = item;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F760__12tOverlapPooli);
#ifdef SKIP_ASM
tOverlap* tOverlapPool::func_0014F760(int index)
{
    return &Items[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F770__12tOverlapPoolP8tOverlap);
#ifdef SKIP_ASM
int tOverlapPool::func_0014F770(tOverlap* item)
{
    return item - Items;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F780__12tOverlapListP8tOverlap);
#ifdef SKIP_ASM
// 88.3%, see doc/problematic_functions.md
void tOverlapList::func_0014F780(tOverlap* item)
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

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F7A8__12tOverlapListP8tOverlap);
#ifdef SKIP_ASM
void tOverlapList::func_0014F7A8(tOverlap* item)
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

INCLUDE_ASM("_Unknown/tu_0014F608", func_0014F7E0__12tOverlapListP8tOverlap);
#ifdef SKIP_ASM
void tOverlapList::func_0014F7E0(tOverlap* item)
{
    tOverlap* next = item->Next;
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
// 88.3%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_0014F608", __15tOverlapManager);
#ifdef SKIP_ASM
tOverlapManager::tOverlapManager() : Indices(256), Pool(256)
{
    Capacity = 256;
    Flags = new ("OverlapFlags", 0) unsigned char[0x1FE00];
    MEM_fill(Flags, 0, 0x1FE00);
}
#endif
