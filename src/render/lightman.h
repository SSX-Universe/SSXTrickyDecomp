#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#include "common.h"
#include "math/vector.h"

struct tARGB;
struct tLightMats; // render/ps2graphicsman.h
struct t4Matrix;
class cLightInst;

// A light of the course data (SSX 3's name). Only the members decompiled code uses are named. Size 0x5C.
struct tLightRecord {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ unsigned int Unknown04; // flags; one with any of 0x70 set has a halo, and they pick its size
    /* 0x08 */ float Unknown08; // a factor of the colour
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ t3Vector Colour;
    /* 0x1C */ char Unknown1C[0xC];
    /* 0x28 */ t3Vector m_fvWorldPos;
    /* 0x34 */ char Unknown34[0x28];
};

// The light manager's interface (SSX 3 name). The vtable pointer is its only member. The number of virtual functions
// and which of them are pure come from retail's vtable (0x00391E20). Their names, arguments and return types are SSX 3's
// (its src/render/lightman.h): here every body is empty, so nothing in retail proves them.
class cLightMan {
public:
    static cLightMan* construct(); // makes the platform's light manager (SSX 3's name)
    static cLightMan* getTheLightMan() { return TheLightMan; } // before slot 8: retail writes it behind the inline slots
    cLightMan();
    virtual ~cLightMan();
    virtual cLightInst* GetLightObj(int index) = 0;                                           // slot 1
    virtual void Init(int numLights) = 0;                                                     // slot 2
    virtual void Purge() = 0;                                                                 // slot 3
    virtual void CreateLights(tLightRecord* lights, int count, int first) = 0;                // slot 4
    virtual void ResetDynamicLights() = 0;                                                    // slot 5
    virtual int GetDynamicLight() = 0;                                                        // slot 6
    virtual void SetAmbient(const tARGB& colour) = 0;                                         // slot 7
    virtual void CreateAmbient(int index, const tARGB& colour, float intensity) {}            // slot 8
    virtual void CreateDirectional(int index, const tARGB& colour, const t3Vector& direction, // slot 9
                                   float intensity) = 0;
    virtual void CreatePoint(int index, const tARGB& colour, const t3Vector& position,        // slot 10
                             float radius, int flags) = 0;
    virtual void CreateSpot(int index, const tARGB& colour, const t3Vector& position,         // slot 11
                            const t3Vector& direction, float innerAngle, float outerAngle, int flags, float radius) = 0;
    virtual void LoadLight(int light, int channel) {}                                         // slot 12
    virtual void SetChannel(int light, int channel) {}                                        // slot 13
    virtual void ClearChannel(int channel) {}                                                 // slot 14

    static cLightMan* TheLightMan; // set by the constructor
};

// Fills the matrices from an ambient colour and three lights, each a direction and a colour. The colours are scaled by 128.
// Descriptive name: fills in the light matrices from an ambient colour and three lights.
void setLightMats(tLightMats* mats, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2, const t4Vector* colour2);
// Descriptive name: fills in light matrices without lights and with full ambient light.
void clearLightMats(tLightMats* mats); // no lights, full ambient

// Turns the lights' directions into a model's space, by its matrix without the position. Column i of the first matrix is
// light i's direction, and the last row of the second, which has their colours, is the ambient colour.
// Descriptive name: turns the lights' directions into a model's space.
void turnLightMats(tLightMats* lights, const t4Matrix* transform);

#endif /* RENDER_LIGHTMAN_H */
