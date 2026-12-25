#ifndef RENDER_PS2LIGHTMAN_H
#define RENDER_PS2LIGHTMAN_H

#include "common.h"
#include "render/lightmangeneric.h"

// The PS2 light manager. It does nothing, see cLightMan.
class cPS2LightMan : public cLightMan {
public:
    cPS2LightMan() {}
    virtual cLightInst* GetLightObj(int index) { return 0; }
    virtual void Init(int numLights) {}
    virtual void Purge() {}
    virtual void CreateLights(tLightRecord* lights, int count, int first) {}
    virtual void ResetDynamicLights() {}
    virtual int GetDynamicLight() { return 0; }
    virtual void SetAmbient(const tARGB& colour) {}
    virtual void CreateDirectional(int index, const tARGB& colour, const t3Vector& direction, float intensity) {}
    virtual void CreatePoint(int index, const tARGB& colour, const t3Vector& position, float radius, int flags) {}
    virtual void CreateSpot(int index, const tARGB& colour, const t3Vector& position, const t3Vector& direction,
                            float innerAngle, float outerAngle, int flags, float radius) {}
    virtual void LoadLight(int light, int channel) {}
    virtual void SetChannel(int light, int channel) {}
    virtual void ClearChannel(int channel) {}

    /* 0x00 */ // vtable pointer
    /* 0x04 */ char Unknown04[0x8C]; // nothing uses it
};

#endif /* RENDER_PS2LIGHTMAN_H */
