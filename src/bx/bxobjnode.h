#ifndef BX_BXOBJNODE_H
#define BX_BXOBJNODE_H

#include "replay/recordheader.h"
#include "common.h"

class cAnimObjectNode;
class cControllerNode;

// A replay frame (the SSX 3 decomp's cBxReplayFrame): the node state is written to it and read back.
// A block of replay data with separate write and read cursors (SSX 3's cReplayFramePtr, without the vtable).
// Size 0x10.
// The saved form of a replay block's first word (SSX 3's tFramePtrSave).
struct tFramePtrSave {
    /* 0x0 */ int Type;
};
class cBxReplayFrame {
public:
    cBxReplayFrame();
    void initBlock(int size);
    void purgeBlock();
    void readRewind();
    void writeRewind();
    void write(const char* data, int size);
    void read(char* data, int size);
    // Unpacks a saved block into this one and moves *d past it (SSX 3's loadBlock).
    bool loadBlock(char** d, tFramePtrSave* ptrsave);
    // Empty in retail, as in SSX 3's cReplayFramePtr.
    void putFrameBlock(bool);
    void getFrameBlock(bool);
    // Reads without moving the read cursor.
    // Descriptive name: Copies data from the frame without moving its read position.
    void peekReplayData(char* data, int size);
    // Write and read the two sort index counters of cBxSortObjNode.
    // Descriptive name: writes the two counters the sorted nodes get their index from.
    void writeSortIndices();
    // Descriptive name: reads the two counters the sorted nodes get their index from.
    void readSortIndices();

    /* 0x0 */ char* Block;
    /* 0x4 */ char* WriteData;
    /* 0x8 */ char* ReadData;
    /* 0xC */ int Size; // bytes written
};

// The types of object node: what a script's command asks for and what a replay frame stores. The type's name and the
// prefix are SSX 3's (its numbers differ); the names are the classes', which are also the names of retail's
// allocations. The ones with 0x100 are the animated objects.
enum tObjNodeType {
    ATYPE_ROLLER = 0,
    ATYPE_DEBOUNCE = 2,
    ATYPE_DEAD = 5,
    ATYPE_COUNTER = 6,
    ATYPE_BOOST = 7,
    ATYPE_TIMER = 8,
    ATYPE_RAIL = 9,
    ATYPE_UVSCROLL = 10,
    ATYPE_TEXFLIP = 11,
    ATYPE_FENCE = 12,
    ATYPE_FLAG = 13,
    ATYPE_CRACKED = 14,
    ATYPE_LAPBOOST = 15,
    ATYPE_RANDOMBOOST = 16,
    ATYPE_CROWDBOX = 17,
    ATYPE_ZBOOST = 18,
    ATYPE_UVSCROLLTEXFLIP = 19,
    ATYPE_MESHANIM = 20,
    ATYPE_TRICKTRIGGER = 21,
    ATYPE_PARTICLE = 22,
    ATYPE_MOVIE = 23,
    ATYPE_TUBEENDBOOST = 24,
    ATYPE_ANIMOBJECT = 0x100,
    ATYPE_ANIMDELTA = 0x101,
    ATYPE_ANIMCOMBO = 0x102,
    ATYPE_ANIMTEXFLIP = 0x103,
    ATYPE_CAMERA = 1000,
    ATYPE_SCRIPT = 1001,
    ATYPE_SPLINEPATH = 1002,
    ATYPE_EMITTER = 1003,
    ATYPE_COLLIDEEMITTER = 1004,
    ATYPE_RAILMAN = 1005,
    ATYPE_RESTORE = 1006,
    ATYPE_BOARDER = 1007,
};

// The saved state of a node with a type, written to the replay as one block. Size 0xC.
class cBxTypeObjNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int ObjNodeType; // bit 8 is a flag (func_0017DD78)
};

// The saved state of a node with a render sort index. Size 0x10.
class cBxSortObjNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ unsigned int SortIndex;
    /* 0x0C */ unsigned int SectionId;
};

// A node of the object buckets (the SSX 3 decomp's cObjNode; its Tricky name is from the symbol table, with no
// RTTI). Size 0xC: the links, then the vtable pointer (GCC 2.x puts it after the data of the first base).
// Virtual order from the retail vtable (0x00386520).
class cBxObjNode {
public:
    cBxObjNode()
    {
        Next = 0;
        Prev = 0;
    }
    cBxObjNode(const int bucket);
    cBxObjNode(const int bucket, cBxReplayFrame* data);
    virtual ~cBxObjNode();
    virtual void update() {}
    virtual void render() {}
    virtual bool compare(cBxObjNode* node) const { return false; }
    virtual bool equal(cBxObjNode* node) const { return false; }
    virtual unsigned int getSortIndex() const { return 0; }
    virtual unsigned int getSectionId() { return 0; }
    virtual void writeToReplayFrame(cBxReplayFrame* data) {}
    virtual void readFromReplayFrame(cBxReplayFrame* data) {}

    /* 0x00 */ cBxObjNode* Next;
    /* 0x04 */ cBxObjNode* Prev;
    /* 0x08 */ // vtable pointer
};

