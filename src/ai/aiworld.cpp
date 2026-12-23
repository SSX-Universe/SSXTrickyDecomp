// Descriptive file name (the real one isn't known).
#include "common.h"
#include "ai/aiworld.h"
#include "camera/camera.h"
#include "math/eamath.h"
#include "intersect/aifwddiff.h"

extern cBxCache D_003464B0;
extern float D_003BC090[3];
extern float D_003BC080[3];
extern float D_003BC070[3];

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

INCLUDE_ASM("ai/aiworld", func_00115DB8__FP8cAIWorld);

INCLUDE_ASM("ai/aiworld", func_00115DC0__FP8cAIWorld);

INCLUDE_ASM("ai/aiworld", func_00115DE8__FP8cAIWorld);

INCLUDE_ASM("ai/aiworld", func_00115DF0__8cAIWorld);

INCLUDE_ASM("ai/aiworld", update__8cAIWorld);
#ifdef SKIP_ASM
// 89.9%, see doc/problematic_functions.md
void cAIWorld::update()
{
    D_003464B0.func_00251D70();
    int i;
    for (i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        D_00337C58->Unknown730->Unknown1C->Boarders[i]->func_0011D438();
    }
    cAI* ai = D_00337C58->Unknown730->Unknown1C;
    int count = ai->Unknown88;
    int useCamera = 0;
    for (i = 0; i < count; i++) {
        cBoarder* boarder = ai->Boarders[i];
        if (boarder->Unknown42C != boarder->Unknown16C) {
            break;
        }
        useCamera = ai->CurrentAIState < 2;
        if (useCamera) {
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
    int count = D_00346488.Resolver.Header->Count;
    for (int j = 0; j < count; j++) {
        cAIUnknownRefItem* item = D_00346488.Resolver.func_00254A28(j);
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
// 41.6%, see doc/problematic_functions.md
void cAIWorld::func_001160F8(const t4vect& position)
{
    cAIUnknownRefTable* table = D_00346488.Resolver.Table;
    int x = EA::Math::floatToInt((position.Vector.X - table->Unknown04 + table->Unknown28) / table->Unknown28);
    int y = EA::Math::floatToInt((position.Vector.Y - table->Unknown08 + table->Unknown28) / table->Unknown28);
    int maxX = 0;
    int maxY = 0;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    maxX = getMax(maxX, x);
    maxY = getMax(maxY, y);
    minX = getMin(x - 2, minX);
    minY = getMin(y - 2, minY);
    maxX = table->Unknown2C - 1 < maxX ? table->Unknown2C - 1 : maxX;
    maxY = table->Unknown30 - 1 < maxY ? table->Unknown30 - 1 : maxY;
    minX = minX > -1 ? minX : 0;
    minY = minY > -1 ? minY : 0;
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            int cellX = clamp(i, 0, D_00346488.Resolver.Table->Unknown2C - 1);
            int cellY = clamp(j, 0, D_00346488.Resolver.Table->Unknown30 - 1);
            func_00116420(cellY * D_00346488.Resolver.Table->Unknown2C + cellX);
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", func_001162C0__8cAIWorld);
#ifdef SKIP_ASM
// 83.6%, see doc/problematic_functions.md
void cAIWorld::func_001162C0()
{
    tAIWorldEntry* e = Entries;
    int n = 0x6B;
    do {
        if (e->Object) {
            e->Count--;
        }
        e++;
        n--;
    } while (n >= 0);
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
                func_0025FED0(&D_00346488.Resolver, object);
                e->Flag = 0;
            } else if (e->Count <= 0) {
                func_00260108(&D_00346488.Resolver, object);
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
            func_00260108(&D_00346488.Resolver, object);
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
// 75.3%, see doc/problematic_functions.md
void cAIWorld::func_00116420(int id)
{
    void* object;
    if (id == 0xFFFF) {
        object = 0;
    } else {
        object = D_00346488.Resolver.Table->Objects[id];
    }
    if (object) {
        tAIWorldEntry* freeEntry = 0;
        int* freeSlot = 0;
        for (int i = 0; i < 0x6C; i++) {
            if (Entries[i].Object == object) {
                Entries[i].Count = 1;
                return;
            }
            if (!freeEntry && !Entries[i].Object) {
                freeEntry = &Entries[i];
                freeSlot = &Slots[i];
            }
        }
        *freeSlot = id;
        freeEntry->Flag = 1;
        freeEntry->Object = object;
        freeEntry->Count = 1;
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
// 44.6%, see doc/problematic_functions.md
void cAIWorld::readFromReplayFrame(cBxReplayFrame* data)
{
    func_001163A0();
    func_00115FE8(this);
    data->read(reinterpret_cast<char*>(Slots), 0x1B0);
    tAIWorldEntry* e = Entries;
    int* slot = Slots;
    int n = 0x6B;
    do {
        int id = *slot;
        n--;
        slot++;
        if (id != -1) {
            void* object = 0;
            if (id != 0xFFFF) {
                object = D_00346488.Resolver.Table->Objects[id];
            }
            e->Count = 1;
            e->Object = object;
            func_00260060(&D_00346488.Resolver, object);
            e->Flag = 0;
        } else {
            e->Object = 0;
            e->Count = 0;
            e->Flag = 0;
        }
        e++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", func_001165C8__Fv);
#ifdef SKIP_ASM
// 78.9%, see doc/problematic_functions.md
void func_001165C8()
{
    D_003BC090[2] = 0.002f;
    D_003BC090[0] = 1.0f;
    D_003BC070[0] = 1.0f;
    D_003BC090[1] = 0.0758f;
    D_003BC080[0] = 1.0f;
    D_003BC080[1] = 0.4746f;
    D_003BC080[2] = 0.0f;
    D_003BC070[1] = 0.9645f;
    D_003BC070[2] = 0.0f;
}
#endif

INCLUDE_ASM("ai/aiworld", func_00116648__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00116648(cAIWorld* world)
{
    func_00115DC0(world);
}
#endif

INCLUDE_ASM("ai/aiworld", _$_8cAIWorld);
#ifdef SKIP_ASM
cAIWorld::~cAIWorld()
{
}
#endif

INCLUDE_ASM("ai/aiworld", func_00116668);

INCLUDE_ASM("ai/aiworld", __tf8cAIWorld);
