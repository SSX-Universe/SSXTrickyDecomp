#ifndef UNKNOWN_TU_00198810_H
#define UNKNOWN_TU_00198810_H

#include "common.h"
#include "object/railmannode.h"

// descriptive name
struct tAnimObjectData;

// The translation of a transform. Descriptive name.
inline t4Vector getMatrixPosition(const t4Matrix& m)
{
    t4Vector position = m.Rows[3];
    return position;
}

// Animating course objects. The state precedes the controller in each replay constructor.
class cAnimObjectNodeState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ short AnimType; // SSX 3's names from here on: 2 plays back and forth, 1 starts again, 0 plays once
    /* 0x0C */ int AnimActive;
    /* 0x10 */ int AnimComplete;
    /* 0x14 */ int Delay; // ticks
    /* 0x18 */ int Unknown18; // ticks between two runs of the instance's script, below zero for no limit
    /* 0x1C */ int Unknown1C; // ticks left of them
    /* 0x20 */ float AnimSpeed;
    /* 0x24 */ float CurrTime;
    /* 0x28 */ float FromTime;
    /* 0x2C */ float ToTime;
};

// descriptive name
struct tAnimObjectBounds {
    /* 0x00 */ t4Vector Center;
    /* 0x10 */ t4Vector Extent;
    /* 0x20 */ t4Vector Min;
    /* 0x30 */ t4Vector Max;
    /* 0x40 */ char Box[0x88]; // a cBroadPhaseBox, which object/broadphasebox.h pads to 0x90
    /* 0xC8 */ t3Vector UnknownC8;
};

class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start, int flag);
    cAnimObjectNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
    virtual void update();
    virtual void func_0017DF00();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float arg);
    virtual void func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void func_00198FC0();
    void func_00199030();
    virtual void loseFocus();
    virtual void func_00199258();
    virtual void func_00199320(tInstanceRecord* instance, int flag);
    virtual int func_0019ADE8();
    t4Matrix* func_001998D0(int index);
    void func_00199CC8(const t4Vector& center, const t3Vector& value);
    tAnimObjectBounds* func_00199D08();
    bool func_0019ADF8();
    void func_0019ADF0(const t4Vector& center, const t3Vector& value);
    bool func_0019AA18(); // whether the instance is in view

    /* 0x5C */ int FrameCount;
    /* 0x60 */ cMeshAnimFrame* Frames;
    /* 0x64 */ tAnimObjectBounds* Bounds;
};

class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimDeltaNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimDeltaNode();
    virtual void signal(int signal, float arg);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x68 */ float Delta;
};

class cAnimComboNodeState {
public:
    /* 0x00 */ int ComboSize;
    /* 0x04 */ int ComboMarker;
    /* 0x08 */ float AnimSpeed2;
    /* 0x0C */ float CurrTime2;
    /* 0x10 */ float FromTime2;
    /* 0x14 */ float ToTime2;
    /* 0x18 */ char AnimActive2;
    /* 0x19 */ char AnimComplete2;
    /* 0x1A */ char Stop;
    /* 0x1B */ char StopInPlace;
};

class cAnimComboNode : public cAnimComboNodeState, public cAnimObjectNode {
public:
    cAnimComboNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimComboNode();
    virtual void func_00199258();
    virtual void signal(int signal, float arg);
    virtual void loseFocus();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x84 */ t4Matrix* ComboXform;
};

class cAnimTexFlipNodeState {
public:
    /* 0x00 */ int FlipSize;
    /* 0x04 */ int FlipMarker;
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ int Texture;
    /* 0x14 */ char Unknown14[4];
};

class cAnimTexFlipNode : public cAnimTexFlipNodeState, public cAnimObjectNode {
public:
    cAnimTexFlipNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimTexFlipNode();
    virtual void func_0017DF00();
    virtual void func_00199320(tInstanceRecord* instance, int flag);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x80 */ cTexFlip Flip;
};

#endif /* UNKNOWN_TU_00198810_H */
