#ifndef OBJECT_ANIMOBJECT_H
#define OBJECT_ANIMOBJECT_H

#include "replay/recordheader.h"
#include "common.h"
#include "object/broadphasebox.h"
#include "bx/appman.h"
#include "object/railmannode.h"
#include "render/graphicsman.h"

// Descriptive names: what an animated object does when its animation ends.
enum tAnimObjectType {
    kAnimObject_Once = 0,
    kAnimObject_Again = 1,
    kAnimObject_BackAndForth = 2,
};

// Descriptive names: the signals that the animated nodes know.
enum tAnimSignal {
    kAnimSignal_Delay = 1,   // wait for some seconds
    kAnimSignal_Advance = 2, // play some more frames (cAnimDeltaNode)
    kAnimSignal_Combo = 3,   // go over to the second animation (cAnimComboNode)
    kAnimSignal_SetTime = 4, // go to a frame
};

// Descriptive name: the only direction that the nodes ask for.
enum { kAnimDir_Backwards = 4 };

// What a script asks for to animate an object.
struct tAnimObjectData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Type; // a tAnimObjectType
    /* 0x10 */ float FromTime; // times are in 30ths of a second, below zero for the animation's own
    /* 0x14 */ float ToTime;
    /* 0x18 */ float Speed;
    /* 0x1C */ float SpeedRange;
    /* 0x20 */ float ScriptInterval; // the seconds between two runs of the instance's script
    /* 0x24 */ int RandomStart;
    /* 0x28 */ int Dir;
};

// The same for a combo node.
struct tAnimComboData : tAnimObjectData {
    /* 0x2C */ float StartTime;
    /* 0x30 */ float EndTime;
    /* 0x34 */ float ComboSpeed;
    /* 0x38 */ int StopAtEnd; // below zero to keep the last frame
};

// The same for a texture flip node.
struct tAnimTexFlipData : tAnimObjectData {
    /* 0x2C */ int StartTexture; // below zero for a random one, -2 for a random one at each flip
    /* 0x30 */ float FlipSpeed;  // flips a second
};

// What an animated object writes to the replay.
class cAnimObjectNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ short AnimType; // a tAnimObjectType
    /* 0x0C */ int AnimActive;
    /* 0x10 */ int AnimComplete;
    /* 0x14 */ int Delay; // ticks
    /* 0x18 */ int ScriptInterval; // the ticks between two runs of the instance's script, below zero for no limit
    /* 0x1C */ int ScriptDelay; // the ticks left of them
    /* 0x20 */ float AnimSpeed;
    /* 0x24 */ float CurrTime;
    /* 0x28 */ float FromTime;
    /* 0x2C */ float ToTime;
};

// Descriptive name: the box that an animated object is hit in.
struct tAnimObjectBounds {
    /* 0x00 */ t4Vector Center;
    /* 0x10 */ t4Vector Extent;
    /* 0x20 */ t4Vector Min;
    /* 0x30 */ t4Vector Max;
    /* 0x40 */ cBroadPhaseBox Box;
    /* 0xC8 */ t3Vector Rotation;
};

class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start,
                    int cacheNow);
    cAnimObjectNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
    virtual void update();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float arg);
    virtual void onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    // Descriptive name: moves the bounds to where the object is.
    void updateBounds();
    // Descriptive name: counts the time down until the instance's script may run again.
    void countScriptDelay();
    virtual void loseFocus();
    virtual void cacheFrame();
    // Descriptive name: draws the instance with the matrices of its animated meshes.
    virtual void drawInstance(const t4Matrix* transform, int clip);
    // Descriptive name: returns the matrix of an animated mesh.
    t4Matrix* getFrameMatrix(int index);
    // Descriptive name: moves and turns the bounds.
    void setBoundsPose(const t4Vector& center, const t3Vector& rotation);
    // Descriptive name: the bounds of an animated object, 0 for the other nodes.
    virtual tAnimObjectBounds* getBounds();
    virtual int hasBounds() { return Bounds != 0; } // whether it has bounds
    // Descriptive name: takes the place and rotation a spline path gives its instance.
    virtual void setPosition(const t4Vector& center, const t3Vector& rotation)
    {
        setBoundsPose(center, rotation);
    }
    // Descriptive name: how many of its meshes are animated.
    virtual int getFrameCount() { return FrameCount; }
    // Descriptive name: whether the instance is in view.
    bool isInView();
    // Descriptive name: makes the frames of the meshes that have an animation.
    void createFrames(); // makes the frames of the meshes that have an animation
    virtual void makeBounds(); // makes the bounds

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
    virtual void drawInstance(const t4Matrix* transform, int clip);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x80 */ cTexFlip Flip;
};

#endif /* OBJECT_ANIMOBJECT_H */
