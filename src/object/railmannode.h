#ifndef OBJECT_RAILMANNODE_H
#define OBJECT_RAILMANNODE_H

#include "replay/recordheader.h"
#include "math/vector2.h"
#include "render/particle.h"
#include "common.h"
#include "math/matrix3.h"
#include "object/counternode.h"
#include "object/keyframeanim.h"
#include "ai/airefman.h"
#include "object/nodereplay.h"
#include "object/broadphasebox.h"
#include "intersect/tree.h"
#include "math/vector2.h"
#include "object/materialrecord.h"
#include "object/rigidbody.h"
#include "video/videostreamman.h"

class cBoarder;
class cGridMesh;

// A particle effect's parameters (SSX 3's tParticleData, which adds three members at the end; PSP names). Size 0xCC.
struct tParticleData {
    /* 0x00 */ int NumParticles;
    /* 0x04 */ int NumBlur;
    /* 0x08 */ float Duration; // negative plays forever
    /* 0x0C */ float Damp;
    /* 0x10 */ float Size;
    /* 0x14 */ float Life;
    /* 0x18 */ float SizeR;
    /* 0x1C */ float LifeR;
    /* 0x20 */ float BlurStep;
    /* 0x24 */ float OffX;
    /* 0x28 */ float OffY;
    /* 0x2C */ float OffZ;
    /* 0x30 */ float R0X;
    /* 0x34 */ float R0Y;
    /* 0x38 */ float R0Z;
    /* 0x3C */ float R1X;
    /* 0x40 */ float R1Y;
    /* 0x44 */ float R1Z;
    /* 0x48 */ float VelX;
    /* 0x4C */ float VelY;
    /* 0x50 */ float VelZ;
    /* 0x54 */ float R0VX;
    /* 0x58 */ float R0VY;
    /* 0x5C */ float R0VZ;
    /* 0x60 */ float R1VX;
    /* 0x64 */ float R1VY;
    /* 0x68 */ float R1VZ;
    /* 0x6C */ float R2VX;
    /* 0x70 */ float R2VY;
    /* 0x74 */ float R2VZ;
    /* 0x78 */ float ForceX;
    /* 0x7C */ float ForceY;
    /* 0x80 */ float ForceZ;
    /* 0x84 */ float StartColA;
    /* 0x88 */ float StartColR;
    /* 0x8C */ float StartColG;
    /* 0x90 */ float StartColB;
    /* 0x94 */ float EndColA;
    /* 0x98 */ float EndColR;
    /* 0x9C */ float EndColG;
    /* 0xA0 */ float EndColB;
    /* 0xA4 */ float R0A;
    /* 0xA8 */ float R0R;
    /* 0xAC */ float R0G;
    /* 0xB0 */ float R0B;
    /* 0xB4 */ float R1A;
    /* 0xB8 */ float R1R;
    /* 0xBC */ float R1G;
    /* 0xC0 */ float R1B;
    /* 0xC4 */ int TextureId;
    /* 0xC8 */ int BlendMode;
};

// The words every script's node data starts with (descriptive name).
struct tMakeNodeData {
    /* 0x00 */ char Unknown00[0xC];
};

// What a script asks for to make a particle or emitter node (descriptive name).
struct tMakeParticleData : tMakeNodeData, tParticleData {
};

// The same effect is embedded at the end of all three emitter types. Only the fields used
// by signal handling and replay are known.
// descriptive name
class tNodeEffect {
public:
    tNodeEffect();
    ~tNodeEffect();
    void func_001D8490(const t4Matrix& transform, const tParticleData* data); // sets the effect up
    void func_001D8AC8(float value);
    void func_001D8B20();
    void func_001D8BC8();
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x000 */ float Unknown00;
    /* 0x004 */ int TextureId; // this and BlendMode are SSX 3's names (cStaticEmitter)
    /* 0x008 */ int BlendMode;
    /* 0x00C */ char Unknown0C[4];
    /* 0x010 */ tParticleEmitter Emitter;
    /* 0x150 */ tBoundBox BoundBox;
};

// Keeps the rails of the loaded sections. Only what decompiled code uses is declared; the virtuals are not
// declared yet (cBxSortObjNode in retail has about 90 slots, and the functions below are some of them).
// One rail the rail manager tracks. Size 0x4.
struct tRailInfo {
    /* 0x0 */ short Unknown0; // -1 when the slot is free
    /* 0x2 */ short Unknown2;
};

// What a rail's id leads to in the game's table of reference-counted objects (the unnamed D_00346488); only the
// flags are used. Size 0x28.
struct tRailResource {
    /* 0x00 */ char Unknown00[0x18];
    /* 0x18 */ int Flags;
    /* 0x1C */ char Unknown1C[8];
    /* 0x24 */ int Unknown24; // from the script file
};
tRailResource* func_002609B0(cAIUnknownRefMan* man, int id);

void func_00149198();
void func_001458E0(); // loads the crowd's pictures and gives every crowd instance a random one

// The crowd's 16 materials, one per picture of data/textures/crowd.ssh.
extern tMaterialRecord D_0031D4B8[16];
extern int D_0031D370;
void func_00145AE8();

