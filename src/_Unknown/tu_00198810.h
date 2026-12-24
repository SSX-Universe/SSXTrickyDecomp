#ifndef UNKNOWN_TU_00198810_H
#define UNKNOWN_TU_00198810_H

#include "replay/recordheader.h"
#include "common.h"
#include "object/broadphasebox.h"
#include "bx/appman.h"
#include "object/railmannode.h"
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

// render/lightman's functions for a model's lights. Column i of the first matrix is light i's direction, and the last
// row of the second, which has their colours, is the ambient colour.
void setLightMats(tLightMats* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
// Descriptive name: turns the lights' directions into a model's space.
void turnLightMats(tLightMats* lights, const t4Matrix* transform); // turns the directions into the model's space

// Animating course objects. The state precedes the controller in each replay constructor.
class cAnimObjectNodeState : public cReplayRecordHeader {
public:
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

class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start, int flag);
    cAnimObjectNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
    virtual void update();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float arg);
    virtual void onCollide(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    // Descriptive name: moves the bounds to where the object is.
    void updateBounds();
    void func_00199030();
    virtual void loseFocus();
    virtual void cacheFrame();
    // Descriptive name: draws the instance with the matrices of its animated meshes.
    virtual void drawInstance(const t4Matrix* transform, int flag);
    // Descriptive name: returns the matrix of an animated mesh.
    t4Matrix* getFrameMatrix(int index);
    void func_00199CC8(const t4Vector& center, const t3Vector& value);
    // Descriptive name: the bounds of an animated object, 0 for the other nodes.
    virtual tAnimObjectBounds* getBounds();
    virtual int func_0013B7B0() { return Bounds != 0; } // whether it has bounds
    // Descriptive name: takes the place and rotation a spline path gives its instance.
    virtual void setPosition(const t4Vector& center, const t3Vector& value)
    {
        func_00199CC8(center, value);
    }
    // Descriptive name: Returns the number of frames.
    virtual int getFrameCount() { return FrameCount; }
    // Whether the instance is in view.
    // Descriptive name: whether the instance is in view.
    bool isInView();
    // Descriptive name: makes the frames of the meshes that have an animation.
    void createFrames(); // makes the frames of the meshes that have an animation
    virtual void func_0013B760(); // makes the bounds

    /* 0x5C */ int FrameCount;
    /* 0x60 */ cMeshAnimFrame* Frames;
    /* 0x64 */ tAnimObjectBounds* Bounds;
};

class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimDeltaNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimDeltaNode() {}
    virtual void update();
    virtual void signal(int signal, float arg);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x68 */ float Delta;
};

class cAnimComboNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ float AnimSpeed2;
    /* 0x0C */ float CurrTime2;
    /* 0x10 */ float FromTime2;
    /* 0x14 */ float ToTime2;
    /* 0x18 */ char AnimActive2;
    /* 0x19 */ char AnimComplete2;
    /* 0x1A */ char Stop;
    /* 0x1B */ char StopInPlace;
};

class cAnimComboNode : private cAnimComboNodeState, public cAnimObjectNode {
public:
    cAnimComboNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimComboNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimComboNode();
    virtual void cacheFrame();
    virtual void signal(int signal, float arg);
    virtual void loseFocus();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x84 */ t4Matrix* ComboXform;
};

class cAnimTexFlipNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ float FlipTime; // flips at 1
    /* 0x0C */ float FlipStep;
    /* 0x10 */ int Texture;
    /* 0x14 */ int RandomTexture;
};

class cAnimTexFlipNode : private cAnimTexFlipNodeState, public cAnimObjectNode {
public:
    cAnimTexFlipNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimTexFlipNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimTexFlipNode() {}
    virtual void update();
    virtual void render();
    // Descriptive name: draws the instance with the matrices of its animated meshes.
    virtual void drawInstance(const t4Matrix* transform, int flag);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x80 */ cTexFlip Flip;
};

#endif /* UNKNOWN_TU_00198810_H */
