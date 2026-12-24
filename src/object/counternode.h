#ifndef OBJECT_COUNTERNODE_H
#define OBJECT_COUNTERNODE_H

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"
#include "bx/bxobjnode.h"
#include "object/materialrecord.h"
#include "replay/recordheader.h"

// Descriptive name: whether a node is of a type (scriptnode.cpp and railmannode.cpp test it the same way).
inline bool isNodeType(const cBxTypeObjNode* node, int type) { return node->ObjNodeType == type; }

class cControllerNode;
struct tScriptRider;
struct tCollideInfo;

// A rider the script follows (unnamed; the game's rider list holds them).
struct tScriptRider {
    /* 0x000 */ char Unknown000[0x460];
    /* 0x460 */ int Index; // written to the replay in place of the pointer
};
// The pose a script starts from or ends at (unnamed, 0x40 bytes); one pointer in it is made relative when saved.
// It is SSX 3's tCollideInfo (position, direction, reflection and speed of a hit).
struct tScriptPose {
    /* 0x00 */ t4Vector Unknown00; // where a collide emitter starts
    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ t4Vector Unknown20; // its direction
    /* 0x30 */ void* Unknown30; // into gCourseData.SphereTrees
    /* 0x34 */ char Unknown34[0xC];
};

// What a script asks for to take an instance out of the world or put it back (SSX 3 name).
struct tMakeDeadData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Type;
};

struct tMeshQuadRecord;

// One mesh of a model. Size 0x18.
struct tModelMesh {
    /* 0x00 */ int Unknown00; // the parent mesh, -1 for none
    /* 0x04 */ tMeshQuadRecord* Data; // 0 for none
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ struct tAnimRecord* Unknown10; // its animation, 0 for none
    /* 0x14 */ const t4Matrix* Unknown14; // its place when it has no animation, 0 for none
};

// A model, as far as the controller nodes use it (the SSX 3 decomp's tModelRecord has a resource ID, then the
// mesh count, then the mesh table).
struct tModelRecord {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int m_iNumMeshes;
    union {
        /* 0x8 */ int m_iMeshes; // an offset until the course is resolved
        /* 0x8 */ tModelMesh* m_Meshes;
    };
    /* 0xC */ tMaterialBlockRecord* UnknownC; // the material block its instances are drawn with (renderModels)
    /* 0x10 */ int Unknown10; // flags; bit 0: a crowd
    /* 0x14 */ float Unknown14; // the length of its animation in 30ths of a second
    /* 0x18 */ t3Vector Unknown18; // the scale of the packed vertices
};

// A world instance, as far as the controller nodes use it (the SSX 3 decomp's tInstanceRecord; Tricky's is
// larger and laid out differently).
struct tInstanceRecord {
    /* 0x00 */ t4Matrix m_fmTransform;
    /* 0x40 */ t4Matrix Unknown40; // passed to the graphics manager as the model's animation matrices
    /* 0x80 */ char Unknown80[0x40];
    // An ID or offset in the file, a pointer once the course is resolved (a union in SSX 3 too: m_ModelID, m_pModel).
    union {
        /* 0xC0 */ int m_iModel;
        /* 0xC0 */ tModelRecord* m_Model;
    };
    // Descriptive names: the fences on either side, for a fence. Indices or -1 until the course is resolved, then 0 for none.
    union {
        /* 0xC4 */ int PrevInstanceIndex;
        /* 0xC4 */ tInstanceRecord* PrevInstance;
    };
    union {
        /* 0xC8 */ int NextInstanceIndex;
        /* 0xC8 */ tInstanceRecord* NextInstance;
    };
    /* 0xCC */ t3Vector m_fvMin; // the bounding box
    /* 0xD8 */ t3Vector m_fvMax;
    /* 0xE4 */ cControllerNode* m_pActiveNode; // the node driving the instance
    /* 0xE8 */ int m_iFlags;
    /* 0xEC */ struct tInstanceScripts* UnknownEC;
    union {
        /* 0xF0 */ int m_iMaterialBlock; // the block's number until the course is resolved
        /* 0xF0 */ tMaterialBlockRecord* m_MaterialBlock;
    };
    /* 0xF4 */ struct tInstanceAudio* Audio; // descriptive name: the sound code's record (sound/icepick/worldsound.h)

    // Descriptive name: where the transform puts the origin.
    t4Vector getPosition() const
    {
        t4Vector position = m_fmTransform.Rows[3];
        return position;
    }
};

// An object driven by the world's scripts. Size 0x2C.
class cControllerNode : public cBxSortObjNode {
public:
    cControllerNode(const int bucket, const int type, tInstanceRecord* inst);
    cControllerNode(const int bucket, cBxReplayFrame* data);
    virtual ~cControllerNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    // Slots 11-26 are new.
    virtual int func_0013B7D0() { return 0; }
    virtual void func_0013B7C8() {}
    virtual void func_0013B7C0() {}
    virtual int func_0013B7B8() { return 1; }
    virtual int func_0013B7B0() { return 0; }
    // Slot 10, 0x0013B7A8. It returns the instance; the base declares an int. Declared here for its place in the unit.
    virtual int func_0017DD98() { return reinterpret_cast<int>(Instance); }
    virtual void func_0013B7A0() {}
    virtual void onCollide(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end) {}
    // Something rolled into it.
    virtual void func_0013B770(const tCollideInfo* collide, const tCollideInfo* hit) { func_0013B7C0(); }
    virtual void func_0013B768() {}
    virtual void func_0013B760() {}
    virtual void expire(const bool runscript);
    virtual void loseFocus();
    virtual void signal(int signal, float arg);
    // Descriptive name: takes the place and rotation a spline path gives its instance. Nothing here; cAnimObjectNode
    // overrides it.
    virtual void setPosition(const t4Vector& position, const t3Vector& rotation) {}
    virtual void func_0013B750() {}
    // Descriptive name: the bounds of an animated object, 0 for the other nodes.
    virtual struct tAnimObjectBounds* getBounds() { return 0; }
    void runCollideScript(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void makeThisDead();
    void setActiveNode(tInstanceRecord* inst);
    void clearActiveNode(tInstanceRecord* inst);
    bool runExpireScript();
    // Descriptive name: tests a shape against the node's instance.
    float intersectInstance(void* input, void* output);

    /* 0x28 */ tInstanceRecord* Instance; // the world instance it drives
};

// Type names from the RTTI strings at 0x36B4B0 and 0x36B498.
class cDeadNode : public cControllerNode {
public:
    cDeadNode(tInstanceRecord* inst, int flag);
    virtual ~cDeadNode();
    virtual void expire(const bool runscript) {}
    virtual void loseFocus() {}
    virtual void signal(int signal, float arg) {}
};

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

// A counter node's saved state, written to the replay as one block. Size 0x10.
class cCounterNodeState : public cReplayRecordHeader {
public:
    // StateSize is 0x10 and StateMarker 0xDEADBEFE when written.
    /* 0x08 */ short Count;
    /* 0x0A */ short Counted; // a bit for each signal argument 1-10 that was counted
    /* 0x0C */ int StateUnknown0C; // remaining timeout in ticks
};

struct tMakeCounterData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int StartCount;
    /* 0x10 */ float Timeout;
};

// An object that counts the signals it receives. RTTI lists cCounterNodeState before cControllerNode, but the
// retail layout has the controller node first (vtable pointer at 8) and the state at 0x2C.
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
