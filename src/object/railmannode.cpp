#include "common.h"
#include "object/railmannode.h"
#include "string.h"
#include <stdio.h>
#include "filesys_internal.h"
#include "ai/aiworld.h"

#include "bx/appman.h"
#include "realmem.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/airefman.h"
#include "object/objunknown346488.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/ps2graphicsman.h"
#include "object/scriptnode.h"
#include "_Unknown/tu_00198810.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldsphtree.h"
#include "sound/bxaudio.h"
#include "main/loadmodules.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"

extern int D_0032DE88; // the current track number
extern int D_0031D498[];
int bxStringHash(char* name);
void renderInstance(cObjUnknown346488* table, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights); // draws it
// The course's light at a point: an ambient colour, three colours and three directions.
void func_0025A160(cObjUnknown346488* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions);
// render/lightman's functions for a model's lights, as in _Unknown/tu_00198810.h.
void func_001CE140(tLightMats* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
void func_001CE310(tLightMats* lights, const t4Matrix* transform); // turns the directions into the model's space
#endif

extern float bendtable[8]; // half a sine wave, the bend of a fence's grid

INCLUDE_ASM("object/railmannode", __11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC11tScriptPoseP15tMakeRollerData);
#ifdef SKIP_ASM
// Turns an instance into a loose roller: takes a copy of its collision tree, sets up the rigid body about the tree's
// centre of mass, and sends it off with the velocity asked for or, without one, with the rider's hit (SSX 3's
// cRollerModifier constructor).
// 99.6%, see doc/problematic_functions.md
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

INCLUDE_ASM("object/railmannode", func_0013DBE8__11cRollerNodeR8t4Vector);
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

INCLUDE_ASM("object/railmannode", Collision__11cRollerNodePC12tCollideInfoPC11tScriptPose);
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

INCLUDE_ASM("object/railmannode", __11cRollerNodeiP14cBxReplayFrame);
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

INCLUDE_ASM("object/railmannode", _$_11cRollerNode);
#ifdef SKIP_ASM
cRollerNode::~cRollerNode()
{
    cAppMan::TheAppMan->Unknown730->Unknown30->removeBox(&Unknown2C0);
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags = Instance->m_iFlags | (Instance->m_iFlags >> 16) | 2;
}
#endif

INCLUDE_ASM("object/railmannode", updateMOI__11cRollerNode);
#ifdef SKIP_ASM
// The inverse moment of inertia in world space: the body's, turned by its rotation.
void cRollerNode::updateMOI()
{
    t4Matrix rotation4;
    Pose.Q.matrix(rotation4);
    t3Matrix rotation;
    t3Matrix transposed;
    rotation = transposed = as3Matrix(rotation4);
    transposed.transpose();
    setInvMOI(rotation * InvBodyMOI * transposed);
}
#endif

INCLUDE_ASM("object/railmannode", getBodyPose__11cRollerNode);
#ifdef SKIP_ASM
// The pose of the instance: the body's, moved back by the offset of its centre (SSX 3's getBodyPose).
tPose cRollerNode::getBodyPose()
{
    tPose pose = Pose;
    func_001108D0(pose.P, -Pose.Q.xform(StateUnknown70));
    return pose;
}
#endif

INCLUDE_ASM("object/railmannode", expire__11cRollerNodeb);
#ifdef SKIP_ASM
void cRollerNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    func_0013B7C8();
}
#endif

