#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "object/rigidbody.h"
#include "object/nodereplay.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("object/rollermodifier", __10cRigidBody);
#ifdef SKIP_ASM
cRigidBody::cRigidBody()
{
}
#endif

INCLUDE_ASM("object/rollermodifier", setW__10cRigidBodyRC8t4Vector);
#ifdef SKIP_ASM
// Sets the angular velocity and the angular momentum that gives it: L = MOI * W (SSX 3's).
void cRigidBody::setW(const t4Vector& w)
{
    AngVel = w;
    t3Matrix moi = InvMOI;
    moi.invert();
    BodyUnknown60 = t4Vector(asVector3(moi * AngVel), 0.0f);
}
#endif

INCLUDE_ASM("object/rollermodifier", updateImplicit__10cRigidBody);
#ifdef SKIP_ASM
// The velocities from the momenta: V = P / M and W = InvMOI * L (SSX 3's). A body spins at 7.5 pi a second at most.
void cRigidBody::updateImplicit()
{
    Vel = InvM * BodyUnknown50;
    AngVel = t4Vector(asVector3(InvMOI * BodyUnknown60), 0.0f);
    float spin = ~AngVel;
    if (spin > 7.5f * 3.14159265f) {
        float scale = 7.5f * 3.14159265f / spin;
        AngVel *= scale;
        BodyUnknown60 *= scale;
    }
}
#endif

INCLUDE_ASM("object/rollermodifier", stepMotion__10cRigidBodyfRC8t4VectorT2);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
// Moves the body on by dt: position and rotation by the velocities, the momenta by the force and torque (SSX 3's).
void cRigidBody::stepMotion(float dt, const t4Vector& force, const t4Vector& torque)
{
    Pose.P += Vel * dt;
    Pose.Q += Pose.Q.deriv(AngVel) * dt;
    Pose.Q.normalize();
    BodyUnknown50 += force * dt;
    BodyUnknown60 += torque * dt;
}
#endif

INCLUDE_ASM("object/rollermodifier", rigidImpact__10cRigidBodyffRC8t4VectorT3);
#ifdef SKIP_ASM
// An impulse against the sliding at the hit point (friction), then one along the normal that turns the approach
// speed round, scaled by elastic (SSX 3's).
void cRigidBody::rigidImpact(float elastic, float friction, const t4Vector& hitP, const t4Vector& hitN)
{
    t4Vector r = hitP - Pose.P;
    t4Vector v = pointVelocity(hitP);
    float vn = v * hitN;
    if (friction != 0.0f) {
        t4Vector vt = v - vn * hitN;
        float lv = ~vt;
        t4Vector vtn = vt / lv;
        float t = vtn * ((getInvMOI() * (r % vtn)) % r);
        float impulse = -friction * lv / (getInvM() + t);
        t4Vector f = impulse * vtn;
        applyImpulse(r, f);
        v = pointVelocity(hitP);
        vn = v * hitN;
        if (vn > 0.0f) {
            return;
        }
    }
    float t = hitN * ((getInvMOI() * (r % hitN)) % r);
    float impulse = -(elastic + 1.0f) * vn / (getInvM() + t);
    t4Vector force = impulse * hitN;
    applyImpulse(r, force);
}
#endif

INCLUDE_ASM("object/rollermodifier", applyImpulse__10cRigidBodyRC8t4VectorT1);
#ifdef SKIP_ASM
// Adds an impulse at pos (relative to the centre of mass) to the momenta and brings the velocities up to date.
void cRigidBody::applyImpulse(const t4Vector& pos, const t4Vector& impulse)
{
    BodyUnknown50 += impulse;
    BodyUnknown60 += pos % impulse;
    Vel = InvM * BodyUnknown50;
    AngVel = t4Vector(asVector3(InvMOI * BodyUnknown60), 0.0f);
}
#endif

INCLUDE_ASM("object/rollermodifier", writeToReplayFrame__10cRigidBodyP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRigidBody::writeToReplayFrame(cBxReplayFrame* data)
{
    StateSize = sizeof(cRigidBodyState);
    StateMarker = 0xDEADBF17;
    data->write(reinterpret_cast<char*>(static_cast<cRigidBodyState*>(this)), sizeof(cRigidBodyState));
}
#endif

INCLUDE_ASM("object/rollermodifier", readFromReplayFrame__10cRigidBodyP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRigidBody::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRigidBodyState*>(this)), sizeof(cRigidBodyState));
}
#endif

INCLUDE_ASM("object/rollermodifier", _GLOBAL_$I$__10cRigidBody);

INCLUDE_ASM("object/rollermodifier", func_00154540);

INCLUDE_ASM("object/rollermodifier", func_00154548);

INCLUDE_ASM("object/rollermodifier", func_00154578);
