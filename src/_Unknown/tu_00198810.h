#ifndef UNKNOWN_TU_00198810_H
#define UNKNOWN_TU_00198810_H

// Inline functions have out-of-line copies in this unit (#pragma implementation in the .cpp).
#pragma interface

#include "common.h"
#include "object/broadphasebox.h"
#include "object/railmannode.h"
#include "ai/ai.h"
#include "render/ps2graphicsman.h"

// What a script asks for to animate an object. The first part's names are from SSX 3's tMakeAnimObjectData.
struct tAnimObjectData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Type;
    /* 0x10 */ float FromTime; // times are in 30ths of a second, below zero for the animation's own
    /* 0x14 */ float ToTime;
    /* 0x18 */ float Speed;
    /* 0x1C */ float SpeedRange;
    /* 0x20 */ float Unknown20; // seconds between two runs of the instance's script
    /* 0x24 */ int RandomStart;
    /* 0x28 */ int Dir; // 4 plays backwards
};

// The same for a combo node (descriptive member names).
struct tAnimComboData : tAnimObjectData {
    /* 0x2C */ float StartTime;
    /* 0x30 */ float EndTime;
    /* 0x34 */ float ComboSpeed;
    /* 0x38 */ int StopAtEnd; // below zero to keep the last frame
};

// The same for a texture flip node (descriptive member names).
struct tAnimTexFlipData : tAnimObjectData {
    /* 0x2C */ int StartTexture; // below zero for a random one, -2 for a random one at each flip
    /* 0x30 */ float FlipSpeed;  // flips a second
};

// The lights on a model: three directions and their colours, as render/lightman lays them out for the VU (descriptive
// names).
struct tLightMatrices {
    /* 0x00 */ t4Matrix Directions; // light i's direction is column i
    /* 0x40 */ t4Matrix Colours;    // the last row is the ambient colour
};
void func_001CE140(tLightMatrices* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
void func_001CE310(tLightMatrices* lights, const t4Matrix* transform); // turns the directions into the model's space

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
    /* 0x40 */ cBroadPhaseBox Box;
    /* 0xC8 */ t3Vector UnknownC8;
};

// Descriptive name: a transform's position. By value through a local: func_00199320 stores the copy twice.
inline t4Vector getMatrixPosition(const t4Matrix& m)
{
    t4Vector position = m.Rows[3];
    return position;
}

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
    virtual void func_00199320(const t4Matrix* transform, int flag);
    virtual int func_0019ADE8();
    t4Matrix* func_001998D0(int index);
    void func_00199CC8(const t4Vector& center, const t3Vector& value);
    tAnimObjectBounds* func_00199D08();
    bool func_0019ADF8();
    void func_0019ADF0(const t4Vector& center, const t3Vector& value);
    // Whether the instance is in view.
    bool func_0019AA18()
    {
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        return D_00337C58->Unknown724->func_001E1B10(min, max) != 1;
    }
    void func_0019AAB0(); // makes the frames of the meshes that have an animation
    void func_001999E8(); // makes the bounds

    /* 0x5C */ int FrameCount;
    /* 0x60 */ cMeshAnimFrame* Frames;
    /* 0x64 */ tAnimObjectBounds* Bounds;
};

class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimDeltaNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimDeltaNode();
    virtual void update();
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
    cAnimComboNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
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
    /* 0x08 */ float FlipTime; // flips at 1
    /* 0x0C */ float FlipStep;
    /* 0x10 */ int Texture;
    /* 0x14 */ int RandomTexture;
};

class cAnimTexFlipNode : public cAnimTexFlipNodeState, public cAnimObjectNode {
public:
    cAnimTexFlipNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimTexFlipNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimTexFlipNode();
    virtual void update();
    virtual void func_0017DF00();
    virtual void func_00199320(const t4Matrix* transform, int flag);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x80 */ cTexFlip Flip;
};

#endif /* UNKNOWN_TU_00198810_H */