class cRailManNode : public cBxSortObjNode {
public:
    cRailManNode(const int bucket);
    cRailManNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailManNode();
    void writeToReplayFrame(cBxReplayFrame* data);
    void func_00148ED8(int index);
    static void addRail(int id, int enable);

    /* 0x28 */ tRailInfo RailInfo[128];

    static cRailManNode* ActiveNode;
};

// What hits a node (SSX 3's, with the PSP names).
struct tCollideInfo {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ t4Vector Direct;
    /* 0x20 */ t4Vector Reflect;
    /* 0x30 */ float Vel;
};

// A cracked node's saved state, written to the replay as one block. Size 0x14.
class cCrackedNodeState {
public:
    /* 0x00 */ int StateSize; // 0x14 when written
    /* 0x04 */ int StateMarker; // 0xDEADBEFF when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ float StateUnknown10;
};

// A node that moves pieces of the world. RTTI lists cCrackedNodeState before cControllerNode, but as in
// cCounterNode the controller node comes first in the layout.
// A flip of texture frames on a world instance (RTTI name; SSX 3's cTexFlipModifier does the same job). The nodes
// that flip textures embed one. Not much of it is known. Size 0x278.
class cTexFlip {
public:
    cTexFlip();
    virtual ~cTexFlip();
    void func_00142AF0(tInstanceRecord* inst, int texIndex);
    void setupMaterialRecords();
    int getNumTextures() const { return NumTexFlipMaterials; } // SSX 3's name
    void func_00142C78(int index);
    void func_00142DA8();

    /* 0x000 */ tInstanceRecord* Instance;
    /* 0x004 */ int TexIndex;
    /* 0x008 */ int NumMaterials;
    /* 0x00C */ int NumTexFlipMaterials;
    /* 0x010 */ tTexFlipMaterialBlockRecord MaterialBlock;
};

// What a script asks for to make a cracked node (descriptive name).
struct tMakeCrackedData : tMakeNodeData {
    /* 0x0C */ float Time; // seconds
    /* 0x10 */ float Unknown10;
};

class cCrackedNode : public cControllerNode, public cCrackedNodeState {
public:
    cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tCollideInfo* collide);
    cCrackedNode(const int bucket, cBxReplayFrame* data);
    virtual ~cCrackedNode();
    virtual void update();
    virtual void func_0017DF00(); // SSX 3's render
    virtual void func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void func_00145808(const tCollideInfo* collide);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    void expire(const bool runscript);
    void loseFocus();

    /* 0x40 */ cTexFlip Unknown40;
};

// The RTTI lists no base; the vtable and the type-info function name cBxTypeObjNode.
class cEmitterNode : public cBxTypeObjNode {
public:
    cEmitterNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data);
    cEmitterNode(const int bucket, cBxReplayFrame* data);
    virtual ~cEmitterNode();
    virtual void update();
    virtual void func_0017DF00(); // SSX 3's render
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x18 */ tInstanceRecord* Unknown18;
    /* 0x1C */ tMakeParticleData* Unknown1C;
    /* 0x20 */ tNodeEffect Effect;
};

// How a camera node plays an animation (descriptive name). Times are in frames; below zero for the animation's end.
struct tCameraNodeData {
    /* 0x00 */ float Start;
    /* 0x04 */ float End;
    /* 0x08 */ float Speed;
    /* 0x0C */ int Reverse; // 1 to play from the end
    union {
        /* 0x10 */ int Animation; // its index
        /* 0x10 */ char* Name; // its name, for the constructor without script data
    };
};

// What a script asks for to make a camera node (descriptive name).
struct tMakeCameraHeader {
    /* 0x00 */ char Unknown00[8];
};
struct tMakeCameraData : tMakeCameraHeader, tCameraNodeData {
};

// Descriptive name: the animation a camera node plays, as the course data keeps it.
struct tCameraAnimation {
    /* 0x00 */ char Unknown00[0x50];
    /* 0x50 */ float Length; // frames
    /* 0x54 */ tAnimRecord* Record;
};

// A camera node's state (RTTI name). Size 0xAC.
class cCameraNodeState {
public:
    ~cCameraNodeState();
    void func_00149338(float& focalLength) const;
    void func_00149348(t3Vector& angles) const;
    void func_00149380(t4Vector& position) const;

    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ float Start; // seconds
    /* 0x0C */ float End;
    /* 0x10 */ float Speed; // seconds a tick
    /* 0x14 */ float Time;
    /* 0x18 */ int Finished;
    /* 0x1C */ cCamAnimFrame Frame;
};

// A node that plays a camera animation (RTTI: cCameraNodeState, cBxTypeObjNode).
class cCameraNode : public cCameraNodeState, public cBxTypeObjNode {
public:
    cCameraNode(const int bucket, tMakeCameraData* data);
    cCameraNode(const int bucket, const tCameraNodeData* params);
    virtual ~cCameraNode();
    virtual void update();
    virtual void func_0017DF00();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    virtual void func_00148550(); // updates the frame to Time
    void func_00148350(const tCameraNodeData* params); // starts the animation

    /* 0xC4 */ tCameraAnimation* Animation;
};

// What a script asks for to make a debounce node (SSX 3's tMakeDebounceData; only the time is used so far).
struct tMakeDebounceData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Time;
};

