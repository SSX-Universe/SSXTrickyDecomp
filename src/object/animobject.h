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

// Descriptive name: the value of tAnimObjectData::Dir for playing backwards; with any other the animation plays forwards.
enum { kAnimDir_Backwards = 4 };

// What a script asks for to animate an object.
struct tAnimObjectData : tMakeNodeData {
    /* 0x0C */ int Type; // a tAnimObjectType
    /* 0x10 */ float FromTime; // times are in 30ths of a second, below zero for the animation's own
    /* 0x14 */ float ToTime;
    /* 0x18 */ float Speed;
    /* 0x1C */ float SpeedRange;
    /* 0x20 */ float ScriptInterval; // the seconds between two runs of the instance's script
    /* 0x24 */ int RandomStart; // whether it starts at a random time
    /* 0x28 */ int Dir; // kAnimDir_Backwards or anything else
};

// The same for a combo node.
struct tAnimComboData : tAnimObjectData {
    /* 0x2C */ float StartTime;
    /* 0x30 */ float EndTime;
    /* 0x34 */ float ComboSpeed;
    // 0 to go on with the first animation, below zero to stay at the last frame, above it to stop where the first one was.
    /* 0x38 */ int StopAtEnd;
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

// Plays the animation of an instance's meshes.
class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    // start isn't 0 when a hit made the node: then its script waits before it runs again.
    cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start,
                    int cacheNow);
    cAnimObjectNode(int bucket, cBxReplayFrame* frame);
    virtual ~cAnimObjectNode();
    virtual void update();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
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
    virtual int hasBounds() { return Bounds != 0; }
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
    void createFrames();
    virtual void makeBounds();

    /* 0x5C */ int FrameCount;
    /* 0x60 */ cMeshAnimFrame* Frames;
    /* 0x64 */ tAnimObjectBounds* Bounds;
};

// Plays an animation only as far as the signals ask for (kAnimSignal_Advance).
class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimDeltaNode(int bucket, cBxReplayFrame* frame);
    virtual ~cAnimDeltaNode() {}
    virtual void update();
    virtual void signal(int signal, float arg);
    virtual void writeToReplayFrame(cBxReplayFrame* frame);

    /* 0x68 */ float Delta; // the seconds of the animation it has yet to play
};

// What a combo node writes to the replay: the second animation.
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

// Plays an animation, and a second one from there when a signal asks for it (kAnimSignal_Combo).
class cAnimComboNode : private cAnimComboNodeState, public cAnimObjectNode {
public:
    cAnimComboNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimComboNode(int bucket, cBxReplayFrame* frame);
    virtual ~cAnimComboNode();
    virtual void cacheFrame();
    virtual void signal(int signal, float arg);
    virtual void loseFocus();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* frame);

    /* 0x84 */ t4Matrix* ComboXform; // where the first animation left each mesh
};

// What an animated texture flip node writes to the replay.
class cAnimTexFlipNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ float FlipTime; // flips at 1
    /* 0x0C */ float FlipStep;
    /* 0x10 */ int Texture;
    /* 0x14 */ int RandomTexture;
};

// Plays an animation and flips through the instance's textures.
class cAnimTexFlipNode : private cAnimTexFlipNodeState, public cAnimObjectNode {
public:
    cAnimTexFlipNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimTexFlipNode(int bucket, cBxReplayFrame* frame);
    virtual ~cAnimTexFlipNode() {}
    virtual void update();
    virtual void render();
    // Descriptive name: draws the instance with the matrices of its animated meshes.
    virtual void drawInstance(const t4Matrix* transform, int clip);
    virtual void writeToReplayFrame(cBxReplayFrame* frame);

    /* 0x80 */ cTexFlip Flip;
};

#endif /* OBJECT_ANIMOBJECT_H */
