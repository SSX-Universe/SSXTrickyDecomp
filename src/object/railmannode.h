#ifndef OBJECT_RAILMANNODE_H
#define OBJECT_RAILMANNODE_H

#include "common.h"
#include "object/counternode.h"
#include "object/keyframeanim.h"
#include "ai/airefman.h"

// Callees shared by several nodes of this file: they work on a sub-object the node embeds (SSX 3's
// effect and light helpers); the sub-objects' classes aren't known yet.
void func_001D8BC8(void* sub);
void func_001D8AC8(void* sub);
void func_001D8D48(void* sub, cBxReplayFrame* data);
// Write a pointed-to value of a node to the replay (unnamed; the last argument is the frame again).
void func_00192FE8(cBxReplayFrame* frame, char* data, cBxReplayFrame* frame2);
void func_00193020(cBxReplayFrame* frame, char* data, cBxReplayFrame* frame2);
void func_00192F30(cBxReplayFrame* frame, cAIUnknownRefItem* item, cBxReplayFrame* frame2);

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
// A flip of texture frames on a world instance (RTTI name; SSX 3's cTexFlipModifier does the same job). The nodes
// that flip textures embed one. Not much of it is known. Size 0x278.
class cTexFlip {
public:
    cTexFlip();
    virtual ~cTexFlip();
    void func_00142DA8();

    /* 0x000 */ int Unknown0;
    /* 0x004 */ int Unknown4;
    /* 0x008 */ int Unknown8;
    /* 0x00C */ int Unknown0C;
    /* 0x010 */ char Unknown10[0x264];
};

class cCrackedNode : public cControllerNode, public cCrackedNodeState {
public:
    cCrackedNode(const int bucket, cBxReplayFrame* data);
    void func_001457A0();
    void func_001457E8(int unused, void* arg);
    void func_00145808(void* arg);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    void expire(const bool runscript);
    void loseFocus();

    /* 0x40 */ cTexFlip Unknown40;
};

// The RTTI lists no base; the vtable and the type-info function name cBxTypeObjNode.
class cEmitterNode : public cBxTypeObjNode {
public:
    void func_00147F28();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x18 */ cAIUnknownRefItem* Unknown18;
    /* 0x1C */ char* Unknown1C;
    /* 0x20 */ char Unknown20[0x10]; // a sub-object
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

// What a script asks for to make a debounce node (SSX 3's tMakeDebounceData; only the time is used so far).
struct tMakeDebounceData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Time;
};

// A node that ignores further collisions for a while (SSX 3 cDebounceNode; Tricky's has no type). Its
// RTTI lists no state class.
class cDebounceNode : public cControllerNode {
public:
    cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data);
    cDebounceNode(const int bucket, cBxReplayFrame* data);
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ int Life; // timer ticks left; expires at 0
};

// The classes below are the other node classes of this file. Their bases are from the __tf functions the
// vtables name (cZBoostNode and the others derive from cControllerNode, the tube-end and random boost nodes from
// cBoostNode, cUVScrollTexFlipNode from cUVScrollNode). Only what decompiled code uses is declared.

// A timer node's saved state. Size 0x10.
class cTimerNodeState {
public:
    /* 0x00 */ int StateSize; // 0x10 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF21 when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
};

// A node that runs two timers (RTTI: cTimerNodeState, cControllerNode).
class cTimerNode : public cControllerNode, public cTimerNodeState {
public:
    cTimerNode(const int bucket, cBxReplayFrame* data);
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A rail node's saved state. Size 0x14.
class cRailNodeState {
public:
    /* 0x00 */ int StateSize; // 0x14 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF13 when written
    /* 0x08 */ int StateRail; // the id of the rail it switches (-1 for none)
    /* 0x0C */ int StateTime; // timer ticks until it expires
    /* 0x10 */ int StateEnable; // whether it switches the rail on or off
};

// A node that switches a rail on or off and expires (RTTI: cRailNodeState, cControllerNode).
class cRailNode : public cControllerNode, public cRailNodeState {
public:
    cRailNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailNode();
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    void func_001403C0(); // switches the rail on
    void func_00140400(); // switches it off
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A boost node's saved state. Size 0x40.
class cBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBEFA when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ char StateUnknown20[0x20];
};

// Size 0x100.
class cBoostNode : public cControllerNode, public cBoostNodeState {
public:
    cBoostNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x70 */ char Unknown70[0x90];
};

class cLapBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF0D when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ char StateUnknown20[0x20];
};

class cLapBoostNode : public cControllerNode, public cLapBoostNodeState {
public:
    cLapBoostNode(const int bucket, cBxReplayFrame* data);
    void expire(const bool runscript);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A random boost node's saved state. Size 0x90.
class cRandomBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0x90 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF16 when written
    /* 0x08 */ char StateUnknown08[0x78];
    /* 0x80 */ char StateUnknown80[6];
    /* 0x86 */ char StateUnknown86[0xA];
};

class cRandomBoostNode : public cBoostNode, public cRandomBoostNodeState {
public:
    cRandomBoostNode(const int bucket, cBxReplayFrame* data);
    void func_001415A0();
    void writeToReplayFrame(cBxReplayFrame* data);
};