// A node that ignores further collisions for a while (SSX 3 cDebounceNode; Tricky's has no type). Its
// RTTI lists no state class.
class cDebounceNode : public cControllerNode {
public:
    virtual ~cDebounceNode();
    cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data);
    cDebounceNode(const int bucket, cBxReplayFrame* data);
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ int Life; // timer ticks left; expires at 0
};

// The classes below are the other node classes of this file. Their bases are from the __tf functions the
// vtables name (cZBoostNode and the others derive from cControllerNode, the tube-end and random boost nodes from
// cBoostNode, cUVScrollTexFlipNode from cUVScrollNode). Only what decompiled code uses is declared.

t4Vector& func_001108D0(t4Vector& a, const t4Vector& b); // a += b, out of line

inline t4Vector operator-(const t4Vector& a) { return -1.0f * a; } // SSX 3's

// A quaternion, real part first (PSP name; tBoarderQuaternion in ai/boarderhandler.h is the same thing).
struct tquat {
    tquat() {}
    tquat(float w, float x, float y, float z)
    {
        W = w;
        V.Vector.X = x;
        V.Vector.Y = y;
        V.Vector.Z = z;
    }
    tquat& operator=(const tquat& q)
    {
        V.Vector.X = q.V.Vector.X;
        V.Vector.Y = q.V.Vector.Y;
        V.Vector.Z = q.V.Vector.Z;
        W = q.W;
        return *this;
    }
    // Scales it to unit length, or makes it no rotation when it is all zero (PSP name).
    void normalize()
    {
        float length = EA::Math::fSqrt(V.Vector.X * V.Vector.X + V.Vector.Y * V.Vector.Y + V.Vector.Z * V.Vector.Z + W * W);
        if (length != 0.0f) {
            float scale = 1.0f / length;
            W *= scale;
            V.Vector.X *= scale;
            V.Vector.Y *= scale;
            V.Vector.Z *= scale;
        } else {
            W = 1.0f;
        }
    }
    // Turns it by an angle about a unit axis (PSP name).
    inline void rotate(const t4Vector& axis, float angle);
    // The same turn applied on the left (PSP name).
    inline void prerotate(const t4Vector& axis, float angle);
    void rotateto(const t4Vector& from, const t4Vector& to); // 0x00250728 (PSP name)
    void prerotateto(const t4Vector& from, const t4Vector& to); // 0x002508B8 (PSP name)
    // A vector rotated by it (PSP name).
    t3Vector xform(const t3Vector& v) const
    {
        t3Vector cross = V % v;
        t3Vector cross2 = V % cross;
        return v + func_00102F80(cross, W + W) + func_00102F80(cross2, 2.0f);
    }
    // The same with w = 0 (SSX 3's).
    t4Vector xform(const t4Vector& v) const { return t4Vector(xform(reinterpret_cast<const t3Vector&>(v)), 0.0f); }
    // The rotation as a matrix, moved to offset (SSX 3's tquat::matrix and tPose::matrix).
    void matrix(t4Matrix& m, const t4Vector& offset) const
    {
        m.Rows[3].Vector.X = 0.0f;
        m.Rows[3].Vector.Y = 0.0f;
        m.Rows[3].Vector.Z = 0.0f;
        m.Rows[3].Vector.W = 1.0f;
        m.Rows[3] = offset;
        float x2 = V.Vector.X + V.Vector.X;
        float y2 = V.Vector.Y + V.Vector.Y;
        float z2 = V.Vector.Z + V.Vector.Z;
        float xx = V.Vector.X * x2;
        float xy = V.Vector.X * y2;
        float xz = V.Vector.X * z2;
        float yy = V.Vector.Y * y2;
        float yz = V.Vector.Y * z2;
        float zz = V.Vector.Z * z2;
        float wx = W * x2;
        float wy = W * y2;
        float wz = W * z2;
        m.Rows[0].Vector.X = 1.0f - yy - zz;
        m.Rows[1].Vector.X = xy - wz;
        m.Rows[2].Vector.X = xz + wy;
        m.Rows[0].Vector.Y = xy + wz;
        m.Rows[1].Vector.Y = 1.0f - xx - zz;
        m.Rows[2].Vector.Y = yz - wx;
        m.Rows[0].Vector.Z = xz - wy;
        m.Rows[1].Vector.Z = yz + wx;
        m.Rows[2].Vector.Z = 1.0f - xx - yy;
        m.Rows[0].Vector.W = 0.0f;
        m.Rows[1].Vector.W = 0.0f;
        m.Rows[2].Vector.W = 0.0f;
    }
    void matrix(t4Matrix& m) const
    {
        float x2 = V.Vector.X + V.Vector.X;
        float y2 = V.Vector.Y + V.Vector.Y;
        float z2 = V.Vector.Z + V.Vector.Z;
        float xx = V.Vector.X * x2;
        float xy = V.Vector.X * y2;
        float xz = V.Vector.X * z2;
        float yy = V.Vector.Y * y2;
        float yz = V.Vector.Y * z2;
        float zz = V.Vector.Z * z2;
        float wx = W * x2;
        float wy = W * y2;
        float wz = W * z2;
        m.Rows[0].Vector.X = 1.0f - yy - zz;
        m.Rows[1].Vector.X = xy - wz;
        m.Rows[2].Vector.X = xz + wy;
        m.Rows[0].Vector.Y = xy + wz;
        m.Rows[1].Vector.Y = 1.0f - xx - zz;
        m.Rows[2].Vector.Y = yz - wx;
        m.Rows[0].Vector.Z = xz - wy;
        m.Rows[1].Vector.Z = yz + wx;
        m.Rows[2].Vector.Z = 1.0f - xx - yy;
        m.Rows[3].Vector.X = 0.0f;
        m.Rows[3].Vector.Y = 0.0f;
        m.Rows[3].Vector.Z = 0.0f;
        m.Rows[3].Vector.W = 1.0f;
        m.Rows[0].Vector.W = 0.0f;
        m.Rows[1].Vector.W = 0.0f;
        m.Rows[2].Vector.W = 0.0f;
    }

