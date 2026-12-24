#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/airefman.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#endif

INCLUDE_ASM("_Unknown/tu_0013D6C0", __11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC11tScriptPoseP15tMakeRollerData);
#ifdef SKIP_ASM
// Turns an instance into a loose roller: takes a copy of its collision tree, sets up the rigid body about the tree's
// centre of mass, and sends it off with the velocity asked for or, without one, with the rider's hit (SSX 3's
// cRollerModifier constructor).
// 97.8%, see doc/problematic_functions.md
cRollerNode::cRollerNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* collide,
                         const tScriptPose* end, tMakeRollerData* data)
    : cControllerNode(bucket, 0, inst)
{
    int hasVelocity = 0;
    Life = 0.0f;
    StateUnknown80 = 0;
    if (data->VelocityX == 0.0f && data->VelocityY == 0.0f && data->VelocityZ == 0.0f) {
        Unknown150 = *reinterpret_cast<const bxSphereTree*>(end->Unknown30);
    } else {
        hasVelocity = 1;
        Unknown150 = *gCourseData.getSphereTreeInfo(inst)->Trees;
    }
    Mass = data->Mass;
    Elast = data->Elast;
    setM(Mass);
    StateUnknown70 = t4Vector(Unknown150.GetCenterOfMass(), 0.0f);
    InvBodyMOI = Unknown150.GetInvMomentOfInertia();
    InvBodyMOI *= 0.075f;
    tPose pose(Instance->m_fmTransform);
    func_001108D0(pose.P, pose.Q.xform(StateUnknown70));
    setPose(pose);
    updateMOI();
    updateImplicit();
    ContactElastic = 0.0f;
    ViscousDrag = 0.0f;
    ContactFriction = 0.5f;
    StopContactSpeed = 277.77777f;
    Unknown2A0 = Unknown150.transCenter
                 - t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2B0 = Unknown150.transCenter
                 + t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Instance->m_iFlags = (Instance->m_iFlags & 0xFFFFFFDF) | 0x40;
    Instance->m_iFlags = (Instance->m_iFlags & 0xFFFFFFFD) | 0x4;
    Instance->m_iFlags |= 0x1;
    if (hasVelocity) {
        t4Vector velocity(data->VelocityX, data->VelocityY, data->VelocityZ, 0.0f);
        func_0013DBE8(velocity);
    } else {
        Collision(collide, end);
    }
    Unknown2C0.setOwner(this);
    Unknown2C0.func_00123098(reinterpret_cast<t4vect*>(&Unknown2A0));
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown2C0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013D6C0", func_0013DBE8__11cRollerNodeR8t4Vector);
#ifdef SKIP_ASM
// Sends it off with a velocity, spinning against it.
void cRollerNode::func_0013DBE8(t4Vector& velocity)
{
    HitFrequency = 0.0f;
    StateUnknown30 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    setV(velocity);
    velocity = velocity * -1.0f;
    velocity = !velocity;
    setW(velocity * 10.0f);
    StateUnknown08 = getKineticEnergy();
}
#endif

INCLUDE_ASM("_Unknown/tu_0013D6C0", Collision__11cRollerNodePC12tCollideInfoPC11tScriptPose);
#ifdef SKIP_ASM
// Knocks it away: half the hit's velocity and an upward kick that is larger for light rollers, spinning about the
// reflected direction (SSX 3's).
void cRollerNode::Collision(const tCollideInfo* info, const tScriptPose* intersect)
{
    HitFrequency = 0.0f;
    StateUnknown30 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    float addZ = 5000.0f / Mass + 100.0f;
    if (addZ > 600.0f) {
        addZ = 600.0f;
    }
    setV(info->Vel * info->Direct / 2.0f + t4Vector(0.0f, 0.0f, addZ, 0.0f));
    setW(info->Reflect * 10.0f);
    StateUnknown08 = getKineticEnergy();
}
#endif

INCLUDE_ASM("_Unknown/tu_0013D6C0", __11cRollerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRollerNode::cRollerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRollerNodeState*>(this)), sizeof(cRollerNodeState));
    cRigidBody::readFromReplayFrame(data);
    Unknown150 = *gCourseData.getSphereTreeInfo(Instance)->Trees;
    Unknown150.func_00239D60(getBodyPose().func_00250428());
    Unknown2A0 = Unknown150.transCenter
                 - t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2B0 = Unknown150.transCenter
                 + t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2C0.setOwner(this);
    Unknown2C0.func_00123098(reinterpret_cast<t4vect*>(&Unknown2A0));
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown2C0);
}
#endif
