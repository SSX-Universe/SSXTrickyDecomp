#ifndef RENDER_FOGMAN_H
#define RENDER_FOGMAN_H

#include "common.h"
#include "ai/ai.h"
#include "object/objunknown346488.h"
#include "math/matrix.h"
#include "render/bxps2tex.h"

struct tPS2ParticleModel; // the fog's spheres are the course data's particle models (main/courseresolve_ps2.h)
tPS2ParticleModel* func_00252318(cObjUnknown346488* data, int index);

// A volume of fog (RTTI name). Only the vtable pointer is known; its virtuals are slots 1-3 (slot 3 draws it).
class cFogVolume {
public:
    cFogVolume();
    virtual ~cFogVolume();
    virtual void unknownSlot1(tPS2ParticleModel* data);
    virtual void unknownSlot2();
    virtual void unknownSlot3(const t4Matrix& transform, int clip, float alpha); // draws the volume
};

// One fog sphere to draw, sorted by depth (SSX 3's). Size 0x8.
struct tFogSortKey {
    /* 0x0 */ int mIdx;
    /* 0x4 */ int miZ;
};

// One fog sprite (SSX 3's; no source name there either). Size 0x30.
struct tFogParticle {
    /* 0x00 */ t4Vector TopLeft; // screen corners: the projected centre minus and plus the scaled radius
    /* 0x10 */ t4Vector BottomRight;
    /* 0x20 */ tARGB Colour; // 0 to 128
};

// The PS2 fog volume (RTTI name).
class cPS2FogVolume : public cFogVolume {
public:
    cPS2FogVolume();
    virtual ~cPS2FogVolume();
    virtual void unknownSlot1(tPS2ParticleModel* data);
    virtual void unknownSlot2();
    virtual void unknownSlot3(const t4Matrix& transform, int clip, float alpha); // draws the volume

    // Descriptive names. The volume owns one block, with an array for each of these.
    /* 0x04 */ char* Data;
    /* 0x08 */ int NumSpheres;
    /* 0x0C */ t4Vector* Positions;
    /* 0x10 */ float* Radii;
    /* 0x14 */ tARGB* Colours;
    /* 0x18 */ t4Vector* ScreenPositions;
};

// The world node that owns the fog volumes (RTTI name). It overrides the base's slots 1 and 2.
class cFogObjMan : public cBxObjNode {
public:
    cFogObjMan(int bucket);
    virtual ~cFogObjMan();
    virtual void update();
    virtual void func_0017DF00();
    void func_001C9BA8(); // makes a volume for each record of the course data
    void func_001C9CD0(); // deletes the volumes

    /* 0x0C */ int NumVolumes;
    /* 0x10 */ cPS2FogVolume* Volumes[64]; // one for each volume (the PS2 class: func_001C9BA8 stores and calls it as such)
};

#endif /* RENDER_FOGMAN_H */