    /* 0x0 */ float W;
    /* 0x4 */ t3Vector V;
};
tquat func_00102E80(const tquat& a, const tquat& b); // the product a * b
void func_00250C10(float angle, float* sine, float* cosine);

inline void tquat::rotate(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00250C10(angle * 0.5f, &sine, &cosine);
    tquat rotation(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z);
    *this = func_00102E80(*this, rotation);
}
inline void tquat::prerotate(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00250C10(angle * 0.5f, &sine, &cosine);
    *this = func_00102E80(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z), *this);
}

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

// A roller node's saved state. Size 0x90.
class cRollerNodeState {
public:
    /* 0x00 */ int StateSize; // 0x90 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF05 when written
    /* 0x08 */ float StateUnknown08;
    /* 0x0C */ float Mass;             // PSP name
    /* 0x10 */ float Elast;            // PSP name
    /* 0x14 */ float ViscousDrag;      // PSP name
    /* 0x18 */ float ContactElastic;   // PSP name
    /* 0x1C */ float ContactFriction;  // PSP name
    /* 0x20 */ float StopContactSpeed; // PSP name
    /* 0x24 */ float Life;             // PSP name
    /* 0x28 */ float HitFrequency;     // PSP name
    /* 0x30 */ t4Vector StateUnknown30;
    /* 0x40 */ t3Matrix InvBodyMOI; // PSP name
    /* 0x64 */ char StateUnknown64[0xC];
    /* 0x70 */ t4Vector StateUnknown70; // the instance's origin from the body's centre
    /* 0x80 */ int StateUnknown80; // a flag
    /* 0x84 */ char StateUnknown84[0xC];
};

struct tMakeRollerData;

// What a roller starts with (SSX 3's tAddRollerData has the mass and the elasticity). Size 0x24 or more.
struct tMakeRollerData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Mass;
    /* 0x10 */ float Elast;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ float VelocityX; // with no velocity the hit sets it off
    /* 0x1C */ float VelocityY;
    /* 0x20 */ float VelocityZ;
};

// A node that rolls an instance (RTTI: cRollerNodeState, cControllerNode; SSX 3's cRollerModifier is the nearest
// class). Only what decompiled code uses is declared.
class cRollerNode : public cControllerNode, public cRigidBody, public cRollerNodeState {
public:
    cRollerNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* collide,
                const tScriptPose* end, tMakeRollerData* data);
    cRollerNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRollerNode();
    virtual void update();
    virtual void func_0017DF00(); // SSX 3's render
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual int func_0013B7D0();
    virtual void func_0013B7C8();
    virtual void func_0013B7C0();
    void expire(const bool runscript);
    virtual void loseFocus();
    // Sends it off with a velocity (nothing in SSX 3 is like it).
    void func_0013DBE8(t4Vector& velocity);
    // SSX 3's name: the hit of a rider that sets it off.
    void Collision(const tCollideInfo* info, const tScriptPose* intersect);
    tPose func_0013E6A0();                      // where the instance is
    void updateMOI();                           // SSX 3's name: turns the inverse inertia with the body
    void func_0013ED30(const t4Vector& offset); // moves the body, its spheres and its box
    void func_0013EDA8();                       // the hits with the terrain and the instances
    void func_0013F330(cControllerNode* node);  // the hit with another instance
    void func_0013F448(cBoarder* rider);        // set off by a rider, or by 0
    void func_0013F5C8(cRollerNode* other);     // the hit with another roller
    float func_00149E30();
    float func_00149E38();
    bxSphereTree* func_00149E40();

    /* 0x150 */ bxSphereTree Unknown150;
    /* 0x2A0 */ t4Vector Unknown2A0;
    /* 0x2B0 */ t4Vector Unknown2B0;
    /* 0x2C0 */ cBroadPhaseBox Unknown2C0;
};

// A timer node's saved state. Size 0x10.
class cTimerNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
};

// What a script asks for to make a timer node (descriptive name).
struct tMakeTimerData : tMakeNodeData {
    /* 0x0C */ float Unknown0C; // seconds
    /* 0x10 */ float Unknown10; // seconds
};

