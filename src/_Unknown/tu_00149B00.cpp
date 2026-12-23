#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#include "ai/ai.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "realmem.h"


// The object func_00149EF8 reads; its class is unknown.
struct tObjectUnknown149EF8 {
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ int Unknown4;
};

t4Vector& func_001108D0(t4Vector& a, const t4Vector& b); // operator+= out of line, as is func_001108D8
t4Vector& func_001108D8(t4Vector& a, const t4Vector& b);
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

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149EF0__FR8t4MatrixRC8t4Vector);
#ifdef SKIP_ASM
void func_00149EF0(t4Matrix& matrix, const t4Vector& offset)
{
    func_001108D0(static_cast<t4Vector&>(matrix.Rows[3]), offset);
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149EF8__FPC20tObjectUnknown149EF8i);
#ifdef SKIP_ASM
bool func_00149EF8(const tObjectUnknown149EF8* object, int value)
{
    return object->Unknown4 == value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149F08__FRC5tquatT0);
#ifdef SKIP_ASM
tquat func_00149F08(const tquat& a, const tquat& b)
{
    tquat q(a.W * b.W - a.V.Vector.X * b.V.Vector.X - a.V.Vector.Y * b.V.Vector.Y - a.V.Vector.Z * b.V.Vector.Z, a.W * b.V.Vector.X + a.V.Vector.X * b.W + a.V.Vector.Y * b.V.Vector.Z - a.V.Vector.Z * b.V.Vector.Y,
            a.W * b.V.Vector.Y + a.V.Vector.Y * b.W + a.V.Vector.Z * b.V.Vector.X - a.V.Vector.X * b.V.Vector.Z, a.W * b.V.Vector.Z + a.V.Vector.Z * b.W + a.V.Vector.X * b.V.Vector.Y - a.V.Vector.Y * b.V.Vector.X);
    return q;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_00149FD8__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector func_00149FD8(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014A008__FRC8t3Vectorf);
#ifdef SKIP_ASM
t3Vector func_0014A008(const t3Vector& a, float scale)
{
    return t3Vector(a.Vector.X * scale, a.Vector.Y * scale, a.Vector.Z * scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014A038__FR8t4VectorRC8t4Vector);
#ifdef SKIP_ASM
void func_0014A038(t4Vector& a, const t4Vector& b)
{
    func_001108D8(a, b);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014A9F8__FR8t4VectorRC8t4Vector);
#ifdef SKIP_ASM
// vector.h's operator+= as a function of its own.
t4Vector& func_0014A9F8(t4Vector& a, const t4Vector& b)
{
    a += b;
    return a;
}
#endif

INCLUDE_ASM("_Unknown/tu_00149B00", __tf15cRigidBodyState);

INCLUDE_ASM("_Unknown/tu_00149B00", func_0014AA60);
