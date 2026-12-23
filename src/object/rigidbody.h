// Descriptive file name (the real one isn't known).
#ifndef OBJECT_RIGIDBODY_H
#define OBJECT_RIGIDBODY_H

#include "math/matrix.h"
#include "math/matrix3.h"
#include "math/quat.h"
#include "math/vector.h"

class cBxReplayFrame;

// A position and a rotation (SSX 3 name).
struct tPose {
    tPose() {}
    tPose(const t4Matrix& m); // 0x002504F0
    tPose(const t4Vector& p, const tquat& q) : Q(q) { P = p; }
    t4Matrix func_00250428() const; // as a matrix

    /* 0x00 */ t4Vector P;
    /* 0x10 */ tquat Q;
};

// A rigid body's saved state (RTTI name). Size 0x90. Pose is SSX 3's name; Vel and AngVel are
// descriptive names for SSX 3's V and W.
class cRigidBodyState {
public:
    /* 0x00 */ int StateSize; // 0x90 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF17 when written
    /* 0x08 */ float InvM;       // PSP name
    /* 0x0C */ t3Matrix InvMOI; // PSP name
    /* 0x30 */ tPose Pose;
    /* 0x50 */ t4Vector BodyUnknown50; // the velocity times the mass
    /* 0x60 */ t4Vector BodyUnknown60; // the angular velocity times the inertia
    /* 0x70 */ t4Vector Vel;
    /* 0x80 */ t4Vector AngVel;
};

class cRigidBody : public cRigidBodyState {
public:
    cRigidBody();
    void func_00110830(const t4Vector& offset); // moves the body
    void setW(const t4Vector& w); // PSP name
    // Bounces the body off a surface at a point with the given normal (PSP name).
    void rigidImpact(float elastic, float friction, const t4Vector& hitP, const t4Vector& hitN);
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);
    void applyImpulse(const t4Vector& pos, const t4Vector& impulse); // PSP name; pos is relative to the centre of mass

    void updateImplicit(); // SSX 3's name: the velocities from the momenta
    // SSX 3's name: moves the body on by dt, with a force and a torque on it.
    void stepMotion(float dt, const t4Vector& force, const t4Vector& torque);

    // SSX 3's inline functions (PSP names).
    void setPose(const tPose& pose) { Pose = pose; }
    void setM(float m) { InvM = 1.0f / m; }
    float getInvM() const { return InvM; }
    float getM() const { return InvM == 0.0f ? -1.0f : 1.0f / InvM; }
    float getKineticEnergy() const { return Vel * BodyUnknown50 + AngVel * BodyUnknown60; }
    void setInvMOI(const t3Matrix& m) { InvMOI = m; }
    void setP(const t4Vector& p)
    {
        BodyUnknown50 = p;
        Vel = p * InvM;
    }
    void setL(const t4Vector& l)
    {
        BodyUnknown60 = l;
        AngVel = t4Vector(
            reinterpret_cast<const t3Vector&>(static_cast<const t4Vector&>(InvMOI * BodyUnknown60)), 0.0f);
    }
    void setV(const t4Vector& v)
    {
        BodyUnknown50 = v / InvM;
        Vel = v;
    }
    // SSX 3's inline functions.
    // getInvMOI, getP and getW: descriptive names, after setInvMOI, setP and setW.
    const t3Matrix& getInvMOI() const { return InvMOI; }
    const t4Vector& getP() const { return BodyUnknown50; }
    const t4Vector& getL() const { return BodyUnknown60; }
    const t4Vector& getV() const { return Vel; }
    const t4Vector& getW() const { return AngVel; }
    // Descriptive name: the velocity of the body's point at p.
    t4Vector pointVelocity(const t4Vector& p) const { return Vel + AngVel % (p - Pose.P); }
};

#endif /* OBJECT_RIGIDBODY_H */