// A node that runs two timers (RTTI: cTimerNodeState, cControllerNode).
class cTimerNode : public cControllerNode, private cTimerNodeState {
public:
    virtual ~cTimerNode();
    cTimerNode(const int bucket, tInstanceRecord* inst, tMakeTimerData* data);
    cTimerNode(const int bucket, cBxReplayFrame* data);
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A rail node's saved state. Size 0x14.
class cRailNodeState {
public:
    /* 0x00 */ int StateSize; // 0x14 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF13 when written
    /* 0x08 */ int StateRail; // the id of the rail it switches (-1 for none)
    /* 0x0C */ int StateTime; // timer ticks until it expires
    /* 0x10 */ bool StateEnable; // whether it switches the rail on or off
};

// What a script asks for to make a rail node (descriptive name).
struct tMakeRailData : tMakeNodeData {
    /* 0x0C */ short Rail;
    /* 0x0E */ char Unknown0E[2];
    /* 0x10 */ int Enable;
    /* 0x14 */ float Time; // seconds
};

// A node that switches a rail on or off and expires (RTTI: cRailNodeState, cControllerNode).
class cRailNode : public cControllerNode, public cRailNodeState {
public:
    cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data);
    cRailNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailNode();
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    void func_001403C0(); // switches the rail on
    void func_00140400(); // switches it off
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A boost node's saved state. Size 0x40.
class cBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBEFA when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector Boost; // the direction it pushes
    /* 0x20 */ float MaxSpeed; // negative for type 2
    /* 0x24 */ float Drag; // below 0 the node drags instead of boosting
    /* 0x28 */ int BoostTime; // timer ticks
    /* 0x2C */ int Time;
    /* 0x30 */ int Type;
    /* 0x34 */ char StateUnknown34[0xC];
};

// What a script asks for to make a boost node (SSX 3's tMakeBoostData with the type a short at 0xC).
struct tMakeBoostData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ short Type;
    /* 0x10 */ float BoostTime;
    /* 0x14 */ float Drag;
    /* 0x18 */ float MaxSpeed;
    /* 0x1C */ float BoostX;
    /* 0x20 */ float BoostY;
    /* 0x24 */ float BoostZ;
};

// Size 0x100.
class cBoostNode : public cControllerNode, public cBoostNodeState {
public:
    cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data);
    cBoostNode(const int bucket, cBxReplayFrame* data);
    ~cBoostNode();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    // The names of slots 27 to 29 are SSX 3's.
    virtual void applyBoost(cBoarder* rider);
    virtual void boostStart();
    virtual void boostEnd();
    virtual void update();

    /* 0x70 */ cBroadPhaseBox Unknown70;
};

class cLapBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF0D when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ float StateMaxSpeed; // SSX 3's MaxSpeed and Drag (cBoostNode)
    /* 0x24 */ float StateDrag;
    /* 0x28 */ short StateUnknown28[6]; // Unknown114 of each rider when the node was made
    /* 0x34 */ short StateUnknown34[6]; // one for each rider
};

// What a script asks for to make a lap boost node (descriptive name).
struct tMakeLapBoostData : tMakeNodeData {
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float X;
    /* 0x18 */ float Y;
    /* 0x1C */ float Z;
};

class cLapBoostNode : public cControllerNode, public cLapBoostNodeState {
public:
    cLapBoostNode(const int bucket, tInstanceRecord* inst, tMakeLapBoostData* data);
    cLapBoostNode(const int bucket, cBxReplayFrame* data);
    ~cLapBoostNode();
    void expire(const bool runscript);
    virtual void loseFocus();
    virtual void update();
    virtual void func_0017DF00(); // SSX 3's render
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x70 */ cBroadPhaseBox Unknown70;
};

// A random boost node's saved state. Size 0x90.
class cRandomBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ t4Vector StateUnknown20[6]; // a float at the start of each, for each rider
    /* 0x80 */ char StateUnknown80[6];
    /* 0x86 */ char StateUnknown86[0xA];
};

// What a script asks for to make a random boost node (a boost node's data and a vector; descriptive name).
struct tMakeRandomBoostData : tMakeBoostData {
    /* 0x28 */ float X;
    /* 0x2C */ float Y;
    /* 0x30 */ float Z;
};

class cRandomBoostNode : public cBoostNode, private cRandomBoostNodeState {
public:
    virtual ~cRandomBoostNode();
    cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data);
    cRandomBoostNode(const int bucket, cBxReplayFrame* data);
    virtual void boostStart();
    virtual void boostEnd();
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyBoost(cBoarder* rider);
};

// Written to the replay after the node's own state: 0x18 bytes of an unnamed global.
extern int D_0031D338[6];

// A tube-end boost node's saved state. Size 0xC0.
class cTubeEndBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10[3];
    /* 0x40 */ t4Vector StateUnknown40[6]; // a float at the start of each, for each rider
    /* 0xA0 */ float StateUnknownA0[3];
    /* 0xAC */ char StateUnknownAC[6];
    /* 0xB2 */ char StateUnknownB2[0xE];
};

// What a script asks for to make a tube-end boost node (descriptive name).
struct tMakeTubeEndBoostData : tMakeBoostData {
    /* 0x28 */ float Unknown28[12];
};

class cTubeEndBoostNode : public cBoostNode, private cTubeEndBoostNodeState {
public:
    virtual ~cTubeEndBoostNode();
    cTubeEndBoostNode(const int bucket, tInstanceRecord* inst, tMakeTubeEndBoostData* data);
    cTubeEndBoostNode(const int bucket, cBxReplayFrame* data);
    virtual void boostStart();
    virtual void boostEnd();
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyBoost(cBoarder* rider);
};

class cZBoostNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF26 when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ float StateMaxSpeed; // SSX 3's MaxSpeed and Drag (cBoostNode)
    /* 0x24 */ float StateDrag;
    /* 0x28 */ char StateUnknown28[4];
    /* 0x2C */ float StateUnknown2C;
    /* 0x30 */ float StateUnknown30;
    /* 0x34 */ char StateUnknown34[6]; // whether each rider is being lifted
    /* 0x3A */ char StateUnknown3A[6];
};

// What a script asks for to make a Z boost node (descriptive name; Tricky only).
struct tMakeZBoostData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Drag;
    /* 0x10 */ float MaxSpeed;
    /* 0x14 */ float BoostX;
    /* 0x18 */ float BoostY;
    /* 0x1C */ float BoostZ;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
};

class cZBoostNode : public cControllerNode, public cZBoostNodeState {
public:
    cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data);
    cZBoostNode(const int bucket, cBxReplayFrame* data);
    ~cZBoostNode();
    virtual void update();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x70 */ cBroadPhaseBox Unknown70;
};

class cTexFlipNodeState {
public:
    /* 0x00 */ int StateSize; // 0x2C when written
    /* 0x04 */ int StateMarker; // 0xDEADBF1D when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ float StateUnknown10;
    /* 0x14 */ float StateUnknown14;
    /* 0x18 */ float StateUnknown18;
    /* 0x1C */ int StateUnknown1C; // the texture the flip starts at
    /* 0x20 */ int StateUnknown20;
    /* 0x24 */ int StateUnknown24;
    /* 0x28 */ int StateUnknown28;
};

// What a script asks for to make a texture flip node (descriptive name).
struct tMakeTexFlipData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int StartId; // below zero for a random start; -2 for ...
    /* 0x10 */ int Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
};

class cTexFlipNode : public cControllerNode, private cTexFlipNodeState {
public:
    virtual ~cTexFlipNode();
    virtual void func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data);
    cTexFlipNode(const int bucket, cBxReplayFrame* data);
    virtual void update();
    virtual void func_0017DF00(); // SSX 3's render
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x58 */ cTexFlip Unknown58;
    /* 0x2D0 */ bool Unknown2D0;
};

extern unsigned int D_0031D478[8]; // how likely a block pauses, of 256, by the crowd's state
extern int D_0031D378[4][16]; // the materials of the four animations

// The materials the crowd is drawn with, one for each block (descriptive name).
struct tCrowdBoxMaterialBlock {
    // Descriptive name: inlined in retail; written in place, func_00145E08 is 97.3%.
    void setMaterial(int i, tMaterialRecord* material) { Materials[i] = material; }

    /* 0x00 */ int NumMaterials;
    /* 0x04 */ tMaterialRecord* Materials[16];
};

class cCrowdBoxNodeState {
public:
    /* 0x00 */ int StateSize; // 0x14 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF00 when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ int StateUnknown10;
};

// What a script asks for to make a crowd box node (descriptive name; only two of its values are used so far).
struct tMakeCrowdBoxData {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
};

class cCrowdBoxNode : public cControllerNode, private cCrowdBoxNodeState {
public:
    virtual ~cCrowdBoxNode();
    virtual void update();
    cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data);
    cCrowdBoxNode(const int bucket, cBxReplayFrame* data);
    void func_00145C00();
    void func_00145E08();
    void func_0017DF00();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x40 */ tCrowdBoxMaterialBlock Materials;
    /* 0x84 */ int Unknown84[16];
    /* 0xC4 */ int UnknownC4[16];
};

class cMeshAnimNodeState {
public:
    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // 0xDEADBF10 when written
    /* 0x08 */ int StateLife; // ticks left (SSX 3's Life, in seconds there)
};
// What a script asks for to throw an instance's meshes about (SSX 3 names).
struct tMakeMeshAnimData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Type;
    /* 0x10 */ float Drag;
    /* 0x14 */ float Life; // seconds
    /* 0x18 */ float VelX;
    /* 0x1C */ float VelY;
    /* 0x20 */ float VelZ;
    /* 0x24 */ float DisperseX;
    /* 0x28 */ float DisperseY;
    /* 0x2C */ float DisperseZ;
    /* 0x30 */ float VelScale;
};
// SSX 3's names, but for the last members.
class cMeshAnimNode : public cControllerNode, public cMeshAnimNodeState {
public:
    cMeshAnimNode(const int bucket, tInstanceRecord* inst, tMakeMeshAnimData* data, const tCollideInfo* collide,
                  cControllerNode* parent);
    cMeshAnimNode(const int bucket, cBxReplayFrame* data);
    virtual ~cMeshAnimNode();
    virtual void update();
    virtual void func_0017DF00(); // SSX 3's render
    void loseFocus();
    void writeToReplayFrame(cBxReplayFrame* data);
    void init();

