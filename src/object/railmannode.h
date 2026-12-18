#ifndef OBJECT_RAILMANNODE_H
#define OBJECT_RAILMANNODE_H

#include "common.h"
#include "object/counternode.h"
#include "object/keyframeanim.h"
#include "ai/airefman.h"

// Callees shared by several nodes of this file: they work on a sub-object the node embeds (SSX 3's
// effect and light helpers); the sub-objects' classes aren't known yet.
void func_00142DA8(void* sub);
void func_001D8BC8(void* sub);

// Keeps the rails of the loaded sections. Only what decompiled code uses is declared; the virtuals are not
// declared yet (cBxSortObjNode in retail has about 90 slots, and the functions below are some of them).
// One rail the rail manager tracks. Size 0x4.
struct tRailInfo {
    /* 0x0 */ short Unknown0; // -1 when the slot is free
    /* 0x2 */ short Unknown2;
};

// What a rail's id leads to in the game's table of reference-counted objects (the unnamed D_00346488); only the
// flags are used. Size 0x28.
struct tRailResource {
    /* 0x00 */ char Unknown00[0x18];
    /* 0x18 */ int Flags;
    /* 0x1C */ char Unknown1C[0xC];
};
tRailResource* func_002609B0(cAIUnknownRefMan* man, int id);

// Three floats set together by func_00149198 (the globals D_003BC320, D_003BC330 and D_003BC340; unnamed).
struct tUnknownFloat3 {
    /* 0x0 */ float Unknown0;
    /* 0x4 */ float Unknown4;
    /* 0x8 */ float Unknown8;
};
extern tUnknownFloat3 D_003BC320;
extern tUnknownFloat3 D_003BC330;
extern tUnknownFloat3 D_003BC340;
void func_00149198();

// An entry of the table D_0031D4B8 (unnamed). Size 0x48.
struct tUnknownEntry48 {
    /* 0x00 */ short Unknown0;
    /* 0x02 */ char Unknown02[0x46];
};
extern tUnknownEntry48 D_0031D4B8[16];
extern int D_0031D370;
void func_00145AE8();

class cRailManNode : public cBxSortObjNode {
public:
    cRailManNode(const int bucket);
    cRailManNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailManNode();
    void writeToReplayFrame(cBxReplayFrame* data);
    void func_00148ED8(int index);
    static void addRail(int id, int enable);

    /* 0x28 */ tRailInfo RailInfo[128];

    static cRailManNode* ActiveNode;
};

// A cracked node's saved state, written to the replay as one block. Size 0x14.
class cCrackedNodeState {
public:
    /* 0x00 */ int StateSize; // 0x14 when written
    /* 0x04 */ int StateMarker; // 0xDEADBEFF when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ float StateUnknown10;
};

// A node that moves pieces of the world. RTTI lists cCrackedNodeState before cControllerNode, but as in
// cCounterNode the controller node comes first in the layout.
class cCrackedNode : public cControllerNode, public cCrackedNodeState {
public:
    cCrackedNode(const int bucket, cBxReplayFrame* data);
    void func_001457A0();
    void func_001433B8();
    void func_001457E8(int unused, void* arg);
    void func_00145808(void* arg);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    void expire(const bool runscript);
    void loseFocus();

    /* 0x40 */ char Unknown40[0x10]; // a sub-object
    /* 0x50 */ char Unknown50[8];
    /* 0x58 */ char Unknown58[0x278]; // a sub-object
    /* 0x2D0 */ int Unknown2D0;
};

// RTTI lists no base for it.
class cEmitterNode {
public:
    void func_00147F28();

    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ char Unknown20[0x10];
};

// A camera animation being played: it keeps a frame up to date for the time it holds and passes the frame's
// camera values on. Not polymorphic; its accessors are in the file's tail after the nodes. Size not known.
// descriptive name
class cCamAnimPlayer {
public:
    ~cCamAnimPlayer();
    void func_00148550(); // updates the frame to Time
    void func_00149338(float& focalLength) const;
    void func_00149348(t3Vector& angles) const;
    void func_00149380(t4Vector& position) const;

    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ float Time;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ cCamAnimFrame Frame;
};

// A node that scrolls UVs.
class cUVScrollNode : public cControllerNode {
public:
    cUVScrollNode(const int bucket, cBxReplayFrame* data);
    void func_001415A0();
    void func_001419F8();
    void func_00141198(int arg);
    void func_00140398(int select, float arg);
    void func_00140048(int select, float arg);
    void func_00140400();
    void expire(const bool runscript);
    void loseFocus();
    void func_001403C0();

    /* 0x2C */ char Unknown2C[0xC];
    /* 0x38 */ int Unknown38;
    /* 0x3C */ char Unknown3C[0x144];
    /* 0x180 */ char Unknown180[6];
    /* 0x186 */ char Unknown186[0x26];
    /* 0x1AC */ char Unknown1AC[6];
};

#endif /* OBJECT_RAILMANNODE_H */