// Written to the replay after the node's own state: 0x18 bytes of an unnamed global.
extern char D_0031D338[0x18];

// A tube-end boost node's saved state. Size 0xC0.
class cTubeEndBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0xC0 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF29 when written
    /* 0x08 */ char StateUnknown08[0xA4];
    /* 0xAC */ char StateUnknownAC[6];
    /* 0xB2 */ char StateUnknownB2[0xE];
};

class cTubeEndBoostNode : public cBoostNode, public cTubeEndBoostNodeState {
public:
    cTubeEndBoostNode(const int bucket, cBxReplayFrame* data);
    void func_001419F8();
    void writeToReplayFrame(cBxReplayFrame* data);
};

class cZBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF26 when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ char StateUnknown20[0x20];
};

class cZBoostNode : public cControllerNode, public cZBoostNodeState {
public:
    cZBoostNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
};

class cTexFlipNodeState {
public:
    /* 0x00 */ int StateSize; // 0x2C when written
    /* 0x04 */ int StateMarker; // 0xDEADBF1D when written
    /* 0x08 */ char StateUnknown08[0x24];
};

class cTexFlipNode : public cControllerNode, public cTexFlipNodeState {
public:
    cTexFlipNode(const int bucket, cBxReplayFrame* data);
    void func_001433B8();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x58 */ cTexFlip Unknown58;
    /* 0x2D0 */ int Unknown2D0;
};

class cCrowdBoxNodeState {
public:
    /* 0x00 */ int StateSize; // 0x14 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF00 when written
    /* 0x08 */ char StateUnknown08[0xC];
};

class cCrowdBoxNode : public cControllerNode, public cCrowdBoxNodeState {
public:
    cCrowdBoxNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
};

class cMeshAnimNodeState {
public:
    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // 0xDEADBF10 when written
    /* 0x08 */ int StateUnknown08;
};

class cMeshAnimNode : public cControllerNode, public cMeshAnimNodeState {
public:
    cMeshAnimNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
};

class cTrickTriggerNodeState {
public:
    /* 0x00 */ int StateSize; // 0x20 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF20 when written
    /* 0x08 */ char StateUnknown08[0x18];
};

class cTrickTriggerNode : public cControllerNode, public cTrickTriggerNodeState {
public:
    cTrickTriggerNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A collide emitter node's saved state. Size 0x40.
class cCollideEmitterNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF28 when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ char StateUnknown20[0x20];
};

// A node that makes emitters collide (RTTI: cCollideEmitterNodeState, cBxTypeObjNode; the state comes first in
// RTTI but after the node in the layout).
class cCollideEmitterNode : public cBxTypeObjNode, public cCollideEmitterNodeState {
public:
    void func_0017DF00();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x60 */ cAIUnknownRefItem* Unknown60;
    /* 0x64 */ char* Unknown64;
    /* 0x68 */ char Unknown68[8];
    /* 0x70 */ char Unknown70[0x10]; // a sub-object
};

// A fence node's saved state. Size 0x1C.
class cFenceNodeState {
public:
    /* 0x00 */ int StateSize; // 0x1C when written
    /* 0x04 */ int StateMarker; // 0xDEADBF03 when written
    /* 0x08 */ char StateUnknown08[0x14];
};

class cFenceNode : public cControllerNode, public cFenceNodeState {
public:
    cFenceNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x48 */ char Unknown48[8];
    /* 0x50 */ char* Unknown50;
};

// A flag node's saved state. Size 0xC.
class cFlagNodeState {
public:
    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // 0xDEADBF04 when written
    /* 0x08 */ int StateUnknown08;
};

class cFlagNode : public cControllerNode, public cFlagNodeState {
public:
    cFlagNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x38 */ char Unknown38[0x10];
    /* 0x48 */ char* Unknown48;
};

// A UV scroll node's saved state. Size 0x24.
class cUVScrollNodeState {
public:
    /* 0x00 */ int StateSize; // 0x24 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF22 when written
    /* 0x08 */ char StateUnknown08[0x1C];
};

// A node that scrolls UVs (RTTI: cUVScrollNodeState, cControllerNode).
class cUVScrollNode : public cControllerNode, public cUVScrollNodeState {
public:
    cUVScrollNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x50 */ char* Unknown50;
};

// A UV scroll and texture flip node's saved state. Size 0x24. It comes first in the layout; the UV scroll node
// that follows at 0x24 carries the vtable pointer.
class cUVScrollTexFlipNodeState {
public:
    /* 0x00 */ int StateSize; // 0x24 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF23 when written
    /* 0x08 */ char StateUnknown08[0x1C];
};

class cUVScrollTexFlipNode : public cUVScrollTexFlipNodeState, public cUVScrollNode {
public:
    cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A node that plays a movie (RTTI: cControllerNode).
class cMovieNode : public cControllerNode {
public:
    cMovieNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A node that makes particles (RTTI: cControllerNode).
class cParticleNode : public cControllerNode {
public:
    cParticleNode(const int bucket, cBxReplayFrame* data);
    void func_0017DF00();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ char* Unknown2C;
    /* 0x30 */ float Unknown30; // the first member of a sub-object
    /* 0x34 */ char Unknown34[0xC];
};

#endif /* OBJECT_RAILMANNODE_H */
