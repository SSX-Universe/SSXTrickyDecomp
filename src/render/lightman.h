#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#include "common.h"
#include "math/vector.h"

struct tARGB;
struct tLightMats; // render/ps2graphicsman.h
struct t4Matrix;
class cLightInst;

// The kinds of light (SSX 3's).
enum eNEWLightType {
    eNEWLight_Directional = 0,
    eNEWLight_Spot = 1,
    eNEWLight_Point = 2,
    eNEWLight_Ambient = 3,
};

// Descriptive names: the bits of tLightRecord::m_iFlags.
enum tLightFlags {
    LIGHT_SMALL_HALO = 0x10,
    LIGHT_MEDIUM_HALO = 0x20,
    LIGHT_LARGE_HALO = 0x40,
    LIGHT_ANY_HALO = LIGHT_SMALL_HALO | LIGHT_MEDIUM_HALO | LIGHT_LARGE_HALO,
    LIGHT_TINTS_OTHERS = 0x100, // it gives no light of its own but colours the other lights
    LIGHT_NOT_TINTED = 0x200,
};

// A light of the course data (SSX 3's name, as the members with an m; the others are descriptive). Size 0x5C.
struct tLightRecord {
    /* 0x00 */ eNEWLightType m_eLightType;
    /* 0x04 */ unsigned int m_iFlags;
    /* 0x08 */ float Unknown08; // a factor of the colour
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ t3Vector Colour;
    /* 0x1C */ t3Vector m_fvDirection;
    /* 0x28 */ t3Vector m_fvWorldPos;
    /* 0x34 */ char Unknown34[0x18];
    /* 0x4C */ float SpotCosine;  // a spotlight gives nothing outside this angle
    /* 0x50 */ int DecayRate;     // the power of the distance the light falls off with, up to 3; 0 for none
    /* 0x54 */ float SpotFalloff; // the power of the angle's cosine a spotlight falls off with
    /* 0x58 */ char Unknown58[4];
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
