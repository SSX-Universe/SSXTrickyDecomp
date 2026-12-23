#ifndef OBJECT_OBJUNKNOWN346488_H
#define OBJECT_OBJUNKNOWN346488_H

#include "ai/airefman.h"

// The course data the world nodes read (unnamed global D_00346488): the sky box, models, terrain, script and fog nodes
// all go through it. Only what decompiled code uses is declared.

struct t4Matrix;
struct tInstanceRecord; // object/counternode.h
struct tLightMats;      // render/ps2graphicsman.h

struct tPS2TGroup;

// A list of up to 0xA2 terrain groups (unnamed; the functions at 0x0025EC60-0x0025ECC8). A null entry ends it.
class cUnknown25EC60 {
public:
    void func_0025EC88(); // empties it
    tPS2TGroup* func_0025ECB8(int index);
    void func_0025ECC8(tPS2TGroup* group); // adds one

    /* 0x000 */ tPS2TGroup* Groups[0xA2];
    /* 0x288 */ int Count;
};

class cObjUnknown346488 {
public:
    void func_00260F90(); // empties the list at 0x3C
    void func_00260F98(tPS2TGroup* group); // adds to it

    /* 0x00 */ cAIUnknownRefMan Resolver; // descriptive name: finds the course's records by index or hash
    /* 0x10 */ char Unknown10[4]; // the resolver's vtable
    /* 0x14 */ int ScriptBase; // subtracted from a script pointer when it is saved
    /* 0x18 */ int PoseBase; // subtracted from the pointer in a pose
    /* 0x1C */ char Unknown1C[0x20];
    /* 0x3C */ cUnknown25EC60 Unknown3C; // the groups in view
};
extern cObjUnknown346488 D_00346488;

// The lights at a position: the ambient colour, and three colours and directions.
void func_0025A160(cObjUnknown346488* object, const t4vect* position, struct tBoarderRenderVector* ambient,
                   struct tBoarderRenderVector* colours, struct tBoarderRenderVector* directions);

// Draws an instance with a transform and lights of the caller's.
void func_00200680(cObjUnknown346488* data, tInstanceRecord* instance, const t4Matrix* transform, tLightMats* lights);

#endif /* OBJECT_OBJUNKNOWN346488_H */
