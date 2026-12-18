#ifndef OBJECT_COUNTERNODE_H
#define OBJECT_COUNTERNODE_H

#include "common.h"

// A replay frame (the SSX 3 decomp's cBxReplayFrame): the node state is written to it and read back.
class cBxReplayFrame {
public:
    void write(const char* data, int size);
    void read(char* data, int size);
};

// The base of the world's objects that update each frame. Only what decompiled code uses is declared: the first
// 8 bytes hold the state (cBxSortObjNodeState), the vtable pointer follows them (GCC 2.x layout).
class cBxSortObjNode {
public:
    cBxSortObjNode(const int bucket, const int type);
    virtual ~cBxSortObjNode();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x00 */ char Unknown00[8];
};

class cControllerNode;

// A world instance, as far as the controller nodes use it (the SSX 3 decomp's tInstanceRecord; Tricky's is
// larger and laid out differently).
struct tInstanceRecord {
    /* 0x00 */ char Unknown00[0xE4];
    /* 0xE4 */ cControllerNode* m_pActiveNode; // the node driving the instance
    /* 0xE8 */ int m_iFlags;
};

// An object driven by the world's scripts. Size 0x2C.
class cControllerNode : public cBxSortObjNode {
public:
    cControllerNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
    void signal(int signal, float arg);
    // Virtual in retail (slots 21 and 22; the slots before them aren't declared yet).
    void expire(const bool runscript);
    void loseFocus();
    void setActiveNode(tInstanceRecord* inst);
    void clearActiveNode(tInstanceRecord* inst);
    bool runExpireScript();

    /* 0x0C */ char Unknown0C[0x1C];
    /* 0x28 */ tInstanceRecord* Instance; // the world instance it drives
};

// A counter node's saved state, written to the replay as one block. Size 0x10.
class cCounterNodeState {
public:
    /* 0x00 */ int StateSize; // 0x10 when written
    /* 0x04 */ int StateMarker; // 0xDEADBEFE when written
    /* 0x08 */ short Count;
    /* 0x0A */ short Counted; // a bit for each signal argument 1-10 that was counted
    /* 0x0C */ int StateUnknown0C;
};

// An object that counts the signals it receives. RTTI lists cCounterNodeState before cControllerNode, but the
// retail layout has the controller node first (vtable pointer at 8) and the state at 0x2C.
class cCounterNode : public cControllerNode, public cCounterNodeState {
public:
    cCounterNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
    void signal(int signal, float arg);
    void expire(const bool runscript);
    void loseFocus();
};

#endif /* OBJECT_COUNTERNODE_H */
