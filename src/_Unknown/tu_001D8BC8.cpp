#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "bx/appman.h"
#include "string.h"
#include "bx/bxutil.h"
#include "math/vector2.h"
#include "math/eamath.h"
#include "render/bxps2tex.h"

extern int D_00392CF8[]; // blend modes

// The allocation labelled "dynamic particles" holds 250 linked records of 0x80 bytes.
// Descriptive names, the members' too, from what func_001D9208 does with them.
struct tDynamicParticle {
    /* 0x00 */ tDynamicParticle* Prev;
    /* 0x04 */ tDynamicParticle* Next;
    /* 0x10 */ t4Vector Position;
    /* 0x20 */ t4Vector LastPosition;
    /* 0x30 */ t4Vector Velocity;
    /* 0x40 */ int Life; // the ticks it has left
    /* 0x44 */ float Size;
    /* 0x48 */ float SizeStep;
    /* 0x50 */ t4Vector Colour;
    /* 0x60 */ t4Vector StartColour;
    /* 0x70 */ t4Vector ColourStep;
};

// Descriptive names, as above. Size 0xE0.
struct tParticleSettings {
    /* 0x00 */ float Count; // the particles made in a tick, and how much that varies
    /* 0x04 */ float CountR;
    /* 0x08 */ float CountRest; // the fraction left for the next tick
    /* 0x0C */ int Life;
    /* 0x10 */ int LifeR;
    /* 0x20 */ t4Vector StartColour;
    /* 0x30 */ t4Vector StartColourR;
    /* 0x40 */ t4Vector EndColour;
    /* 0x50 */ t4Vector EndColourR;
    /* 0x60 */ float StartSize;
    /* 0x64 */ float StartSizeR;
    /* 0x68 */ float EndSize;
    /* 0x6C */ float EndSizeR;
    /* 0x70 */ float Damp; // what a particle keeps of its velocity in a tick
    /* 0x80 */ t4Vector Force;
    /* 0x90 */ int TextureId;
    /* 0xA0 */ t4Vector Position;
    /* 0xB0 */ t4Vector LastPosition;
    /* 0xC0 */ t4Vector Velocity;
    /* 0xD0 */ float Brightness;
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
    int func_001D9208(int index, const t4Vector& position, const t4Vector& velocity);
    int func_001D9700(int index);
    virtual void func_0017DF00();
    virtual void update(); // slot 1 of retail's table (0x00392D30)

