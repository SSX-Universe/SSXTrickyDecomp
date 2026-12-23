#ifndef OBJECT_OBJUNKNOWN346488_H
#define OBJECT_OBJUNKNOWN346488_H

// The course data the world nodes read (unnamed global D_00346488): the sky box, models, terrain, script and fog nodes
// all go through it. Only what decompiled code uses is declared.

// The head of the course data (unnamed; pointed to by 0x04).
struct tObjUnknown346488Head {
    /* 0x00 */ char Unknown00[0x30];
    /* 0x30 */ int NumFogVolumes;
    /* 0x34 */ char Unknown34[0x3C];
    /* 0x70 */ void** Unknown70;
};

class cObjUnknown346488 {
public:
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ tObjUnknown346488Head* Head;
    /* 0x08 */ char Unknown08[0xC];
    /* 0x14 */ int ScriptBase; // subtracted from a script pointer when it is saved
    /* 0x18 */ int PoseBase; // subtracted from the pointer in a pose
};
extern cObjUnknown346488 D_00346488;

#endif /* OBJECT_OBJUNKNOWN346488_H */
