#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "bx/appman.h"
#include "object/objunknown346488.h"
#include "ai/aimanager.h"
#include "object/railmannode.h"
#include "ai/boardercache.h"
#include "ai/boarderhandler.h"
#include "object/scriptnode.h"
#include "sound/bxaudio.h"
#include "string.h"
#include "stdio.h"
#include "filesys_internal.h"
#include "ai/aiworld.h"
#include "realmem.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "ai/ai.h"
#include "ai/airefman.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/lightman.h"
#include "render/graphicsman.h"
#include "object/animobject.h"
#include "intersect/intersect.h"
#include "intersect/worldsphtree.h"
#include "main/loadmodules.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#include "bx/core/hashname.h"
#include "main/gamerender.h"

// Descriptive name: How many collision emitters each rider has.
extern int gNumCollideEmitters[];
#endif

extern float bendtable[8]; // half a sine wave, the bend of a fence's grid: one value per column

INCLUDE_ASM("object/railmannode", __11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC14tIntersectInfoP15tMakeRollerData);
#ifdef SKIP_ASM
// Turns an instance into a loose roller: takes a copy of its collision tree, sets up the rigid body about the tree's
// centre of mass, and sends it off with the velocity asked for or, without one, with the rider's hit.
cRollerNode::cRollerNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* collide,
                         const tIntersectInfo* end, tMakeRollerData* data)
    : cControllerNode(bucket, ATYPE_ROLLER, inst)
{
    int hasVelocity = 0;
    Life = 0.0f;
    IsIdle = 0;
    if (data->VelocityX == 0.0f && data->VelocityY == 0.0f && data->VelocityZ == 0.0f) {
        SphTree = *end->SphTree;
    } else {
        hasVelocity = 1;
        SphTree = *gCourseData.getSphereTreeInfo(inst)->Trees;
    }
    Mass = data->Mass;
    Elast = data->Elast;
    setM(Mass);
    COMOffset = t4Vector(SphTree.GetCenterOfMass(), 0.0f);
    InvBodyMOI = SphTree.GetInvMomentOfInertia();
    InvBodyMOI *= 0.075f;
    tPose pose(Instance->m_fmTransform);
    translate(pose.P, pose.Q.xform(COMOffset));
    setPose(pose);
    updateMOI();
    updateImplicit();
    ContactElastic = 0.0f;
    ViscousDrag = 0.0f;
    ContactFriction = 0.5f;
    StopContactSpeed = kph2cps(10.0f);
    BoxMin = SphTree.transCenter
                 - t4Vector(SphTree.GetRadius(), SphTree.GetRadius(), SphTree.GetRadius(), 0.0f);
    BoxMax = SphTree.transCenter
                 + t4Vector(SphTree.GetRadius(), SphTree.GetRadius(), SphTree.GetRadius(), 0.0f);
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_CAN_BE_HIT) | INST_HIT_BY_NODE;
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
    Instance->m_iFlags |= INST_VISIBLE;
    if (hasVelocity) {
        t4Vector velocity(data->VelocityX, data->VelocityY, data->VelocityZ, 0.0f);
        launch(velocity);
    } else {
        Collision(collide, end);
    }
    OverlapBox.setOwner(this);
    OverlapBox.setBox(reinterpret_cast<t4vect*>(&BoxMin));
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", launch__11cRollerNodeR8t4Vector);
#ifdef SKIP_ASM
// Sends it off with a velocity, spinning against it.
void cRollerNode::launch(t4Vector& velocity)
{
    HitFrequency = 0.0f;
    StateUnknown30 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    setV(velocity);
    velocity = velocity * -1.0f;
    velocity = !velocity;
    setW(velocity * 10.0f);
    KineticEnergy = getKineticEnergy();
}
#endif