    /* 0x00C */ int ActiveSlots;
    /* 0x010 */ tParticleSlot Slots[12];
    /* 0xB50 */ tDynamicParticle* Pool;
    /* 0xB54 */ int FreeCount;
    /* 0xB58 */ tDynamicParticle* FreeList;
    /* 0xB5C */ int UsedCount;
};
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8BC8__11tNodeEffect);
#ifdef SKIP_ASM
// Draws the emitter unless its bounds are outside the view (SSX 3's cStaticEmitter::render).
void tNodeEffect::func_001D8BC8()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (graphics->func_001E1B10(BoundBoxMin, BoundBoxMax) == 1) {
        return;
    }
    int index = bracket(0, BlendMode, 10);
    int blendMode = D_00392CF8[index];
    graphics->func_001E94E8(1);
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E9418(blendMode);
    graphics->SetTexture(D_00337C58->Unknown30->Textures[TextureId], 0);
    graphics->RenderParticleEmitter(Emitter);
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", writeToReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::writeToReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    values[0] = Unknown00;
    values[1] = Emitter.EndTime;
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
    Emitter.EndTime = values[1];
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8DC0);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8DF0__FPv);
#ifdef SKIP_ASM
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
cParticleMan::cParticleMan(int bucket) : cBxObjNode(bucket)
{
    ActiveSlots = 0;
    int i;
    for (i = 11; i >= 0; i--) {
        Slots[i].Active = 0;
    }
    tDynamicParticle* pool = new ("dynamic particles", 0) tDynamicParticle[250];
    Pool = pool;
    FreeCount = 250;
    FreeList = pool;
    UsedCount = 0;
    pool[0].Prev = 0;
    for (i = 0; i < 249; i++) {
        pool[i].Next = &pool[i + 1];
        pool[i + 1].Prev = &pool[i];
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
    int i;
    for (i = 11; i >= 0; i--) {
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
int cParticleMan::func_001D9138(int index)
{
    if (!ActiveSlots) {
        return 0;
    }
    if (!Slots[index].Active) {
        return 1;
    }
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
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9208__12cParticleManiRC8t4VectorT2);
#ifdef SKIP_ASM
// Moves an emitter to position, moves its particles on a tick, removes those whose time is up and makes new ones.
int cParticleMan::func_001D9208(int index, const t4Vector& position, const t4Vector& velocity)
{
    if (!ActiveSlots || !Slots[index].Active) {
        return 0;
    }
    tParticleSlot* slot = &Slots[index];
    tParticleSettings* settings = &slot->Settings;
    slot->Settings.LastPosition = slot->Settings.Position;
    slot->Settings.Position = position;
    slot->Settings.Position.Vector.W = 1.0f;
    slot->Settings.Velocity = velocity + 0.14930607f * (position - slot->Settings.LastPosition - velocity);
    slot->Settings.Velocity.Vector.W = 1.0f;
    tDynamicParticle* particle = slot->Head;
    while (particle) {
        if (particle->Life == 0) {
            if (!particle->Prev) {
                if (particle->Next) {
                    particle->Next->Prev = 0;
                }
                slot->Head = particle->Next;
            } else if (!particle->Next) {
                particle->Prev->Next = 0;
            } else {
                particle->Prev->Next = particle->Next;
                particle->Next->Prev = particle->Prev;
            }
            tDynamicParticle* next = particle->Next;
            func_001D9018(particle);
            particle = next;
            slot->Count--;
        } else {
            particle->Colour += particle->ColourStep;
            particle->Size += particle->SizeStep;
            particle->LastPosition = particle->Position;
            particle->Velocity = particle->Velocity * slot->Settings.Damp;
            particle->Position += particle->Velocity + slot->Settings.Force;
            particle->Position.Vector.W = 1.0f;
            particle->Life--;
            particle = particle->Next;
        }
    }
    float amount = settings->Count + settings->CountR * frand(-1.0f, 1.0f) + settings->CountRest;
    int count = static_cast<int>(amount);
    settings->CountRest = amount - static_cast<float>(count);
    for (int i = 0; i < count; i++) {
        int life = settings->Life + static_cast<int>(settings->LifeR * frand(-1.0f, 1.0f));
        float startSize = settings->StartSize + settings->StartSizeR * frand(-1.0f, 1.0f);
        float endSize = settings->EndSize + settings->EndSizeR * frand(-1.0f, 1.0f);
        t4Vector startColour;
        t4Vector endColour;
        startColour = settings->StartColour + settings->StartColourR * frand(-1.0f, 1.0f);
        endColour = settings->EndColour + settings->EndColourR * frand(-1.0f, 1.0f);
        particle = func_001D8FD8();
        if (!particle) {
            return 1;
        }
        particle->Life = life;
        float step = 1.0f / static_cast<float>(life);
        particle->Colour = startColour;
        particle->StartColour = startColour;
        particle->ColourStep = (endColour - startColour) * step;
        particle->Velocity = settings->Velocity;
        particle->Position = settings->Position;
        particle->LastPosition = settings->Position;
        particle->Prev = 0;
        particle->SizeStep = (endSize - startSize) * step;
        particle->Size = startSize;
        particle->Next = slot->Head;
        if (slot->Head) {
            slot->Head->Prev = particle;
        }
        slot->Head = particle;
        slot->Count++;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9700__12cParticleMani);
#ifdef SKIP_ASM
// Draws an emitter: a glow at its position, then its particles.
int cParticleMan::func_001D9700(int index)
{
    if (!ActiveSlots || !Slots[index].Active) {
        return 0;
    }
    tParticleSlot* slot = &Slots[index];
    tDynamicParticle* particle = slot->Head;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->SetTexture(D_00337C58->Unknown30->Textures[28], 0);
    graphics->DrawSprite(slot->Settings.Position, t2Vector(18.871937f, 18.871937f), t2Vector(0.0f, 0.0f), t2Vector(0.5f, 0.5f),
                         tARGB(slot->Settings.Brightness * 1.6129689f + 0.37703115f, 0.9979741f, 0.998004f, 0.9905221f));
    graphics->SetTexture(slot->Settings.TextureId, 0);
    while (particle) {
        graphics->DrawSprite(particle->Position, t2Vector(particle->Size, particle->Size), t2Vector(0.0f, 0.0f), t2Vector(1.0f, 1.0f),
                             tARGB(particle->Colour.Vector.X, particle->Colour.Vector.Y, particle->Colour.Vector.Z,
                                   particle->Colour.Vector.W));
        particle = particle->Next;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", update__12cParticleMan);
#ifdef SKIP_ASM
void cParticleMan::update()
{
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9A68);

INCLUDE_ASM("_Unknown/tu_001D8BC8", __tf12cParticleMan);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9B38);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9B68);
