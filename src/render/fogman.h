#ifndef RENDER_FOGMAN_H
#define RENDER_FOGMAN_H

#include "common.h"
#include "object/objunknown346488.h"
#include "math/matrix.h"
#include "render/graphicstypes.h"

struct tPS2ParticleModel; // the fog's spheres are the course data's particle models (main/courseresolve_ps2.h)

// A volume of fog. Descriptive names: init, render.
class cFogVolume {
public:
    cFogVolume();
    virtual ~cFogVolume();
    virtual void init(tPS2ParticleModel* data);
    virtual void unknownSlot2();
    virtual void render(const t4Matrix& transform, int clip, float alpha);
};

class cPS2FogVolume;

// Descriptive name.
#define MAX_FOG_VOLUMES 64
// Descriptive name: how many spheres a volume can have.
#define MAX_FOG_SPHERES 100

// The world node that owns the fog volumes.
class cFogObjMan : public cBxObjNode {
public:
    cFogObjMan(int bucket);
    virtual ~cFogObjMan();
    virtual void update();
    virtual void render();
    // Descriptive name: makes a volume for each particle model of the course.
    void createVolumes();
    // Descriptive name: Deletes the fog volumes.
    void deleteVolumes();

    /* 0x0C */ int NumVolumes;
    /* 0x10 */ cPS2FogVolume* Volumes[MAX_FOG_VOLUMES];
};

// One fog sphere to draw, sorted by depth.
struct tFogSortKey {
    /* 0x0 */ int mIdx;
    /* 0x4 */ int miZ;
};

// One fog sprite.
struct tFogParticle {
    /* 0x00 */ t4Vector TopLeft; // screen corners: the projected centre minus and plus the scaled radius
    /* 0x10 */ t4Vector BottomRight;
    /* 0x20 */ tARGB Colour; // 0 to 128
};

// The PS2 fog volume: a group of spheres.
class cPS2FogVolume : public cFogVolume {
public:
    cPS2FogVolume();
    virtual ~cPS2FogVolume();
    virtual void init(tPS2ParticleModel* data);
    virtual void unknownSlot2();
    virtual void render(const t4Matrix& transform, int clip, float alpha);

    // Descriptive names. The volume owns one block, with an array for each of these.
    /* 0x04 */ char* Data;
    /* 0x08 */ int NumSpheres;
    /* 0x0C */ t4Vector* Positions;
    /* 0x10 */ float* Radii;
    /* 0x14 */ tARGB* Colours;
    /* 0x18 */ t4Vector* ScreenPositions;
};

#endif /* RENDER_FOGMAN_H */
