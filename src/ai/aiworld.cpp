// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "aiworld.h"
#endif
#include "ai/aiworld.h"
#include "camera/camera.h"
#include "math/eamath.h"
#include "intersect/aifwddiff.h"

extern cBxCache D_003464B0;

// Descriptive name.
static inline int getMin(const int& a, const int& b)
{
    return a < b ? a : b;
}

// Descriptive name.
static inline int getMax(const int& a, const int& b)
{
    return a < b ? b : a;
}

// Descriptive name.
static inline int clamp(int value, int low, int high)
{
    return value < low ? low : (high < value ? high : value);
}

// Descriptive name: the object with an id of the table, 0 for the id 0xFFFF.
static inline void* getObject(const cAIUnknownRefMan& man, int id)
{
    if (id == 0xFFFF) {
        return 0;
    }
    return man.Table->Objects[id];
}

// Descriptive name: the number of the grid cell at a column and row, both kept inside the grid.
static inline int getCell(const cAIUnknownRefMan& man, int x, int y)
{
    x = clamp(x, 0, man.Table->Unknown2C - 1);
    y = clamp(y, 0, man.Table->Unknown30 - 1);
    return y * man.Table->Unknown2C + x;
}

INCLUDE_ASM("ai/aiworld", func_00115DB8__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00115DB8(cAIWorld* world)
{
    world->func_00115DF0();
}
#endif

INCLUDE_ASM("ai/aiworld", func_00115DC0__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00115DC0(cAIWorld* world)
{
    world->func_00115DF0();
    func_00115FE8(world);
}
#endif

INCLUDE_ASM("ai/aiworld", func_00115DE8__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00115DE8(cAIWorld* world)
{
    world->func_00115DF0();
}
#endif

INCLUDE_ASM("ai/aiworld", func_00115DF0__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::func_00115DF0()
{
    tAIWorldEntry* entry = Entries;
    int* slot = Slots;
    for (int i = 0; i < 0x6C; i++) {
        entry->Object = 0;
        entry->Count = 0;
        entry->Flag = 0;
        *slot = -1;
        entry++;
        slot++;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", update__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::update()
{
    D_003464B0.func_00251D70();
    int i;
    for (i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        D_00337C58->Unknown730->Unknown1C->Boarders[i]->func_0011D438();
    }
    int count = D_00337C58->Unknown730->Unknown1C->Unknown88;
    int useCamera = 0;
    for (i = 0; i < count; i++) {
        if (D_00337C58->Unknown730->Unknown1C->Boarders[i]->Unknown42C != D_00337C58->Unknown730->Unknown1C->Boarders[i]->Unknown16C) {
            break;
        }
        if (D_00337C58->Unknown730->Unknown1C->CurrentAIState < 2) {
            useCamera = 1;
            break;
        }
    }
    if (i < count) {
        func_001162C0();
        for (i = 0; i < count; i++) {
            func_001160F8(D_00337C58->Unknown730->Unknown1C->Boarders[i]->Unknown140);
        }
        if (useCamera) {
            func_001160F8(t4Vector(D_00337C58->Unknown730->Views[0].Unknown10->func_00173C18()->Unknown00, 1.0f));
        }
        func_001162F8();
    }
}
#endif

INCLUDE_ASM("ai/aiworld", func_00115FE8__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00115FE8(cAIWorld* world)
{
    int i = 0;
    if (i < D_00337C58->Unknown730->Unknown1C->Unknown88) {
        do {
            D_00337C58->Unknown730->Unknown1C->Boarders[i]->Unknown42C = -1;
            i++;
        } while (i < D_00337C58->Unknown730->Unknown1C->Unknown88);
    }
    int count = D_00346488.Resolver.RefMan.Header->Count;
    for (int j = 0; j < count; j++) {
        cAIUnknownRefItem* item = D_00346488.Resolver.RefMan.func_00254A28(j);
        int flags = item->UnknownE8 & 0xFFFF0000;
        flags |= flags >> 16;
        item->UnknownE8 = flags | 2;
        if (item->UnknownE4) {
            delete item->UnknownE4;
            item->UnknownE4 = 0;
        }
    }
    func_00149A88();
}
#endif

INCLUDE_ASM("ai/aiworld", func_001160F8__8cAIWorldRC6t4vect);
#ifdef SKIP_ASM
// 79.9%, see doc/problematic_functions.md
void cAIWorld::func_001160F8(const t4vect& position)
{
    int maxX = 0;
    int maxY = 0;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    cAIUnknownRefTable* table = D_00346488.Resolver.RefMan.Table;
    int x = EA::Math::floatToInt((position.Vector.X - table->Unknown04 + table->Unknown28) / table->Unknown28);
    int y = EA::Math::floatToInt((position.Vector.Y - table->Unknown08 + table->Unknown28) / table->Unknown28);
    if (maxX < x) {
        maxX = x;
    }
    if (x - 2 < minX) {
        minX = x - 2;
    }
    if (maxY < y) {
        maxY = y;
    }
    if (y - 2 < minY) {
        minY = y - 2;
    }
    if (table->Unknown2C - 1 < maxX) {
        maxX = table->Unknown2C - 1;
    }
    if (minX < 0) {
        minX = 0;
    }
    if (table->Unknown30 - 1 < maxY) {
        maxY = table->Unknown30 - 1;
    }
    if (minY < 0) {
        minY = 0;
    }
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            func_00116420(getCell(D_00346488.Resolver.RefMan, i, j));
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", func_001162C0__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::func_001162C0()
{
    for (int i = 0; i < 0x6C; i++) {
        if (Entries[i].Object) {
            Entries[i].Count--;
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", func_001162F8__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::func_001162F8()
{
    tAIWorldEntry* e = Entries;
    int* slot = Slots;
    int n = 0x6B;
    do {
        void* object = e->Object;
        n--;
        if (object) {
            if (e->Flag) {
                func_0025FED0(&D_00346488.Resolver.RefMan, object);
                e->Flag = 0;
            } else if (e->Count <= 0) {
                func_00260108(&D_00346488.Resolver.RefMan, object);
                e->Object = 0;
                *slot = -1;
            }
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", func_001163A0__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::func_001163A0()
{
    tAIWorldEntry* e = Entries;
    int* slot = Slots;
    int n = 0x6B;
    do {
        void* object = e->Object;
        n--;
        if (object) {
            func_00260108(&D_00346488.Resolver.RefMan, object);
            e->Object = 0;
            *slot = -1;
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", func_00116420__8cAIWorldi);
#ifdef SKIP_ASM
void cAIWorld::func_00116420(int id)
{
    void* object = getObject(D_00346488.Resolver.RefMan, id);
    if (object) {
        tAIWorldEntry* freeEntry = 0;
        int* freeSlot = 0;
        tAIWorldEntry* entry = Entries;
        int* slot = Slots;
        for (int i = 0; i < 0x6C; i++) {
            if (entry->Object == object) {
                entry->Count = 1;
                return;
            }
            if (!freeEntry && !entry->Object) {
                freeEntry = entry;
                freeSlot = slot;
            }
            entry++;
            slot++;
        }
        *freeSlot = id;
        freeEntry->Object = object;
        freeEntry->Count = 1;
        freeEntry->Flag = 1;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", writeToReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIWorld::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Slots), 0x1B0);
}
#endif

INCLUDE_ASM("ai/aiworld", readFromReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
// 97.9%, see doc/problematic_functions.md
void cAIWorld::readFromReplayFrame(cBxReplayFrame* data)
{
    func_001163A0();
    func_00115FE8(this);
    data->read(reinterpret_cast<char*>(Slots), sizeof(Slots));
    int* slot = Slots;
    tAIWorldEntry* entry = Entries;
    for (int i = 0; i < 0x6C; i++) {
        if (*slot != -1) {
            void* object = getObject(D_00346488.Resolver.RefMan, *slot);
            entry->Object = object;
            entry->Count = 1;
            func_00260060(&D_00346488.Resolver.RefMan, object);
            entry->Flag = 0;
        } else {
            entry->Object = 0;
            entry->Count = 0;
            entry->Flag = 0;
        }
        slot++;
        entry++;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", _GLOBAL_$I$_$_8cAIWorld);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("ai/aiworld", func_00116648__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00116648(cAIWorld* world)
{
    func_00115DC0(world);
}
#endif

// The destructor and the constructor are inline in ai/aiworld.h.
INCLUDE_ASM("ai/aiworld", _$_8cAIWorld);

INCLUDE_ASM("ai/aiworld", __8cAIWorldi);

INCLUDE_RODATA("ai/aiworld", D_00365770);

INCLUDE_RODATA("ai/aiworld", D_00365798);

INCLUDE_ASM("ai/aiworld", __tf8cAIWorld);
