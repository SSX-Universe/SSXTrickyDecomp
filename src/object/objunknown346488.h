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

class cAIUnknownRefTable;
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

    /* 0x00 */ cAIUnknownRefTable* Table;
    /* 0x04 */ tObjUnknown346488Head* Head;
    /* 0x08 */ char Unknown08[0xC];
    /* 0x14 */ int ScriptBase; // subtracted from a script pointer when it is saved
    /* 0x18 */ int PoseBase; // subtracted from the pointer in a pose
    /* 0x1C */ char Unknown1C[0x20];
    /* 0x3C */ cUnknown25EC60 Unknown3C; // the groups in view
};
extern cObjUnknown346488 D_00346488;

#endif /* OBJECT_OBJUNKNOWN346488_H */
