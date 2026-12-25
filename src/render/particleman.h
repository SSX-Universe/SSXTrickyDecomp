#ifndef RENDER_PARTICLEMAN_H
#define RENDER_PARTICLEMAN_H

#include "bx/bxobjnode.h"
#include "math/vector.h"

// Descriptive names, the members' too: one particle of an emitter that moves.
struct tDynamicParticle {
    /* 0x00 */ tDynamicParticle* Prev;
    /* 0x04 */ tDynamicParticle* Next;
    /* 0x10 */ t4Vector Position;
    /* 0x20 */ t4Vector LastPosition;
    /* 0x30 */ t4Vector Velocity;
    /* 0x40 */ int Life; // the ticks it has left
    /* 0x44 */ float Size;
    /* 0x48 */ float SizeStep;
    /* 0x50 */ t4Vector Colour; // the alpha first
    /* 0x60 */ t4Vector StartColour;
    /* 0x70 */ t4Vector ColourStep;
};

// Descriptive names: how an emitter makes its particles. A member with an R at its end is how much the one before varies.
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
    /* 0xD0 */ float Alpha;
};

// Descriptive name: an emitter and its particles.
struct tParticleSlot {
    /* 0x00 */ int Active;
    /* 0x04 */ tDynamicParticle* Head;
    /* 0x08 */ int Count;
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ tParticleSettings Settings;
};

// Descriptive names.
#define MAX_PARTICLE_SLOTS 12
#define MAX_DYNAMIC_PARTICLES 250

// The emitters that move, and their particles.
class cParticleMan : public cBxObjNode {
public:
    cParticleMan(int bucket);
    virtual ~cParticleMan();
    // Descriptive name: Takes a particle from the free list, or returns 0 if it's empty.
    tDynamicParticle* allocParticle();
    // Descriptive name: Puts a particle back in the free list.
    int freeParticle(tDynamicParticle* particle);
    // Descriptive name: Copies the settings into a free emitter slot and returns its index, or -1.
    int addSlot(const tParticleSettings* settings);
    // Descriptive name: Returns the settings of an active emitter slot.
    tParticleSettings* getSettings(int index);
    // Descriptive name: Frees the particles of an emitter slot and the slot.
    int removeSlot(int index);
    // Descriptive name: Moves an emitter slot to a position and updates its particles.
    int updateSlot(int index, const t4Vector& position, const t4Vector& velocity);
    // Descriptive name: Draws the particles of an emitter slot.
    int renderSlot(int index);
    virtual void update();
    virtual void render();

    /* 0x00C */ int ActiveSlots;
    /* 0x010 */ tParticleSlot Slots[MAX_PARTICLE_SLOTS];
    /* 0xB50 */ tDynamicParticle* Pool;
    /* 0xB54 */ int FreeCount;
    /* 0xB58 */ tDynamicParticle* FreeList;
    /* 0xB5C */ int UsedCount;
};

#endif // RENDER_PARTICLEMAN_H
