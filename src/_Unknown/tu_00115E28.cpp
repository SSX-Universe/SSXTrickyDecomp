#include "common.h"
#include "ai/aiworld.h"

extern float D_003BC090[3];
extern float D_003BC080[3];
extern float D_003BC070[3];

INCLUDE_ASM("_Unknown/tu_00115E28", func_00115E28);

INCLUDE_ASM("_Unknown/tu_00115E28", func_00115FE8__FP8cAIWorld);

INCLUDE_ASM("_Unknown/tu_00115E28", func_001160F8);

INCLUDE_ASM("_Unknown/tu_00115E28", func_001162C0__8cAIWorld);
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

INCLUDE_ASM("_Unknown/tu_00115E28", func_001162F8__8cAIWorld);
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
                func_0025FED0(&D_00346488, object);
                e->Flag = 0;
            } else if (e->Count <= 0) {
                func_00260108(&D_00346488, object);
                e->Object = 0;
                *slot = -1;
            }
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00115E28", func_001163A0__8cAIWorld);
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
            func_00260108(&D_00346488, object);
            e->Object = 0;
            *slot = -1;
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00115E28", func_00116420__8cAIWorldi);
#ifdef SKIP_ASM
// 75%, see doc/problematic_functions.md
void cAIWorld::func_00116420(int id)
{
    void* object;
    if (id == 0xFFFF) {
        object = 0;
    } else {
        object = D_00346488.Table->Objects[id];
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

INCLUDE_ASM("_Unknown/tu_00115E28", writeToReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIWorld::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Slots), 0x1B0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00115E28", readFromReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
// 66.9%, see doc/problematic_functions.md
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
                object = D_00346488.Table->Objects[id];
            }
            e->Count = 1;
            e->Object = object;
            func_00260060(&D_00346488, object);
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

INCLUDE_ASM("_Unknown/tu_00115E28", func_001165C8__Fv);
#ifdef SKIP_ASM
// 79%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_00115E28", func_00116648__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00116648(cAIWorld* world)
{
    func_00115DC0(world);
}
#endif

INCLUDE_ASM("_Unknown/tu_00115E28", _$_8cAIWorld);
#ifdef SKIP_ASM
cAIWorld::~cAIWorld()
{
}
#endif
