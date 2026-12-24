#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#include "common.h"
#include "math/vector.h"
#include "render/lightrecord.h"

struct tARGB;
struct tLightMats; // render/ps2graphicsman.h
struct t4Matrix;
class cLightInst;

// The interface of the light manager. Every function is empty, so nothing in the game shows what they are for: the names and
// arguments are SSX 3's.
class cLightMan {
public:
    static cLightMan* construct(); // makes the platform's light manager
    static cLightMan* getTheLightMan() { return TheLightMan; }
    cLightMan();
    virtual ~cLightMan();
    virtual cLightInst* GetLightObj(int index) = 0;
    virtual void Init(int numLights) = 0;
    virtual void Purge() = 0;
    virtual void CreateLights(tLightRecord* lights, int count, int first) = 0;
    virtual void ResetDynamicLights() = 0;
    virtual int GetDynamicLight() = 0;
    virtual void SetAmbient(const tARGB& colour) = 0;
    virtual void CreateAmbient(int index, const tARGB& colour, float intensity) {}
    virtual void CreateDirectional(int index, const tARGB& colour, const t3Vector& direction,
                                   float intensity) = 0;
    virtual void CreatePoint(int index, const tARGB& colour, const t3Vector& position,
                             float radius, int flags) = 0;
    virtual void CreateSpot(int index, const tARGB& colour, const t3Vector& position,
                            const t3Vector& direction, float innerAngle, float outerAngle, int flags, float radius) = 0;
    virtual void LoadLight(int light, int channel) {}
    virtual void SetChannel(int light, int channel) {}
    virtual void ClearChannel(int channel) {}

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