    /* 0x038 */ tquat Qrot[24]; // per-mesh rotations
    /* 0x1C0 */ t4Vector Axis[24];
    /* 0x340 */ float Angle[24];
    /* 0x3A0 */ t4Vector Disperse;
    /* 0x3B0 */ t4Vector InitVel;
    /* 0x3C0 */ t4Vector Pos[24];
    /* 0x540 */ t4Vector Vel[24];
    /* 0x6C0 */ t4Matrix* Unknown6C0; // an array it frees; its first position is where the light is taken
    /* 0x6C4 */ int Type;
    /* 0x6C8 */ float Drag;
    /* 0x6CC */ int Unknown6CC; // whether the meshes still move and draw
    /* 0x6D0 */ int Unknown6D0; // set once it has been in view; always drawn from then on
};

class cTrickTriggerNodeState {
public:
    /* 0x00 */ int StateSize; // 0x20 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF20 when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ int StateUnknown10;
    /* 0x14 */ int StateUnknown14; // the rider's index
    /* 0x18 */ int StateUnknown18;
    /* 0x1C */ int StateUnknown1C;
};

// What a script asks for to make a trick trigger node (descriptive name).
struct tMakeTrickTriggerData : tMakeNodeData {
    /* 0x0C */ short Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ float Time; // seconds
};

class cTrickTriggerNode : public cControllerNode, public cTrickTriggerNodeState {
public:
    cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data, cBoarder* rider);
    cTrickTriggerNode(const int bucket, cBxReplayFrame* data);
    ~cTrickTriggerNode();
    virtual void update();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x4C */ cBoarder* Unknown4C; // the rider
    /* 0x50 */ cBroadPhaseBox Unknown50;
};

// A collide emitter node's saved state. Size 0x40.
class cCollideEmitterNodeState {
public:
    /* 0x00 */ int StateSize; // 0x40 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF28 when written
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ t4Vector StateUnknown20;
    /* 0x30 */ int StateUnknown30;
    /* 0x34 */ char StateUnknown34[0xC];
};

// A node that makes emitters collide (RTTI: cCollideEmitterNodeState, cBxTypeObjNode; the state comes first in
// RTTI but after the node in the layout).
class cCollideEmitterNode : public cBxTypeObjNode, public cCollideEmitterNodeState {
public:
    cCollideEmitterNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tScriptPose* pose,
                        tMakeParticleData* data);
    cCollideEmitterNode(const int bucket, cBxReplayFrame* data);
    virtual ~cCollideEmitterNode();
    void update();
    void func_00148748(); // sets the effect up from the saved position and velocity
    void func_0017DF00();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x60 */ tInstanceRecord* Unknown60;
    /* 0x64 */ tMakeParticleData* Unknown64;
    /* 0x68 */ char Unknown68[8];
    /* 0x70 */ tNodeEffect Effect;
};

// A fence node's saved state. Size 0x1C.
class cFenceNodeState {
public:
    /* 0x00 */ int StateSize; // 0x1C when written
    /* 0x04 */ int StateMarker; // 0xDEADBF03 when written
    /* 0x08 */ float Force;
    /* 0x0C */ float ForceMax;
    /* 0x10 */ float ForceStep;
    /* 0x14 */ int NextPropTime; // timer ticks until the wave reaches the next fence
    /* 0x18 */ int PrevPropTime;
};

// What a script asks for to make a fence node (SSX 3's tMakeFenceData).
struct tMakeFenceData : tMakeNodeData {
    /* 0x0C */ int Type;
    /* 0x10 */ float Flexibility;
};

class cFenceNode : public cControllerNode, public cFenceNodeState {
public:
    virtual ~cFenceNode();
    cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, const tCollideInfo* collide);
    cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, bool next, float force);
    cFenceNode(const int bucket, cBxReplayFrame* data);
    void setupFence();
    void update();
    void makeNeighbour(tInstanceRecord* pInst, bool bNext);
    void neighbourCollide(bool bNext, float force);
    void updateGrid();
    void func_0017DF00();
    virtual void func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void setForce(float force);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x48 */ int Type; // from the script data
    /* 0x4C */ float Flexibility;
    /* 0x50 */ tMakeFenceData* FenceData;
    /* 0x54 */ cGridMesh* GridMesh;
    /* 0x58 */ t3Vector Unknown58[16]; // the grid's vertices (SSX 3's Verts)
    /* 0x118 */ t2Vector Unknown118[16]; // the grid's texture coordinates
    /* 0x198 */ t3Vector Unknown198; // the grid's normal
    /* 0x1A4 */ t3Vector Unknown1A4; // the scale it is drawn with
    /* 0x1B0 */ tInstanceRecord* NextInstance;
    /* 0x1B4 */ tInstanceRecord* PrevInstance;
};

// A flag node's saved state. Size 0xC.
class cFlagNodeState {
public:
    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // 0xDEADBF04 when written
    /* 0x08 */ int StateUnknown08;
};

// What a script asks for to make a flag (SSX 3 naming style, as tMakeFenceData).
struct tMakeFlagData : tMakeNodeData {
    /* 0x0C */ int Type;
    /* 0x10 */ float Unknown10; // waves per second; -1 for a random value
    /* 0x14 */ float Unknown14; // the wave's height; -1 for a random value
    /* 0x18 */ float Time; // in seconds
};