INCLUDE_ASM("object/railmannode", Collision__11cRollerNodePC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
// Knocks it away: half the hit's velocity and an upward kick that is larger for light rollers, spinning about the
// reflected direction.
void cRollerNode::Collision(const tCollideInfo* info, const tIntersectInfo* intersect)
{
    HitFrequency = 0.0f;
    StateUnknown30 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    float addZ = 5000.0f / Mass + 100.0f;
    if (addZ > 600.0f) {
        addZ = 600.0f;
    }
    setV(info->Vel * info->Direct / 2.0f + t4Vector(0.0f, 0.0f, addZ, 0.0f));
    setW(info->Reflect * 10.0f);
    KineticEnergy = getKineticEnergy();
}
#endif

INCLUDE_ASM("object/railmannode", __11cRollerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRollerNode::cRollerNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRollerNodeState*>(this)), sizeof(cRollerNodeState));
    cRigidBody::readFromReplayFrame(frame);
    SphTree = *gCourseData.getSphereTreeInfo(Instance)->Trees;
    SphTree.TransformAbs(getBodyPose().toMatrix());
    BoxMin = SphTree.transCenter
                 - t4Vector(SphTree.GetRadius(), SphTree.GetRadius(), SphTree.GetRadius(), 0.0f);
    BoxMax = SphTree.transCenter
                 + t4Vector(SphTree.GetRadius(), SphTree.GetRadius(), SphTree.GetRadius(), 0.0f);
    OverlapBox.setOwner(this);
    OverlapBox.setBox(reinterpret_cast<t4vect*>(&BoxMin));
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cRollerNode);
#ifdef SKIP_ASM
cRollerNode::~cRollerNode()
{
    cAppMan::TheAppMan->Game->OverlapMan->removeBox(&OverlapBox);
    Instance->m_iFlags &= INST_START_FLAGS | INST_GROUP_ACTIVE;
    Instance->m_iFlags = Instance->m_iFlags | (Instance->m_iFlags >> INST_START_SHIFT) | INST_DRAWN_BY_COURSE;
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
// The pose of the instance: the body's, moved back by the offset of its centre.
tPose cRollerNode::getBodyPose()
{
    tPose pose = Pose;
    translate(pose.P, -Pose.Q.xform(COMOffset));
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
    goIdle();
}
#endif

INCLUDE_ASM("object/railmannode", update__11cRollerNode);
#ifdef SKIP_ASM
// It tumbles under gravity and drag until its smoothed energy runs low or it has rolled for ten seconds; then it stops and
// expires. The drag grows with the time and with the hits.
void cRollerNode::update()
{
    if (isIdle()) {
        return;
    }
    KineticEnergy = KineticEnergy * 0.95f + getKineticEnergy() * 0.05f / getM();
    Life += 1.0f / 60.0f;
    if (KineticEnergy < 10000.0f || Life >= 10.0f) {
        Life = 0.0f;
        setP(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        setL(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        expire(true);
        return;
    }
    HitFrequency *= 5.0f / 6.0f;
    float hits = bracket(0.0f, HitFrequency * 10.0f, 2.0f);
    float drag = Life * 2.0f * hits + hits;
    t4Vector force = t4Vector(0.0f, 0.0f, -980.0f / getInvM(), 0.0f) - drag * Momentum;
    t4Vector torque = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - drag * AngMomentum;
    stepMotion(1.0f / 60.0f, force, torque);
    updateMOI();
    updateImplicit();
    SphTree.TransformAbs(getBodyPose().toMatrix());
    BoxMin = SphTree.transCenter
                 - t4Vector(SphTree.GetRadius(), SphTree.GetRadius(), SphTree.GetRadius(), 0.0f);
    BoxMax = SphTree.transCenter
                 + t4Vector(SphTree.GetRadius(), SphTree.GetRadius(), SphTree.GetRadius(), 0.0f);
    cAppMan::TheAppMan->Game->OverlapMan->updateBox(&OverlapBox);
    collide();
}
#endif

INCLUDE_ASM("object/railmannode", translateMe__11cRollerNodeRC8t4Vector);
#ifdef SKIP_ASM
void cRollerNode::translateMe(const t4Vector& offset)
{
    move(offset);
    SphTree.addOffset(offset);
    BoxMin += offset;
    BoxMax += offset;
    cAppMan::TheAppMan->Game->OverlapMan->updateBox(&OverlapBox);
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
// Pushes the node out of the terrain and then out of the instances it overlaps, damps it and bounces it off them.
void cRollerNode::collide()
{
    tIntersectInfo hit;
    cWorldSphTree shape(&SphTree, true);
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
            // After five seconds the next hit on the ground ends it.
            if (Life > 5.0f) {
                Life = 10.0f;
            }
        }
    }
    // The same for the instances, except that a slow node bounces off them too and that Life stays.
    {
        tIntersectInfo hit;
        cWorldSphTree shape(&SphTree, true);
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
    tIntersectInfo hit;
    cWorldSphTree shape(&SphTree, true);
    if (node->intersectInstance(&shape, &hit) > 0.0f) {
        if (node->isIdle()) {
            tCollideInfo collide;
            collide.Pos = hit.Ipos;
            collide.Direct = hit.Inorm;
            collide.Reflect = hit.Inorm;
            collide.Vel = ~Vel;
            node->bump(&collide, &hit);
        }
        rigidImpact(0.9f, 0.0f, hit.Ipos, hit.Inorm);
    }
}
#endif

INCLUDE_ASM("object/railmannode", startRolling__11cRollerNodeP8cBoarder);
#ifdef SKIP_ASM
// Starts it rolling: takes its energy, runs the instance's script (or sets the body going without one) and has
// the hit heard if a rider did it.
void cRollerNode::startRolling(cBoarder* rider)
{
    if (isIdle()) {
        Life = 0.0f;
        HitFrequency = 0.0f;
        KineticEnergy = Vel * Momentum + AngVel * AngMomentum;
        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnCollide);
        if (script != -1) {
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, script, Instance, 0, 0, 0);
        } else {
            wakeUp();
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
    if (SphTree.IsTreeCollision(other->SphTree, away, point)) {
        t4Vector normal = !away;
        t4Vector velocity = pointVelocity(point);
        t4Vector otherVelocity = other->pointVelocity(point);
        float normalSpeed = (velocity - otherVelocity) * normal;
        if (normalSpeed < 0.0f) {
            t4Vector arm = point - Pose.P;
            t4Vector otherArm = point - other->Pose.P;
            float elastic = (ContactElastic + other->ContactElastic) * 0.5f;
            float turn = normal * ((getInvMOI() * (arm % normal)) % arm);
            float otherTurn = normal * ((other->getInvMOI() * (otherArm % normal)) % otherArm);
            t4Vector force = -(elastic + 1.0f) * normalSpeed / (getInvM() + other->getInvM() + turn + otherTurn) * normal;
            applyImpulse(arm, force);
            other->applyImpulse(otherArm, -1.0f * force);
            other->startRolling(0);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::render()
{
    if (Instance->m_iFlags & INST_DRAWN_BY_NODE) {
        if (cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(BoxMin, BoxMax) == GM_CLIPCODE_OUTSIDE) {
            return;
        }
        tLightMats lights;
        t4Matrix matrix = getBodyPose().toMatrix();
        t4Vector ambient;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector position = getMatrixPosition(matrix);
        getLightsAt(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        setLightMats(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
                      &colours[2]);
        turnLightMats(&lights, &matrix);
        renderInstance(&gCourseData, Instance, &matrix, &lights);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cRollerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRollerNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cRollerNodeState* state = this;
    state->StateSize = sizeof(cRollerNodeState);
    state->StateMarker = kStateMarker_RollerNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRollerNodeState));
    cRigidBody::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceData);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data)
    : cControllerNode(bucket, ATYPE_DEBOUNCE, inst)
{
    Life = EA::Math::floatToInt(data->Time * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(&Life), sizeof(Life));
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
void cDebounceNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&Life), sizeof(Life));
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP15tInstanceRecordP14tMakeTimerData);
#ifdef SKIP_ASM
cTimerNode::cTimerNode(const int bucket, tInstanceRecord* inst, tMakeTimerData* data)
    : cControllerNode(bucket, ATYPE_TIMER, inst)
{
    Life = EA::Math::floatToInt(data->Life * 60.0f);
    Time = EA::Math::floatToInt(data->Time * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTimerNode::cTimerNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cTimerNodeState*>(this)), sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", update__10cTimerNode);
#ifdef SKIP_ASM
// Runs the instance's script when the time is up, and expires. A node with a life below zero can't expire: it runs the script
// each tick from then on, until a signal sets the time again.
void cTimerNode::update()
{
    Time--;
    if (Time <= 0) {
        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnTrigger);
        if (script != -1) {
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, script, Instance, 0, 0, 0);
        }
        expire(false);
    }
    if (Life > 0) {
        if (--Life == 0) {
            expire(true);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__10cTimerNode);
#ifdef SKIP_ASM
void cTimerNode::loseFocus()
{
    if (Life >= 0) {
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
    if (Life >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__10cTimerNodeif);
#ifdef SKIP_ASM
void cTimerNode::signal(int signal, float arg)
{
    if (signal == kTimerSignal_SetTime) {
        Time = EA::Math::floatToInt(arg * 60.0f);
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cTimerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTimerNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cTimerNodeState* state = this;
    state->StateSize = sizeof(cTimerNodeState);
    state->StateMarker = kStateMarker_TimerNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP15tInstanceRecordP13tMakeRailData);
#ifdef SKIP_ASM
cRailNode::cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data) : cControllerNode(bucket, ATYPE_RAIL, inst)
{
    StateRail = data->Rail;
    StateTime = EA::Math::floatToInt(data->Time * 60.0f);
    unsigned int flags = Instance->m_iFlags;
    flags &= ~INST_DRAWN_BY_COURSE;
    flags |= INST_DRAWN_BY_NODE;
    flags &= ~INST_CAN_BE_HIT;
    flags |= INST_HIT_BY_NODE;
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
cRailNode::cRailNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailNodeState*>(this)), sizeof(cRailNodeState));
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
    Instance->m_iFlags &= INST_START_FLAGS | INST_GROUP_ACTIVE;
    Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
    Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
    if (StateRail != -1) {
        tSplineRecord* rail = getRail(&gCourseData.Resolver.RefMan, StateRail);
        unsigned int flags = rail->m_iFlags;
        rail->m_iFlags = (flags & RAIL_START_FLAGS) | (flags >> RAIL_START_SHIFT);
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
    if (signal == kRailSignal_Off) {
        disableRail();
    } else if (signal == kRailSignal_On) {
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
        getRail(&gCourseData.Resolver.RefMan, StateRail)->m_iFlags |= RAIL_ON;
    }
}
#endif

INCLUDE_ASM("object/railmannode", disableRail__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::disableRail()
{
    if (StateRail != -1) {
        getRail(&gCourseData.Resolver.RefMan, StateRail)->m_iFlags &= ~RAIL_ON;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cRailNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cRailNodeState* state = this;
    state->StateSize = sizeof(cRailNodeState);
    state->StateMarker = kStateMarker_RailNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRailNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiiP15tInstanceRecordP14tMakeBoostData);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data)
    : cControllerNode(bucket, type, inst)
{
    Type = data->Type;
    BoostTime = EA::Math::floatToInt(data->BoostTime * 60.0f);
    Time = Type == kBoost_Timed ? BoostTime : 0;
    Boost = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    OverlapBox.setOwner(this);
    MaxSpeed = data->MaxSpeed * 100.0f;
    Drag = data->Drag;
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cBoostNodeState*>(this)), sizeof(cBoostNodeState));
    OverlapBox.setOwner(this);
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cBoostNode);
#ifdef SKIP_ASM
cBoostNode::~cBoostNode()
{
    cAppMan::TheAppMan->Game->OverlapMan->removeBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", update__10cBoostNode);
#ifdef SKIP_ASM
// Boosts the riders who touch it. Unless it stays, it expires when its time has run out and no rider is touching it. One
// without a time of its own rests for BoostTime when it gets kBoostSignal_Restart.
void cBoostNode::update()
{
    bool alive;
    switch (Type) {
    case kBoost_Stays:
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
    if (Type == kBoost_Timed || Time <= 0) {
        cBroadPhasePair* pair = OverlapBox.Pairs;
        while (pair) {
            int other = pair->getOtherIndex(&OverlapBox);
            cBxSortObjNode* owner = pair->Boxes[other]->Owner;
            if (owner->ObjNodeType == ATYPE_BOARDER) {
                cBoarder* rider = static_cast<cBoarderHandler*>(owner);
                tIntersectInfo hit;
                cWorldBoarder shape(&rider->SphereTree, true);
                if (intersectInstance(&shape, &hit) > 0.0f) {
                    alive = true;
                    applyBoost(rider);
                }
            }
            pair = pair->getNext(&OverlapBox);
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
void cBoostNode::signal(int signal, float arg)
{
    if (signal == kBoostSignal_Restart) {
        Time = BoostTime;
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoostNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cBoostNodeState* state = this;
    state->StateSize = sizeof(cBoostNodeState);
    state->StateMarker = kStateMarker_BoostNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP15tInstanceRecordP17tMakeLapBoostData);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, tInstanceRecord* inst, tMakeLapBoostData* data)
    : cControllerNode(bucket, ATYPE_LAPBOOST, inst)
{
    Boost = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    StateMaxSpeed = data->MaxSpeed * 100.0f;
    StateDrag = data->Drag;
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        LapsLeft[i] = cAppMan::TheAppMan->Game->getRider(i)->LapsLeft;
        IsBoosted[i] = 0;
    }
    OverlapBox.setOwner(this);
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cLapBoostNodeState*>(this)), sizeof(cLapBoostNodeState));
    OverlapBox.setOwner(this);
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cLapBoostNode);
#ifdef SKIP_ASM
cLapBoostNode::~cLapBoostNode()
{
    cAppMan::TheAppMan->Game->OverlapMan->removeBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cLapBoostNode);
#ifdef SKIP_ASM
// Carries the riders that touch it over the lap line: moves each one a little towards its middle once, slows them down on
// the ground plane and pushes them along. Also notes where they came in, for the boost at the end of the tube.
void cLapBoostNode::update()
{
    int touched[6]; // by the riders' indices
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        touched[i] = 0;
    }
    for (cBroadPhasePair* pair = OverlapBox.Pairs; pair; pair = pair->getNext(&OverlapBox)) {
        int other = pair->getOtherIndex(&OverlapBox);
        cBxSortObjNode* owner = pair->Boxes[other]->Owner;
        if (owner->ObjNodeType != ATYPE_BOARDER) {
            continue;
        }
        cBoarder* rider = static_cast<cBoarderHandler*>(owner);
        touched[rider->AIIndex] = 1;
        if (LapsLeft[rider->AIIndex] >= rider->LapsLeft) {
            LapsLeft[rider->AIIndex]--;
        }
        if (LapsLeft[rider->AIIndex] < 0) {
            continue;
        }
        // Which end of the tube is it? More than 10 m above the floor the side of the middle counts.
        if (IsBoosted[rider->AIIndex] == 0) {
            tInstanceRecord* inst = Instance;
            int end = kTubeEnd_Low;
            if (rider->Position.Vector.Z - inst->m_fvMin.Vector.Z > 1000.0f) {
                end = kTubeEnd_HighInFront;
                t4Vector min(inst->m_fvMin.Vector.X, inst->m_fvMin.Vector.Y, 0.0f, 1.0f);
                t4Vector max(inst->m_fvMax.Vector.X, inst->m_fvMax.Vector.Y, 0.0f, 1.0f);
                t4Vector center = min + (max - min) * 0.5f;
                t4Vector position(rider->Position.Vector.X, rider->Position.Vector.Y, 0.0f, 1.0f);
                t4Vector axis = inst->m_fmTransform * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
                axis.Vector.Z = 0.0f;
                if ((position - center) * axis < 0.0f) {
                    end = kTubeEnd_HighBehind;
                }
            }
            gTubeEnds[rider->AIIndex] = end;
        }
        if (rider->MotionState == MS_WipeoutRecover) {
            static_cast<t4Vector&>(rider->Velocity) *= 0.95f;
            continue;
        }
        if (rider->MotionState == MS_Wipeout) {
            rider->Velocity.Vector.X *= 0.95f;
            rider->Velocity.Vector.Y *= 0.95f;
            // The rider's body while they are wiping out.
            rider->Handler->cWipeOutMotion::Body.setV(static_cast<t4Vector&>(rider->Velocity));
        }
        // Within 10 m of the middle the rider is lifted off the ground, 10 cm up and 20 cm inwards, and then pushed.
        t4Vector offset((Instance->m_fvMax + Instance->m_fvMin) * 0.5f, 1.0f);
        offset -= static_cast<t4Vector&>(rider->Position);
        offset.Vector.Z = 0.0f;
        if (~offset <= 1000.0f || IsBoosted[rider->AIIndex]) {
            if (IsBoosted[rider->AIIndex] == 0) {
                offset = !offset;
                offset *= 20.0f;
                offset.Vector.Z = 10.0f;
                static_cast<t4Vector&>(rider->Position) += offset;
            }
            IsBoosted[rider->AIIndex] = 1;
            rider->Velocity[0] *= 0.92f;
            rider->Velocity[1] *= 0.92f;
            t4Vector& velocity = static_cast<t4Vector&>(rider->Velocity);
            float speed = StateMaxSpeed - velocity * Boost;
            if (speed > 0.0f) {
                t4Vector push = Boost * (speed * StateDrag * (1.0f / 60.0f));
                velocity += push;
            }
        }
    }
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (touched[i] == 0) {
            IsBoosted[i] = 0;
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
void cLapBoostNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cLapBoostNodeState* state = this;
    state->StateSize = sizeof(cLapBoostNodeState);
    state->StateMarker = kStateMarker_LapBoostNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cLapBoostNodeState));
}
#endif

// Descriptive name: a direction that is still to be picked for a rider.
#define NOT_PICKED 1e10f

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP15tInstanceRecordP20tMakeRandomBoostData);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data)
    : cBoostNode(bucket, ATYPE_RANDOMBOOST, inst, data)
{
    OtherBoost = t4Vector(data->OtherBoostX, data->OtherBoostY, data->OtherBoostZ, 0.0f);
    MEM_fill(IsTouching, 0, sizeof(IsTouching));
    for (int i = 0; i < 6; i++) {
        Directions[i] = t4Vector(NOT_PICKED, NOT_PICKED, NOT_PICKED, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, cBxReplayFrame* frame) : cBoostNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRandomBoostNodeState*>(this)), sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", applyBoost__16cRandomBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider along a direction of its own: one picked at random between the node's two when it first gets here.
void cRandomBoostNode::applyBoost(cBoarder* rider)
{
    t4Vector& direction = Directions[rider->AIIndex];
    if (direction.Vector.X == NOT_PICKED) {
        t4Vector range = Boost - OtherBoost;
        direction = (Boost + OtherBoost) * 0.5f;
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
    IsTouching[rider->AIIndex] = 1;
}
#endif

INCLUDE_ASM("object/railmannode", boostStart__16cRandomBoostNode);
#ifdef SKIP_ASM
void cRandomBoostNode::boostStart()
{
    MEM_fill(IsTouching, 0, sizeof(IsTouching));
}
#endif

INCLUDE_ASM("object/railmannode", boostEnd__16cRandomBoostNode);
#ifdef SKIP_ASM
// A rider who has left it gets another direction the next time.
void cRandomBoostNode::boostEnd()
{
    if (Time <= 0) {
        for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
            if (IsTouching[i] == 0) {
                Directions[i].x() = NOT_PICKED;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__16cRandomBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandomBoostNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBoostNode::writeToReplayFrame(frame);
    cRandomBoostNodeState* state = this;
    state->StateSize = sizeof(cRandomBoostNodeState);
    state->StateMarker = kStateMarker_RandomBoostNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __17cTubeEndBoostNodeiP15tInstanceRecordP21tMakeTubeEndBoostData);
#ifdef SKIP_ASM
cTubeEndBoostNode::cTubeEndBoostNode(const int bucket, tInstanceRecord* inst, tMakeTubeEndBoostData* data)
    : cBoostNode(bucket, ATYPE_TUBEENDBOOST, inst, data)
{
    EndBoosts[0] = t4Vector(data->EndBoosts[0][0], data->EndBoosts[0][1], data->EndBoosts[0][2], 0.0f);
    EndBoosts[1] = t4Vector(data->EndBoosts[1][0], data->EndBoosts[1][1], data->EndBoosts[1][2], 0.0f);
    EndBoosts[2] = t4Vector(data->EndBoosts[2][0], data->EndBoosts[2][1], data->EndBoosts[2][2], 0.0f);
    EndSpeeds[0] = data->EndSpeeds[0] * 100.0f;
    EndSpeeds[1] = data->EndSpeeds[1] * 100.0f;
    EndSpeeds[2] = data->EndSpeeds[2] * 100.0f;
    MEM_fill(IsTouching, 0, sizeof(IsTouching));
    for (int i = 0; i < 6; i++) {
        Directions[i] = t4Vector(NOT_PICKED, NOT_PICKED, NOT_PICKED, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __17cTubeEndBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTubeEndBoostNode::cTubeEndBoostNode(const int bucket, cBxReplayFrame* frame) : cBoostNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cTubeEndBoostNodeState*>(this)), sizeof(cTubeEndBoostNodeState));
    frame->read(reinterpret_cast<char*>(gTubeEnds), sizeof(gTubeEnds));
}
#endif

INCLUDE_ASM("object/railmannode", applyBoost__17cTubeEndBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider along the direction and up to the speed of the end the rider was given.
void cTubeEndBoostNode::applyBoost(cBoarder* rider)
{
    t4Vector& direction = Directions[rider->AIIndex];
    if (direction.Vector.X == NOT_PICKED) {
        direction = EndBoosts[gTubeEnds[rider->AIIndex]];
        direction = !direction;
    }
    t4Vector& velocity = static_cast<t4Vector&>(rider->Velocity);
    float speed = EndSpeeds[gTubeEnds[rider->AIIndex]] - velocity * direction;
    if (speed > 0.0f) {
        t4Vector push = direction * (speed * Drag * (1.0f / 60.0f));
        velocity += push;
    }
    IsTouching[rider->AIIndex] = 1;
}
#endif

INCLUDE_ASM("object/railmannode", boostStart__17cTubeEndBoostNode);
#ifdef SKIP_ASM
void cTubeEndBoostNode::boostStart()
{
    MEM_fill(IsTouching, 0, sizeof(IsTouching));
}
#endif

INCLUDE_ASM("object/railmannode", boostEnd__17cTubeEndBoostNode);
#ifdef SKIP_ASM
// A rider who has left it gets a direction by how they entered the tube the next time.
void cTubeEndBoostNode::boostEnd()
{
    if (Time <= 0) {
        for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
            if (IsTouching[i] == 0) {
                Directions[i].x() = NOT_PICKED;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__17cTubeEndBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTubeEndBoostNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBoostNode::writeToReplayFrame(frame);
    cTubeEndBoostNodeState* state = this;
    state->StateSize = sizeof(cTubeEndBoostNodeState);
    state->StateMarker = kStateMarker_TubeEndBoostNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cTubeEndBoostNodeState));
    frame->write(reinterpret_cast<char*>(gTubeEnds), sizeof(gTubeEnds));
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP15tInstanceRecordP15tMakeZBoostData);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data)
    : cControllerNode(bucket, ATYPE_ZBOOST, inst)
{
    Boost = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    StateMaxSpeed = data->MaxSpeed * 100.0f;
    StateDrag = data->Drag;
    Height = data->Height;
    Tolerance = data->Tolerance;
    MEM_fill(IsLifted, 0, sizeof(IsLifted));
    OverlapBox.setOwner(this);
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cZBoostNodeState*>(this)), sizeof(cZBoostNodeState));
    OverlapBox.setOwner(this);
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cZBoostNode);
#ifdef SKIP_ASM
cZBoostNode::~cZBoostNode()
{
    cAppMan::TheAppMan->Game->OverlapMan->removeBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", update__11cZBoostNode);
#ifdef SKIP_ASM
// Lifts the riders that touched it straight up until they are at its height; from Tolerance below on they are put there at
// once. Expires when nobody is being lifted.
void cZBoostNode::update()
{
    bool alive = false;
    cBroadPhasePair* pair = OverlapBox.Pairs;
    while (pair) {
        int other = pair->getOtherIndex(&OverlapBox);
        cBxSortObjNode* owner = pair->Boxes[other]->Owner;
        if (owner->ObjNodeType == ATYPE_BOARDER) {
            cBoarder* rider = static_cast<cBoarderHandler*>(owner);
            tIntersectInfo hit;
            cWorldBoarder shape(&rider->SphereTree, true);
            if (intersectInstance(&shape, &hit) > 0.0f) {
                IsLifted[rider->AIIndex] = 1;
            }
        }
        pair = pair->getNext(&OverlapBox);
    }
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (IsLifted[i]) {
            cBoarder* rider = cAppMan::TheAppMan->Game->AI->Boarders[i];
            float height = rider->Position.Vector.Z;
            if (height < Height) {
                if (Height - height < Tolerance) {
                    rider->Position.Vector.Z = Height;
                } else {
                    if (rider->MotionState == MS_Wipeout) {
                        rider->putAt(t4Vector(rider->Position), t4Vector(rider->Velocity), 0,
                                             rider->Heading, 0.0f);
                    }
                    t4Vector& velocity = rider->Velocity;
                    float speed = StateMaxSpeed - velocity * Boost;
                    if (speed > 0.0f) {
                        t4Vector push = Boost * (speed * StateDrag * (1.0f / 60.0f));
                        velocity += push;
                    }
                    rider->Velocity.Vector.X = 0.0f;
                    rider->Velocity.Vector.Y = 0.0f;
                }
                alive = true;
            } else {
                IsLifted[i] = 0;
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
void cZBoostNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cZBoostNodeState* state = this;
    state->StateSize = sizeof(cZBoostNodeState);
    state->StateMarker = kStateMarker_ZBoostNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cZBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData);
#ifdef SKIP_ASM
cUVScrollNode::cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data)
    : cControllerNode(bucket, type, inst)
{
    ScrollData = data;
    Life = EA::Math::floatToInt(data->Life * 60.0f);
    UV.Vector.X = 0;
    UV.Vector.Y = 0;
    NumContexts = 0;
    TimeOn = data->TimeOn;
    On = true;
    TimeOff = data->TimeOff;
    Time = 0;
    Type = data->Type;
    ScriptDelay = HIT_DELAY_TICKS;
    readScrollData();
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
    findModelSlot();
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollNode::cUVScrollNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cUVScrollNodeState*>(this)), sizeof(cUVScrollNodeState));
    ScrollData = reinterpret_cast<tMakeUVScrollData*>(readReplayNodeData(frame, frame));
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
            gUVScrollModelUses[ModelUseSlot].Drawn = kUVScrollDrawn;
            gUVScrollModelUses[ModelUseSlot].Count = 0;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", readScrollData__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::readScrollData()
{
    tMakeUVScrollData* data = ScrollData;
    UVScroll.Vector.X = data->ScrollU;
    UVScroll.Vector.Y = data->ScrollV;
    TimeOn = data->TimeOn;
    TimeOff = data->TimeOff;
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    NumContexts = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->MeshLodHi) {
            NumContexts += mesh->MeshLodHi->NumContexts;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", findModelSlot__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::findModelSlot()
{
    ModelUseSlot = -1;
    for (int i = 0; i < MAX_UV_SCROLL_MODELS; i++) {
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
// Scrolls the texture for TimeOn seconds and rests for TimeOff. Two of the types turn round each time, and one of
// those also speeds up and slows down.
void cUVScrollNode::update()
{
    if (ScriptDelay > 0) {
        ScriptDelay--;
    }
    if (Life > 0) {
        if (--Life == 0) {
            expire(true);
            return;
        }
    }
    if (TimeOn <= 0.0f && TimeOff <= 0.0f) {
        return;
    }
    Time += 1.0f / 60.0f;
    if (On) {
        if (TimeOn <= Time) {
            Time = 0.0f;
            if (TimeOff > 0.0f) {
                On = false;
            }
            if (Type == kUVScroll_Smooth || Type == kUVScroll_BackAndForth) {
                UVScroll = -UVScroll;
            }
        }
        if (On) {
            if (Type == kUVScroll_Smooth) {
                const t2Vector& scroll = UVScroll;
                if (UVScroll.Vector.X < 0.0f) {
                    if (Time < TimeOn * 0.5f) {
                        UV += scroll * Time * (1.0f / TimeOn);
                    } else {
                        UV += scroll * (TimeOn - Time) * (1.0f / TimeOn);
                    }
                } else {
                    float left = TimeOn - Time;
                    if (left < TimeOn * 0.5f) {
                        UV += scroll * left * (1.0f / TimeOn);
                    } else {
                        UV += scroll * (TimeOn - left) * (1.0f / TimeOn);
                    }
                }
            } else {
                UV += UVScroll;
            }
            if (UV.Vector.X > 1.0f) {
                UV.Vector.X -= 1.0f;
            } else if (UV.Vector.X < -1.0f) {
                UV.Vector.X += 1.0f;
            }
            if (UV.Vector.Y > 1.0f) {
                UV.Vector.Y -= 1.0f;
            } else if (UV.Vector.Y < -1.0f) {
                UV.Vector.Y += 1.0f;
            }
        }
    } else if (TimeOff <= Time) {
        Time = 0.0f;
        if (TimeOn > 0.0f) {
            On = true;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__13cUVScrollNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
void cUVScrollNode::onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    if (ScriptDelay <= 0) {
        runCollideScript(rider, start, end);
        ScriptDelay = HIT_DELAY_TICKS;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__13cUVScrollNode);
#ifdef SKIP_ASM
// Draws the instance with its scrolled UVs; only the first node of a model scrolls it each frame.
void cUVScrollNode::render()
{
    const tModelRecord* model = Instance->m_Model;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    t2Vector offsets[24];
    const t2Vector* scroll = offsets;
    for (int i = 0; i < NumContexts; i++) {
        offsets[i] = UV;
    }
    if (ModelUseSlot >= 0) {
        int drawn = gUVScrollModelUses[ModelUseSlot].Drawn;
        gUVScrollModelUses[ModelUseSlot].Drawn = kUVScrollDrawn;
        if (drawn) {
            scroll = 0;
        }
    }
    graphics->RenderModel(model, Instance->m_MaterialBlock,
                          Instance->m_fmTransform, Instance->LightMats, 0, scroll);
}
#endif

INCLUDE_ASM("object/railmannode", renderTexFlip__13cUVScrollNodeP27tTexFlipMaterialBlockRecordi);
#ifdef SKIP_ASM
// The same with a texture flip's materials, and only when the instance is in view.
void cUVScrollNode::renderTexFlip(tTexFlipMaterialBlockRecord* materials, int unused)
{
    const tModelRecord* model = Instance->m_Model;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    t2Vector offsets[24];
    const t2Vector* scroll = offsets;
    for (int i = 0; i < NumContexts; i++) {
        offsets[i] = UV;
    }
    if (ModelUseSlot >= 0) {
        int drawn = gUVScrollModelUses[ModelUseSlot].Drawn;
        gUVScrollModelUses[ModelUseSlot].Drawn = kUVScrollDrawn;
        if (drawn) {
            scroll = 0;
        }
    }
    if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f),
            t4Vector(Instance->m_fvMax, 1.0f)) != GM_CLIPCODE_OUTSIDE) {
        graphics->RenderModel(model,
                              reinterpret_cast<const tMaterialBlockRecord*>(materials), Instance->m_fmTransform,
                              Instance->LightMats, 0, scroll);
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cUVScrollNodeif);
#ifdef SKIP_ASM
// A value out of its range is ignored.
void cUVScrollNode::signal(int signal, float arg)
{
    if (signal == kUVScrollSignal_SetSpeedU || signal == kUVScrollSignal_SetSpeedV) {
        if (arg >= -1.0f && arg <= 1.0f) {
            if (signal == kUVScrollSignal_SetSpeedU) {
                UVScroll.Vector.X = arg;
            } else {
                UVScroll.Vector.Y = arg;
            }
        }
    } else if (signal == kUVScrollSignal_SetTimeOn || signal == kUVScrollSignal_SetTimeOff) {
        if (arg >= 0.0f && arg <= 60.0f) {
            if (signal == kUVScrollSignal_SetTimeOn) {
                TimeOn = arg;
            } else {
                TimeOff = arg;
            }
        }
    } else if (signal == kUVScrollSignal_SetU || signal == kUVScrollSignal_SetV) {
        if (arg >= -4.0f && arg <= 4.0f) {
            if (signal == kUVScrollSignal_SetU) {
                UV.Vector.X = arg;
            } else {
                UV.Vector.Y = arg;
            }
        }
    }
    if (signal < kUVScrollSignal_SetSpeedU || signal > kUVScrollSignal_SetV) {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cUVScrollNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cUVScrollNodeState* state = this;
    state->StateSize = sizeof(cUVScrollNodeState);
    state->StateMarker = kStateMarker_UVScrollNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollNodeState));
    writeReplayNodeData(frame, reinterpret_cast<char*>(ScrollData), frame);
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

INCLUDE_ASM("object/railmannode", init__8cTexFlipP15tInstanceRecordi);
#ifdef SKIP_ASM
void cTexFlip::init(tInstanceRecord* inst, int texIndex)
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
            record->Flags = material->Flags;
            for (int j = 1; j < 4; j++) {
                // The first record's, whichever material this is: a slip of the original.
                MaterialBlock.MaterialRecords[0].Textures[j] = -1;
            }
            MaterialBlock.MaterialRecords[i].Textures[0] = material->TextureFlip->Textures[TexIndex].Texture;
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
            MaterialBlock.MaterialRecords[i].Textures[0] = flip->Textures[TexIndex].Texture;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__8cTexFlip);
#ifdef SKIP_ASM
// Draws the instance with this node's materials.
void cTexFlip::render()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f),
            t4Vector(Instance->m_fvMax, 1.0f)) != GM_CLIPCODE_OUTSIDE) {
        setupMaterialRecords();
        graphics->RenderModel(Instance->m_Model,
                              reinterpret_cast<const tMaterialBlockRecord*>(&MaterialBlock),
                              Instance->m_fmTransform, Instance->LightMats, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData);
#ifdef SKIP_ASM
cTexFlipNode::cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data)
    : cControllerNode(bucket, ATYPE_TEXFLIP, inst)
{
    Life = EA::Math::floatToInt(data->Life * 60.0f);
    Speed = data->Speed * (1.0f / 60.0f);
    IsShown = true;
    Dir = data->Dir;
    Time = 0;
    BaseSpeed = Speed;
    Type = data->Type;
    ScriptDelay = HIT_DELAY_TICKS;
    if (data->StartId < Time) {
        TexIndex = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, 8.0f)));
    } else {
        TexIndex = data->StartId;
    }
    if (data->StartId == -2.0f) {
        IsRandom = 1;
    } else {
        IsRandom = 0;
    }
    TexFlip.init(Instance, TexIndex);
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTexFlipNode::cTexFlipNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cTexFlipNodeState*>(this)), sizeof(cTexFlipNodeState));
    TexFlip.init(Instance, TexIndex);
}
#endif