INCLUDE_ASM("object/railmannode", update__11cRollerNode);
#ifdef SKIP_ASM
// It tumbles under gravity and drag until its smoothed energy runs low or its last hit is ten seconds ago; then it
// stops and expires.
void cRollerNode::update()
{
    if (func_0013B7D0()) {
        return;
    }
    StateUnknown08 = StateUnknown08 * 0.95f + getKineticEnergy() * 0.05f / getM();
    Life += 1.0f / 60.0f;
    if (StateUnknown08 < 10000.0f || Life >= 10.0f) {
        Life = 0.0f;
        setP(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        setL(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        expire(true);
        return;
    }
    HitFrequency *= 5.0f / 6.0f;
    float hits = bracket(0.0f, HitFrequency * 10.0f, 2.0f);
    float drag = Life * 2.0f * hits + hits;
    t4Vector force = t4Vector(0.0f, 0.0f, -980.0f / getInvM(), 0.0f) - drag * BodyUnknown50;
    t4Vector torque = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - drag * BodyUnknown60;
    stepMotion(1.0f / 60.0f, force, torque);
    updateMOI();
    updateImplicit();
    Unknown150.func_00239D60(getBodyPose().func_00250428());
    Unknown2A0 = Unknown150.transCenter
                 - t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2B0 = Unknown150.transCenter
                 + t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    cAppMan::TheAppMan->Unknown730->Unknown30->updateBox(&Unknown2C0);
    collide();
}
#endif

INCLUDE_ASM("object/railmannode", translateMe__11cRollerNodeRC8t4Vector);
#ifdef SKIP_ASM
void cRollerNode::translateMe(const t4Vector& offset)
{
    func_00110830(offset);
    Unknown150.addOffset(offset);
    Unknown2A0 += offset;
    Unknown2B0 += offset;
    cAppMan::TheAppMan->Unknown730->Unknown30->updateBox(&Unknown2C0);
}
#endif

#ifdef SKIP_ASM
// Descriptive name: how far to move out of something: the overlap, at least 2, along the normal.
static inline t4Vector pushOffset(float overlap, const t4Vector& normal)
{
    return (overlap < 2.0f ? 2.0f : overlap) * normal;
}
#endif

INCLUDE_ASM("object/railmannode", collide__11cRollerNode);
#ifdef SKIP_ASM
// Pushes the node out of the terrain and the instances it overlaps, damps it and bounces it off them (SSX 3's
// cRollerModifier::collide).
void cRollerNode::collide()
{
    tIntersectInfo hit;
    cWorldSphTree shape(&Unknown150, true);
    float overlap = terrainIntersect(&gCourseData, &shape, &hit, 0);
    if (overlap > 0.0f) {
        t4Vector offset = pushOffset(overlap, hit.Inorm);
        translateMe(offset);
        setL((29.0f / 30.0f) * getL());
        setV((29.0f / 30.0f) * getV());
        if (pointVelocity(hit.Ipos) * hit.Inorm < 0.0f) {
            float speed = ~Vel;
            float elastic = ContactElastic;
            float friction = ContactFriction;
            if (speed < StopContactSpeed) {
                elastic = 0.0f;
            }
            rigidImpact(elastic, friction, hit.Ipos, hit.Inorm);
            HitFrequency += 1.0f / 60.0f;
            if (Life > 5.0f) {
                Life = 10.0f;
            }
        }
    }
    {
        tIntersectInfo hit;
        cWorldSphTree shape(&Unknown150, true);
        float overlap = staticObjectIntersect(&gCourseData, &shape, &hit);
        if (overlap > 0.0f) {
            t4Vector offset = pushOffset(overlap, hit.Inorm);
            translateMe(offset);
            setL((29.0f / 30.0f) * getL());
            setV((29.0f / 30.0f) * getV());
            if (pointVelocity(hit.Ipos) * hit.Inorm < 0.0f) {
                rigidImpact(ContactElastic, ContactFriction, hit.Ipos, hit.Inorm);
                HitFrequency += 1.0f / 60.0f;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", collideNode__11cRollerNodeP15cControllerNode);
#ifdef SKIP_ASM
// Bounces off another instance, and tells its node about the hit if it can be set off.
void cRollerNode::collideNode(cControllerNode* node)
{
    tCollideInfo hit;
    cWorldSphTree shape(&Unknown150, true);
    if (node->intersectInstance(&shape, &hit) > 0.0f) {
        if (node->func_0013B7D0()) {
            tCollideInfo collide;
            collide.Pos = hit.Direct;
            collide.Direct = hit.Reflect;
            collide.Reflect = hit.Reflect;
            collide.Vel = ~Vel;
            node->func_0013B770(&collide, &hit);
        }
        rigidImpact(0.9f, 0.0f, hit.Direct, hit.Reflect);
    }
}
#endif

INCLUDE_ASM("object/railmannode", startRolling__11cRollerNodeP8cBoarder);
#ifdef SKIP_ASM
// Starts it rolling: takes its energy, runs the instance's script (or sets the body going without one) and has
// the hit heard if a rider did it.
void cRollerNode::startRolling(cBoarder* rider)
{
    if (func_0013B7D0()) {
        Life = 0.0f;
        HitFrequency = 0.0f;
        StateUnknown08 = Vel * BodyUnknown50 + AngVel * BodyUnknown60;
        int script = getWScriptHeaderId(&gCourseData, Instance, 1);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
        } else {
            func_0013B7C0();
        }
        if (rider) {
            gpBXAudio->CollisionSound(rider, Instance);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", collideRoller__11cRollerNodeP11cRollerNode);
#ifdef SKIP_ASM
// Bounces off another roller node with half of both nodes' elasticity, and sets the other one off.
void cRollerNode::collideRoller(cRollerNode* other)
{
    t4Vector away;
    t4Vector point;
    if (Unknown150.IsTreeCollision(other->Unknown150, away, point)) {
        t4Vector normal = !away;
        t4Vector v = pointVelocity(point);
        t4Vector otherV = other->pointVelocity(point);
        float vn = (v - otherV) * normal;
        if (vn < 0.0f) {
            t4Vector r = point - Pose.P;
            t4Vector otherR = point - other->Pose.P;
            float elastic = (ContactElastic + other->ContactElastic) * 0.5f;
            float turn = normal * ((getInvMOI() * (r % normal)) % r);
            float otherTurn = normal * ((other->getInvMOI() * (otherR % normal)) % otherR);
            t4Vector force = -(elastic + 1.0f) * vn / (getInvM() + other->getInvM() + turn + otherTurn) * normal;
            applyImpulse(r, force);
            other->applyImpulse(otherR, -1.0f * force);
            other->startRolling(0);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::render()
{
    if (Instance->m_iFlags & 4) {
        if (cAppMan::TheAppMan->Unknown724->ClipBoxToView(Unknown2A0, Unknown2B0) == 1) {
            return;
        }
        tLightMats lights;
        t4Matrix matrix = getBodyPose().func_00250428();
        t4Vector ambient;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector position = getMatrixPosition(matrix);
        func_0025A160(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        func_001CE140(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
                      &colours[2]);
        func_001CE310(&lights, &matrix);
        renderInstance(&gCourseData, Instance, &matrix, &lights);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cRollerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRollerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cRollerNodeState* state = this;
    state->StateSize = sizeof(cRollerNodeState);
    state->StateMarker = 0xDEADBF05;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRollerNodeState));
    cRigidBody::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceData);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data)
    : cControllerNode(bucket, 2, inst)
{
    Life = EA::Math::floatToInt(data->Time * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&Life), 4);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cDebounceNode);
#ifdef SKIP_ASM
// Expires the node once its time has run out.
void cDebounceNode::update()
{
    if (Life > 0 && --Life == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__13cDebounceNode);
#ifdef SKIP_ASM
void cDebounceNode::loseFocus()
{
    if (Life >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__13cDebounceNodeb);
#ifdef SKIP_ASM
void cDebounceNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (Life >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cDebounceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cDebounceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Life), 4);
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP15tInstanceRecordP14tMakeTimerData);
#ifdef SKIP_ASM
cTimerNode::cTimerNode(const int bucket, tInstanceRecord* inst, tMakeTimerData* data)
    : cControllerNode(bucket, 8, inst)
{
    StateUnknown08 = EA::Math::floatToInt(data->Unknown0C * 60.0f);
    StateUnknown0C = EA::Math::floatToInt(data->Unknown10 * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTimerNode::cTimerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTimerNodeState*>(this)), sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", update__10cTimerNode);
#ifdef SKIP_ASM
// Starts the instance's timer script each time the timer runs out, and expires with its life.
void cTimerNode::update()
{
    StateUnknown0C--;
    if (StateUnknown0C <= 0) {
        int script = getWScriptHeaderId(&gCourseData, Instance, 4);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
        }
        expire(false);
    }
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__10cTimerNode);
#ifdef SKIP_ASM
void cTimerNode::loseFocus()
{
    if (StateUnknown08 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__10cTimerNodeb);
#ifdef SKIP_ASM
void cTimerNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateUnknown08 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__10cTimerNodeif);
#ifdef SKIP_ASM
void cTimerNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown0C = EA::Math::floatToInt(arg * 60.0f);
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cTimerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTimerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTimerNodeState* state = this;
    state->StateSize = sizeof(cTimerNodeState);
    state->StateMarker = 0xDEADBF21;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP15tInstanceRecordP13tMakeRailData);
#ifdef SKIP_ASM
cRailNode::cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data) : cControllerNode(bucket, 9, inst)
{
    StateRail = data->Rail;
    StateTime = EA::Math::floatToInt(data->Time * 60.0f);
    unsigned int flags = Instance->m_iFlags;
    flags &= ~2u;
    flags |= 4;
    flags &= ~0x20u;
    flags |= 0x40;
    StateEnable = data->Enable != 0;
    Instance->m_iFlags = flags;
    if (StateEnable) {
        enableRail();
    } else {
        disableRail();
    }
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRailNode::cRailNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRailNodeState*>(this)), sizeof(cRailNodeState));
    if (StateEnable) {
        enableRail();
    } else {
        disableRail();
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cRailNode);
#ifdef SKIP_ASM
cRailNode::~cRailNode()
{
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    if (StateRail != -1) {
        tRailResource* rail = func_002609B0(&gCourseData.Resolver.RefMan, StateRail);
        unsigned int flags = rail->Flags;
        rail->Flags = (flags & 0xFFFF0000) | (flags >> 16);
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__9cRailNode);
#ifdef SKIP_ASM
// Expires the node once its time has run out.
void cRailNode::update()
{
    if (StateTime > 0 && --StateTime == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::loseFocus()
{
    if (StateTime >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__9cRailNodeb);
#ifdef SKIP_ASM
void cRailNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateTime >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__9cRailNodeif);
#ifdef SKIP_ASM
void cRailNode::signal(int signal, float arg)
{
    if (signal == 0) {
        disableRail();
    } else if (signal == 1) {
        enableRail();
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", enableRail__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::enableRail()
{
    if (StateRail != -1) {
        func_002609B0(&gCourseData.Resolver.RefMan, StateRail)->Flags |= 1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", disableRail__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::disableRail()
{
    if (StateRail != -1) {
        func_002609B0(&gCourseData.Resolver.RefMan, StateRail)->Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cRailNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cRailNodeState* state = this;
    state->StateSize = sizeof(cRailNodeState);
    state->StateMarker = 0xDEADBF13;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRailNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiiP15tInstanceRecordP14tMakeBoostData);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data)
    : cControllerNode(bucket, type, inst)
{
    Type = data->Type;
    BoostTime = EA::Math::floatToInt(data->BoostTime * 60.0f);
    Time = Type == 1 ? BoostTime : 0;
    Boost = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    Unknown70.setOwner(this);
    MaxSpeed = data->MaxSpeed * 100.0f;
    Drag = data->Drag;
    Unknown70.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBoostNodeState*>(this)), sizeof(cBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cBoostNode);
#ifdef SKIP_ASM
cBoostNode::~cBoostNode()
{
    cAppMan::TheAppMan->Unknown730->Unknown30->removeBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__10cBoostNode);
#ifdef SKIP_ASM
// Type 0 stays for good. The others work while their time runs out (type 1 from the start) and expire on a tick
// when it has run out and no rider touches them.
void cBoostNode::update()
{
    bool alive;
    switch (Type) {
    case 0:
        alive = true;
        break;
    default:
        alive = false;
        break;
    }
    if (Time > 0) {
        if (--Time > 0) {
            alive = true;
        }
    }
    boostStart();
    if (Type == 1 || Time <= 0) {
        cBroadPhasePair* pair = Unknown70.Pairs;
        while (pair) {
            int other = !pair->isSecond(&Unknown70);
            cBxSortObjNode* owner = pair->Boxes[other]->Owner;
            if (owner->ObjNodeType == 0x3EF) {
                cBoarder* rider = static_cast<cBoarderHandler*>(owner);
                tCollideInfo collide;
                cWorldBoarder shape(&rider->Unknown470, true);
                if (intersectInstance(&shape, &collide) > 0.0f) {
                    alive = true;
                    applyBoost(rider);
                }
            }
            pair = pair->Next[pair->isSecond(&Unknown70)];
        }
    }
    boostEnd();
    if (!alive) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", applyBoost__10cBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider until it moves at the node's top speed along the push.
void cBoostNode::applyBoost(cBoarder* rider)
{
    t4Vector& velocity = static_cast<t4Vector&>(rider->Velocity);
    float speed = MaxSpeed - velocity * Boost;
    if (speed > 0.0f) {
        t4Vector push = Boost * (speed * Drag * (1.0f / 60.0f));
        velocity += push;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__10cBoostNodeif);
#ifdef SKIP_ASM
// Signal 1 restarts the boost timer.
void cBoostNode::signal(int signal, float arg)
{
    if (signal == 1) {
        Time = BoostTime;
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cBoostNodeState* state = this;
    state->StateSize = sizeof(cBoostNodeState);
    state->StateMarker = 0xDEADBEFA;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP15tInstanceRecordP17tMakeLapBoostData);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, tInstanceRecord* inst, tMakeLapBoostData* data)
    : cControllerNode(bucket, 15, inst)
{
    StateUnknown10 = t4Vector(data->X, data->Y, data->Z, 0.0f);
    StateMaxSpeed = data->Unknown10 * 100.0f;
    StateDrag = data->Unknown0C;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        StateUnknown28[i] = cAppMan::TheAppMan->Unknown730->getRider(i)->Unknown114;
        StateUnknown34[i] = 0;
    }
    Unknown70.setOwner(this);
    Unknown70.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cLapBoostNodeState*>(this)), sizeof(cLapBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cLapBoostNode);
#ifdef SKIP_ASM
cLapBoostNode::~cLapBoostNode()
{
    cAppMan::TheAppMan->Unknown730->Unknown30->removeBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cLapBoostNode);
#ifdef SKIP_ASM
// Carries the riders that touch it over the lap line: pulls each one to its middle once, slows him sideways and pushes
// him along. Also notes on which side of the node he came in, for the boost at the end of the tube.
void cLapBoostNode::update()
{
    int touched[6];
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        touched[i] = 0;
    }
    for (cBroadPhasePair* pair = Unknown70.Pairs; pair; pair = pair->Next[pair->isSecond(&Unknown70)]) {
        int other = !pair->isSecond(&Unknown70);
        cBxSortObjNode* owner = pair->Boxes[other]->Owner;
        if (owner->ObjNodeType != 0x3EF) {
            continue;
        }
        cBoarder* rider = static_cast<cBoarderHandler*>(owner);
        touched[rider->Unknown460] = 1;
        if (StateUnknown28[rider->Unknown460] >= rider->Unknown114) {
            StateUnknown28[rider->Unknown460]--;
        }
        if (StateUnknown28[rider->Unknown460] < 0) {
            continue;
        }
        if (StateUnknown34[rider->Unknown460] == 0) {
            tInstanceRecord* inst = Instance;
            int type = 0;
            if (rider->Position.Vector.Z - inst->m_fvMin.Vector.Z > 1000.0f) {
                type = 2;
                t4Vector min(inst->m_fvMin.Vector.X, inst->m_fvMin.Vector.Y, 0.0f, 1.0f);
                t4Vector max(inst->m_fvMax.Vector.X, inst->m_fvMax.Vector.Y, 0.0f, 1.0f);
                t4Vector center = min + (max - min) * 0.5f;
                t4Vector position(rider->Position.Vector.X, rider->Position.Vector.Y, 0.0f, 1.0f);
                t4Vector axis = inst->m_fmTransform * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
                axis.Vector.Z = 0.0f;
                if ((position - center) * axis < 0.0f) {
                    type = 1;
                }
            }
            D_0031D338[rider->Unknown460] = type;
        }
        if (rider->Unknown424 == 6) {
            static_cast<t4Vector&>(rider->Velocity) *= 0.95f;
            continue;
        }
        if (rider->Unknown424 == 5) {
            rider->Velocity.Vector.X *= 0.95f;
            rider->Velocity.Vector.Y *= 0.95f;
            // The rider's body while he wipes out.
            rider->Unknown5AE0->cWipeOutMotion::Unknown70.setV(static_cast<t4Vector&>(rider->Velocity));
        }
        t4Vector offset((Instance->m_fvMax + Instance->m_fvMin) * 0.5f, 1.0f);
        offset -= static_cast<t4Vector&>(rider->Position);
        offset.Vector.Z = 0.0f;
        if (~offset <= 1000.0f || StateUnknown34[rider->Unknown460]) {
            if (StateUnknown34[rider->Unknown460] == 0) {
                offset = !offset;
                offset *= 20.0f;
                offset.Vector.Z = 10.0f;
                static_cast<t4Vector&>(rider->Position) += offset;
            }
            StateUnknown34[rider->Unknown460] = 1;
            rider->Velocity[0] *= 0.92f;
            rider->Velocity[1] *= 0.92f;
            t4Vector& velocity = static_cast<t4Vector&>(rider->Velocity);
            float speed = StateMaxSpeed - velocity * StateUnknown10;
            if (speed > 0.0f) {
                t4Vector push = StateUnknown10 * (speed * StateDrag * (1.0f / 60.0f));
                velocity += push;
            }
        }
    }
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (touched[i] == 0) {
            StateUnknown34[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__13cLapBoostNode);
#ifdef SKIP_ASM
void cLapBoostNode::render()
{
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__13cLapBoostNode);
#ifdef SKIP_ASM
void cLapBoostNode::loseFocus()
{
}
#endif

INCLUDE_ASM("object/railmannode", expire__13cLapBoostNodeb);
#ifdef SKIP_ASM
void cLapBoostNode::expire(const bool runscript)
{
    if (runscript) {
        runExpireScript();
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cLapBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cLapBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cLapBoostNodeState* state = this;
    state->StateSize = sizeof(cLapBoostNodeState);
    state->StateMarker = 0xDEADBF0D;
    data->write(reinterpret_cast<const char*>(state), sizeof(cLapBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP15tInstanceRecordP20tMakeRandomBoostData);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data)
    : cBoostNode(bucket, 0x10, inst, data)
{
    StateUnknown10 = t4Vector(data->X, data->Y, data->Z, 0.0f);
    MEM_fill(StateUnknown80, 0, 6);
    for (int i = 0; i < 6; i++) {
        StateUnknown20[i] = t4Vector(1e10f, 1e10f, 1e10f, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, cBxReplayFrame* data) : cBoostNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRandomBoostNodeState*>(this)), sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", applyBoost__16cRandomBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider along a direction of its own: one picked at random between the node's two when it first gets here.
void cRandomBoostNode::applyBoost(cBoarder* rider)
{
    t4Vector& direction = StateUnknown20[rider->Unknown460];
    if (direction.Vector.X == 1e10f) {
        t4Vector range = Boost - StateUnknown10;
        direction = (Boost + StateUnknown10) * 0.5f;
        range.Vector.X = EA::Math::fAbs(range.Vector.X) * 0.5f;
        range.Vector.Y = EA::Math::fAbs(range.Vector.Y) * 0.5f;
        range.Vector.Z = EA::Math::fAbs(range.Vector.Z) * 0.5f;
        if (range.Vector.X > 0.005f) {
            direction.Vector.X += AIfrand(-range.Vector.X, range.Vector.X);
        }
        if (range.Vector.Y > 0.005f) {
            direction.Vector.Y += AIfrand(-range.Vector.Y, range.Vector.Y);
        }
        if (range.Vector.Z > 0.005f) {
            direction.Vector.Z += AIfrand(-range.Vector.Z, range.Vector.Z);
        }
        direction = !direction;
    }
    t4Vector& velocity = static_cast<t4Vector&>(rider->Velocity);
    float speed = MaxSpeed - velocity * direction;
    if (speed > 0.0f) {
        t4Vector push = direction * (speed * Drag * (1.0f / 60.0f));
        velocity += push;
    }
    StateUnknown80[rider->Unknown460] = 1;
}
#endif

INCLUDE_ASM("object/railmannode", boostStart__16cRandomBoostNode);
#ifdef SKIP_ASM
void cRandomBoostNode::boostStart()
{
    MEM_fill(StateUnknown80, 0, 6);
}
#endif

INCLUDE_ASM("object/railmannode", boostEnd__16cRandomBoostNode);
#ifdef SKIP_ASM
void cRandomBoostNode::boostEnd()
{
    if (Time <= 0) {
        for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
            if (StateUnknown80[i] == 0) {
                (StateUnknown20 + i)->Vector.X = 1e10f;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__16cRandomBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandomBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoostNode::writeToReplayFrame(data);
    cRandomBoostNodeState* state = this;
    state->StateSize = sizeof(cRandomBoostNodeState);
    state->StateMarker = 0xDEADBF16;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __17cTubeEndBoostNodeiP15tInstanceRecordP21tMakeTubeEndBoostData);
#ifdef SKIP_ASM
cTubeEndBoostNode::cTubeEndBoostNode(const int bucket, tInstanceRecord* inst, tMakeTubeEndBoostData* data)
    : cBoostNode(bucket, 0x18, inst, data)
{
    StateUnknown10[0] = t4Vector(data->Unknown28[0], data->Unknown28[1], data->Unknown28[2], 0.0f);
    StateUnknown10[1] = t4Vector(data->Unknown28[3], data->Unknown28[4], data->Unknown28[5], 0.0f);
    StateUnknown10[2] = t4Vector(data->Unknown28[6], data->Unknown28[7], data->Unknown28[8], 0.0f);
    StateUnknownA0[0] = data->Unknown28[9] * 100.0f;
    StateUnknownA0[1] = data->Unknown28[10] * 100.0f;
    StateUnknownA0[2] = data->Unknown28[11] * 100.0f;
    MEM_fill(StateUnknownAC, 0, 6);
    for (int i = 0; i < 6; i++) {
        StateUnknown40[i] = t4Vector(1e10f, 1e10f, 1e10f, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __17cTubeEndBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTubeEndBoostNode::cTubeEndBoostNode(const int bucket, cBxReplayFrame* data) : cBoostNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTubeEndBoostNodeState*>(this)), sizeof(cTubeEndBoostNodeState));
    data->read(reinterpret_cast<char*>(D_0031D338), sizeof(D_0031D338));
}
#endif

INCLUDE_ASM("object/railmannode", applyBoost__17cTubeEndBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider along the direction and up to the speed of the end the rider was given.
void cTubeEndBoostNode::applyBoost(cBoarder* rider)
{
    t4Vector& direction = StateUnknown40[rider->Unknown460];
    if (direction.Vector.X == 1e10f) {
        direction = StateUnknown10[D_0031D338[rider->Unknown460]];
        direction = !direction;
    }
    t4Vector& velocity = static_cast<t4Vector&>(rider->Velocity);
    float speed = StateUnknownA0[D_0031D338[rider->Unknown460]] - velocity * direction;
    if (speed > 0.0f) {
        t4Vector push = direction * (speed * Drag * (1.0f / 60.0f));
        velocity += push;
    }
    StateUnknownAC[rider->Unknown460] = 1;
}
#endif

INCLUDE_ASM("object/railmannode", boostStart__17cTubeEndBoostNode);
#ifdef SKIP_ASM
void cTubeEndBoostNode::boostStart()
{
    MEM_fill(StateUnknownAC, 0, 6);
}
#endif

INCLUDE_ASM("object/railmannode", boostEnd__17cTubeEndBoostNode);
#ifdef SKIP_ASM
void cTubeEndBoostNode::boostEnd()
{
    if (Time <= 0) {
        for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
            if (StateUnknownAC[i] == 0) {
                (StateUnknown40 + i)->Vector.X = 1e10f;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__17cTubeEndBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTubeEndBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoostNode::writeToReplayFrame(data);
    cTubeEndBoostNodeState* state = this;
    state->StateSize = sizeof(cTubeEndBoostNodeState);
    state->StateMarker = 0xDEADBF29;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTubeEndBoostNodeState));
    data->write(reinterpret_cast<char*>(D_0031D338), sizeof(D_0031D338));
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP15tInstanceRecordP15tMakeZBoostData);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data) : cControllerNode(bucket, 0x12, inst)
{
    StateUnknown10 = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    StateMaxSpeed = data->MaxSpeed * 100.0f;
    StateDrag = data->Drag;
    StateUnknown2C = data->Unknown20;
    StateUnknown30 = data->Unknown24;
    MEM_fill(StateUnknown34, 0, 6);
    Unknown70.setOwner(this);
    Unknown70.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cZBoostNodeState*>(this)), sizeof(cZBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cZBoostNode);
#ifdef SKIP_ASM
cZBoostNode::~cZBoostNode()
{
    cAppMan::TheAppMan->Unknown730->Unknown30->removeBox(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__11cZBoostNode);
#ifdef SKIP_ASM
// Lifts the riders that touch it to its height, then pushes them along until they are above it. Expires when nobody
// is being lifted.
void cZBoostNode::update()
{
    bool alive = false;
    cBroadPhasePair* pair = Unknown70.Pairs;
    while (pair) {
        int other = !pair->isSecond(&Unknown70);
        cBxSortObjNode* owner = pair->Boxes[other]->Owner;
        if (owner->ObjNodeType == 0x3EF) {
            cBoarder* rider = static_cast<cBoarderHandler*>(owner);
            tCollideInfo collide;
            cWorldBoarder shape(&rider->Unknown470, true);
            if (intersectInstance(&shape, &collide) > 0.0f) {
                StateUnknown34[rider->Unknown460] = 1;
            }
        }
        pair = pair->Next[pair->isSecond(&Unknown70)];
    }
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (StateUnknown34[i]) {
            cBoarder* rider = cAppMan::TheAppMan->Unknown730->Unknown1C->Boarders[i];
            float height = rider->Position.Vector.Z;
            if (height < StateUnknown2C) {
                if (StateUnknown2C - height < StateUnknown30) {
                    rider->Position.Vector.Z = StateUnknown2C;
                } else {
                    if (rider->Unknown424 == 5) {
                        rider->putAt(t4Vector(rider->Position), t4Vector(rider->Velocity), 0,
                                             rider->Unknown1B0, 0.0f);
                    }
                    t4Vector& velocity = rider->Velocity;
                    float speed = StateMaxSpeed - velocity * StateUnknown10;
                    if (speed > 0.0f) {
                        t4Vector push = StateUnknown10 * (speed * StateDrag * (1.0f / 60.0f));
                        velocity += push;
                    }
                    rider->Velocity.Vector.X = 0.0f;
                    rider->Velocity.Vector.Y = 0.0f;
                }
                alive = true;
            } else {
                StateUnknown34[i] = 0;
            }
        }
    }
    if (!alive) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cZBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cZBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cZBoostNodeState* state = this;
    state->StateSize = sizeof(cZBoostNodeState);
    state->StateMarker = 0xDEADBF26;
    data->write(reinterpret_cast<const char*>(state), sizeof(cZBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData);
#ifdef SKIP_ASM
cUVScrollNode::cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data)
    : cControllerNode(bucket, type, inst)
{
    Unknown50 = data;
    StateUnknown0C = EA::Math::floatToInt(data->Unknown20 * 60.0f);
    UVOffset.Vector.X = 0;
    UVOffset.Vector.Y = 0;
    Unknown64 = 0;
    TimeOn = data->TimeOn;
    StateUnknown1C = true;
    TimeOff = data->TimeOff;
    StateUnknown18 = 0;
    StateUnknown08 = data->Unknown0C;
    StateUnknown20 = 30;
    readScrollData();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    findModelSlot();
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollNode::cUVScrollNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollNodeState*>(this)), sizeof(cUVScrollNodeState));
    Unknown50 = reinterpret_cast<tMakeUVScrollData*>(func_00192EF8(data, data));
    readScrollData();
    findModelSlot();
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cUVScrollNode);
#ifdef SKIP_ASM
cUVScrollNode::~cUVScrollNode()
{
    if (ModelUseSlot >= 0) {
        gUVScrollModelUses[ModelUseSlot].Count--;
        if (gUVScrollModelUses[ModelUseSlot].Count <= 0) {
            gUVScrollModelUses[ModelUseSlot].Model = 0;
            gUVScrollModelUses[ModelUseSlot].Unknown8 = kUVScrollDrawn;
            gUVScrollModelUses[ModelUseSlot].Count = 0;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", readScrollData__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::readScrollData()
{
    tMakeUVScrollData* data = Unknown50;
    UVScroll.Vector.X = data->ScrollU;
    UVScroll.Vector.Y = data->ScrollV;
    TimeOn = data->TimeOn;
    TimeOff = data->TimeOff;
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    Unknown64 = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Data) {
            Unknown64 += mesh->Data->Unknown20;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", findModelSlot__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::findModelSlot()
{
    ModelUseSlot = -1;
    for (int i = 0; i < 128; i++) {
        tModelRecord* model = gUVScrollModelUses[i].Model;
        if (model) {
            if (model == Instance->m_Model) {
                ModelUseSlot = i;
                break;
            }
        } else if (ModelUseSlot < 0) {
            ModelUseSlot = i;
        }
    }
    if (ModelUseSlot >= 0) {
        gUVScrollModelUses[ModelUseSlot].Model = Instance->m_Model;
        gUVScrollModelUses[ModelUseSlot].Count++;
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__13cUVScrollNode);
#ifdef SKIP_ASM
// Scrolls the texture for TimeOn seconds and rests for TimeOff. Types 1 and 2 turn round each time; type 1 also
// speeds up and slows down.
void cUVScrollNode::update()
{
    if (StateUnknown20 > 0) {
        StateUnknown20--;
    }
    if (StateUnknown0C > 0) {
        if (--StateUnknown0C == 0) {
            expire(true);
            return;
        }
    }
    if (TimeOn <= 0.0f && TimeOff <= 0.0f) {
        return;
    }
    StateUnknown18 += 1.0f / 60.0f;
    if (StateUnknown1C) {
        if (TimeOn <= StateUnknown18) {
            StateUnknown18 = 0.0f;
            if (TimeOff > 0.0f) {
                StateUnknown1C = false;
            }
            if (StateUnknown08 == 1 || StateUnknown08 == 2) {
                UVScroll = -UVScroll;
            }
        }
        if (StateUnknown1C) {
            if (StateUnknown08 == 1) {
                const t2Vector& scroll = UVScroll;
                if (UVScroll.Vector.X < 0.0f) {
                    if (StateUnknown18 < TimeOn * 0.5f) {
                        UVOffset += scroll * StateUnknown18 * (1.0f / TimeOn);
                    } else {
                        UVOffset += scroll * (TimeOn - StateUnknown18) * (1.0f / TimeOn);
                    }
                } else {
                    float left = TimeOn - StateUnknown18;
                    if (left < TimeOn * 0.5f) {
                        UVOffset += scroll * left * (1.0f / TimeOn);
                    } else {
                        UVOffset += scroll * (TimeOn - left) * (1.0f / TimeOn);
                    }
                }
            } else {
                UVOffset += UVScroll;
            }
            if (UVOffset.Vector.X > 1.0f) {
                UVOffset.Vector.X -= 1.0f;
            } else if (UVOffset.Vector.X < -1.0f) {
                UVOffset.Vector.X += 1.0f;
            }
            if (UVOffset.Vector.Y > 1.0f) {
                UVOffset.Vector.Y -= 1.0f;
            } else if (UVOffset.Vector.Y < -1.0f) {
                UVOffset.Vector.Y += 1.0f;
            }
        }
    } else if (TimeOff <= StateUnknown18) {
        StateUnknown18 = 0.0f;
        if (TimeOn > 0.0f) {
            StateUnknown1C = true;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__13cUVScrollNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
void cUVScrollNode::onCollide(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (StateUnknown20 <= 0) {
        runCollideScript(rider, start, end);
        StateUnknown20 = 30;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__13cUVScrollNode);
#ifdef SKIP_ASM
// Draws the instance with its scrolled UVs; only the first node of a model scrolls it each frame.
void cUVScrollNode::render()
{
    const tModelRecord* model = Instance->m_Model;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    t2Vector offsets[24];
    const t2Vector* scroll = offsets;
    for (int i = 0; i < Unknown64; i++) {
        offsets[i] = UVOffset;
    }
    if (ModelUseSlot >= 0) {
        int drawn = gUVScrollModelUses[ModelUseSlot].Unknown8;
        gUVScrollModelUses[ModelUseSlot].Unknown8 = kUVScrollDrawn;
        if (drawn) {
            scroll = 0;
        }
    }
    graphics->RenderModel(model, Instance->m_MaterialBlock,
                          Instance->m_fmTransform, &Instance->Unknown40, 0, scroll);
}
#endif

INCLUDE_ASM("object/railmannode", renderTexFlip__13cUVScrollNodeP27tTexFlipMaterialBlockRecordi);
#ifdef SKIP_ASM
// The same with a texture flip's materials, and only when the instance is in view.
void cUVScrollNode::renderTexFlip(tTexFlipMaterialBlockRecord* materials, int flag)
{
    const tModelRecord* model = Instance->m_Model;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    t2Vector offsets[24];
    const t2Vector* scroll = offsets;
    for (int i = 0; i < Unknown64; i++) {
        offsets[i] = UVOffset;
    }
    if (ModelUseSlot >= 0) {
        int drawn = gUVScrollModelUses[ModelUseSlot].Unknown8;
        gUVScrollModelUses[ModelUseSlot].Unknown8 = kUVScrollDrawn;
        if (drawn) {
            scroll = 0;
        }
    }
    if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) != 1) {
        graphics->RenderModel(model,
                              reinterpret_cast<const tMaterialBlockRecord*>(materials), Instance->m_fmTransform,
                              &Instance->Unknown40, 0, scroll);
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cUVScrollNodeif);
#ifdef SKIP_ASM
// The signals set the scroll speed (1, 2), the on and off times (3, 4) and the offset (5, 6); values out of
// range are ignored.
void cUVScrollNode::signal(int signal, float arg)
{
    if (signal == 1 || signal == 2) {
        if (arg >= -1.0f && arg <= 1.0f) {
            if (signal == 1) {
                UVScroll.Vector.X = arg;
            } else {
                UVScroll.Vector.Y = arg;
            }
        }
    } else if (signal == 3 || signal == 4) {
        if (arg >= 0.0f && arg <= 60.0f) {
            if (signal == 3) {
                TimeOn = arg;
            } else {
                TimeOff = arg;
            }
        }
    } else if (signal == 5 || signal == 6) {
        if (arg >= -4.0f && arg <= 4.0f) {
            if (signal == 5) {
                UVOffset.Vector.X = arg;
            } else {
                UVOffset.Vector.Y = arg;
            }
        }
    }
    if (signal < 1 || signal > 6) {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cUVScrollNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cUVScrollNodeState* state = this;
    state->StateSize = sizeof(cUVScrollNodeState);
    state->StateMarker = 0xDEADBF22;
    data->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollNodeState));
    func_00193020(data, reinterpret_cast<char*>(Unknown50), data);
}
#endif

INCLUDE_ASM("object/railmannode", __8cTexFlip);
#ifdef SKIP_ASM
cTexFlip::cTexFlip()
{
    Instance = 0;
    TexIndex = 0;
    NumMaterials = 0;
    NumTexFlipMaterials = 0;
}
#endif

INCLUDE_ASM("object/railmannode", func_00142AF0__8cTexFlipP15tInstanceRecordi);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
void cTexFlip::func_00142AF0(tInstanceRecord* inst, int texIndex)
{
    Instance = inst;
    NumMaterials = inst->m_MaterialBlock->NumMaterials;
    int i;
    for (i = 0; i < NumMaterials; i++) {
        if (Instance->m_MaterialBlock->Materials[i].m_pMaterial->TextureFlip) {
            NumTexFlipMaterials = Instance->m_MaterialBlock->Materials[i].m_pMaterial->TextureFlip->NumTextures;
            break;
        }
    }
    setTexIndex(texIndex);
    MEM_fill(&MaterialBlock, 0, sizeof(MaterialBlock));
    MaterialBlock.NumMaterials = NumMaterials;
    for (i = 0; i < NumMaterials; i++) {
        tMaterialRecord* material = Instance->m_MaterialBlock->Materials[i].m_pMaterial;
        if (material->TextureFlip) {
            tMaterialRecord* record = &MaterialBlock.MaterialRecords[i];
            MaterialBlock.Materials[i] = record;
            record->Unknown40 = material->Unknown40;
            for (int j = 0; j < 3; j++) {
                MaterialBlock.MaterialRecords[0].Unknown02[j] = -1;
            }
            MaterialBlock.MaterialRecords[i].Texture = material->TextureFlip->Textures[TexIndex].Texture;
        } else {
            MaterialBlock.Materials[i] = material;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", setTexIndex__8cTexFlipi);
#ifdef SKIP_ASM
// Picks the texture to show: a negative index is a random one, then it is kept inside the flip's textures.
void cTexFlip::setTexIndex(int index)
{
    if (index < 0) {
        if (NumTexFlipMaterials >= 3) {
            index = EA::Math::floatToInt(EA::Math::fCeil(frand(1.0f, static_cast<float>(NumTexFlipMaterials))));
        } else {
            index = 1;
        }
    }
    if (index >= NumTexFlipMaterials) {
        index = NumTexFlipMaterials - 1;
    }
    TexIndex = index;
}
#endif

INCLUDE_ASM("object/railmannode", setupMaterialRecords__8cTexFlip);
#ifdef SKIP_ASM
// Gives each animated material copy the current texture of its flip.
void cTexFlip::setupMaterialRecords()
{
    for (int i = 0; i < NumMaterials; i++) {
        tTextureFlipRecord* flip = Instance->m_MaterialBlock->Materials[i].m_pMaterial->TextureFlip;
        if (flip) {
            MaterialBlock.MaterialRecords[i].Texture = flip->Textures[TexIndex].Texture;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__8cTexFlip);
#ifdef SKIP_ASM
// Draws the instance with this node's materials.
void cTexFlip::render()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) != 1) {
        setupMaterialRecords();
        graphics->RenderModel(Instance->m_Model,
                              reinterpret_cast<const tMaterialBlockRecord*>(&MaterialBlock),
                              Instance->m_fmTransform, &Instance->Unknown40, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData);
#ifdef SKIP_ASM
cTexFlipNode::cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data)
    : cControllerNode(bucket, 0xB, inst)
{
    StateUnknown0C = EA::Math::floatToInt(data->Unknown18 * 60.0f);
    StateUnknown14 = data->Unknown14 * (1.0f / 60.0f);
    Unknown2D0 = true;
    StateUnknown20 = data->Unknown10;
    StateUnknown10 = 0;
    StateUnknown18 = StateUnknown14;
    StateUnknown08 = data->Unknown1C;
    StateUnknown24 = 30;
    if (data->StartId < StateUnknown10) {
        StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, 8.0f)));
    } else {
        StateUnknown1C = data->StartId;
    }
    if (data->StartId == -2.0f) {
        StateUnknown28 = 1;
    } else {
        StateUnknown28 = 0;
    }
    Unknown58.func_00142AF0(Instance, StateUnknown1C);
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTexFlipNode::cTexFlipNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTexFlipNodeState*>(this)), sizeof(cTexFlipNodeState));
    Unknown58.func_00142AF0(Instance, StateUnknown1C);
}
#endif

INCLUDE_ASM("object/railmannode", update__12cTexFlipNode);
#ifdef SKIP_ASM
// Shows the next texture each time the timer passes 1. Type 0 steps forwards or backwards, or picks a random texture;
// types 1 and 2 take turns, a step at 10 frames a second and one after a random wait.
void cTexFlipNode::update()
{
    if (StateUnknown24 > 0) {
        StateUnknown24--;
    }
    if (StateUnknown0C > 0) {
        if (--StateUnknown0C == 0) {
            expire(true);
            return;
        }
    }
    if (StateUnknown14 > 0.0f) {
        StateUnknown10 += StateUnknown14;
        if (StateUnknown10 >= 1.0f) {
            StateUnknown10 -= 1.0f;
            if (StateUnknown08 == 0) {
                if (StateUnknown20 == 0) {
                    if (StateUnknown28 && Unknown58.getNumTextures() > 1) {
                        StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown58.getNumTextures() - 1))));
                    } else {
                        StateUnknown1C++;
                        if (StateUnknown1C >= Unknown58.getNumTextures()) {
                            StateUnknown1C = 0;
                        }
                    }
                } else {
                    if (StateUnknown28 && Unknown58.getNumTextures() > 1) {
                        StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown58.getNumTextures() - 1))));
                    } else {
                        StateUnknown1C--;
                        if (StateUnknown1C < 0) {
                            StateUnknown1C = Unknown58.getNumTextures() - 1;
                        }
                    }
                }
            } else if (StateUnknown08 == 1) {
                StateUnknown08 = 2;
                StateUnknown1C++;
                StateUnknown14 = 1.0f / 6.0f;
                if (StateUnknown1C >= Unknown58.getNumTextures()) {
                    StateUnknown1C = 0;
                }
            } else if (StateUnknown08 == 2) {
                StateUnknown14 = StateUnknown18 * frand(0.25f, 1.0f);
                StateUnknown08 = 1;
                StateUnknown1C++;
                if (StateUnknown1C >= Unknown58.getNumTextures()) {
                    StateUnknown1C = 0;
                }
            }
            Unknown58.setTexIndex(StateUnknown1C);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__12cTexFlipNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
void cTexFlipNode::onCollide(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (StateUnknown24 <= 0) {
        runCollideScript(rider, start, end);
        StateUnknown24 = 30;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__12cTexFlipNode);
#ifdef SKIP_ASM
void cTexFlipNode::render()
{
    if (Unknown2D0) {
        Unknown58.render();
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cTexFlipNodeif);
#ifdef SKIP_ASM
void cTexFlipNode::signal(int signal, float arg)
{
    switch (signal) {
    case 1:
        StateUnknown14 = arg;
        break;
    case 2:
        if (arg >= 0.0f && arg < 9.0f) {
            StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown58.setTexIndex(StateUnknown1C);
        }
        break;
    case 3:
        StateUnknown1C++;
        if (StateUnknown1C >= Unknown58.getNumTextures()) {
            StateUnknown1C = 1;
        }
        Unknown58.setTexIndex(StateUnknown1C);
        break;
    case 4:
        Unknown2D0 = arg != 0.0f;
        break;
    default:
        cControllerNode::signal(signal, arg);
        break;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTexFlipNodeState* state = this;
    state->StateSize = sizeof(cTexFlipNodeState);
    state->StateMarker = 0xDEADBF1D;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo);
#ifdef SKIP_ASM
// A fence that something hit.
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, 0xC, inst)
{
    FenceData = data;
    setupFence();
    float force = 0.0f;
    NextPropTime = 0;
    PrevPropTime = 0;
    if (GridMesh) {
        t4Vector axis = !(Instance->m_fmTransform * t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
        force = axis * collide->Direct;
        force *= EA::Math::fAbs(collide->Vel) * 0.001f;
    } else {
        force = collide->Reflect * collide->Direct;
        force *= EA::Math::fAbs(collide->Vel) * 0.001f;
    }
    setForce(force);
    if (NextInstance) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevInstance) {
        makeNeighbour(PrevInstance, false);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDatabf);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, bool next, float force)
    : cControllerNode(bucket, 0xC, inst)
{
    FenceData = data;
    setupFence();
    setForce(force);
    NextPropTime = 4;
    PrevPropTime = 4;
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cFenceNode);
#ifdef SKIP_ASM
cFenceNode::~cFenceNode()
{
    if (GridMesh) {
        cAppMan::TheAppMan->Unknown724->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cFenceNodeState* state = this;
    FenceData = reinterpret_cast<tMakeFenceData*>(func_00192EF8(data, data));
    setupFence();
    data->read(reinterpret_cast<char*>(state), sizeof(cFenceNodeState));
}
#endif

INCLUDE_RODATA("object/railmannode", D_0036C390);

INCLUDE_ASM("object/railmannode", makeNeighbour__10cFenceNodeP15tInstanceRecordb);
#ifdef SKIP_ASM
void cFenceNode::makeNeighbour(tInstanceRecord* pInst, bool bNext)
{
    if (GridMesh && pInst) {
        float force;
        if (ForceStep < 0.0f) {
            force = ForceMax * 0.4f;
        } else {
            force = ForceMax * -0.4f;
        }
        cControllerNode* node = pInst->m_pActiveNode;
        if (node) {
            if (isNodeType(node, 0xC) && EA::Math::fAbs(force) >= 0.25f) {
                if (bNext) {
                    if (NextInstance && NextInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(NextInstance->m_pActiveNode)->neighbourCollide(bNext, force);
                    }
                } else {
                    if (PrevInstance && PrevInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(PrevInstance->m_pActiveNode)->neighbourCollide(false, force);
                    }
                }
            }
        } else if (EA::Math::fAbs(force) >= 0.25f) {
            new ("Fence", 0x40000000) cFenceNode(3, pInst, FenceData, bNext, force);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", neighbourCollide__10cFenceNodebf);
#ifdef SKIP_ASM
void cFenceNode::neighbourCollide(bool bNext, float force)
{
    setForce(force);
    if (bNext) {
        if (!NextPropTime) {
            NextPropTime = 4;
        }
    } else {
        if (!PrevPropTime) {
            PrevPropTime = 4;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__10cFenceNode);
#ifdef SKIP_ASM
void cFenceNode::update()
{
    if (NextPropTime > 0 && --NextPropTime == 0) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevPropTime > 0 && --PrevPropTime == 0) {
        makeNeighbour(PrevInstance, false);
    }
    Force += ForceStep;
    if (ForceMax < 0.01f && __builtin_fabsf(Force) < 0.01f) {
        expire(true);
        return;
    }
    if (ForceStep >= 0.0f) {
        if (Force >= ForceMax) {
            Force = ForceMax;
            ForceMax *= 0.5f;
            ForceStep = -ForceMax * 0.1f;
        }
    } else {
        if (Force <= -ForceMax) {
            Force = -ForceMax;
            ForceMax *= 0.5f;
            ForceStep = ForceMax * 0.1f;
        }
    }
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", updateGrid__10cFenceNode);
#ifdef SKIP_ASM
// Bends the grid into a half sine wave across its eight columns, scaled by the force and the fence's flexibility.
// A type 1 fence moves both rows; any other moves only the first (the second stays fixed).
void cFenceNode::updateGrid()
{
    if (GridMesh) {
        t3Vector amplitude(200.0f, 0.0f, 0.0f);
        amplitude *= Force * Flexibility;
        t3Vector offsets[8];
        t3Vector* offset = offsets;
        for (int i = 0; i < 8; i++) {
            *offset++ = amplitude * bendtable[i];
        }
        t3Vector verts[16];
        t3Vector normals[16];
        if (Type == 1) {
            for (int i = 0; i < 8; i++) {
                verts[i] = Verts[i] + offsets[i];
                verts[i + 8] = Verts[i + 8] + offsets[i];
                normals[i] = GridNormal;
                normals[i + 8] = GridNormal;
            }
        } else {
            for (int i = 0; i < 8; i++) {
                verts[i] = Verts[i] + offsets[i];
                verts[i + 8] = Verts[i + 8];
                normals[i] = GridNormal;
                normals[i + 8] = GridNormal;
            }
        }
        GridMesh->Update(verts, normals, GridUVs);
    }
}
#endif

INCLUDE_ASM("object/railmannode", setupFence__10cFenceNode);
#ifdef SKIP_ASM
// Builds the fence's 8 by 2 grid from the instance's first quad.
void cFenceNode::setupFence()
{
    NextInstance = 0;
    Type = FenceData->Type;
    Flexibility = FenceData->Flexibility;
    ForceMax = 0.0f;
    Force = 0.0f;
    ForceStep = 0.0f;
    PrevInstance = 0;
    if (!(Instance->m_iFlags & 0x400)) {
        NextInstance = Instance->UnknownC8;
    }
    if (!(Instance->m_iFlags & 0x200)) {
        PrevInstance = Instance->UnknownC4;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    GridMesh = cAppMan::TheAppMan->Unknown724->CreateGridMesh(8, 2, 0x60000000);
    const tModelRecord* model = Instance->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t3Vector pos[4];
    t3Vector normals[4];
    t2Vector quv[4];
    cAppMan::TheAppMan->Unknown724->func_001E2948(mesh->Data, pos, normals, quv);
    DrawScale = model->Unknown18;
    if (DrawScale.Vector.X < 1.0f) {
        DrawScale.Vector.X = 1.0f;
    }
    DrawScale.Vector.X *= 250.0f;
    Flexibility /= DrawScale.Vector.X;
    for (int i = 0; i < 4; i++) {
        pos[i].Vector.X *= 0.004f;
    }
    for (int column = 0; column < 8; column++) {
        Verts[column] = pos[0] + (pos[1] - pos[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        Verts[column + 8] = pos[2] + (pos[3] - pos[2]) * static_cast<float>(column) * (1.0f / 7.0f);
        GridUVs[column] = quv[0] + (quv[1] - quv[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        GridUVs[column + 8] = quv[2] + (quv[3] - quv[2]) * static_cast<float>(column) * (1.0f / 7.0f);
    }
    GridNormal = normals[0];
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__10cFenceNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// Something hit the fence: it takes the force and passes it to both neighbours.
// It gets a rider's hit in the place of the poses.
void cFenceNode::onCollide(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    const tCollideInfo* collide = reinterpret_cast<const tCollideInfo*>(start);
    if (ForceMax >= 1.0f) {
        return;
    }
    setForce(collide->Reflect * collide->Direct * (collide->Vel * 0.001f));
    if (NextPropTime == 0) {
        NextPropTime = 4;
    }
    if (PrevPropTime == 0) {
        PrevPropTime = 4;
    }
}
#endif

INCLUDE_ASM("object/railmannode", setForce__10cFenceNodef);
#ifdef SKIP_ASM
void cFenceNode::setForce(float force)
{
    ForceMax += EA::Math::fAbs(force);
    if (ForceMax > 1.0f) {
        ForceMax = 1.0f;
    }
    if (ForceStep == 0.0f) {
        if (force < 0.0f) {
            ForceStep = ForceMax * -0.1f;
        } else {
            ForceStep = ForceMax * 0.1f;
        }
    } else if (ForceStep < 0.0f) {
        ForceStep = ForceMax * -0.1f;
    } else {
        ForceStep = ForceMax * 0.1f;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__10cFenceNode);
#ifdef SKIP_ASM
void cFenceNode::render()
{
    if (cAppMan::TheAppMan->Unknown724->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) == 1) {
        return;
    }
    t4Matrix transform = Instance->m_fmTransform.scale(t4Vector(DrawScale, 1.0f));
    if (GridMesh) {
        GridMesh->Render(&transform, Instance->m_MaterialBlock, &Instance->Unknown40);
    } else {
        cAppMan::TheAppMan->Unknown724->RenderModel(Instance->m_Model, Instance->m_MaterialBlock, Instance->m_fmTransform,
                                            &Instance->Unknown40, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cFenceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFenceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00193020(data, reinterpret_cast<char*>(FenceData), data);
    cFenceNodeState* state = this;
    state->StateSize = sizeof(cFenceNodeState);
    state->StateMarker = 0xDEADBF03;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFenceNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP15tInstanceRecordP13tMakeFlagData);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data) : cControllerNode(bucket, 0xD, inst)
{
    FlagData = data;
    setupFlag();
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    FlagData = reinterpret_cast<tMakeFlagData*>(func_00192EF8(data, data));
    setupFlag();
    data->read(reinterpret_cast<char*>(static_cast<cFlagNodeState*>(this)), sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cFlagNode);
#ifdef SKIP_ASM
cFlagNode::~cFlagNode()
{
    if (GridMesh) {
        cAppMan::TheAppMan->Unknown724->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", setupFlag__9cFlagNode);
#ifdef SKIP_ASM
// Reads the wave from the script data and builds the flag's 8 by 2 grid from the instance's first quad.
void cFlagNode::setupFlag()
{
    Unknown38 = FlagData->Type;
    PhaseStep = FlagData->Unknown10 * (1.0f / 60.0f);
    Unknown40 = FlagData->Unknown14;
    StateUnknown08 = EA::Math::floatToInt(FlagData->Time * 60.0f);
    if (Unknown40 == -1.0f) {
        Unknown40 = frand(5.0f, 50.0f) * (1.0f / 60.0f);
    }
    if (PhaseStep == -1.0f) {
        PhaseStep = frand(0.5f, 2.0f) * (1.0f / 60.0f);
    }
    Phase = frand(0.0f, 1.0f);
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    GridMesh = cAppMan::TheAppMan->Unknown724->CreateGridMesh(8, 2, 0x60000000);
    const tModelRecord* model = Instance->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t3Vector pos[4];
    t3Vector normals[4];
    t2Vector quv[4];
    cAppMan::TheAppMan->Unknown724->func_001E2948(mesh->Data, pos, normals, quv);
    DrawScale = model->Unknown18;
    if (DrawScale.Vector.X < 1.0f) {
        DrawScale.Vector.X = 1.0f;
    }
    DrawScale.Vector.X *= 250.0f;
    Unknown40 /= DrawScale.Vector.X;
    for (int i = 0; i < 4; i++) {
        pos[i].Vector.X *= 0.004f;
    }
    for (int column = 0; column < 8; column++) {
        GridVertices[column] = pos[0] + (pos[1] - pos[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        GridVertices[column + 8] = pos[2] + (pos[3] - pos[2]) * static_cast<float>(column) * (1.0f / 7.0f);
        GridUVs[column] = quv[0] + (quv[1] - quv[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        GridUVs[column + 8] = quv[2] + (quv[3] - quv[2]) * static_cast<float>(column) * (1.0f / 7.0f);
    }
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", update__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::update()
{
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
            return;
        }
    }
    Phase += PhaseStep;
    if (Phase >= 1.0f) {
        Phase -= 1.0f;
    }
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", updateGrid__9cFlagNode);
#ifdef SKIP_ASM
// Bends the grid into one sine wave that grows towards the free end: the last column, or the first when the type
// isn't 0.
void cFlagNode::updateGrid()
{
    if (GridMesh) {
        float phase = Phase * -6.2831855f;
        t3Vector offsets[8];
        if (Unknown38 == 0) {
            offsets[0] = t3Vector(0.0f, 0.0f, 0.0f);
            t3Vector* offset = &offsets[1];
            for (float i = 1.0f; i < 8.0f; i += 1.0f) {
                float along = i * (1.0f / 8.0f);
                float x = Unknown40 * along * fSin(phase + along * 6.2831855f);
                *offset++ = t3Vector(x, 0.0f, 0.0f);
            }
        } else {
            offsets[7] = t3Vector(0.0f, 0.0f, 0.0f);
            t3Vector* offset = &offsets[6];
            for (float i = 1.0f; i < 8.0f; i += 1.0f) {
                float along = i * (1.0f / 8.0f);
                float x = Unknown40 * along * fSin(phase + along * 6.2831855f);
                *offset-- = t3Vector(x, 0.0f, 0.0f);
            }
        }
        t3Vector verts[16];
        t3Vector normals[16];
        t3Vector normal(1.0f, 0.0f, 0.0f);
        for (int i = 0; i < 8; i++) {
            verts[i] = GridVertices[i] + offsets[i];
            verts[i + 8] = GridVertices[i + 8] + offsets[i];
            normals[i] = normal;
            normals[i + 8] = normal;
        }
        GridMesh->Update(verts, normals, GridUVs);
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::render()
{
    if (cAppMan::TheAppMan->Unknown724->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) == 1) {
        return;
    }
    t4Matrix transform = Instance->m_fmTransform.scale(t4Vector(DrawScale, 1.0f));
    if (GridMesh) {
        GridMesh->Render(&transform, Instance->m_MaterialBlock, &Instance->Unknown40);
    } else {
        cAppMan::TheAppMan->Unknown724->RenderModel(Instance->m_Model, Instance->m_MaterialBlock, Instance->m_fmTransform,
                                            &Instance->Unknown40, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cFlagNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00193020(data, reinterpret_cast<char*>(FlagData), data);
    cFlagNodeState* state = this;
    state->StateSize = sizeof(cFlagNodeState);
    state->StateMarker = 0xDEADBF04;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP15tInstanceRecordP16tMakeCrackedDataPC12tCollideInfo);
#ifdef SKIP_ASM
cCrackedNode::cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, 14, inst)
{
    StateUnknown08 = EA::Math::floatToInt(data->Time * 60.0f);
    StateUnknown10 = data->Unknown10;
    StateUnknown0C = 30;
    applyHit(collide);
    Instance->m_iFlags &= ~2u;
    Instance->m_iFlags |= 4;
    Unknown40.func_00142AF0(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrackedNode::cCrackedNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCrackedNodeState*>(this)), sizeof(cCrackedNodeState));
    Unknown40.func_00142AF0(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", update__12cCrackedNode);
#ifdef SKIP_ASM
// Counts the node's times down; once its strength is used up it runs the instance's script or dies.
void cCrackedNode::update()
{
    if (StateUnknown0C > 0) {
        StateUnknown0C--;
    }
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
            return;
        }
    }
    if (StateUnknown10 <= 0.0f) {
        int script = getWScriptHeaderId(&gCourseData, Instance, 4);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
        } else {
            makeThisDead();
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__12cCrackedNodeb);
#ifdef SKIP_ASM
void cCrackedNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0100;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::loseFocus()
{
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0000;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::render()
{
    Unknown40.render();
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cCrackedNodeif);
#ifdef SKIP_ASM
void cCrackedNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown08 = EA::Math::floatToInt(arg * 60.0f);
    } else if (signal == 2) {
        StateUnknown10 = arg;
    }
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__12cCrackedNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// It gets a rider's hit in the place of the poses.
void cCrackedNode::onCollide(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (StateUnknown0C == 0) {
        applyHit(reinterpret_cast<const tCollideInfo*>(start));
    }
}
#endif

INCLUDE_ASM("object/railmannode", applyHit__12cCrackedNodePC12tCollideInfo);
#ifdef SKIP_ASM
// A hit wears the ice out by its force along the surface normal.
void cCrackedNode::applyHit(const tCollideInfo* collide)
{
    if (collide != 0 && StateUnknown10 > 0.0f) {
        StateUnknown10 -= __builtin_fabsf(collide->Direct * collide->Reflect * collide->Vel) * (36.0f * 0.001f);
        StateUnknown0C = 30;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cCrackedNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrackedNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrackedNodeState* state = this;
    state->StateSize = 0x14;
    state->StateMarker = 0xDEADBEFF;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrackedNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", loadCrowdTextures__Fv);
#ifdef SKIP_ASM
// Loads the crowd's 16 pictures and gives every material of every crowd instance a random one.
void loadCrowdTextures()
{
    MEM_fill(gCrowdMaterials, 0, sizeof(gCrowdMaterials));
    void* pack = FILE_loadpack("data/textures/crowd.ssh", 0x10);
    for (int i = 0; i < 16; i++) {
        tMaterialRecord* material = &gCrowdMaterials[i];
        material->Texture = 0;
        material->Unknown02[0] = -1;
        material->Unknown02[1] = -1;
        material->Unknown02[2] = -1;
        material->Unknown40 = 0x20001;
        if (pack) {
            char name[32];
            sprintf(name, "crowd%02d", i);
            const SHAPE* shape = reinterpret_cast<const SHAPE*>(SHAPE_pointer(pack, i));
            if (shape) {
                material->Texture = cAppMan::TheAppMan->Unknown724->AddTexture(shape, name, GM_TEXTYPE_DYNAMIC);
            }
        }
    }
    for (int i = 0; i < gCourseData.Resolver.RefMan.getNumInstances(); i++) {
        tInstanceRecord* inst = reinterpret_cast<tInstanceRecord*>(gCourseData.Resolver.RefMan.getInstance(i));
        if (inst->m_Model->Unknown10 & 1) {
            tMaterialID* materials = inst->m_MaterialBlock->Materials;
            for (int j = 0; j < inst->m_MaterialBlock->NumMaterials; j++) {
                const tMaterialRecord* picture = &gCrowdMaterials[BXrand() & 15];
                tMaterialRecord* material = materials[j].m_pMaterial;
                material->Unknown40 = 0x20001;
                material->Texture = picture->Texture;
            }
        }
    }
    if (pack) {
        REAL__MEM_free(pack);
    }
    D_0031D370 = 1;
}
#endif

INCLUDE_ASM("object/railmannode", clearCrowdTextures__Fv);
#ifdef SKIP_ASM
// Forgets the textures of the crowd's materials.
void clearCrowdTextures()
{
    D_0031D370 = 0;
    for (int i = 0; i < 16; i++) {
        gCrowdMaterials[i].Texture = 0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP15tInstanceRecordP17tMakeCrowdBoxData);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data)
    : cControllerNode(bucket, 0x11, inst)
{
    StateUnknown08 = data->Unknown10;
    StateUnknown0C = data->Unknown14;
    StateUnknown10 = 0;
    initMaterials();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCrowdBoxNodeState*>(this)), sizeof(cCrowdBoxNodeState));
    initMaterials();
}
#endif

INCLUDE_ASM("object/railmannode", initMaterials__13cCrowdBoxNode);
#ifdef SKIP_ASM
void cCrowdBoxNode::initMaterials()
{
    MEM_fill(&Materials, 0, sizeof(Materials));
    Materials.NumMaterials = 0x10;
    for (int i = 0; i < 16; i++) {
        Unknown84[i] = BXrand() & 0xF;
        UnknownC4[i] = BXrand() & 3;
    }
    updateMaterials();
}
#endif

INCLUDE_ASM("object/railmannode", update__13cCrowdBoxNode);
#ifdef SKIP_ASM
// Every fifth tick, sets how lively the crowd is by the riders near it, and changes its pictures.
void cCrowdBoxNode::update()
{
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Tick % 5 == 0) {
        StateUnknown10 = 7;
        if (cAppMan::TheAppMan->Unknown730->Unknown1C->CurrentAIState != 1) {
            StateUnknown10 = 0;
            for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
                cBoarder* rider = cAppMan::TheAppMan->Unknown730->Unknown1C->Boarders[i];
                if (rider->Unknown41C == 1) {
                    if (~(static_cast<t4Vector&>(rider->Position) - getMatrixPosition(Instance->m_fmTransform)) <= 20000.0f) {
                        StateUnknown10 = (gpBXAudio->GetInstanceIntensity(rider->Unknown38) + 4) & 7;
                    }
                }
            }
        }
        updateMaterials();
    }
}
#endif

INCLUDE_ASM("object/railmannode", updateMaterials__13cCrowdBoxNode);
#ifdef SKIP_ASM
void cCrowdBoxNode::updateMaterials()
{
    int i;
    if (StateUnknown10) {
        for (i = 0; i < 16; i++) {
            Unknown84[i]++;
            if (Unknown84[i] >= 16 && (Unknown84[i] & 0xF) == 0) {
                unsigned int random = BXrand();
                UnknownC4[i] = random & 3;
                if (StateUnknown10 < 7 && (random & 0xFF) < kCrowdPauseChance[StateUnknown10]) {
                    Unknown84[i] = -static_cast<int>(random & 0x3F);
                }
            }
        }
    }
    int block = 0;
    for (i = 0; i < StateUnknown08; i++) {
        for (int column = 0; column < StateUnknown0C; column++) {
            if (Unknown84[block] >= 0) {
                Materials.setMaterial(block, &gCrowdMaterials[kCrowdAnimMaterials[UnknownC4[block]][(Unknown84[block] + block) & 0xF]]);
            } else {
                Materials.setMaterial(block, &gCrowdMaterials[kCrowdAnimMaterials[UnknownC4[block]][0]]);
            }
            block++;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__13cCrowdBoxNode);
#ifdef SKIP_ASM
// Draws the crowd when it is in view.
void cCrowdBoxNode::render()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) != 1) {
        graphics->RenderModel(Instance->m_Model,
                              reinterpret_cast<const tMaterialBlockRecord*>(&Materials), Instance->m_fmTransform,
                              &Instance->Unknown40, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrowdBoxNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrowdBoxNodeState* state = this;
    state->StateSize = sizeof(cCrowdBoxNodeState);
    state->StateMarker = 0xDEADBF00;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrowdBoxNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data)
    : cUVScrollNode(bucket, 0x13, inst, data)
{
    cUVScrollTexFlipNodeState* state = this;
    state->StateUnknown08 = data->Unknown2C;
    state->StateUnknown18 = data->Unknown28 * (1.0f / 60.0f);
    state->StateUnknown1C = state->StateUnknown18;
    state->StateUnknown14 = 0.0f;
    state->StateUnknown0C = data->Unknown30;
    if (data->StartId < state->StateUnknown14) {
        state->StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, 8.0f)));
    } else {
        state->StateUnknown10 = data->StartId;
    }
    if (data->StartId == -2.0f) {
        state->StateUnknown20 = 1;
    } else {
        state->StateUnknown20 = 0;
    }
    Unknown90.func_00142AF0(Instance, state->StateUnknown10);
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data) : cUVScrollNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollTexFlipNodeState*>(this)),
               sizeof(cUVScrollTexFlipNodeState));
    Unknown90.func_00142AF0(Instance, StateUnknown10);
}
#endif

INCLUDE_ASM("object/railmannode", update__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
// Flips the texture as cTexFlipNode does, then scrolls it.
void cUVScrollTexFlipNode::update()
{
    cUVScrollTexFlipNodeState* flip = this;
    if (flip->StateUnknown18 > 0.0f) {
        flip->StateUnknown14 += flip->StateUnknown18;
        if (flip->StateUnknown14 >= 1.0f) {
            flip->StateUnknown14 -= 1.0f;
            if (flip->StateUnknown08 == 0) {
                if (flip->StateUnknown0C == 0) {
                    if (flip->StateUnknown20 && Unknown90.getNumTextures() > 1) {
                        flip->StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown90.getNumTextures() - 1))));
                    } else {
                        flip->StateUnknown10++;
                        if (flip->StateUnknown10 >= Unknown90.getNumTextures()) {
                            flip->StateUnknown10 = 0;
                        }
                    }
                } else {
                    if (flip->StateUnknown20 && Unknown90.getNumTextures() > 1) {
                        flip->StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown90.getNumTextures() - 1))));
                    } else {
                        flip->StateUnknown10--;
                        if (flip->StateUnknown10 < 0) {
                            flip->StateUnknown10 = Unknown90.getNumTextures() - 1;
                        }
                    }
                }
            } else if (flip->StateUnknown08 == 1) {
                flip->StateUnknown08 = 2;
                flip->StateUnknown10++;
                flip->StateUnknown18 = 1.0f / 6.0f;
                if (flip->StateUnknown10 >= Unknown90.getNumTextures()) {
                    flip->StateUnknown10 = 0;
                }
            } else if (flip->StateUnknown08 == 2) {
                flip->StateUnknown18 = flip->StateUnknown1C * frand(0.25f, 1.0f);
                flip->StateUnknown08 = 1;
                flip->StateUnknown10++;
                if (flip->StateUnknown10 >= Unknown90.getNumTextures()) {
                    flip->StateUnknown10 = 0;
                }
            }
            Unknown90.setTexIndex(flip->StateUnknown10);
        }
    }
    cUVScrollNode::update();
}
#endif

INCLUDE_ASM("object/railmannode", render__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::render()
{
    Unknown90.setupMaterialRecords();
    renderTexFlip(&Unknown90.MaterialBlock, Unknown308);
}
#endif

INCLUDE_ASM("object/railmannode", signal__20cUVScrollTexFlipNodeif);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::signal(int signal, float arg)
{
    if (signal == 21) {
        cUVScrollTexFlipNodeState::StateUnknown18 = arg;
    } else if (signal == 22) {
        if (arg >= 0.0f && arg < 9.0f) {
            cUVScrollTexFlipNodeState::StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown90.setTexIndex(cUVScrollTexFlipNodeState::StateUnknown10);
        }
    } else if (signal == 23) {
        cUVScrollTexFlipNodeState::StateUnknown10++;
        if (cUVScrollTexFlipNodeState::StateUnknown10 >= Unknown90.getNumTextures()) {
            cUVScrollTexFlipNodeState::StateUnknown10 = 1;
        }
        Unknown90.setTexIndex(cUVScrollTexFlipNodeState::StateUnknown10);
    } else {
        cUVScrollNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__20cUVScrollTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cUVScrollNode::writeToReplayFrame(data);
    cUVScrollTexFlipNodeState* state = this;
    state->StateSize = sizeof(cUVScrollTexFlipNodeState);
    state->StateMarker = 0xDEADBF23;
    data->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP15cControllerNode);
#ifdef SKIP_ASM
// Sets up the flying pieces of an instance: each mesh starts at its place in the world, with the frames of the
// animation that drove the instance if there was one, and init picks the spins and velocities.
cMeshAnimNode::cMeshAnimNode(const int bucket, tInstanceRecord* inst, tMakeMeshAnimData* data,
                             const tCollideInfo* collide, cControllerNode* parent)
    : cControllerNode(bucket, 0x14, inst)
{
    Type = data->Type;
    StateLife = EA::Math::floatToInt(data->Life * 60.0f);
    Drag = data->Drag;
    WasInView = 0;
    Unknown6C0 = 0;
    tModelRecord* model = Instance->m_Model;
    const tModelMesh* meshes = model->m_Meshes;
    t4Matrix matrices[24];
    if (parent && parent->func_0017DD78()) {
        const tModelMesh* mesh = meshes;
        cAnimObjectNode* anim = static_cast<cAnimObjectNode*>(parent);
        int frame = 0;
        anim->getFrameCount();
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->Unknown10) {
                int parentMesh = mesh->Unknown00;
                if (parentMesh != -1) {
                    matrices[i] = *anim->func_001998D0(frame++) * matrices[parentMesh];
                } else {
                    matrices[i] = *anim->func_001998D0(frame++);
                }
            } else {
                if (mesh->Unknown14) {
                    matrices[i] = *mesh->Unknown14;
                } else {
                    matrices[i] = t4Matrix::Identity;
                }
                if (mesh->Unknown00 != -1) {
                    matrices[i] = matrices[i] * matrices[mesh->Unknown00];
                }
            }
        }
    } else {
        const tModelMesh* mesh = meshes;
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->Unknown14) {
                matrices[i] = *mesh->Unknown14;
            } else {
                matrices[i] = t4Matrix::Identity;
            }
            if (mesh->Unknown00 != -1) {
                matrices[i] = matrices[i] * matrices[mesh->Unknown00];
            }
        }
    }
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        tPose pose(matrices[i] * Instance->m_fmTransform);
        Qrot[i] = pose.Q;
        Pos[i] = pose.P;
    }
    Disperse = t4Vector(data->DisperseX, data->DisperseY, data->DisperseZ, 0.0f);
    if (data->VelX == 0.0f && data->VelY == 0.0f && data->VelZ == 0.0f) {
        if (collide) {
            InitVel = EA::Math::fAbs(collide->Vel) * collide->Direct;
        } else {
            InitVel = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        }
    } else {
        InitVel = Instance->m_fmTransform * t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f);
    }
    InitVel *= data->VelScale;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    init();
}
#endif

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMeshAnimNode::cMeshAnimNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cMeshAnimNodeState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cMeshAnimNodeState));
    MeshActive = 0;
    Unknown6C0 = 0;
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cMeshAnimNode);
#ifdef SKIP_ASM
cMeshAnimNode::~cMeshAnimNode()
{
    if (Unknown6C0) {
        delete[] Unknown6C0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", init__13cMeshAnimNode);
#ifdef SKIP_ASM
// Gives each mesh a random spin (rate and unit axis) and a velocity: the initial velocity per tick plus a random
// spread of up to Disperse per second (x and y in either direction).
void cMeshAnimNode::init()
{
    tModelRecord* model = Instance->m_Model;
    MeshActive = 1;
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        Angle[i] = frand(2.0f, 10.0f) * (1.0f / 60.0f);
        Axis[i] = t4Vector(frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), 0.0f);
        Axis[i] = !Axis[i];
    }
    for (int j = 0; j < model->m_iNumMeshes; j++) {
        float vx = frand(0.0f, Disperse.Vector.X) * (1.0f / 60.0f);
        if (BXrand() & 1) {
            vx = -vx;
        }
        float vy = frand(0.0f, Disperse.Vector.Y) * (1.0f / 60.0f);
        if (BXrand() & 1) {
            vy = -vy;
        }
        float vz = frand(0.0f, Disperse.Vector.Z) * (1.0f / 60.0f);
        Vel[j] = InitVel * (1.0f / 60.0f);
        Vel[j] += t4Vector(vx, vy, vz, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__13cMeshAnimNode);
#ifdef SKIP_ASM
// Counts the life down (expiring at zero), then spins each mesh about its axis and lets it fall.
void cMeshAnimNode::update()
{
    if (StateLife <= 0 || --StateLife <= 0) {
        if (Type != 1) {
            expire(true);
        }
        MeshActive = 0;
        return;
    }
    if (MeshActive) {
        tModelRecord* model = Instance->m_Model;
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            Qrot[i].rotate(Axis[i], Angle[i]);
            Qrot[i].normalize();
        }
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            Pos[i] += Vel[i];
            Vel[i] += t4Vector(0.0f, 0.0f, Drag * (-980.0f * (1.0f / 60.0f)), 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__13cMeshAnimNode);
#ifdef SKIP_ASM
void cMeshAnimNode::loseFocus()
{
    if (Type == 1) {
        Instance->m_iFlags &= 0xFFFF0100;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    } else {
        makeThisDead();
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__13cMeshAnimNode);
#ifdef SKIP_ASM
// 99.7%, see doc/problematic_functions.md
// Draws each mesh at its own place and rotation, lit by the course's lights unless the model has its own.
void cMeshAnimNode::render()
{
    if (!MeshActive) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    if (!WasInView) {
        if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) == 1) {
            return;
        }
    }
    WasInView = 1;
    tModelRecord* model = Instance->m_Model;
    t4Matrix matrices[24];
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        Qrot[i].matrix(matrices[i], Pos[i]);
    }
    if (model->Unknown10 & 2) {
        graphics->RenderModel(model, Instance->m_MaterialBlock, t4Matrix::Identity, &Instance->Unknown40, matrices, 0);
    } else {
        tLightMats lights;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector ambient;
        if (Unknown6C0) {
            t4Vector position = getMatrixPosition(*Unknown6C0);
            func_0025A160(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient), reinterpret_cast<tBoarderRenderVector*>(colours), reinterpret_cast<tBoarderRenderVector*>(directions));
        } else {
            t4Vector position = getMatrixPosition(Instance->m_fmTransform);
            func_0025A160(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient), reinterpret_cast<tBoarderRenderVector*>(colours), reinterpret_cast<tBoarderRenderVector*>(directions));
        }
        func_001CE140(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2], &colours[2]);
        func_001CE310(&lights, &Instance->m_fmTransform);
        graphics->RenderModel(model, Instance->m_MaterialBlock, t4Matrix::Identity, &lights.Matrix0, matrices, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cMeshAnimNodeState* state = this;
    state->StateSize = sizeof(cMeshAnimNodeState);
    state->StateMarker = 0xDEADBF10;
    data->write(reinterpret_cast<const char*>(state), sizeof(cMeshAnimNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP15tInstanceRecordP21tMakeTrickTriggerDataP8cBoarder);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data,
                                     cBoarder* rider)
    : cControllerNode(bucket, 0x15, inst)
{
    StateUnknown08 = data->Unknown0C;
    StateUnknown0C = data->Unknown10;
    StateUnknown1C = EA::Math::floatToInt(data->Time * 60.0f);
    Unknown4C = rider;
    StateUnknown14 = rider->Unknown460;
    Unknown50.setOwner(this);
    StateUnknown10 = rider->Unknown5820.Unknown74.Unknown7C;
    Unknown50.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTrickTriggerNodeState*>(this)), sizeof(cTrickTriggerNodeState));
    Unknown4C = cAppMan::TheAppMan->Unknown730->getRider(StateUnknown14);
    Unknown50.setOwner(this);
    Unknown50.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", _$_17cTrickTriggerNode);
#ifdef SKIP_ASM
cTrickTriggerNode::~cTrickTriggerNode()
{
    cAppMan::TheAppMan->Unknown730->Unknown30->removeBox(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", update__17cTrickTriggerNode);
#ifdef SKIP_ASM
// Runs the instance's script once the rider has scored enough inside the box, and expires when the rider leaves it.
void cTrickTriggerNode::update()
{
    if (Unknown4C) {
        cBroadPhasePair* pair = Unknown50.Pairs;
        while (pair) {
            int other = !pair->isSecond(&Unknown50);
            cBxSortObjNode* owner = pair->Boxes[other]->Owner;
            if (owner->ObjNodeType == 0x3EF) {
                cBoarder* rider = static_cast<cBoarderHandler*>(owner);
                if (rider == Unknown4C) {
                    if (rider->Unknown424 == 1) {
                        return;
                    }
                    if (rider->Unknown5820.Unknown74.Unknown7C - StateUnknown10 >= StateUnknown0C) {
                        int script = getWScriptHeaderId(&gCourseData, Instance, 4);
                        if (script != -1) {
                            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
                            Unknown4C = 0;
                            return;
                        }
                    }
                }
            }
            pair = pair->Next[pair->isSecond(&Unknown50)];
        }
        expire(true);
    } else if (StateUnknown1C > 0) {
        if (--StateUnknown1C == 0) {
            expire(false);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__17cTrickTriggerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTrickTriggerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTrickTriggerNodeState* state = this;
    state->StateSize = sizeof(cTrickTriggerNodeState);
    state->StateMarker = 0xDEADBF20;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTrickTriggerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cBxTypeObjNode(bucket, 0x3EB)
{
    Unknown18 = inst;
    Unknown1C = data;
    Effect.init(inst->m_fmTransform, data);
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    Unknown18 = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, data));
    Unknown1C = reinterpret_cast<tMakeParticleData*>(func_00192EC0(data, data));
    Effect.readFromReplayFrame(data);
    Effect.init(Unknown18->m_fmTransform, Unknown1C);
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cEmitterNode);
#ifdef SKIP_ASM
cEmitterNode::~cEmitterNode()
{}
#endif

INCLUDE_ASM("object/railmannode", update__12cEmitterNode);
#ifdef SKIP_ASM
void cEmitterNode::update()
{
    if ((Unknown18->m_iFlags & 0x900) != 0x100) {
        delete this;
        return;
    }
    if (Effect.Unknown00 < 0.0f) {
        Effect.update();
    } else {
        Effect.update();
        if (Effect.Unknown00 <= 0.0f) {
            delete this;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__12cEmitterNode);
#ifdef SKIP_ASM
void cEmitterNode::render()
{
    Effect.render();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cEmitterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cEmitterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNode::writeToReplayFrame(data);
    writeReplayInstance(data, reinterpret_cast<cAIUnknownRefItem*>(Unknown18), data);
    func_00192FE8(data, reinterpret_cast<char*>(Unknown1C), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cControllerNode(bucket, 0x16, inst)
{
    Unknown2C = data;
    Effect.init(inst->m_fmTransform, data);
    if (Effect.Unknown00 < 0.0f) {
        Effect.func_001D8AC8(0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    Unknown2C = reinterpret_cast<tMakeParticleData*>(func_00192EF8(data, data));
    Effect.readFromReplayFrame(data);
    Effect.init(Instance->m_fmTransform, Unknown2C);
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cParticleNode);
#ifdef SKIP_ASM
cParticleNode::~cParticleNode()
{}
#endif

INCLUDE_ASM("object/railmannode", update__13cParticleNode);
#ifdef SKIP_ASM
void cParticleNode::update()
{
    if (Effect.Unknown00 < 0.0f) {
        Effect.update();
        return;
    }
    Effect.update();
    if (Effect.Unknown00 <= 0.0f) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cParticleNodeif);
#ifdef SKIP_ASM
void cParticleNode::signal(int signal, float arg)
{
    if (signal == 1) {
        if (Effect.Unknown00 < 0.0f) {
            Effect.func_001D8AC8(arg);
        }
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__13cParticleNode);
#ifdef SKIP_ASM
void cParticleNode::render()
{
    Effect.render();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cParticleNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cParticleNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00193020(data, reinterpret_cast<char*>(Unknown2C), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __11cCameraNodeiP15tMakeCameraData);
#ifdef SKIP_ASM
// Descriptive name: inlined in retail; written in place, the constructor is 75.8%. The index comes as a reference: with a
// value our compiler loads it later than retail does.
static inline tCameraAnimation* findCameraAnimation(const int& index)
{
    return static_cast<tCameraAnimation*>(gCourseData.Resolver.RefMan.getCamera(index));
}

cCameraNode::cCameraNode(const int bucket, tMakeCameraData* data) : cBxTypeObjNode(bucket, 1000)
{
    Animation = findCameraAnimation(data->Animation);
    func_00148350(data);
}
#endif

INCLUDE_ASM("object/railmannode", __11cCameraNodeiPC15tCameraNodeData);
#ifdef SKIP_ASM
cCameraNode::cCameraNode(const int bucket, const tCameraNodeData* params) : cBxTypeObjNode(bucket, 1000)
{
    func_00148350(params);
}
#endif

INCLUDE_ASM("object/railmannode", func_00148350__11cCameraNodePC15tCameraNodeData);
#ifdef SKIP_ASM
void cCameraNode::func_00148350(const tCameraNodeData* params)
{
    int hash = bxStringHash(params->Name);
    Animation = reinterpret_cast<tCameraAnimation*>(gCourseData.Resolver.RefMan.findCameraByHash(hash));
    if (Animation) {
        Start = (params->Start < 0.0f ? Animation->Length : params->Start) / 30.0f;
        End = params->End < 0.0f ? Animation->Length / 30.0f : params->End / 30.0f;
        Speed = params->Speed / 30.0f * (1.0f / 60.0f);
        if (params->Reverse == 1) {
            Speed = -Speed;
            Time = End;
        } else {
            Time = Start;
        }
        Finished = 0;
        Frame.AnimRecord = Animation->Record;
        updateFrame();
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cCameraNode);
#ifdef SKIP_ASM
cCameraNode::~cCameraNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", update__11cCameraNode);
#ifdef SKIP_ASM
void cCameraNode::update()
{
    if (Finished) {
        return;
    }
    Time += Speed;
    if (Speed >= 0.0f) {
        if (Time >= End) {
            Time = End;
            Finished = 1;
        }
    } else {
        if (Time <= Start) {
            Time = Start;
            Finished = 1;
        }
    }
    updateFrame();
}
#endif

INCLUDE_ASM("object/railmannode", updateFrame__11cCameraNode);
#ifdef SKIP_ASM
void cCameraNode::updateFrame()
{
    Frame.update(Time);
}
#endif

INCLUDE_ASM("object/railmannode", __19cCollideEmitterNodeiP15tInstanceRecordP8cBoarderPC11tScriptPoseP17tMakeParticleData);
#ifdef SKIP_ASM
cCollideEmitterNode::cCollideEmitterNode(const int bucket, tInstanceRecord* inst, cBoarder* rider,
                                         const tScriptPose* pose, tMakeParticleData* data)
    : cBxTypeObjNode(bucket, 0x3EC)
{
    Unknown60 = inst;
    StateUnknown30 = rider->Unknown460;
    StateUnknown10 = pose->Unknown00;
    Unknown64 = data;
    float speed = ~t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f);
    t4Vector velocity = pose->Unknown20 * speed;
    StateUnknown20 = velocity;
    setupEffect();
    D_0031D498[StateUnknown30]++;
}
#endif

INCLUDE_ASM("object/railmannode", __19cCollideEmitterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCollideEmitterNode::cCollideEmitterNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCollideEmitterNodeState*>(this)),
               sizeof(cCollideEmitterNodeState));
    Unknown60 = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, data));
    Unknown64 = reinterpret_cast<tMakeParticleData*>(func_00192EC0(data, data));
    Effect.readFromReplayFrame(data);
    setupEffect();
    D_0031D498[StateUnknown30]++;
}
#endif

INCLUDE_ASM("object/railmannode", setupEffect__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::setupEffect()
{
    tParticleData data = *static_cast<tParticleData*>(Unknown64);
    data.OffX = StateUnknown10.Vector.X;
    data.OffY = StateUnknown10.Vector.Y;
    data.OffZ = StateUnknown10.Vector.Z;
    data.VelX = StateUnknown20.Vector.X;
    data.VelY = StateUnknown20.Vector.Y;
    data.VelZ = StateUnknown20.Vector.Z;
    Effect.init(t4Matrix::Identity, &data);
}
#endif

INCLUDE_ASM("object/railmannode", _$_19cCollideEmitterNode);
#ifdef SKIP_ASM
cCollideEmitterNode::~cCollideEmitterNode()
{
    D_0031D498[StateUnknown30]--;
}
#endif

INCLUDE_ASM("object/railmannode", canAddEmitter__FP8cBoarder);
#ifdef SKIP_ASM
bool canAddEmitter(cBoarder* rider)
{
    if (rider->Unknown41C != 1) {
        return D_0031D498[rider->Unknown460] < 1;
    }
    return D_0031D498[rider->Unknown460] < 3;
}
#endif

INCLUDE_ASM("object/railmannode", update__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::update()
{
    if ((Unknown60->m_iFlags & 0x900) != 0x100) {
        delete this;
        return;
    }
    Effect.update();
    if (Effect.Unknown00 <= 0.0f) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::render()
{
    Effect.render();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__19cCollideEmitterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCollideEmitterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNode::writeToReplayFrame(data);
    cCollideEmitterNodeState* state = this;
    state->StateSize = sizeof(cCollideEmitterNodeState);
    state->StateMarker = 0xDEADBF28;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCollideEmitterNodeState));
    writeReplayInstance(data, reinterpret_cast<cAIUnknownRefItem*>(Unknown60), data);
    func_00192FE8(data, reinterpret_cast<char*>(Unknown64), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __10cMovieNodeiP15tInstanceRecordP13tMakeNodeData);
#ifdef SKIP_ASM
cMovieNode::cMovieNode(const int bucket, tInstanceRecord* inst, tMakeNodeData* data)
    : cControllerNode(bucket, 0x17, inst)
{
    openMovie();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __10cMovieNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMovieNode::cMovieNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    openMovie();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", openMovie__10cMovieNode);
#ifdef SKIP_ASM
// Descriptive name: a value kept inside a range, as clamp in ai/computer.cpp does for floats.
static inline int clampTrack(int track, int low, int high) { return track < low ? low : (track > high ? high : track); }
// Opens the movie of the current track.
void cMovieNode::openMovie()
{
    cVideoStreamMan* man = cAppMan::TheAppMan->Unknown730->VideoStreamMan;
    char path[0x40];
    int track = clampTrack(D_0032DE88, 0, 12);
    switch (track) {
    case 0:
        strcpy(path, "data/video/jgari");
        break;
    case 1:
        strcpy(path, "data/video/jsnow");
        break;
    case 2:
        strcpy(path, "data/video/jelysium");
        break;
    case 3:
        strcpy(path, "data/video/jmesa");
        break;
    case 4:
        strcpy(path, "data/video/jmerquer");
        break;
    case 5:
        strcpy(path, "data/video/jaloha");
        break;
    case 6:
        strcpy(path, "data/video/jpipe");
        break;
    case 8:
        strcpy(path, "data/video/jmegaple");
        break;
    case 11:
        strcpy(path, "data/video/jalaska");
        break;
    case 7:
    case 9:
    case 10:
    case 12:
    default:
        strcpy(path, "data/video/jumbo");
        break;
    }
    libc__strcat(path, ".sss");
    Unknown2C = man->OpenFile(path, 0x80, 0x40, 1, 15);
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cMovieNode);
#ifdef SKIP_ASM
cMovieNode::~cMovieNode()
{
    cAppMan::TheAppMan->Unknown730->VideoStreamMan->releaseStream(Unknown2C);
}
#endif

INCLUDE_ASM("object/railmannode", update__10cMovieNode);
#ifdef SKIP_ASM
void cMovieNode::update()
{
}
#endif

INCLUDE_ASM("object/railmannode", render__10cMovieNode);
#ifdef SKIP_ASM
// Draws the instance with the movie's current frame as its material.
void cMovieNode::render()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int material = cAppMan::TheAppMan->Unknown730->VideoStreamMan->func_002001C8(Unknown2C);
    graphics->SetBlendMode(3);
    graphics->RenderModel(Instance->m_Model,
                          reinterpret_cast<const tMaterialBlockRecord*>(material), Instance->m_fmTransform,
                          &Instance->Unknown40, 0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cMovieNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMovieNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodei);
#ifdef SKIP_ASM
cRailManNode::cRailManNode(const int bucket) : cBxSortObjNode(bucket, 0x3ED)
{
    ActiveNode = this;
    for (int i = 0; i < 128; i++) {
        RailInfo[i].Unknown2 = 0;
        RailInfo[i].Unknown0 = -1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// Restores the tracked rails from the replay and applies each one's state again.
cRailManNode::cRailManNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    ActiveNode = this;
    data->read(reinterpret_cast<char*>(RailInfo), sizeof(RailInfo));
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].Unknown0 != -1) {
            applyRailState(i);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", applyRailState__12cRailManNodei);
#ifdef SKIP_ASM
// Sets or clears the flag of the rail's resource that says whether the rail is on.
void cRailManNode::applyRailState(int index)
{
    func_002609B0(&gCourseData.Resolver.RefMan, RailInfo[index].Unknown0);
    if (RailInfo[index].Unknown2) {
        func_002609B0(&gCourseData.Resolver.RefMan, RailInfo[index].Unknown0)->Flags |= 1;
    } else {
        func_002609B0(&gCourseData.Resolver.RefMan, RailInfo[index].Unknown0)->Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cRailManNode);
#ifdef SKIP_ASM
cRailManNode::~cRailManNode()
{
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].Unknown0 != -1) {
            tRailResource* rail = func_002609B0(&gCourseData.Resolver.RefMan, RailInfo[i].Unknown0);
            unsigned int flags = rail->Flags;
            rail->Flags = (flags & 0xFFFF0000) | (flags >> 16);
        }
    }
    ActiveNode = 0;
}
#endif

INCLUDE_ASM("object/railmannode", addRail__12cRailManNodeii);
#ifdef SKIP_ASM
// Sets whether a rail is on, listing it first if the manager doesn't track it yet. SSX 3 name.
void cRailManNode::addRail(int id, int enable)
{
    if (ActiveNode == 0) {
        new ("RailMan", 0x40000000) cRailManNode(3);
    }
    int slot = -1;
    for (int i = 0; i < 128; i++) {
        if (slot == -1) {
            if (ActiveNode->RailInfo[i].Unknown0 == -1) {
                slot = i;
            }
        }
        if (ActiveNode->RailInfo[i].Unknown0 == id) {
            ActiveNode->RailInfo[i].Unknown2 = enable;
            ActiveNode->applyRailState(i);
            return;
        }
    }
    if (slot != -1) {
        ActiveNode->RailInfo[slot].Unknown0 = id;
        ActiveNode->RailInfo[slot].Unknown2 = enable;
        ActiveNode->applyRailState(slot);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cRailManNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailManNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(RailInfo), sizeof(RailInfo));
}
#endif

INCLUDE_ASM("object/railmannode", _GLOBAL_$I$__11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC11tScriptPoseP15tMakeRollerData);

INCLUDE_RODATA("object/railmannode", _vt$12cRailManNode);

INCLUDE_RODATA("object/railmannode", _vt$10cMovieNode);

INCLUDE_RODATA("object/railmannode", _vt$19cCollideEmitterNode);

INCLUDE_RODATA("object/railmannode", _vt$11cCameraNode);

INCLUDE_RODATA("object/railmannode", _vt$13cParticleNode);

INCLUDE_RODATA("object/railmannode", _vt$12cEmitterNode);

INCLUDE_RODATA("object/railmannode", _vt$17cTrickTriggerNode);

INCLUDE_RODATA("object/railmannode", _vt$13cMeshAnimNode);

INCLUDE_RODATA("object/railmannode", _vt$13cCrowdBoxNode);

INCLUDE_RODATA("object/railmannode", _vt$13cDebounceNode);

INCLUDE_RODATA("object/railmannode", _vt$12cCrackedNode);

INCLUDE_RODATA("object/railmannode", _vt$9cFlagNode);

INCLUDE_RODATA("object/railmannode", _vt$10cFenceNode);

INCLUDE_RODATA("object/railmannode", _vt$20cUVScrollTexFlipNode);

INCLUDE_RODATA("object/railmannode", _vt$12cTexFlipNode);

INCLUDE_RODATA("object/railmannode", _vt$8cTexFlip);

INCLUDE_RODATA("object/railmannode", _vt$13cUVScrollNode);

INCLUDE_RODATA("object/railmannode", _vt$11cZBoostNode);

INCLUDE_RODATA("object/railmannode", _vt$17cTubeEndBoostNode);

INCLUDE_RODATA("object/railmannode", _vt$16cRandomBoostNode);

INCLUDE_RODATA("object/railmannode", _vt$13cLapBoostNode);

INCLUDE_RODATA("object/railmannode", _vt$10cBoostNode);

INCLUDE_RODATA("object/railmannode", _vt$9cRailNode);

INCLUDE_RODATA("object/railmannode", _vt$10cTimerNode);

INCLUDE_RODATA("object/railmannode", _vt$11cRollerNode);

INCLUDE_ASM("object/railmannode", __tf12cRailManNode);

INCLUDE_RODATA("object/railmannode", D_0036DC20);

INCLUDE_ASM("object/railmannode", __tf10cMovieNode);

INCLUDE_RODATA("object/railmannode", D_0036DC38);

INCLUDE_ASM("object/railmannode", __tf19cCollideEmitterNode);

INCLUDE_ASM("object/railmannode", readFromReplayFrame__11cCameraNodeP14cBxReplayFrame);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cCameraNodeP14cBxReplayFrame);

INCLUDE_ASM("object/railmannode", getFocalLength__C11cCameraNodeRf);

INCLUDE_ASM("object/railmannode", getAngles__C11cCameraNodeR8t3Vector);

INCLUDE_ASM("object/railmannode", getPosition__C11cCameraNodeR8t4Vector);

INCLUDE_ASM("object/railmannode", render__11cCameraNode);

INCLUDE_ASM("object/railmannode", func_001493C8__11cCameraNode);

INCLUDE_ASM("object/railmannode", func_001493D0__11cCameraNode);

INCLUDE_ASM("object/railmannode", func_001493D8__11cCameraNode);

INCLUDE_ASM("object/railmannode", func_001493E0__11cCameraNode);

INCLUDE_RODATA("object/railmannode", D_0036DC58);

INCLUDE_ASM("object/railmannode", __tf11cCameraNode);

INCLUDE_ASM("object/railmannode", _$_16cCameraNodeState);

INCLUDE_RODATA("object/railmannode", D_0036DC78);

INCLUDE_ASM("object/railmannode", __tf13cParticleNode);

INCLUDE_ASM("object/railmannode", __tf12cEmitterNode);

INCLUDE_RODATA("object/railmannode", D_0036DCA8);

INCLUDE_ASM("object/railmannode", __tf17cTrickTriggerNode);

INCLUDE_RODATA("object/railmannode", D_0036DCC8);

INCLUDE_ASM("object/railmannode", __tf13cMeshAnimNode);

INCLUDE_ASM("object/railmannode", _$_13cCrowdBoxNode);

INCLUDE_RODATA("object/railmannode", D_0036DCE8);

INCLUDE_ASM("object/railmannode", __tf13cCrowdBoxNode);

INCLUDE_ASM("object/railmannode", _$_13cDebounceNode);

INCLUDE_RODATA("object/railmannode", D_0036DD08);

INCLUDE_ASM("object/railmannode", __tf13cDebounceNode);

INCLUDE_ASM("object/railmannode", _$_12cCrackedNode);

INCLUDE_ASM("object/railmannode", __tf12cCrackedNode);

INCLUDE_RODATA("object/railmannode", D_0036DD38);

INCLUDE_ASM("object/railmannode", __tf9cFlagNode);

INCLUDE_RODATA("object/railmannode", D_0036DD58);

INCLUDE_ASM("object/railmannode", __tf10cFenceNode);

INCLUDE_ASM("object/railmannode", _$_20cUVScrollTexFlipNode);

INCLUDE_RODATA("object/railmannode", D_0036DD78);

INCLUDE_ASM("object/railmannode", __tf20cUVScrollTexFlipNode);

INCLUDE_ASM("object/railmannode", _$_12cTexFlipNode);

INCLUDE_RODATA("object/railmannode", D_0036DDA0);

INCLUDE_ASM("object/railmannode", __tf12cTexFlipNode);

INCLUDE_ASM("object/railmannode", _$_8cTexFlip);

INCLUDE_RODATA("object/railmannode", D_0036DDC0);

INCLUDE_ASM("object/railmannode", __tf8cTexFlip);

INCLUDE_ASM("object/railmannode", clearUVScrollDrawn__13cUVScrollNode);

INCLUDE_ASM("object/railmannode", clearUVScrollModels__13cUVScrollNode);

INCLUDE_ASM("object/railmannode", __tf13cUVScrollNode);

#ifdef SKIP_ASM

// The object func_00149EF8 reads; its class is unknown.
struct tObjectUnknown149EF8 {
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ int Unknown4;
};

t4Vector& func_001108D0(t4Vector& a, const t4Vector& b); // operator+= out of line, as is addTo
// Descriptive name: adds a vector to another one.
t4Vector& addTo(t4Vector& a, const t4Vector& b);
#endif

INCLUDE_RODATA("object/railmannode", D_0036DDF0);

INCLUDE_ASM("object/railmannode", __tf11cZBoostNode);

INCLUDE_ASM("object/railmannode", func_00149B60__17cTubeEndBoostNodeii);

INCLUDE_ASM("object/railmannode", _$_17cTubeEndBoostNode);

INCLUDE_RODATA("object/railmannode", D_0036DE10);

INCLUDE_ASM("object/railmannode", __tf17cTubeEndBoostNode);

INCLUDE_ASM("object/railmannode", _$_16cRandomBoostNode);

INCLUDE_RODATA("object/railmannode", D_0036DE38);

INCLUDE_ASM("object/railmannode", __tf16cRandomBoostNode);

INCLUDE_RODATA("object/railmannode", D_0036DE60);

INCLUDE_ASM("object/railmannode", __tf13cLapBoostNode);

INCLUDE_ASM("object/railmannode", boostEnd__10cBoostNode);

INCLUDE_ASM("object/railmannode", boostStart__10cBoostNode);

INCLUDE_RODATA("object/railmannode", D_0036DE80);

INCLUDE_ASM("object/railmannode", __tf10cBoostNode);

INCLUDE_RODATA("object/railmannode", D_0036DEA0);

INCLUDE_ASM("object/railmannode", __tf9cRailNode);

INCLUDE_ASM("object/railmannode", _$_10cTimerNode);

INCLUDE_RODATA("object/railmannode", D_0036DEC0);

INCLUDE_ASM("object/railmannode", __tf10cTimerNode);

INCLUDE_ASM("object/railmannode", func_0013B7C0__11cRollerNode);

INCLUDE_ASM("object/railmannode", func_0013B7C8__11cRollerNode);

INCLUDE_ASM("object/railmannode", func_0013B7D0__11cRollerNode);

INCLUDE_ASM("object/railmannode", func_00149E30__11cRollerNode);

INCLUDE_ASM("object/railmannode", func_00149E38__11cRollerNode);

INCLUDE_ASM("object/railmannode", func_00149E40__11cRollerNode);

INCLUDE_ASM("object/railmannode", loseFocus__11cRollerNode);

INCLUDE_RODATA("object/railmannode", D_0036DEE0);

INCLUDE_ASM("object/railmannode", __tf11cRollerNode);

INCLUDE_ASM("object/railmannode", func_00149EE8__FPvP6t4vect);
#ifdef SKIP_ASM
void func_00149EE8(void* box, t4vect* bounds)
{
    static_cast<cBroadPhaseBox*>(box)->setBounds(bounds, bounds + 1);
}
#endif

INCLUDE_ASM("object/railmannode", func_00149EF0__FR8t4MatrixRC8t4Vector);
#ifdef SKIP_ASM
void func_00149EF0(t4Matrix& matrix, const t4Vector& offset)
{
    func_001108D0(static_cast<t4Vector&>(matrix.Rows[3]), offset);
}
#endif

INCLUDE_ASM("object/railmannode", func_00149EF8__FPC20tObjectUnknown149EF8i);
#ifdef SKIP_ASM
bool func_00149EF8(const tObjectUnknown149EF8* object, int value)
{
    return object->Unknown4 == value;
}
#endif

INCLUDE_ASM("object/railmannode", func_00149F08__FRC5tquatT0);
#ifdef SKIP_ASM
tquat func_00149F08(const tquat& a, const tquat& b)
{
    tquat q(a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z, a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y,
            a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z, a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X);
    return q;
}
#endif

INCLUDE_ASM("object/railmannode", func_00149FD8__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector func_00149FD8(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("object/railmannode", func_0014A008__FRC8t3Vectorf);
#ifdef SKIP_ASM
t3Vector func_0014A008(const t3Vector& a, float scale)
{
    return t3Vector(a.Vector.X * scale, a.Vector.Y * scale, a.Vector.Z * scale);
}
#endif

INCLUDE_ASM("object/railmannode", func_0014A038__FR8t4VectorRC8t4Vector);
#ifdef SKIP_ASM
void func_0014A038(t4Vector& a, const t4Vector& b)
{
    addTo(a, b);
}
#endif

INCLUDE_ASM("object/railmannode", __builtin_vec_delete);
#ifdef SKIP_ASM
void operator delete[](void* block)
{
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0014A080__FPv);
#ifdef SKIP_ASM
// The same code as operator delete[] again.
void func_0014A080(void* block)
{
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("object/railmannode", D_0036DF00);

INCLUDE_ASM("object/railmannode", __tf10cRigidBody);

INCLUDE_RODATA("object/railmannode", D_0036E000);

INCLUDE_RODATA("object/railmannode", D_0036E018);

INCLUDE_ASM("object/railmannode", __tf16cRollerNodeState);

INCLUDE_ASM("object/railmannode", __tf15cTimerNodeState);

INCLUDE_ASM("object/railmannode", __tf14cRailNodeState);

INCLUDE_ASM("object/railmannode", __tf15cBoostNodeState);

INCLUDE_ASM("object/railmannode", __tf18cLapBoostNodeState);

INCLUDE_ASM("object/railmannode", __tf21cRandomBoostNodeState);

INCLUDE_ASM("object/railmannode", __tf22cTubeEndBoostNodeState);

INCLUDE_ASM("object/railmannode", __tf16cZBoostNodeState);

INCLUDE_ASM("object/railmannode", __tf18cUVScrollNodeState);

INCLUDE_ASM("object/railmannode", __tf17cTexFlipNodeState);

INCLUDE_ASM("object/railmannode", __tf25cUVScrollTexFlipNodeState);

INCLUDE_ASM("object/railmannode", __tf15cFenceNodeState);

INCLUDE_ASM("object/railmannode", __tf14cFlagNodeState);

INCLUDE_ASM("object/railmannode", __tf17cCrackedNodeState);

INCLUDE_ASM("object/railmannode", __tf18cCrowdBoxNodeState);

INCLUDE_ASM("object/railmannode", __tf18cMeshAnimNodeState);

INCLUDE_ASM("object/railmannode", __tf22cTrickTriggerNodeState);

INCLUDE_ASM("object/railmannode", __tf16cCameraNodeState);

INCLUDE_ASM("object/railmannode", __tf24cCollideEmitterNodeState);

INCLUDE_ASM("object/railmannode", func_0014A9F8__FR8t4VectorRC8t4Vector);
#ifdef SKIP_ASM
// vector.h's operator+= as a function of its own.
t4Vector& func_0014A9F8(t4Vector& a, const t4Vector& b)
{
    a += b;
    return a;
}
#endif

INCLUDE_ASM("object/railmannode", __tf15cRigidBodyState);

INCLUDE_ASM("object/railmannode", func_0014AA60);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "object/railmannode.h"

int D_0031D338[6] = { 0 };
float bendtable[8] = { 0.0f, 0.38267f, 0.7071f, 0.92387f, 0.92387f, 0.7071f, 0.38267f, 0.0f };
int D_0031D370 = 0;
int kCrowdAnimMaterials[4][16] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 0, 1, 2, 3, 2, 1, 0, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 6, 5, 4, 3, 2, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 5, 4, 3, 2, 1 },
};
unsigned int kCrowdPauseChance[8] = { 256, 0, 50, 100, 200, 100, 50, 0 };
int D_0031D498[6] = { 0 };
cRailManNode* cRailManNode::ActiveNode = 0;
tMaterialRecord gCrowdMaterials[16] = { { 0 } };

tUVScrollModelUse gUVScrollModelUses[128] = { { 0 } };