class cFlagNode : public cControllerNode, public cFlagNodeState {
public:
    virtual ~cFlagNode();
    cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data);
    cFlagNode(const int bucket, cBxReplayFrame* data);
    void update();
    void func_00144938();
    void func_00144EC8(); // moves the grid
    void func_0017DF00();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x38 */ int Unknown38; // from the script data: 0 when the first column is the fixed one
    /* 0x3C */ float Unknown3C; // added to 0x44 every update
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44; // wraps at 1
    /* 0x48 */ tMakeFlagData* FlagData;
    /* 0x4C */ cGridMesh* GridMesh;
    /* 0x50 */ t3Vector Unknown50[16]; // the grid's vertices
    /* 0x110 */ t2Vector Unknown110[16]; // the grid's texture coordinates
    /* 0x190 */ t3Vector Unknown190; // the scale it is drawn with
};

// A UV scroll node's saved state. Size 0x24.
class cUVScrollNodeState {
public:
    /* 0x00 */ int StateSize; // 0x24 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF22 when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ t2Vector UVOffset; // set by signals 5 and 6 (SSX 3's cUVScrollModifier::UV)
    /* 0x18 */ float StateUnknown18; // seconds since it last started or stopped
    /* 0x1C */ bool StateUnknown1C; // whether it is scrolling
    /* 0x20 */ int StateUnknown20;
};

// What a script asks for to make a UV scroll node (descriptive name; its values are read through the pointer the
// node keeps at 0x50).
struct tMakeUVScrollData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float ScrollU;
    /* 0x14 */ float ScrollV;
    /* 0x18 */ float TimeOn;
    /* 0x1C */ float TimeOff;
    /* 0x20 */ float Unknown20;
};

// Whether a model used by UV scroll nodes was drawn already (descriptive names). An enum and not an int: retail doesn't
// load the slot again after it has stored one of these (cUVScrollNode's destructor).
enum tUVScrollDrawn { kUVScrollNotDrawn, kUVScrollDrawn };

// How many UV scroll nodes use a model (unnamed table D_0031D938 of 128 entries; descriptive name). Size 0xC.
struct tUVScrollModelUse {
    /* 0x0 */ tModelRecord* Model; // 0 for a free entry
    /* 0x4 */ int Count;
    /* 0x8 */ tUVScrollDrawn Unknown8; // set when the last node of a model goes
};
extern tUVScrollModelUse D_0031D938[128];

// A node that scrolls UVs (RTTI: cUVScrollNodeState, cControllerNode).
class cUVScrollNode : public cControllerNode, public cUVScrollNodeState {
public:
    cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data);
    cUVScrollNode(const int bucket, cBxReplayFrame* data);
    virtual ~cUVScrollNode();
    virtual void func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    virtual void update();
    void func_001421A8();
    void func_00142220();
    void func_0017DF00();
    void func_001427B8(tTexFlipMaterialBlockRecord* materials, int flag);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x50 */ tMakeUVScrollData* Unknown50;
    /* 0x54 */ t2Vector UVScroll; // SSX 3's name; from the script data, then set by signals 1 and 2
    /* 0x5C */ float TimeOn; // signal 3
    /* 0x60 */ float TimeOff; // signal 4
    /* 0x64 */ int Unknown64; // a count taken over the instance's meshes
    /* 0x68 */ int Unknown68; // the slot of the instance's model in D_0031D938 (-1 for none)
};

// A UV scroll and texture flip node's saved state. Size 0x24. It comes first in the layout; the UV scroll node
// that follows at 0x24 carries the vtable pointer.
class cUVScrollTexFlipNodeState {
public:
    /* 0x00 */ int StateSize; // 0x24 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF23 when written
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ int StateUnknown10; // the texture the flip starts at
    /* 0x14 */ float StateUnknown14;
    /* 0x18 */ float StateUnknown18;
    /* 0x1C */ float StateUnknown1C;
    /* 0x20 */ int StateUnknown20;
};

// What a script asks for to make one (descriptive name).
struct tMakeUVScrollTexFlipData : tMakeUVScrollData {
    /* 0x24 */ int StartId; // below zero for a random start
    /* 0x28 */ float Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
};

class cUVScrollTexFlipNode : private cUVScrollTexFlipNodeState, public cUVScrollNode {
public:
    virtual ~cUVScrollTexFlipNode();
    virtual void update();
    void func_0017DF00();
    void signal(int signal, float arg);
    cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data);
    cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x90 */ cTexFlip Unknown90;
    /* 0x308 */ int Unknown308;
    /* 0x30C */ char Unknown30C[0x24]; // from the size func_0013C5D0 allocates
};

// A node that plays a movie (RTTI: cControllerNode).
class cMovieNode : public cControllerNode {
public:
    cMovieNode(const int bucket, tInstanceRecord* inst, tMakeNodeData* data); // data is unused, but it is passed
    cMovieNode(const int bucket, cBxReplayFrame* data);
    ~cMovieNode();
    virtual void update();
    void func_0017DF00();
    void func_00148B28();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ int Unknown2C; // the movie, released when the node goes
};

// A node that makes particles (RTTI: cControllerNode).
class cParticleNode : public cControllerNode {
public:
    virtual ~cParticleNode();
    cParticleNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data);
    cParticleNode(const int bucket, cBxReplayFrame* data);
    void update();
    void func_0017DF00();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ tMakeParticleData* Unknown2C;
    /* 0x30 */ tNodeEffect Effect;
};

bool func_00148900(cBoarder* rider);

#endif /* OBJECT_RAILMANNODE_H */