INCLUDE_ASM("object/railmannode", update__12cTexFlipNode);
#ifdef SKIP_ASM
// Shows the next texture each time the timer passes 1. An even flip steps forwards or backwards, or picks a random
// texture. The other two types take turns: a texture stays for a random time, the next one for six frames.
void cTexFlipNode::update()
{
    if (ScriptDelay > 0) {
        ScriptDelay--;
    }
    if (Life > 0) {
        if (--Life == 0) {
            expire(true);
            return;
        }
    }
    if (Speed > 0.0f) {
        Time += Speed;
        if (Time >= 1.0f) {
            Time -= 1.0f;
            if (Type == kTexFlip_Even) {
                if (Dir == 0) {
                    if (IsRandom && TexFlip.getNumTextures() > 1) {
                        TexIndex = EA::Math::floatToInt(
                            EA::Math::fCeil(frand(0.0f, static_cast<float>(TexFlip.getNumTextures() - 1))));
                    } else {
                        TexIndex++;
                        if (TexIndex >= TexFlip.getNumTextures()) {
                            TexIndex = 0;
                        }
                    }
                } else {
                    if (IsRandom && TexFlip.getNumTextures() > 1) {
                        TexIndex = EA::Math::floatToInt(
                            EA::Math::fCeil(frand(0.0f, static_cast<float>(TexFlip.getNumTextures() - 1))));
                    } else {
                        TexIndex--;
                        if (TexIndex < 0) {
                            TexIndex = TexFlip.getNumTextures() - 1;
                        }
                    }
                }
            } else if (Type == kTexFlip_Wait) {
                Type = kTexFlip_Flicker;
                TexIndex++;
                Speed = 1.0f / 6.0f;
                if (TexIndex >= TexFlip.getNumTextures()) {
                    TexIndex = 0;
                }
            } else if (Type == kTexFlip_Flicker) {
                Speed = BaseSpeed * frand(0.25f, 1.0f);
                Type = kTexFlip_Wait;
                TexIndex++;
                if (TexIndex >= TexFlip.getNumTextures()) {
                    TexIndex = 0;
                }
            }
            TexFlip.setTexIndex(TexIndex);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__12cTexFlipNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
void cTexFlipNode::onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    if (ScriptDelay <= 0) {
        runCollideScript(rider, start, end);
        ScriptDelay = HIT_DELAY_TICKS;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__12cTexFlipNode);
#ifdef SKIP_ASM
void cTexFlipNode::render()
{
    if (IsShown) {
        TexFlip.render();
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cTexFlipNodeif);
#ifdef SKIP_ASM
void cTexFlipNode::signal(int signal, float arg)
{
    switch (signal) {
    case kTexFlipSignal_SetSpeed:
        Speed = arg;
        break;
    case kTexFlipSignal_SetTexture:
        if (arg >= 0.0f && arg < 9.0f) {
            TexIndex = EA::Math::floatToInt(EA::Math::fCeil(arg));
            TexFlip.setTexIndex(TexIndex);
        }
        break;
    case kTexFlipSignal_NextTexture:
        TexIndex++;
        if (TexIndex >= TexFlip.getNumTextures()) {
            TexIndex = 1;
        }
        TexFlip.setTexIndex(TexIndex);
        break;
    case kTexFlipSignal_Show:
        IsShown = arg != 0.0f;
        break;
    default:
        cControllerNode::signal(signal, arg);
        break;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTexFlipNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cTexFlipNodeState* state = this;
    state->StateSize = sizeof(cTexFlipNodeState);
    state->StateMarker = kStateMarker_TexFlipNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo);
#ifdef SKIP_ASM
// A fence that something hit.
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, ATYPE_FENCE, inst)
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
    : cControllerNode(bucket, ATYPE_FENCE, inst)
{
    FenceData = data;
    setupFence();
    setForce(force);
    NextPropTime = FENCE_WAVE_TICKS;
    PrevPropTime = FENCE_WAVE_TICKS;
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cFenceNode);
#ifdef SKIP_ASM
cFenceNode::~cFenceNode()
{
    if (GridMesh) {
        cAppMan::TheAppMan->GraphicsMan->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    cFenceNodeState* state = this;
    FenceData = reinterpret_cast<tMakeFenceData*>(readReplayNodeData(frame, frame));
    setupFence();
    frame->read(reinterpret_cast<char*>(state), sizeof(cFenceNodeState));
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
            force = ForceMax * 0.4f; // the wave gets weaker from fence to fence
        } else {
            force = ForceMax * -0.4f;
        }
        cControllerNode* node = pInst->m_pActiveNode;
        if (node) {
            if (isNodeType(node, ATYPE_FENCE) && EA::Math::fAbs(force) >= 0.25f) {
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
            new ("Fence", MEMF_POOL) cFenceNode(kBucket_Objects, pInst, FenceData, bNext, force);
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
            NextPropTime = FENCE_WAVE_TICKS;
        }
    } else {
        if (!PrevPropTime) {
            PrevPropTime = FENCE_WAVE_TICKS;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__10cFenceNode);
#ifdef SKIP_ASM
// The fence swings to and fro: each time it is bent as far as ForceMax it turns round, with half of that. The wave goes on
// to the fences beside it after their ticks.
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
void cFenceNode::updateGrid()
{
    if (GridMesh) {
        t3Vector amplitude(200.0f, 0.0f, 0.0f);
        amplitude *= Force * Flexibility;
        t3Vector offsets[GRID_COLUMNS];
        t3Vector* offset = offsets;
        for (int i = 0; i < GRID_COLUMNS; i++) {
            *offset++ = amplitude * bendtable[i];
        }
        t3Vector verts[GRID_VERTICES];
        t3Vector normals[GRID_VERTICES];
        if (Type == kFence_BothRows) {
            for (int i = 0; i < GRID_COLUMNS; i++) {
                verts[i] = Verts[i] + offsets[i];
                verts[i + GRID_COLUMNS] = Verts[i + GRID_COLUMNS] + offsets[i];
                normals[i] = GridNormal;
                normals[i + GRID_COLUMNS] = GridNormal;
            }
        } else {
            for (int i = 0; i < GRID_COLUMNS; i++) {
                verts[i] = Verts[i] + offsets[i];
                verts[i + GRID_COLUMNS] = Verts[i + GRID_COLUMNS];
                normals[i] = GridNormal;
                normals[i + GRID_COLUMNS] = GridNormal;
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
    if (!(Instance->m_iFlags & INST_LAST_FENCE)) {
        NextInstance = Instance->NextInstance;
    }
    if (!(Instance->m_iFlags & INST_FIRST_FENCE)) {
        PrevInstance = Instance->PrevInstance;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
    GridMesh = cAppMan::TheAppMan->GraphicsMan->CreateGridMesh(GRID_COLUMNS, GRID_ROWS, MEMF_POOL | MEMF_MAYFAIL);
    const tModelRecord* model = Instance->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t3Vector pos[4];
    t3Vector normals[4];
    t2Vector quv[4];
    cAppMan::TheAppMan->GraphicsMan->GetMeshQuad(mesh->MeshLodHi, pos, normals, quv);
    DrawScale = model->Scale;
    if (DrawScale.Vector.X < 1.0f) {
        DrawScale.Vector.X = 1.0f;
    }
    // The vertices are kept with an x 250 times smaller, which the scale makes up for when it is drawn.
    DrawScale.Vector.X *= 250.0f;
    Flexibility /= DrawScale.Vector.X;
    for (int i = 0; i < 4; i++) {
        pos[i].Vector.X *= 0.004f;
    }
    for (int column = 0; column < GRID_COLUMNS; column++) {
        Verts[column] = pos[0] + (pos[1] - pos[0]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
        Verts[column + GRID_COLUMNS] = pos[2] + (pos[3] - pos[2]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
        GridUVs[column] = quv[0] + (quv[1] - quv[0]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
        GridUVs[column + GRID_COLUMNS] = quv[2] + (quv[3] - quv[2]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
    }
    GridNormal = normals[0];
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__10cFenceNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
// Something hit the fence: it takes the force and passes it to both neighbours.
void cFenceNode::onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    if (ForceMax >= 1.0f) {
        return;
    }
    setForce(start->Reflect * start->Direct * (start->Vel * 0.001f));
    if (NextPropTime == 0) {
        NextPropTime = FENCE_WAVE_TICKS;
    }
    if (PrevPropTime == 0) {
        PrevPropTime = FENCE_WAVE_TICKS;
    }
}
#endif

INCLUDE_ASM("object/railmannode", setForce__10cFenceNodef);
#ifdef SKIP_ASM
// Adds to how far the fence swings. A fence that is swinging already keeps its direction.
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
    if (cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f),
        t4Vector(Instance->m_fvMax, 1.0f)) == GM_CLIPCODE_OUTSIDE) {
        return;
    }
    t4Matrix transform = Instance->m_fmTransform.scale(t4Vector(DrawScale, 1.0f));
    if (GridMesh) {
        GridMesh->Render(&transform, Instance->m_MaterialBlock, Instance->LightMats);
    } else {
        cAppMan::TheAppMan->GraphicsMan->RenderModel(Instance->m_Model, Instance->m_MaterialBlock,
            Instance->m_fmTransform,
                                            Instance->LightMats, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cFenceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFenceNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    writeReplayNodeData(frame, reinterpret_cast<char*>(FenceData), frame);
    cFenceNodeState* state = this;
    state->StateSize = sizeof(cFenceNodeState);
    state->StateMarker = kStateMarker_FenceNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cFenceNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP15tInstanceRecordP13tMakeFlagData);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data) : cControllerNode(bucket, ATYPE_FLAG, inst)
{
    FlagData = data;
    setupFlag();
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    FlagData = reinterpret_cast<tMakeFlagData*>(readReplayNodeData(frame, frame));
    setupFlag();
    frame->read(reinterpret_cast<char*>(static_cast<cFlagNodeState*>(this)), sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cFlagNode);
#ifdef SKIP_ASM
cFlagNode::~cFlagNode()
{
    if (GridMesh) {
        cAppMan::TheAppMan->GraphicsMan->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", setupFlag__9cFlagNode);
#ifdef SKIP_ASM
// Reads the wave from the script data and builds the flag's 8 by 2 grid from the instance's first quad.
void cFlagNode::setupFlag()
{
    Type = FlagData->Type;
    PhaseStep = FlagData->WaveSpeed * (1.0f / 60.0f);
    WaveHeight = FlagData->WaveHeight;
    Life = EA::Math::floatToInt(FlagData->Time * 60.0f);
    if (WaveHeight == -1.0f) {
        WaveHeight = frand(5.0f, 50.0f) * (1.0f / 60.0f);
    }
    // Tested after the division by 60, so a speed of -1 in the script isn't a random one.
    if (PhaseStep == -1.0f) {
        PhaseStep = frand(0.5f, 2.0f) * (1.0f / 60.0f);
    }
    Phase = frand(0.0f, 1.0f);
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
    GridMesh = cAppMan::TheAppMan->GraphicsMan->CreateGridMesh(GRID_COLUMNS, GRID_ROWS, MEMF_POOL | MEMF_MAYFAIL);
    const tModelRecord* model = Instance->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t3Vector pos[4];
    t3Vector normals[4];
    t2Vector quv[4];
    cAppMan::TheAppMan->GraphicsMan->GetMeshQuad(mesh->MeshLodHi, pos, normals, quv);
    DrawScale = model->Scale;
    if (DrawScale.Vector.X < 1.0f) {
        DrawScale.Vector.X = 1.0f;
    }
    // The vertices are kept with an x 250 times smaller, which the scale makes up for when it is drawn.
    DrawScale.Vector.X *= 250.0f;
    WaveHeight /= DrawScale.Vector.X;
    for (int i = 0; i < 4; i++) {
        pos[i].Vector.X *= 0.004f;
    }
    for (int column = 0; column < GRID_COLUMNS; column++) {
        GridVertices[column] = pos[0] + (pos[1] - pos[0]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
        GridVertices[column + GRID_COLUMNS] =
            pos[2] + (pos[3] - pos[2]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
        GridUVs[column] = quv[0] + (quv[1] - quv[0]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
        GridUVs[column + GRID_COLUMNS] = quv[2] + (quv[3] - quv[2]) * static_cast<float>(column) * (1.0f / (GRID_COLUMNS - 1));
    }
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", update__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::update()
{
    if (Life > 0) {
        if (--Life == 0) {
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
        float phase = Phase * (-2.0f * EA::Math::kPi);
        t3Vector offsets[GRID_COLUMNS];
        if (Type == 0) {
            offsets[0] = t3Vector(0.0f, 0.0f, 0.0f);
            t3Vector* offset = &offsets[1];
            for (float i = 1.0f; i < static_cast<float>(GRID_COLUMNS); i += 1.0f) {
                float along = i * (1.0f / GRID_COLUMNS);
                float x = WaveHeight * along * fSin(phase + along * (2.0f * EA::Math::kPi));
                *offset++ = t3Vector(x, 0.0f, 0.0f);
            }
        } else {
            offsets[GRID_COLUMNS - 1] = t3Vector(0.0f, 0.0f, 0.0f);
            t3Vector* offset = &offsets[GRID_COLUMNS - 2];
            for (float i = 1.0f; i < static_cast<float>(GRID_COLUMNS); i += 1.0f) {
                float along = i * (1.0f / GRID_COLUMNS);
                float x = WaveHeight * along * fSin(phase + along * (2.0f * EA::Math::kPi));
                *offset-- = t3Vector(x, 0.0f, 0.0f);
            }
        }
        t3Vector verts[GRID_VERTICES];
        t3Vector normals[GRID_VERTICES];
        t3Vector normal(1.0f, 0.0f, 0.0f);
        for (int i = 0; i < GRID_COLUMNS; i++) {
            verts[i] = GridVertices[i] + offsets[i];
            verts[i + GRID_COLUMNS] = GridVertices[i + GRID_COLUMNS] + offsets[i];
            normals[i] = normal;
            normals[i + GRID_COLUMNS] = normal;
        }
        GridMesh->Update(verts, normals, GridUVs);
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::render()
{
    if (cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f),
        t4Vector(Instance->m_fvMax, 1.0f)) == GM_CLIPCODE_OUTSIDE) {
        return;
    }
    t4Matrix transform = Instance->m_fmTransform.scale(t4Vector(DrawScale, 1.0f));
    if (GridMesh) {
        GridMesh->Render(&transform, Instance->m_MaterialBlock, Instance->LightMats);
    } else {
        cAppMan::TheAppMan->GraphicsMan->RenderModel(Instance->m_Model, Instance->m_MaterialBlock,
            Instance->m_fmTransform,
                                            Instance->LightMats, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cFlagNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    writeReplayNodeData(frame, reinterpret_cast<char*>(FlagData), frame);
    cFlagNodeState* state = this;
    state->StateSize = sizeof(cFlagNodeState);
    state->StateMarker = kStateMarker_FlagNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP15tInstanceRecordP16tMakeCrackedDataPC12tCollideInfo);
#ifdef SKIP_ASM
cCrackedNode::cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, ATYPE_CRACKED, inst)
{
    Life = EA::Math::floatToInt(data->Time * 60.0f);
    Strength = data->Strength;
    HitDelay = HIT_DELAY_TICKS;
    applyHit(collide);
    Instance->m_iFlags &= ~INST_DRAWN_BY_COURSE;
    Instance->m_iFlags |= INST_DRAWN_BY_NODE;
    TexFlip.init(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrackedNode::cCrackedNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cCrackedNodeState*>(this)), sizeof(cCrackedNodeState));
    TexFlip.init(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", update__12cCrackedNode);
#ifdef SKIP_ASM
// Counts the node's times down; once its strength is used up it runs the instance's script or dies.
void cCrackedNode::update()
{
    if (HitDelay > 0) {
        HitDelay--;
    }
    if (Life > 0) {
        if (--Life == 0) {
            expire(true);
            return;
        }
    }
    if (Strength <= 0.0f) {
        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnTrigger);
        if (script != -1) {
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, script, Instance, 0, 0, 0);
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
    if (Life >= 0) {
        Instance->m_iFlags &= INST_START_FLAGS | INST_GROUP_ACTIVE;
        Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
        Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::loseFocus()
{
    if (Life >= 0) {
        Instance->m_iFlags &= INST_START_FLAGS;
        Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
        Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::render()
{
    TexFlip.render();
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cCrackedNodeif);
#ifdef SKIP_ASM
void cCrackedNode::signal(int signal, float arg)
{
    if (signal == kCrackedSignal_SetLife) {
        Life = EA::Math::floatToInt(arg * 60.0f);
    } else if (signal == kCrackedSignal_SetStrength) {
        Strength = arg;
    }
}
#endif

INCLUDE_ASM("object/railmannode", onCollide__12cCrackedNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
void cCrackedNode::onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    if (HitDelay == 0) {
        applyHit(start);
    }
}
#endif

INCLUDE_ASM("object/railmannode", applyHit__12cCrackedNodePC12tCollideInfo);
#ifdef SKIP_ASM
// A hit wears the ice out by its force along the surface normal.
void cCrackedNode::applyHit(const tCollideInfo* collide)
{
    if (collide != 0 && Strength > 0.0f) {
        Strength -= __builtin_fabsf(collide->Direct * collide->Reflect * collide->Vel) * (36.0f * 0.001f);
        HitDelay = HIT_DELAY_TICKS;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cCrackedNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrackedNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cCrackedNodeState* state = this;
    state->StateSize = sizeof(cCrackedNodeState);
    state->StateMarker = kStateMarker_CrackedNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cCrackedNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", loadCrowdTextures__Fv);
#ifdef SKIP_ASM
// Loads the crowd's pictures and gives every material of every crowd instance a random one.
void loadCrowdTextures()
{
    MEM_fill(gCrowdMaterials, 0, sizeof(gCrowdMaterials));
    void* pack = FILE_loadpack("data/textures/crowd.ssh", MEMF_FROMTOP);
    for (int i = 0; i < NUM_CROWD_TEXTURES; i++) {
        tMaterialRecord* material = &gCrowdMaterials[i];
        material->Textures[0] = 0;
        material->Textures[1] = -1;
        material->Textures[2] = -1;
        material->Textures[3] = -1;
        material->Flags = MATERIAL_BLENDED | 1;
        if (pack) {
            char name[32];
            sprintf(name, "crowd%02d", i);
            const SHAPE* shape = reinterpret_cast<const SHAPE*>(SHAPE_pointer(pack, i));
            if (shape) {
                material->Textures[0] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, name, GM_TEXTYPE_DYNAMIC);
            }
        }
    }
    for (int i = 0; i < gCourseData.Resolver.getNumInstances(); i++) {
        tInstanceRecord* inst = reinterpret_cast<tInstanceRecord*>(gCourseData.Resolver.RefMan.getInstance(i));
        if (inst->m_Model->Flags & MODEL_CROWD) {
            tMaterialID* materials = inst->m_MaterialBlock->Materials;
            for (int j = 0; j < inst->m_MaterialBlock->NumMaterials; j++) {
                const tMaterialRecord* picture = &gCrowdMaterials[BXrand() & (NUM_CROWD_TEXTURES - 1)];
                tMaterialRecord* material = materials[j].m_pMaterial;
                material->Flags = MATERIAL_BLENDED | 1;
                material->Textures[0] = picture->Textures[0];
            }
        }
    }
    if (pack) {
        REAL__MEM_free(pack);
    }
    gCrowdTexturesLoaded = 1;
}
#endif

INCLUDE_ASM("object/railmannode", clearCrowdTextures__Fv);
#ifdef SKIP_ASM
// Forgets the textures of the crowd's materials.
void clearCrowdTextures()
{
    gCrowdTexturesLoaded = 0;
    for (int i = 0; i < NUM_CROWD_TEXTURES; i++) {
        gCrowdMaterials[i].Textures[0] = 0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP15tInstanceRecordP17tMakeCrowdBoxData);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data)
    : cControllerNode(bucket, ATYPE_CROWDBOX, inst)
{
    NumRows = data->NumRows;
    NumColumns = data->NumColumns;
    Excitement = 0;
    initMaterials();
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cCrowdBoxNodeState*>(this)), sizeof(cCrowdBoxNodeState));
    initMaterials();
}
#endif

INCLUDE_ASM("object/railmannode", initMaterials__13cCrowdBoxNode);
#ifdef SKIP_ASM
void cCrowdBoxNode::initMaterials()
{
    MEM_fill(&Materials, 0, sizeof(Materials));
    Materials.NumMaterials = MAX_CROWD_BLOCKS;
    for (int i = 0; i < MAX_CROWD_BLOCKS; i++) {
        AnimFrames[i] = BXrand() & (NUM_CROWD_ANIM_FRAMES - 1);
        Anims[i] = BXrand() & (NUM_CROWD_ANIMS - 1);
    }
    updateMaterials();
}
#endif

INCLUDE_ASM("object/railmannode", update__13cCrowdBoxNode);
#ifdef SKIP_ASM
// Every fifth tick, sets how excited the crowd is and changes its pictures. Before the race it is all excitement, then it
// follows the crowd's sound level of a player within 200 m.
void cCrowdBoxNode::update()
{
    if (cAppMan::TheAppMan->Game->AI->Tick % 5 == 0) {
        Excitement = MAX_CROWD_EXCITEMENT;
        if (cAppMan::TheAppMan->Game->AI->CurrentAIState != AIS_PreRace) {
            Excitement = 0;
            for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
                cBoarder* rider = cAppMan::TheAppMan->Game->AI->Boarders[i];
                if (rider->Driver == kDriver_Player) {
                    if (~(static_cast<t4Vector&>(rider->Position) - getMatrixPosition(Instance->m_fmTransform)) <= 20000.0f) {
                        Excitement = (gpBXAudio->GetInstanceIntensity(rider->ViewIndex) + 4) & MAX_CROWD_EXCITEMENT;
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
// Each person goes through an animation of their own, and after it may pause for a while.
void cCrowdBoxNode::updateMaterials()
{
    int i;
    if (Excitement) {
        for (i = 0; i < MAX_CROWD_BLOCKS; i++) {
            AnimFrames[i]++;
            if (AnimFrames[i] >= NUM_CROWD_ANIM_FRAMES && (AnimFrames[i] & (NUM_CROWD_ANIM_FRAMES - 1)) == 0) {
                unsigned int random = BXrand();
                Anims[i] = random & (NUM_CROWD_ANIMS - 1);
                if (Excitement < MAX_CROWD_EXCITEMENT && (random & 0xFF) < kCrowdPauseChance[Excitement]) {
                    AnimFrames[i] = -static_cast<int>(random & 0x3F); // the frames below zero are the pause
                }
            }
        }
    }
    int block = 0;
    for (i = 0; i < NumRows; i++) {
        for (int column = 0; column < NumColumns; column++) {
            if (AnimFrames[block] >= 0) {
                int frame = (AnimFrames[block] + block) & (NUM_CROWD_ANIM_FRAMES - 1);
                Materials.setMaterial(block, &gCrowdMaterials[kCrowdAnimMaterials[Anims[block]][frame]]);
            } else {
                Materials.setMaterial(block, &gCrowdMaterials[kCrowdAnimMaterials[Anims[block]][0]]);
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
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f),
            t4Vector(Instance->m_fvMax, 1.0f)) != GM_CLIPCODE_OUTSIDE) {
        graphics->RenderModel(Instance->m_Model,
                              reinterpret_cast<const tMaterialBlockRecord*>(&Materials), Instance->m_fmTransform,
                              Instance->LightMats, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrowdBoxNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cCrowdBoxNodeState* state = this;
    state->StateSize = sizeof(cCrowdBoxNodeState);
    state->StateMarker = kStateMarker_CrowdBoxNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cCrowdBoxNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data)
    : cUVScrollNode(bucket, ATYPE_UVSCROLLTEXFLIP, inst, data)
{
    FlipType = data->FlipType;
    FlipSpeed = data->FlipSpeed * (1.0f / 60.0f);
    BaseFlipSpeed = FlipSpeed;
    FlipTime = 0.0f;
    FlipDir = data->FlipDir;
    if (data->StartId < FlipTime) {
        TexIndex = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, 8.0f)));
    } else {
        TexIndex = data->StartId;
    }
    if (data->StartId == -2.0f) {
        IsRandom = 1;
    } else {
        IsRandom = 0;
    }
    TexFlip.init(Instance, TexIndex);
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* frame) : cUVScrollNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cUVScrollTexFlipNodeState*>(this)),
               sizeof(cUVScrollTexFlipNodeState));
    TexFlip.init(Instance, TexIndex);
}
#endif

INCLUDE_ASM("object/railmannode", update__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
// Flips the texture as cTexFlipNode does, then scrolls it.
void cUVScrollTexFlipNode::update()
{
    if (FlipSpeed > 0.0f) {
        FlipTime += FlipSpeed;
        if (FlipTime >= 1.0f) {
            FlipTime -= 1.0f;
            if (FlipType == kTexFlip_Even) {
                if (FlipDir == 0) {
                    if (IsRandom && TexFlip.getNumTextures() > 1) {
                        TexIndex = EA::Math::floatToInt(
                            EA::Math::fCeil(frand(0.0f, static_cast<float>(TexFlip.getNumTextures() - 1))));
                    } else {
                        TexIndex++;
                        if (TexIndex >= TexFlip.getNumTextures()) {
                            TexIndex = 0;
                        }
                    }
                } else {
                    if (IsRandom && TexFlip.getNumTextures() > 1) {
                        TexIndex = EA::Math::floatToInt(
                            EA::Math::fCeil(frand(0.0f, static_cast<float>(TexFlip.getNumTextures() - 1))));
                    } else {
                        TexIndex--;
                        if (TexIndex < 0) {
                            TexIndex = TexFlip.getNumTextures() - 1;
                        }
                    }
                }
            } else if (FlipType == kTexFlip_Wait) {
                FlipType = kTexFlip_Flicker;
                TexIndex++;
                FlipSpeed = 1.0f / 6.0f;
                if (TexIndex >= TexFlip.getNumTextures()) {
                    TexIndex = 0;
                }
            } else if (FlipType == kTexFlip_Flicker) {
                FlipSpeed = BaseFlipSpeed * frand(0.25f, 1.0f);
                FlipType = kTexFlip_Wait;
                TexIndex++;
                if (TexIndex >= TexFlip.getNumTextures()) {
                    TexIndex = 0;
                }
            }
            TexFlip.setTexIndex(TexIndex);
        }
    }
    cUVScrollNode::update();
}
#endif

INCLUDE_ASM("object/railmannode", render__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::render()
{
    TexFlip.setupMaterialRecords();
    renderTexFlip(&TexFlip.MaterialBlock, Unknown308);
}
#endif

INCLUDE_ASM("object/railmannode", signal__20cUVScrollTexFlipNodeif);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::signal(int signal, float arg)
{
    if (signal == kUVScrollTexFlipSignal_SetSpeed) {
        cUVScrollTexFlipNodeState::FlipSpeed = arg;
    } else if (signal == kUVScrollTexFlipSignal_SetTexture) {
        if (arg >= 0.0f && arg < 9.0f) {
            cUVScrollTexFlipNodeState::TexIndex = EA::Math::floatToInt(EA::Math::fCeil(arg));
            TexFlip.setTexIndex(cUVScrollTexFlipNodeState::TexIndex);
        }
    } else if (signal == kUVScrollTexFlipSignal_NextTexture) {
        cUVScrollTexFlipNodeState::TexIndex++;
        if (cUVScrollTexFlipNodeState::TexIndex >= TexFlip.getNumTextures()) {
            cUVScrollTexFlipNodeState::TexIndex = 1;
        }
        TexFlip.setTexIndex(cUVScrollTexFlipNodeState::TexIndex);
    } else {
        cUVScrollNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__20cUVScrollTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cUVScrollNode::writeToReplayFrame(frame);
    cUVScrollTexFlipNodeState* state = this;
    state->StateSize = sizeof(cUVScrollTexFlipNodeState);
    state->StateMarker = kStateMarker_UVScrollTexFlipNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP15cControllerNode);
#ifdef SKIP_ASM
// Sets up the flying pieces of an instance: each mesh starts at its place in the world, with the frames of the
// animation that drove the instance if there was one, and init picks the spins and velocities.
cMeshAnimNode::cMeshAnimNode(const int bucket, tInstanceRecord* inst, tMakeMeshAnimData* data,
                             const tCollideInfo* collide, cControllerNode* parent)
    : cControllerNode(bucket, ATYPE_MESHANIM, inst)
{
    Type = data->Type;
    StateLife = EA::Math::floatToInt(data->Life * 60.0f);
    Drag = data->Drag;
    WasInView = 0;
    LightPlace = 0;
    tModelRecord* model = Instance->m_Model;
    const tModelMesh* meshes = model->m_Meshes;
    t4Matrix matrices[MAX_MODEL_MESHES];
    if (parent && parent->isAnimObject()) {
        const tModelMesh* mesh = meshes;
        cAnimObjectNode* anim = static_cast<cAnimObjectNode*>(parent);
        int frame = 0;
        anim->getFrameCount(); // the original asks for it too, and does nothing with it
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->Animation) {
                int parentMesh = mesh->Parent;
                if (parentMesh != -1) {
                    matrices[i] = *anim->getFrameMatrix(frame++) * matrices[parentMesh];
                } else {
                    matrices[i] = *anim->getFrameMatrix(frame++);
                }
            } else {
                if (mesh->Matrix) {
                    matrices[i] = *mesh->Matrix;
                } else {
                    matrices[i] = t4Matrix::Identity;
                }
                if (mesh->Parent != -1) {
                    matrices[i] = matrices[i] * matrices[mesh->Parent];
                }
            }
        }
    } else {
        const tModelMesh* mesh = meshes;
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->Matrix) {
                matrices[i] = *mesh->Matrix;
            } else {
                matrices[i] = t4Matrix::Identity;
            }
            if (mesh->Parent != -1) {
                matrices[i] = matrices[i] * matrices[mesh->Parent];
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
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
    init();
}
#endif

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMeshAnimNode::cMeshAnimNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    cMeshAnimNodeState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cMeshAnimNodeState));
    MeshActive = 0;
    LightPlace = 0;
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cMeshAnimNode);
#ifdef SKIP_ASM
cMeshAnimNode::~cMeshAnimNode()
{
    if (LightPlace) {
        delete[] LightPlace;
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
        if (Type != kMeshAnim_ReturnsOnLoseFocus) {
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
    if (Type == kMeshAnim_ReturnsOnLoseFocus) {
        Instance->m_iFlags &= INST_START_FLAGS | INST_GROUP_ACTIVE;
        Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
        Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
        delete this;
    } else {
        makeThisDead();
    }
}
#endif

INCLUDE_ASM("object/railmannode", render__13cMeshAnimNode);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
// Draws each mesh at its own place and rotation, lit by the lights around the instance unless the model keeps the
// instance's own light.
void cMeshAnimNode::render()
{
    if (!MeshActive) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (!WasInView) {
        if (graphics->ClipBoxToView(t4Vector(Instance->m_fvMin, 1.0f),
                t4Vector(Instance->m_fvMax, 1.0f)) == GM_CLIPCODE_OUTSIDE) {
            return;
        }
    }
    WasInView = 1;
    tModelRecord* model = Instance->m_Model;
    t4Matrix matrices[MAX_MODEL_MESHES];
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        Qrot[i].matrix(matrices[i], Pos[i]);
    }
    if (model->Flags & MODEL_OWN_LIGHT) {
        graphics->RenderModel(model, Instance->m_MaterialBlock, t4Matrix::Identity, Instance->LightMats, matrices, 0);
    } else {
        tLightMats lights;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector ambient;
        if (LightPlace) {
            t4Vector position = getMatrixPosition(*LightPlace);
            getLightsAt(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                reinterpret_cast<tBoarderRenderVector*>(colours), reinterpret_cast<tBoarderRenderVector*>(directions));
        } else {
            t4Vector position = getMatrixPosition(Instance->m_fmTransform);
            getLightsAt(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                reinterpret_cast<tBoarderRenderVector*>(colours), reinterpret_cast<tBoarderRenderVector*>(directions));
        }
        setLightMats(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
            &colours[2]);
        turnLightMats(&lights, &Instance->m_fmTransform);
        graphics->RenderModel(model, Instance->m_MaterialBlock, t4Matrix::Identity, &lights.Matrix0, matrices, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cMeshAnimNodeState* state = this;
    state->StateSize = sizeof(cMeshAnimNodeState);
    state->StateMarker = kStateMarker_MeshAnimNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cMeshAnimNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP15tInstanceRecordP21tMakeTrickTriggerDataP8cBoarder);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data,
                                     cBoarder* rider)
    : cControllerNode(bucket, ATYPE_TRICKTRIGGER, inst)
{
    StateUnknown08 = data->Unknown0C;
    PointsNeeded = data->PointsNeeded;
    Life = EA::Math::floatToInt(data->Time * 60.0f);
    Rider = rider;
    RiderIndex = rider->AIIndex;
    OverlapBox.setOwner(this);
    StartPoints = rider->RiderMetrix.Totals.TotalPoints;
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cTrickTriggerNodeState*>(this)), sizeof(cTrickTriggerNodeState));
    Rider = cAppMan::TheAppMan->Game->getRider(RiderIndex);
    OverlapBox.setOwner(this);
    OverlapBox.setBounds(&Instance->m_fvMin, &Instance->m_fvMax);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", _$_17cTrickTriggerNode);
#ifdef SKIP_ASM
cTrickTriggerNode::~cTrickTriggerNode()
{
    cAppMan::TheAppMan->Game->OverlapMan->removeBox(&OverlapBox);
}
#endif

INCLUDE_ASM("object/railmannode", update__17cTrickTriggerNode);
#ifdef SKIP_ASM
// Waits while the rider is in the air inside the box. When they are down it runs the instance's script if they have scored
// enough, and expires if they haven't or if they have left the box.
void cTrickTriggerNode::update()
{
    if (Rider) {
        cBroadPhasePair* pair = OverlapBox.Pairs;
        while (pair) {
            int other = pair->getOtherIndex(&OverlapBox);
            cBxSortObjNode* owner = pair->Boxes[other]->Owner;
            if (owner->ObjNodeType == ATYPE_BOARDER) {
                cBoarder* rider = static_cast<cBoarderHandler*>(owner);
                if (rider == Rider) {
                    if (rider->MotionState == MS_Air) {
                        return;
                    }
                    if (rider->RiderMetrix.Totals.TotalPoints - StartPoints >= PointsNeeded) {
                        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnTrigger);
                        if (script != -1) {
                            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, script, Instance, 0, 0, 0);
                            Rider = 0;
                            return;
                        }
                    }
                }
            }
            pair = pair->getNext(&OverlapBox);
        }
        expire(true);
    } else if (Life > 0) {
        if (--Life == 0) {
            expire(false);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__17cTrickTriggerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTrickTriggerNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cTrickTriggerNodeState* state = this;
    state->StateSize = sizeof(cTrickTriggerNodeState);
    state->StateMarker = kStateMarker_TrickTriggerNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cTrickTriggerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cBxTypeObjNode(bucket, ATYPE_EMITTER)
{
    Instance = inst;
    ParticleData = data;
    Effect.init(inst->m_fmTransform, data);
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, cBxReplayFrame* frame) : cBxTypeObjNode(bucket, frame)
{
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(frame, frame));
    ParticleData = reinterpret_cast<tMakeParticleData*>(readReplayEmitterData(frame, frame));
    Effect.readFromReplayFrame(frame);
    Effect.init(Instance->m_fmTransform, ParticleData);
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
    if ((Instance->m_iFlags & (INST_GROUP_ACTIVE | INST_STOPPED)) != INST_GROUP_ACTIVE) {
        delete this;
        return;
    }
    if (Effect.Duration < 0.0f) {
        Effect.update();
    } else {
        Effect.update();
        if (Effect.Duration <= 0.0f) {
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
void cEmitterNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxTypeObjNode::writeToReplayFrame(frame);
    writeReplayInstance(frame, Instance, frame);
    writeReplayEmitterData(frame, reinterpret_cast<char*>(ParticleData), frame);
    Effect.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cControllerNode(bucket, ATYPE_PARTICLE, inst)
{
    ParticleData = data;
    Effect.init(inst->m_fmTransform, data);
    if (Effect.Duration < 0.0f) {
        Effect.setTime(0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    ParticleData = reinterpret_cast<tMakeParticleData*>(readReplayNodeData(frame, frame));
    Effect.readFromReplayFrame(frame);
    Effect.init(Instance->m_fmTransform, ParticleData);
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
    if (Effect.Duration < 0.0f) {
        Effect.update();
        return;
    }
    Effect.update();
    if (Effect.Duration <= 0.0f) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cParticleNodeif);
#ifdef SKIP_ASM
void cParticleNode::signal(int signal, float arg)
{
    if (signal == kParticleSignal_SetTime) {
        if (Effect.Duration < 0.0f) {
            Effect.setTime(arg);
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
void cParticleNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    writeReplayNodeData(frame, reinterpret_cast<char*>(ParticleData), frame);
    Effect.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/railmannode", __11cCameraNodeiP15tMakeCameraData);
#ifdef SKIP_ASM
// Descriptive name: a camera of the course by its index.
static inline tPS2Camera* findCamera(const int& index)
{
    return static_cast<tPS2Camera*>(gCourseData.Resolver.RefMan.getCamera(index));
}

cCameraNode::cCameraNode(const int bucket, tMakeCameraData* data) : cBxTypeObjNode(bucket, ATYPE_CAMERA)
{
    Camera = findCamera(data->Animation);
    // This looks the camera up once more, by its name, though the command has its index there: a slip of the original.
    startAnimation(data);
}
#endif

INCLUDE_ASM("object/railmannode", __11cCameraNodeiPC15tCameraNodeData);
#ifdef SKIP_ASM
cCameraNode::cCameraNode(const int bucket, const tCameraNodeData* params) : cBxTypeObjNode(bucket, ATYPE_CAMERA)
{
    startAnimation(params);
}
#endif

INCLUDE_ASM("object/railmannode", startAnimation__11cCameraNodePC15tCameraNodeData);
#ifdef SKIP_ASM
// The times of a camera's animation are frames, 30 a second; Speed is what one tick adds.
void cCameraNode::startAnimation(const tCameraNodeData* params)
{
    int hash = bxStringHash(params->Name);
    Camera = reinterpret_cast<tPS2Camera*>(gCourseData.Resolver.RefMan.findCameraByHash(hash));
    if (Camera) {
        Start = (params->Start < 0.0f ? Camera->AnimLength : params->Start) / 30.0f;
        End = params->End < 0.0f ? Camera->AnimLength / 30.0f : params->End / 30.0f;
        Speed = params->Speed / 30.0f * (1.0f / 60.0f);
        if (params->Reverse == 1) {
            Speed = -Speed;
            Time = End;
        } else {
            Time = Start;
        }
        Finished = 0;
        Frame.AnimRecord = Camera->Animation;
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

INCLUDE_ASM("object/railmannode", __19cCollideEmitterNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoP17tMakeParticleData);
#ifdef SKIP_ASM
cCollideEmitterNode::cCollideEmitterNode(const int bucket, tInstanceRecord* inst, cBoarder* rider,
                                         const tCollideInfo* collide, tMakeParticleData* data)
    : cBxTypeObjNode(bucket, ATYPE_COLLIDEEMITTER)
{
    Instance = inst;
    RiderIndex = rider->AIIndex;
    Position = collide->Pos;
    ParticleData = data;
    float speed = ~t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f);
    t4Vector velocity = collide->Reflect * speed;
    Velocity = velocity;
    setupEffect();
    gNumCollideEmitters[RiderIndex]++;
}
#endif

INCLUDE_ASM("object/railmannode", __19cCollideEmitterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCollideEmitterNode::cCollideEmitterNode(const int bucket, cBxReplayFrame* frame) : cBxTypeObjNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cCollideEmitterNodeState*>(this)),
               sizeof(cCollideEmitterNodeState));
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(frame, frame));
    ParticleData = reinterpret_cast<tMakeParticleData*>(readReplayEmitterData(frame, frame));
    Effect.readFromReplayFrame(frame);
    setupEffect();
    gNumCollideEmitters[RiderIndex]++;
}
#endif

INCLUDE_ASM("object/railmannode", setupEffect__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::setupEffect()
{
    tParticleData data = *static_cast<tParticleData*>(ParticleData);
    data.OffX = Position.Vector.X;
    data.OffY = Position.Vector.Y;
    data.OffZ = Position.Vector.Z;
    data.VelX = Velocity.Vector.X;
    data.VelY = Velocity.Vector.Y;
    data.VelZ = Velocity.Vector.Z;
    Effect.init(t4Matrix::Identity, &data);
}
#endif

INCLUDE_ASM("object/railmannode", _$_19cCollideEmitterNode);
#ifdef SKIP_ASM
cCollideEmitterNode::~cCollideEmitterNode()
{
    gNumCollideEmitters[RiderIndex]--;
}
#endif

INCLUDE_ASM("object/railmannode", canAddEmitter__FP8cBoarder);
#ifdef SKIP_ASM
// A computer rider gets one emitter at a time, a player three.
bool canAddEmitter(cBoarder* rider)
{
    if (rider->Driver != kDriver_Player) {
        return gNumCollideEmitters[rider->AIIndex] < 1;
    }
    return gNumCollideEmitters[rider->AIIndex] < 3;
}
#endif

INCLUDE_ASM("object/railmannode", update__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::update()
{
    if ((Instance->m_iFlags & (INST_GROUP_ACTIVE | INST_STOPPED)) != INST_GROUP_ACTIVE) {
        delete this;
        return;
    }
    Effect.update();
    if (Effect.Duration <= 0.0f) {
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
void cCollideEmitterNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxTypeObjNode::writeToReplayFrame(frame);
    cCollideEmitterNodeState* state = this;
    state->StateSize = sizeof(cCollideEmitterNodeState);
    state->StateMarker = kStateMarker_CollideEmitterNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cCollideEmitterNodeState));
    writeReplayInstance(frame, Instance, frame);
    writeReplayEmitterData(frame, reinterpret_cast<char*>(ParticleData), frame);
    Effect.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/railmannode", __10cMovieNodeiP15tInstanceRecordP13tMakeNodeData);
#ifdef SKIP_ASM
cMovieNode::cMovieNode(const int bucket, tInstanceRecord* inst, tMakeNodeData* data)
    : cControllerNode(bucket, ATYPE_MOVIE, inst)
{
    openMovie();
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
}
#endif

INCLUDE_ASM("object/railmannode", __10cMovieNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMovieNode::cMovieNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    openMovie();
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
}
#endif

INCLUDE_ASM("object/railmannode", openMovie__10cMovieNode);
#ifdef SKIP_ASM
// Descriptive name: a venue kept inside a range.
static inline int clampVenue(int venue, int low, int high)
{
    return venue < low ? low : (venue > high ? high : venue);
}

// Opens the movie of the venue; those without one of their own share a movie.
void cMovieNode::openMovie()
{
    cVideoStreamMan* man = cAppMan::TheAppMan->Game->VideoStreamMan;
    char path[64];
    int venue = clampVenue(gGameData.Roster.Course, 0, kVenueFe);
    switch (venue) {
    case kVenueGaribaldi:
        strcpy(path, "data/video/jgari");
        break;
    case kVenueSnowdream:
        strcpy(path, "data/video/jsnow");
        break;
    case kVenueElysiumAlps:
        strcpy(path, "data/video/jelysium");
        break;
    case kVenueMesablanca:
        strcpy(path, "data/video/jmesa");
        break;
    case kVenueMerquryCity:
        strcpy(path, "data/video/jmerquer");
        break;
    case kVenueAlohaIceJam:
        strcpy(path, "data/video/jaloha");
        break;
    case kVenuePipedream:
        strcpy(path, "data/video/jpipe");
        break;
    case kVenueTokyoMegaplex:
        strcpy(path, "data/video/jmegaple");
        break;
    case kVenueAlaska:
        strcpy(path, "data/video/jalaska");
        break;
    case kVenueUntracked:
    case kVenueBigAirDome:
    case kVenueTrickTutorial:
    case kVenueFe:
    default:
        strcpy(path, "data/video/jumbo");
        break;
    }
    libc__strcat(path, ".sss");
    Stream = man->OpenFile(path, 128, 64, 1, 15); // 128 by 64 pixels, looped, 15 frames a second
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cMovieNode);
#ifdef SKIP_ASM
cMovieNode::~cMovieNode()
{
    cAppMan::TheAppMan->Game->VideoStreamMan->releaseStream(Stream);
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
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int material = cAppMan::TheAppMan->Game->VideoStreamMan->getMaterial(Stream);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->RenderModel(Instance->m_Model,
                          reinterpret_cast<const tMaterialBlockRecord*>(material), Instance->m_fmTransform,
                          Instance->LightMats, 0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cMovieNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMovieNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodei);
#ifdef SKIP_ASM
cRailManNode::cRailManNode(const int bucket) : cBxSortObjNode(bucket, ATYPE_RAILMAN)
{
    ActiveNode = this;
    for (int i = 0; i < MAX_SWITCHED_RAILS; i++) {
        RailInfo[i].IsOn = 0;
        RailInfo[i].Rail = -1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// Restores the tracked rails from the replay and applies each one's state again.
cRailManNode::cRailManNode(const int bucket, cBxReplayFrame* frame) : cBxSortObjNode(bucket, frame)
{
    ActiveNode = this;
    frame->read(reinterpret_cast<char*>(RailInfo), sizeof(RailInfo));
    for (int i = 0; i < MAX_SWITCHED_RAILS; i++) {
        if (RailInfo[i].Rail != -1) {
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
    getRail(&gCourseData.Resolver.RefMan, RailInfo[index].Rail); // the original looks it up here too
    if (RailInfo[index].IsOn) {
        getRail(&gCourseData.Resolver.RefMan, RailInfo[index].Rail)->m_iFlags |= RAIL_ON;
    } else {
        getRail(&gCourseData.Resolver.RefMan, RailInfo[index].Rail)->m_iFlags &= ~RAIL_ON;
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cRailManNode);
#ifdef SKIP_ASM
cRailManNode::~cRailManNode()
{
    for (int i = 0; i < MAX_SWITCHED_RAILS; i++) {
        if (RailInfo[i].Rail != -1) {
            tSplineRecord* rail = getRail(&gCourseData.Resolver.RefMan, RailInfo[i].Rail);
            unsigned int flags = rail->m_iFlags;
            rail->m_iFlags = (flags & RAIL_START_FLAGS) | (flags >> RAIL_START_SHIFT);
        }
    }
    ActiveNode = 0;
}
#endif

INCLUDE_ASM("object/railmannode", addRail__12cRailManNodeii);
#ifdef SKIP_ASM
// Sets whether a rail is on, listing it first if the manager doesn't track it yet.
void cRailManNode::addRail(int id, int enable)
{
    if (ActiveNode == 0) {
        new ("RailMan", MEMF_POOL) cRailManNode(kBucket_Objects);
    }
    int slot = -1;
    for (int i = 0; i < MAX_SWITCHED_RAILS; i++) {
        if (slot == -1) {
            if (ActiveNode->RailInfo[i].Rail == -1) {
                slot = i;
            }
        }
        if (ActiveNode->RailInfo[i].Rail == id) {
            ActiveNode->RailInfo[i].IsOn = enable;
            ActiveNode->applyRailState(i);
            return;
        }
    }
    if (slot != -1) {
        ActiveNode->RailInfo[slot].Rail = id;
        ActiveNode->RailInfo[slot].IsOn = enable;
        ActiveNode->applyRailState(slot);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cRailManNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailManNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxSortObjNode::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(RailInfo), sizeof(RailInfo));
}
#endif

INCLUDE_ASM("object/railmannode", _GLOBAL_$I$__11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC14tIntersectInfoP15tMakeRollerData);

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

INCLUDE_RODATA("object/railmannode", D_0036DDF0);

INCLUDE_ASM("object/railmannode", __tf11cZBoostNode);

INCLUDE_ASM("object/railmannode", setTubeEnd__17cTubeEndBoostNodeii);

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

INCLUDE_ASM("object/railmannode", wakeUp__11cRollerNode);

INCLUDE_ASM("object/railmannode", goIdle__11cRollerNode);

INCLUDE_ASM("object/railmannode", isIdle__11cRollerNode);

INCLUDE_ASM("object/railmannode", getElast__11cRollerNode);

INCLUDE_ASM("object/railmannode", getMass__11cRollerNode);

INCLUDE_ASM("object/railmannode", getSphereTree__11cRollerNode);

INCLUDE_ASM("object/railmannode", loseFocus__11cRollerNode);

INCLUDE_RODATA("object/railmannode", D_0036DEE0);

INCLUDE_ASM("object/railmannode", __tf11cRollerNode);

INCLUDE_ASM("object/railmannode", func_00149EE8__FPvP6t4vect);

INCLUDE_ASM("object/railmannode", func_00149EF0__FR8t4MatrixRC8t4Vector);

INCLUDE_ASM("object/railmannode", func_00149EF8__FPC20tObjectUnknown149EF8i);

INCLUDE_ASM("object/railmannode", func_00149F08__FRC5tquatT0);

INCLUDE_ASM("object/railmannode", func_00149FD8__FRC8t4Vectorf);

INCLUDE_ASM("object/railmannode", func_0014A008__FRC8t3Vectorf);

INCLUDE_ASM("object/railmannode", func_0014A038__FR8t4VectorRC8t4Vector);

INCLUDE_ASM("object/railmannode", __builtin_vec_delete);

INCLUDE_ASM("object/railmannode", func_0014A080__FPv);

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

INCLUDE_ASM("object/railmannode", __tf15cRigidBodyState);

INCLUDE_ASM("object/railmannode", func_0014AA60);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "object/railmannode.h"

int gTubeEnds[6] = { 0 };
float bendtable[8] = { 0.0f, 0.38267f, 0.7071f, 0.92387f, 0.92387f, 0.7071f, 0.38267f, 0.0f };
int gCrowdTexturesLoaded = 0;
int kCrowdAnimMaterials[NUM_CROWD_ANIMS][NUM_CROWD_ANIM_FRAMES] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 0, 1, 2, 3, 2, 1, 0, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 6, 5, 4, 3, 2, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 5, 4, 3, 2, 1 },
};
unsigned int kCrowdPauseChance[MAX_CROWD_EXCITEMENT + 1] = { 256, 0, 50, 100, 200, 100, 50, 0 };
int gNumCollideEmitters[6] = { 0 };
cRailManNode* cRailManNode::ActiveNode = 0;
tMaterialRecord gCrowdMaterials[NUM_CROWD_TEXTURES] = { { 0 } };

tUVScrollModelUse gUVScrollModelUses[MAX_UV_SCROLL_MODELS] = { { 0 } };
