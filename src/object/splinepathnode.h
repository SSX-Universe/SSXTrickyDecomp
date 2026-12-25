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

// Descriptive names: what happens at the end of the path.
enum tSplinePathEnd {
    kSplinePathEnd_Done = 0,
    kSplinePathEnd_Restart = 1, // anything but the other three
    kSplinePathEnd_TurnBack = 2,
    kSplinePathEnd_Stop = 3,
};

// Descriptive names: which angles follow the path.
enum tSplinePathTurn {
    kSplinePathTurn_Both = 0,
    kSplinePathTurn_Heading = 1,
    kSplinePathTurn_Pitch = 2,
    kSplinePathTurn_None = 3,
};

class cSplineSegment;
// Descriptive name: the bytes of a cSplineCursor that go into the replay as they are: the header and Index.
enum { SPLINE_CURSOR_REPLAY_SIZE = 0xC };

// Descriptive name: a place on one of the course's spline paths. The first three members go to the replay.
class cSplineCursor {
public:
    cSplineCursor() { Segment = 0; }
    ~cSplineCursor() {}
    void init(int index);
    // Descriptive name: Goes forward to the segment that holds the distance.
    cSplineSegment* findSegmentForward(float distance);
    // Descriptive name: Goes back to the segment that holds the distance.
    cSplineSegment* findSegmentBackward(float distance);
    void getPos(t4vect* position, t4vect* direction, float distance);
    int isVisible(); // whether its box is in view
    void draw(const tARGB* colour);
    float calcLength(); // the length of the whole path
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    float getLength() const { return Length; }
    int getIndex() const { return Index; }

    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Index;
    /* 0x0C */ cSplineSegment* Segment; // the one last used
    /* 0x10 */ float Length;
};

// Where a copy of the model is on the path (the allocation is called "SplinePathModelPoses"). Size 0x20.
struct tSplinePathPose {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t3Vector Rotation;
};

// What a spline path node writes to the replay. Size 0x3C.
class cSplinePathNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int NumPoses;
    /* 0x0C */ int EndMode; // a tSplinePathEnd
    /* 0x10 */ int TurnMode; // a tSplinePathTurn
    /* 0x14 */ int ShowsPath; // whether the path itself is drawn, as a line
    /* 0x18 */ int IsDone; // set at the end of the path with kSplinePathEnd_Done
    /* 0x1C */ float HeadingOffset; // in radians
    /* 0x20 */ float Spacing; // the distance between two copies
    /* 0x24 */ float Speed; // a tick
    /* 0x28 */ float Distance; // of the first copy from the start of the path
    /* 0x2C */ tARGB PathColour;
};

// Descriptive name: what a script gives to start one.
struct tSplinePathData : tMakeNodeData {
    /* 0x0C */ int Path; // the path's index
    /* 0x10 */ int EndMode; // a tSplinePathEnd
    /* 0x14 */ int TurnMode; // a tSplinePathTurn
    /* 0x18 */ int NumPoses;
    /* 0x1C */ float Speed; // in metres a second
    /* 0x20 */ float HeadingOffset; // in radians
    /* 0x24 */ int ShowPath;
    /* 0x28 */ float PathAlpha; // the colour the path is drawn in
    /* 0x2C */ float PathRed;
    /* 0x30 */ float PathGreen;
    /* 0x34 */ float PathBlue;
};

// Moves an instance, or copies of its model, along a spline path. Size 0xA0.
class cSplinePathNode : public cBxSortObjNode, private cSplinePathNodeState {
public:
    cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data);
    cSplinePathNode(int bucket, cBxReplayFrame* frame);
    virtual ~cSplinePathNode();
    virtual void update();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
    // Descriptive name: puts every copy at its place on the path.
    void updatePoses(t4Vector* direction);
    // Descriptive name: puts one copy at a distance along the path.
    void updatePose(int index, t4Vector* direction, float distance);
    // Descriptive name: sets the speed so that the object keeps ahead of the leading player.
    void updateSpeed(t4Vector* direction);
    // Descriptive name: Sets the speed along the path.
    void setSpeed(float speed) { Speed = speed / 60.0f; } // in units a second
    // Descriptive name: Sets the colour the path is drawn in.
    void setColour(const tRGB& colour) { PathColour = tARGB(1.0f, colour.R, colour.G, colour.B); }

    /* 0x64 */ cSplineCursor Path;
    /* 0x78 */ tInstanceRecord* Instance;
    /* 0x7C */ tSplinePathPose* Poses; // NumPoses of them
    /* 0x80 */ t4Vector BoxMin; // the corners of a cube around the instance, from its position
    /* 0x90 */ t4Vector BoxMax;
};

tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxReplayFrame* frame); // reads a reference back

#endif /* OBJECT_SPLINEPATHNODE_H */
