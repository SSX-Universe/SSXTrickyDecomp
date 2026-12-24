#ifndef OBJECT_SPLINEPATHNODE_H
#define OBJECT_SPLINEPATHNODE_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "object/counternode.h"
#include "object/nodereplay.h"
#include "render/graphicstypes.h"
#include "replay/recordheader.h"

// Four floats a script gives (unnamed; nothing in this unit reads them).
struct tUnknown1FA108 {
    tUnknown1FA108() {}
    tUnknown1FA108(float a, float b, float c, float d)
        : Unknown00(a), Unknown04(b), Unknown08(c), Unknown0C(d)
    {
    }

    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
};


// A position on one of the course's spline paths (unnamed; its functions are at 0x2514C0). The first three members are
// what is written to the replay.
struct tAIUnknownRef80;
// Descriptive name: A place on a spline that can be moved along it.
class cSplineCursor {
public:
    cSplineCursor() { Segment = 0; }
    ~cSplineCursor() {}
    void init(int index);
    // Descriptive name: Goes forward to the segment that holds the distance.
    tAIUnknownRef80* findSegmentForward(float distance);
    // Descriptive name: Goes back to the segment that holds the distance.
    tAIUnknownRef80* findSegmentBackward(float distance);
    void getPos(t4vect* position, t4vect* direction, float distance);
    int isVisible(); // is its box in view?
    void draw(const tUnknown1FA108* colour); // draws the path
    float calcLength(); // the length of the whole path
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);
    float getLength() const { return Length; }
    int getIndex() const { return Index; }

    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // 0xDEADBF1A when written
    /* 0x08 */ int Index;
    /* 0x0C */ tAIUnknownRef80* Segment; // the one last used
    /* 0x10 */ float Length;
};

// Where a copy of the model is on the path (the allocation is called "SplinePathModelPoses"). Size 0x20.
struct tSplinePathPose {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t3Vector Rotation;
};

// What a spline path node writes to the replay (RTTI name). Size 0x3C.
class cSplinePathNodeState : public cReplayRecordHeader {
public:
    // StateSize is 0x3C and StateMarker 0xDEADBF1C when written.
    /* 0x08 */ int NumPoses;
    /* 0x0C */ int Unknown34; // at the path's end: 0 is done, 2 turns back, 3 stops, anything else starts again
    /* 0x10 */ int Unknown38; // which angles follow the path: 0 both, 1 the heading, 2 the pitch, 3 none
    /* 0x14 */ int Unknown3C;
    /* 0x18 */ int Unknown40; // set once it is done
    /* 0x1C */ float Unknown44; // added to the heading
    /* 0x20 */ float Spacing; // the distance between two copies
    /* 0x24 */ float Speed;
    /* 0x28 */ float Distance;
    /* 0x2C */ tUnknown1FA108 Unknown54;
};

// What a script gives to start one (unnamed).
struct tSplinePathData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Path; // the path's index
    /* 0x10 */ int Unknown10; // goes to Unknown34 of the node
    /* 0x14 */ int Unknown14; // to Unknown38
    /* 0x18 */ int NumPoses;
    /* 0x1C */ float Speed; // in metres a second
    /* 0x20 */ float Unknown20; // added to the heading
    /* 0x24 */ int Unknown24; // to Unknown3C
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
};

// Moves an instance, or copies of its model, along a spline path (RTTI name). Size 0xA0.
class cSplinePathNode : public cBxSortObjNode, private cSplinePathNodeState {
public:
    cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data);
    cSplinePathNode(int bucket, cBxReplayFrame* data);
    virtual ~cSplinePathNode();
    virtual void update();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    // Descriptive name: Updates the poses of the node.
    void updatePoses(t4Vector* direction);
    // Descriptive name: Updates the pose with this index.
    void updatePose(int index, t4Vector* direction, float distance);
    // Descriptive name: sets the speed by how far ahead of the last player the object is.
    void updateSpeed(t4Vector* direction);
    // Descriptive name: Sets the speed along the path.
    void setSpeed(float speed) { Speed = speed / 60.0f; } // in units a second
    // Descriptive name: Sets the colour the path is drawn in.
    void setColour(const tRGB& colour) { Unknown54 = tUnknown1FA108(1.0f, colour.R, colour.G, colour.B); }

    /* 0x64 */ cSplineCursor Path;
    /* 0x78 */ tInstanceRecord* Instance;
    /* 0x7C */ tSplinePathPose* Poses; // NumPoses of them
    /* 0x80 */ t4Vector Unknown80; // the box's corners from the instance's position, as cubes
    /* 0x90 */ t4Vector Unknown90;
};

cAIUnknownRefItem* readReplayInstance(cBxReplayFrame* unused, cBxReplayFrame* data); // reads a reference back

#endif /* OBJECT_SPLINEPATHNODE_H */
