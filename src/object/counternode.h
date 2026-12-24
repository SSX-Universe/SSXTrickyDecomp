#ifndef OBJECT_COUNTERNODE_H
#define OBJECT_COUNTERNODE_H

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"
#include "bx/bxobjnode.h"
#include "object/instancerecord.h"
#include "object/materialrecord.h"
#include "replay/recordheader.h"

// Descriptive name: whether a node is of a type.
inline bool isNodeType(const cBxTypeObjNode* node, int type) { return node->ObjNodeType == type; }

class cControllerNode;

// Descriptive names: what a script can tell every node (cControllerNode::signal).
enum tNodeSignal {
    kNodeSignal_Start = 7, // the instance's emitters and spline path go on
    kNodeSignal_Stop = 8,
};

// Descriptive names: how a counter node counts.
enum tCounterSignal {
    kCounterSignal_CountOnce = 1, // each number once
    kCounterSignal_CountInOrder = 2, // and only after the number before it
    kCounterSignal_Count = 3,
};

// Descriptive names: what a script does to an instance and its node.
enum tMakeDeadType {
    kMakeDead_Remove = 0, // no node any more
    kMakeDead_Expire = 1,
    kMakeDead_Dead = 2,
    kMakeDead_DeadAndStopped = 3,
    kMakeDead_Restore = 4,
};
class cBoarder;
class cWorldIntersectType;
struct tCollideInfo;
struct tIntersectInfo;

// What a script asks for to take an instance out of the world or put it back.
struct tMakeDeadData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Type; // a tMakeDeadType
};

// A node that drives an instance of the course.
class cControllerNode : public cBxSortObjNode {
public:
    cControllerNode(const int bucket, const int type, tInstanceRecord* inst);
    cControllerNode(const int bucket, cBxReplayFrame* data);
    virtual ~cControllerNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    // Descriptive names: whether the node rests until something wakes it up, as a roller that lies still.
    virtual int isIdle() { return 0; }
    virtual void goIdle() {}
    virtual void wakeUp() {}
    virtual int canWakeUp() { return 1; }
    // Descriptive name: whether it has bounds of its own.
    virtual int hasBounds() { return 0; }
    // Descriptive name: the instance, as a number.
    virtual int getInstance() { return reinterpret_cast<int>(Instance); }
    virtual void func_0013B7A0() {} // empty, as the two below; no node has its own and no caller was found
    virtual void onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end) {}
    // Descriptive name: something other than a rider hit it.
    virtual void bump(const tCollideInfo* collide, const tIntersectInfo* hit) { wakeUp(); }
    virtual void func_0013B768() {}
    // Descriptive name: makes the bounds.
    virtual void makeBounds() {}
    virtual void expire(const bool runscript);
    virtual void loseFocus();
    virtual void signal(int signal, float arg);
    // Descriptive name: takes the place and rotation a spline path gives its instance. Nothing here; cAnimObjectNode
    // overrides it.
    virtual void setPosition(const t4Vector& position, const t3Vector& rotation) {}
    virtual void func_0013B750() {}
    // Descriptive name: the bounds of an animated object, 0 for the other nodes.
    virtual struct tAnimObjectBounds* getBounds() { return 0; }
    void runCollideScript(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    void makeThisDead();
    void setActiveNode(tInstanceRecord* inst);
    void clearActiveNode(tInstanceRecord* inst);
    bool runExpireScript();
    // Descriptive name: tests a shape against the node's instance.
    float intersectInstance(cWorldIntersectType* test, tIntersectInfo* info);

    /* 0x28 */ tInstanceRecord* Instance; // the world instance it drives
};

// Keeps an instance that is out of use.
class cDeadNode : public cControllerNode {
public:
    cDeadNode(tInstanceRecord* inst, int stopped);
    virtual ~cDeadNode();
    virtual void expire(const bool runscript) {}
    virtual void loseFocus() {}
    virtual void signal(int signal, float arg) {}
};

// Keeps an instance that has been put back.
class cRestoreNode : public cControllerNode {
public:
    cRestoreNode(tInstanceRecord* inst);
    cRestoreNode(int bucket, cBxReplayFrame* data);
    virtual ~cRestoreNode();
    virtual void expire(const bool runscript) {}
    virtual void signal(int signal, float arg) {}
    virtual void writeToReplayFrame(cBxReplayFrame* data);
};

void makeDead(tInstanceRecord* inst, const tMakeDeadData* data);

// What a counter node writes to the replay.
class cCounterNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ short Count;
    /* 0x0A */ short Counted; // a bit for each signal argument 1-10 that was counted
    /* 0x0C */ int Timeout; // ticks until it expires
};

struct tMakeCounterData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int StartCount;
    /* 0x10 */ float Timeout;
};

// Counts the signals it gets and then runs the instance's script.
class cCounterNode : public cControllerNode, private cCounterNodeState {
public:
    virtual ~cCounterNode() {}
    cCounterNode(const int bucket, tInstanceRecord* inst, tMakeCounterData* data);
    virtual void update();
    cCounterNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
    void signal(int signal, float arg);
    void expire(const bool runscript);
    void loseFocus();
};

#endif /* OBJECT_COUNTERNODE_H */
