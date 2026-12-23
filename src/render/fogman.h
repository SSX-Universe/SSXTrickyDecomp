#ifndef RENDER_FOGMAN_H
#define RENDER_FOGMAN_H

#include "common.h"
#include "ai/ai.h"
#include "object/objunknown346488.h"

// A fog volume's record in the course data (unnamed): it points back to the volume made from it.
class cFogVolume;
struct tFogVolumeData {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ cFogVolume* Volume;
};
tFogVolumeData* func_00252318(cObjUnknown346488* data, int index);

// A volume of fog (RTTI name). Only the vtable pointer is known; its virtuals are slots 1-3 (purpose unknown).
class cFogVolume {
public:
    cFogVolume();
    virtual ~cFogVolume();
    virtual void unknownSlot1(tFogVolumeData* data);
    virtual void unknownSlot2();
    virtual void unknownSlot3();
};

// The PS2 fog volume (RTTI name).
class cPS2FogVolume : public cFogVolume {
public:
    cPS2FogVolume();
    virtual ~cPS2FogVolume();
    virtual void unknownSlot1(tFogVolumeData* data);
    virtual void unknownSlot2();
    virtual void unknownSlot3();

    /* 0x04 */ char* Unknown04; // an array the volume owns, deleted with it
    /* 0x08 */ char Unknown08[0x14]; // size 0x1C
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
    /* 0x10 */ cFogVolume* Volumes[64]; // one for each volume
};

#endif /* RENDER_FOGMAN_H */
