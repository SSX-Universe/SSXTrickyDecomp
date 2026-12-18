#ifndef OBJECT_RAILMANNODE_H
#define OBJECT_RAILMANNODE_H

#include "common.h"
#include "object/counternode.h"
#include "object/keyframeanim.h"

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

class cRailManNode : public cBxSortObjNode {
public:
    cRailManNode(const int bucket);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x0C */ char Unknown0C[0x1C];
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
    void func_001403C0();

    /* 0x2C */ char Unknown2C[0xC];
    /* 0x38 */ int Unknown38;
    /* 0x3C */ char Unknown3C[0x144];
    /* 0x180 */ char Unknown180[6];
    /* 0x186 */ char Unknown186[0x26];
    /* 0x1AC */ char Unknown1AC[6];
};

#endif /* OBJECT_RAILMANNODE_H */
