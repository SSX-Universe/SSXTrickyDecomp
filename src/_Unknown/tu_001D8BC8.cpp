#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "bx/appman.h"
#include "string.h"

// The allocation labelled "dynamic particles" holds 250 linked records of 0x80 bytes.
// descriptive name
struct tDynamicParticle {
    /* 0x00 */ tDynamicParticle* Prev;
    /* 0x04 */ tDynamicParticle* Next;
    /* 0x08 */ char Unknown08[0x48];
    /* 0x50 */ t4Vector Unknown50;
    /* 0x60 */ char Unknown60[0x20];
};

// descriptive name
struct tParticleSettings {
    /* 0x00 */ char Unknown00[0xA0];
    /* 0xA0 */ t4Vector UnknownA0;
    /* 0xB0 */ t4Vector UnknownB0;
    /* 0xC0 */ char UnknownC0[0x10];
    /* 0xD0 */ float UnknownD0;
    /* 0xD4 */ char UnknownD4[0xC];
};

// descriptive name
struct tParticleSlot {
    /* 0x00 */ int Active;
    /* 0x04 */ tDynamicParticle* Head;
    /* 0x08 */ int Count;
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ tParticleSettings Settings;
};

class cParticleMan : public cBxObjNode {
public:
    cParticleMan(int bucket);
    virtual ~cParticleMan();
    tDynamicParticle* func_001D8FD8();
    int func_001D9018(tDynamicParticle* particle);
    int func_001D9060(const tParticleSettings* settings);
    tParticleSettings* func_001D9108(int index);
    int func_001D9138(int index);
    int func_001D9700(int index);
    virtual void func_0017DF00();

    /* 0x00C */ int ActiveSlots;
    /* 0x010 */ tParticleSlot Slots[12];
    /* 0xB50 */ tDynamicParticle* Pool;
    /* 0xB54 */ int FreeCount;
    /* 0xB58 */ tDynamicParticle* FreeList;
    /* 0xB5C */ int UsedCount;
};
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8BC8__11tNodeEffect);

INCLUDE_ASM("_Unknown/tu_001D8BC8", writeToReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::writeToReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    values[0] = Unknown00;
    values[1] = Unknown18;
    data->write(reinterpret_cast<const char*>(values), sizeof(values));
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", readFromReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::readFromReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    data->read(reinterpret_cast<char*>(values), sizeof(values));
    Unknown00 = values[0];
    Unknown18 = values[1];
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8DC0);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8DF0__FPv);
#ifdef SKIP_ASM
// Whether the block lies in the pool.
static inline int isInPool(const tMemPool* pool, const void* block)
{
    int offset = reinterpret_cast<int>(block) - pool->Start;
    return offset > 0 && offset < pool->Size;
}

// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_001D8DF0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", __12cParticleMani);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
cParticleMan::cParticleMan(int bucket) : cBxObjNode(bucket)
{
    ActiveSlots = 0;
    for (int i = 11; i >= 0; i--) {
        Slots[i].Active = 0;
    }
    tDynamicParticle* pool = new ("dynamic particles", 0) tDynamicParticle[250];
    Pool = pool;
    FreeCount = 250;
    FreeList = pool;
    UsedCount = 0;
    pool[0].Prev = 0;
    for (int j = 0; j < 249; j++) {
        pool[j].Next = &pool[j + 1];
        pool[j + 1].Prev = &pool[j];
    }
    pool[249].Next = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", _$_12cParticleMan);
#ifdef SKIP_ASM
cParticleMan::~cParticleMan()
{
    tDynamicParticle* pool = Pool;
    ActiveSlots = 0;
    for (int i = 11; i >= 0; i--) {
        Slots[i].Active = 0;
    }
    if (pool) {
        delete[] pool;
    }
    Pool = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8FD8__12cParticleMan);
#ifdef SKIP_ASM
tDynamicParticle* cParticleMan::func_001D8FD8()
{
    int count = FreeCount;
    if (!count) {
        return 0;
    }
    tDynamicParticle* particle = FreeList;
    FreeList = FreeList->Next;
    if (FreeList != 0) {
        FreeList->Prev = 0;
    }
    FreeCount = count - 1;
    UsedCount++;
    return particle;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9018__12cParticleManP16tDynamicParticle);
#ifdef SKIP_ASM
int cParticleMan::func_001D9018(tDynamicParticle* particle)
{
    if (FreeList) {
        particle->Next = FreeList;
        FreeList->Prev = particle;
    } else {
        particle->Next = 0;
    }
    particle->Prev = 0;
    FreeList = particle;
    FreeCount++;
    UsedCount--;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9060__12cParticleManPC17tParticleSettings);
#ifdef SKIP_ASM
int cParticleMan::func_001D9060(const tParticleSettings* settings)
{
    if (ActiveSlots >= 12) {
        return -1;
    }
    ActiveSlots++;
    int index = -1;
    int i;
    for (i = 0; i < 12; i++) {
        if (!Slots[i].Active) {
            index = i;
            break;
        }
    }
    tParticleSlot* slot = &Slots[i];
    slot->Active = 1;
    slot->Count = 0;
    slot->Head = 0;
    MEM_copy(&slot->Settings, settings, sizeof(tParticleSettings));
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9108__12cParticleMani);
#ifdef SKIP_ASM
tParticleSettings* cParticleMan::func_001D9108(int index)
{
    // Retail accepts 12 here, although func_001D9060 only allocates indices 0 through 11.
    if (index < 0 || index > 12 || !Slots[index].Active) {
        return 0;
    }
    return &Slots[index].Settings;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9138__12cParticleMani);
#ifdef SKIP_ASM
// 91%, see doc/problematic_functions.md
int cParticleMan::func_001D9138(int index)
{
    int result = 0;
    if (ActiveSlots) {
        if (Slots[index].Active) {
            if (Slots[index].Count) {
                tDynamicParticle* particle = Slots[index].Head;
                while (particle) {
                    tDynamicParticle* next = particle->Next;
                    func_001D9018(particle);
                    Slots[index].Count--;
                    particle = next;
                }
                Slots[index].Head = 0;
                Slots[index].Count = 0;
            }
            ActiveSlots--;
            Slots[index].Active = 0;
        }
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9208);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9700__12cParticleMani);

void func_001D98F8()
{
}

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_0017DF00__12cParticleMan);
#ifdef SKIP_ASM
void cParticleMan::func_0017DF00()
{
    if (ActiveSlots) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->func_001E9418(3);
        graphics->func_001E93E8(2, 0);
        graphics->func_001E9478(0, 0, 0.08f);
        graphics->func_001E94E8(1);
        for (int i = 0; i < 12; i++) {
            if (Slots[i].Active) {
                func_001D9700(i);
            }
        }
        graphics->func_001E9418(3);
        graphics->func_001E9478(0, 2, 0.08f);
        graphics->func_001E94E8(0);
        graphics->func_001E93E8(0, 0);
    }
}
#endif