// Keeps the nodes in buckets (the SSX 3 decomp's cBucketMan). Each bucket has a main list (Head..Tail) and a
// list of nodes waiting to be added (AddHead..AddTail), each bounded by sentinel nodes. Size 0x8.
class cBucketMan {
public:
    // One bucket. Size 0x34.
    struct tBucketHeader {
        /* 0x00 */ int Flags;
        /* 0x04 */ cBxObjNode Head;
        /* 0x10 */ cBxObjNode Tail;
        /* 0x1C */ cBxObjNode AddHead;
        /* 0x28 */ cBxObjNode AddTail;
    };

    cBucketMan();
    cBxObjNode* first(int bucket);
    cBxObjNode* next(cBxObjNode* node, const int bucket);
    cBxObjNode* addfirst(int bucket);
    cBxObjNode* addnext(cBxObjNode* node, const int bucket);
    cBxObjNode* last(int bucket);
    cBxObjNode* prev(cBxObjNode* node, const int bucket);
    void add(cBxObjNode* node, const int bucket);
    void purgeBucket(int bucket);
    void mergeBucket(int bucket);
    void renderBucket(int bucket); // calls virtual slot 2 on every node
    void updateBucket(int bucket);
    void init(int numBuckets);
    void setsortflag(int bucket);
    void remove(cBxObjNode* node);
    void unlink(cBxObjNode* node);
    // Descriptive name: takes a node out of its bucket and adds it to another.
    void moveToBucket(cBxObjNode* node, int bucket); // remove, then add
    // Descriptive name: moves every node of one bucket to another.
    void moveBucket(int bucket, int fromBucket);
    // Descriptive name: deletes the nodes with the lowest section ids until fewer than a count are left.
    void limitBucket(int bucket, int count);
    void purge();

    /* 0x0 */ int NumBuckets;
    /* 0x4 */ tBucketHeader* Buckets;
};

// Descriptive names, after the nodes that cGame::Init and the scripts put into them: the buckets of a race. They are
// updated in the order of kUpdateBuckets (main/game). The front end numbers its buckets differently.
enum tGameBucket {
    BUCKET_BACKGROUND = 0, // the terrain and the sky
    BUCKET_MODELS = 1,
    BUCKET_EFFECTS = 2,  // the snow, the particles and the movies on screens
    BUCKET_SCRIPTED = 3, // the objects that scripts move; sorted
    BUCKET_PRE_AI = 5,
    BUCKET_LESSON = 6,
    BUCKET_AI = 7,
    BUCKET_RIDERS = 8,
    BUCKET_CAMERAS = 9,
    BUCKET_POST_AI = 11,
    BUCKET_OVERLAYS = 12,
    BUCKET_DEAD = 13, // the objects that a script took away (cDeadNode)
    BUCKET_COUNT = 14
};

// The one bucket manager.
extern cBucketMan gBucketMan;

// A node with a type (cBxTypeObjNodeState). Size 0x18. Retail's vtable (0x003864C0) adds two slots to
// cBxObjNode's.
class cBxTypeObjNode : public cBxObjNode, public cBxTypeObjNodeState {
public:
    cBxTypeObjNode() {}
    cBxTypeObjNode(const int bucket, const int type);
    cBxTypeObjNode(const int bucket, cBxReplayFrame* data);
    virtual ~cBxTypeObjNode() {}
    virtual void update() {}
    virtual void render() {}
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual int shouldRebound() { return ObjNodeType != 0; }
    virtual int func_0017DD98() { return 0; }

    bool func_0017DD88(int type) { return ObjNodeType == type; }
    bool func_0017DD78() { return (ObjNodeType >> 8) & 1; }
};

// The base of the world's objects that update each frame (cBxSortObjNodeState). Size 0x28. Its retail vtable
// (0x00386460) adds no slots.
class cBxSortObjNode : public cBxTypeObjNode, public cBxSortObjNodeState {
public:
    cBxSortObjNode(const int bucket, const int type);
    cBxSortObjNode(const int bucket, cBxReplayFrame* data);
    virtual ~cBxSortObjNode() {}
    virtual void update() {}
    virtual void render() {}
    virtual bool compare(cBxObjNode* node) const { return SortIndex <= node->getSortIndex(); }
    virtual bool equal(cBxObjNode* node) const { return SortIndex == node->getSortIndex(); }
    virtual unsigned int getSortIndex() const { return SortIndex; }
    virtual unsigned int getSectionId() { return SectionId; }
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    static void init()
    {
        ObjNodeSortIndex = 1;
        ObjNodeNoSortIndex = 1;
    }
    static unsigned int nextSortIndex() { return ObjNodeSortIndex++; }
    static unsigned int nextNoSortIndex() { return ObjNodeNoSortIndex++; }

    // The next index of a node that is sorted, and of the dead nodes (type 5), which are numbered apart.
    static unsigned int ObjNodeSortIndex;
    static unsigned int ObjNodeNoSortIndex;
};

// The animated object a controller node is part of.
cAnimObjectNode& func_0017D1C8(cControllerNode& node);

#endif /* BX_BXOBJNODE_H */
