#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#include "ai/ai.h"
#include "realmem.h"

// A quaternion (SSX 3 name); the real part comes first here.
struct tquat {
    tquat(float w, float x, float y, float z)
    {
        W = w;
        X = x;
        Y = y;
        Z = z;
    }

    /* 0x0 */ float W;
    /* 0x4 */ float X;
    /* 0x8 */ float Y;
    /* 0xC */ float Z;
};
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf11cZBoostNode);

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149B60__Fii);
#ifdef SKIP_ASM
void func_00149B60(int index, int value)
{
    D_0031D338[index] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", _$_17cTubeEndBoostNode);
#ifdef SKIP_ASM
cTubeEndBoostNode::~cTubeEndBoostNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf17cTubeEndBoostNode);

INCLUDE_ASM("_Unknown/tu_00149B00", _$_16cRandomBoostNode);
#ifdef SKIP_ASM
cRandomBoostNode::~cRandomBoostNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf16cRandomBoostNode);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf13cLapBoostNode);

INCLUDE_ASM("_Unknown/tu_00149B00", boostEnd__10cBoostNode);
#ifdef SKIP_ASM
void cBoostNode::boostEnd()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", boostStart__10cBoostNode);
#ifdef SKIP_ASM
void cBoostNode::boostStart()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf10cBoostNode);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf9cRailNode);

INCLUDE_ASM("_Unknown/tu_00149B00", _$_10cTimerNode);
#ifdef SKIP_ASM
cTimerNode::~cTimerNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf10cTimerNode);

INCLUDE_ASM("_Unknown/tu_00149B00", func_0013B7C0__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::func_0013B7C0()
{
    StateUnknown80 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_0013B7C8__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::func_0013B7C8()
{
    StateUnknown80 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_0013B7D0__11cRollerNode);
#ifdef SKIP_ASM
int cRollerNode::func_0013B7D0()
{
    return StateUnknown80;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149E30__11cRollerNode);
#ifdef SKIP_ASM
float cRollerNode::func_00149E30()
{
    return StateUnknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149E38__11cRollerNode);
#ifdef SKIP_ASM
float cRollerNode::func_00149E38()
{
    return StateUnknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149E40__11cRollerNode);
#ifdef SKIP_ASM
bxSphereTree* cRollerNode::func_00149E40()
{
    return &Unknown150;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", loseFocus__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::loseFocus()
{
    delete this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf11cRollerNode);

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149EE8__FPvP6t4vect);
#ifdef SKIP_ASM
void func_00149EE8(void* box, t4vect* bounds)
{
    func_001507E8(box, bounds, bounds + 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149EF0);

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149EF8);

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149F08__FRC5tquatT0);
#ifdef SKIP_ASM
tquat func_00149F08(const tquat& a, const tquat& b)
{
    tquat q(a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z, a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y,
            a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z, a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X);
    return q;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149FD8);

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014A008);

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014A038);

INCLUDE_ASM("_Unknown/tu_00149B00", __builtin_vec_delete);
#ifdef SKIP_ASM
void operator delete[](void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014A080__FPv);
#ifdef SKIP_ASM
// The same code as operator delete[] again.
void func_0014A080(void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf10cRigidBody);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf16cRollerNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf15cTimerNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf14cRailNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf15cBoostNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf18cLapBoostNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf21cRandomBoostNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf22cTubeEndBoostNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf16cZBoostNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf18cUVScrollNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf17cTexFlipNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf25cUVScrollTexFlipNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf15cFenceNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf14cFlagNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf17cCrackedNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf18cCrowdBoxNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf18cMeshAnimNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf22cTrickTriggerNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf16cCameraNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf24cCollideEmitterNodeState);

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014A9F8);

INCLUDE_ASM("_Unknown/tu_00149B00", __tf15cRigidBodyState);

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014AA60);
