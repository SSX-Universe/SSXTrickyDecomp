#ifndef OBJECT_COUNTERNODE_H
#define OBJECT_COUNTERNODE_H

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"
#include "bx/bxobjnode.h"
#include "object/instancerecord.h"
#include "object/materialrecord.h"
#include "object/nodesignals.h"
#include "replay/recordheader.h"

// Descriptive name: whether a node is of a type.
inline bool isNodeType(const cBxTypeObjNode* node, int type) { return node->ObjNodeType == type; }

class cControllerNode;

// Descriptive names: what a script does to an instance and its node.
enum tMakeDeadType {
    kMakeDead_Remove = 0, // ends its node, and the instance is as it started
    kMakeDead_Expire = 1,
    kMakeDead_Dead = 2, // out of use for good (cDeadNode)
    kMakeDead_DeadAndStopped = 3,
    kMakeDead_Restore = 4, // out of use until its part of the course goes out of use (cRestoreNode)
};
class cBoarder;
class cWorldIntersectType;
struct tCollideInfo;
struct tIntersectInfo;

// What every command that makes something starts with (cScriptNode gives the command itself).
struct tMakeNodeData {
    // Descriptive names.
    /* 0x00 */ int CommandType; // a tScriptCommandType
    /* 0x04 */ int CommandSize;
    /* 0x08 */ int Kind; // what to make: an ATYPE_ type, or a tScriptEffect
};

// What a script asks for to take an instance out of the world or put it back.
struct tMakeDeadData : tMakeNodeData {
    /* 0x0C */ int Type; // a tMakeDeadType
};

// A node that drives an instance of the course.
class cControllerNode : public cBxSortObjNode {
public:
    cControllerNode(const int bucket, const int type, tInstanceRecord* inst);
    cControllerNode(const int bucket, cBxReplayFrame* frame);
    virtual ~cControllerNode();
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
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
    // The numbers are in object/nodesignals.h; what arg is depends on the signal: a time, a speed, a texture and so on.
    virtual void signal(int signal, float arg);
    // Descriptive name: takes the place and rotation a spline path gives its instance. Nothing here; cAnimObjectNode
    // overrides it.
    virtual void setPosition(const t4Vector& position, const t3Vector& rotation) {}
    virtual void func_0013B750() {}
    // Descriptive name: the bounds of an animated object, 0 for the other nodes.
    virtual struct tAnimObjectBounds* getBounds() { return 0; }
    void runCollideScript(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    void makeThisDead(); // puts a dead node in its place
    void setActiveNode(tInstanceRecord* inst);
    void clearActiveNode(tInstanceRecord* inst);
    bool runExpireScript();
    // Descriptive name: tests a shape against the node's instance.
    float intersectInstance(cWorldIntersectType* test, tIntersectInfo* info);

    /* 0x28 */ tInstanceRecord* Instance; // the world instance it drives
};

// Keeps an instance out of use: it isn't drawn and can't be hit.
class cDeadNode : public cControllerNode {
public:
    cDeadNode(tInstanceRecord* inst, int stopped);
    virtual ~cDeadNode();
    virtual void expire(const bool runscript) {}
    virtual void loseFocus() {}
    virtual void signal(int signal, float arg) {}
};

// The same until its part of the course goes out of use: then loseFocus puts the instance back as it started.
class cRestoreNode : public cControllerNode {
public:
    cRestoreNode(tInstanceRecord* inst);
    cRestoreNode(int bucket, cBxReplayFrame* frame);
    virtual ~cRestoreNode();
    virtual void expire(const bool runscript) {}
    virtual void signal(int signal, float arg) {}
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
};

void makeDead(tInstanceRecord* inst, const tMakeDeadData* data);

// What a counter node writes to the replay.
class cCounterNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ short Count; // the signals it still waits for
    /* 0x0A */ short Counted; // a bit for each signal argument 1-10 that was counted
    /* 0x0C */ int Timeout; // ticks until it expires
};

// What a script asks for to make a counter node.
struct tMakeCounterData : tMakeNodeData {
    /* 0x0C */ int StartCount;
    /* 0x10 */ float Timeout; // seconds
};

// Counts the signals it gets and then runs the instance's script.
class cCounterNode : public cControllerNode, private cCounterNodeState {
public:
    virtual ~cCounterNode() {}
    cCounterNode(const int bucket, tInstanceRecord* inst, tMakeCounterData* data);
    virtual void update();
    cCounterNode(const int bucket, cBxReplayFrame* frame);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void signal(int signal, float arg);
    void expire(const bool runscript);
    void loseFocus();
};

#endif /* OBJECT_COUNTERNODE_H */
