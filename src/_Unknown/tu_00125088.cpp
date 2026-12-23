#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldboarder.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "sound/bxaudio.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

#ifdef SKIP_ASM
// Descriptive name: cWorldBoarder::func_00257C88, inlined in retail in func_00126250 (written in place, the function
// drops from a match to 98.4%); intersect/worldboarder has the out-of-line copy as a body of its own.
static inline void setGround(cWorldBoarder& test, const t4Vector& normal)
{
    test.Unknown2D0 = 1;
    test.Unknown2E0 = normal;
}

// Descriptive name: the same for cWorldBoarder::func_00257C80, inlined in retail in func_00125088 (written in place, the
// function drops from a match with 991111b to 99.8%).
static inline void setKind(cWorldBoarder& test, int value) { test.Unknown2F0 = value; }
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00125088__8cBoarder);
#ifdef SKIP_ASM
// Tests the rider against the instances and against the nodes his box overlaps, rollers included, and reacts to the
// hits (SSX 3's cRider::checkObjectCollisions).
void cBoarder::func_00125088()
{
    {
        tIntersectInfo info;
        cWorldBoarder test(&Unknown470, true);
        setKind(test, 1);
        float depth = func_0025B878(&D_00346488, &test, &info);
        if (depth >= 0.0f) {
            if (Unknown424 == 2) {
                info.Inorm = !(info.Inorm - info.Inorm * Unknown2A0 * Unknown2A0);
            }
            float speed = -1.0f * info.Inorm * Unknown150;
            tInstanceRecord* inst = info.Inst;
            tAIUnknownWipeOut hit;
            hit.Unknown00 = info.Ipos;
            hit.Unknown10 = !Unknown150;
            hit.Velocity = info.Inorm;
            hit.Unknown30 = speed;
            func_0013BD40(inst, reinterpret_cast<tScriptRider*>(this), reinterpret_cast<const tScriptPose*>(&hit),
                          reinterpret_cast<const tScriptPose*>(&info));
            if (inst->m_iFlags & 0x80) {
                func_00125A00(inst, hit, info, depth);
            }
            D_00343050->func_00216C50(this, inst);
        }
    }

    cBroadPhasePair* pair = Unknown700.Pairs;
    while (pair) {
        int index = !pair->func_00110838(&Unknown700);
        cControllerNode* node = static_cast<cControllerNode*>(pair->Boxes[index]->Owner);
        tInstanceRecord* inst = reinterpret_cast<tInstanceRecord*>(node->func_0017DD98());
        switch (node->ObjNodeType) {
        case 0: {
            cRollerNode* roller = static_cast<cRollerNode*>(node);
            t4Vector overlap;
            t4Vector position;
            if (roller->Unknown150.IsRiderTreeCollision(&Unknown470, overlap, position)) {
                tAIUnknownWipeOut hit;
                hit.Unknown00 = position;
                hit.Unknown10 = !Unknown150;
                hit.Velocity = !overlap;
                hit.Unknown30 = hit.Velocity * (Unknown150 - roller->pointVelocity(position));
                float speed = hit.Velocity * Unknown150;
                if (speed > 0.0f) {
                    func_00126540(hit, hit.Velocity, speed);
                }
                if (hit.Unknown30 < 0.0f) {
                    float closing = hit.Unknown30 * 1.3f;
                    t4Vector r = position - roller->Pose.P;
                    float inverse = 1.0f;
                    float impulse = closing / (hit.Velocity * t4Vector(roller->InvMOI * t3Vector(asVector3(r % hit.Velocity)) % asVector3(r), 0.0f) + roller->getInvM() + inverse / func_0011D7B0());
                    t4Vector force = impulse * hit.Velocity;
                    roller->applyImpulse(r, force);
                    roller->func_0013F448(this);
                }
            }
            break;
        }
        case 0x100:
        case 0x101:
        case 0x102:
        case 0x103:
            if (inst->UnknownEC->SurfaceType == -1) {
                tIntersectInfo info;
                cWorldBoarder test(&Unknown470, true);
                float depth = node->func_0013AAD0(&test, &info);
                if (depth > 0.0f) {
                    tAIUnknownWipeOut hit;
                    hit.Unknown00 = info.Ipos;
                    hit.Unknown10 = !Unknown150;
                    hit.Velocity = info.Inorm;
                    hit.Unknown30 = hit.Velocity * Unknown150;
                    func_0013BD40(inst, reinterpret_cast<tScriptRider*>(this),
                                  reinterpret_cast<const tScriptPose*>(&hit),
                                  reinterpret_cast<const tScriptPose*>(&info));
                    if (inst->m_iFlags & 0x80) {
                        func_00125A00(inst, hit, info, depth);
                        D_00343050->func_00216C50(this, inst);
                    }
                }
            }
            break;
        }
        pair = pair->Next[pair->func_00110838(&Unknown700)];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_001257A0__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Turns the rider away from the surface he hit, by at most 20 degrees (SSX 3's cRider::turnFromCollision).
void cBoarder::func_001257A0(const t4Vector& normal)
{
    t4Vector side = !(Unknown1A0 % normal);
    t4Vector forward = Unknown1A0 % side;
    float x = Unknown180 * forward;
    float y = Unknown180 * side;
    float angle = EA::Math::fATan2(y, x);
    float turn;
    if (angle > 0.0f) {
        turn = bracket(0.0f, 1.9198622f - angle, 0.34906584f);
    } else {
        turn = bracket(-0.34906584f, -1.9198622f - angle, 0.0f);
    }
    if (turn != 0.0f) {
        func_00128E90(Unknown1A0, -turn);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00125A00__8cBoarderP15tInstanceRecordRC17tAIUnknownWipeOutRC14tIntersectInfof);
#ifdef SKIP_ASM
// Reacts to hitting an instance: pushes the rider out and works out how much speed the hit gives back from the
// instance's mass and elasticity (SSX 3's cRider::doObjectCollision).
void cBoarder::func_00125A00(tInstanceRecord* inst, const tAIUnknownWipeOut& hit, const tIntersectInfo& info,
                             float depth)
{
    if (Unknown428 == 0x16) {
        return;
    }
    float mass = inst->UnknownEC->Unknown00;
    float elastic = inst->UnknownEC->Unknown04;
    if (mass == 0.0f) {
        func_00124DD0(info.Inorm, 1);
        return;
    }
    func_00125C48(info.Inorm);
    float impulse;
    float speed = -1.0f * info.Inorm * Unknown150;
    if (!inst->m_pActiveNode || inst->m_pActiveNode->func_0017DDA0()) {
        t4Vector offset = depth * 1.1f * info.Inorm;
        Unknown140 += offset;
        func_001267A0(offset);
        impulse = elastic * speed + speed;
        if (impulse < speed + 55.555553f) {
            impulse = speed + 55.555553f;
        }
        if (Unknown424 == 2) {
            func_001257A0(info.Inorm);
        }
    } else {
        float share = 1.0f / (func_0011D7B0() / mass + 1.0f);
        float scaled = speed * share;
        float left = scaled * scaled - (1.0f - elastic) * share;
        if (left < 0.0f) {
            left = 0.0f;
        }
        impulse = EA::Math::fSqrt(left) - scaled;
    }
    func_0011A7A0(speed * 0.0012f);
    Unknown150 += impulse * info.Inorm;
    func_00126540(hit, info.Inorm, impulse);
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00125C48__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
void cBoarder::func_00125C48(const t4Vector& vector)
{
    float change = vector * Unknown2F0;
    float total = Unknown2E4;
    Unknown2E4 = total + (change > 0.0f ? 1.0f - change : 1.0f);
    Unknown2F0 = vector;
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00125CB8__8cBoarder);
#ifdef SKIP_ASM
// Descriptive names: the larger and the smaller of two, as in cGroundMotion::getBoostForce. In line in function 0x125CB8:
// with the comparisons written there it drops to 99.7%.
static inline float most(const float& a, const float& b)
{
    return a < b ? b : a;
}

static inline float least(const float& a, const float& b)
{
    return a < b ? a : b;
}

// Puts the rider on a rail when his board is near enough to one (SSX 3's cRider::checkRailBoardCollisions).
void cBoarder::func_00125CB8()
{
    tIntersectInfo info;
    t4Vector direction = !Unknown150;
    const t4Vector& position = Unknown4A60.getOffset();
    const t4Vector& side = Unknown4A60.getXAxis();
    const t4Vector& front = Unknown4A60.getYAxis();
    const t4Vector& up = Unknown4A60.getZAxis();
    if (!func_00259330(&D_00346488, position, direction, &info)) {
        return;
    }
    if (direction * info.Inorm < 0.0f) {
        info.Inorm *= -1.0f;
    }
    t4Vector offset = info.Ipos - position;
    offset += front * -30.0f;
    bool canLand = true;
    if (offset * direction < -0.2f) {
        canLand = false;
    } else if (Unknown46C0.func_0015EEC0(0) == 0xE || Unknown46C0.func_0015EEC0(0) == 0xF ||
               Unknown46C0.func_0015EEC0(0) == 0x10) {
        if (!Unknown46C0.func_0015FFB8(4, 0)) {
            canLand = false;
        }
    }
    if (!canLand) {
        return;
    }
    float amount = Unknown284.X;
    float x = side * offset;
    float y = front * offset;
    float z = up * offset;
    float maxX = amount * 150.0f + (1.0f - amount) * 80.0f;
    float maxY = amount * 50.0f + (1.0f - amount) * 50.0f;
    float maxZ = amount * 50.0f + (1.0f - amount) * 30.0f;
    if (EA::Math::fAbs(x) < maxX * 0.9f && EA::Math::fAbs(y) < maxY * 0.9f && EA::Math::fAbs(z) < maxZ * 0.9f) {
        float along = Unknown150 * info.Inorm;
        float speed = most(555.55554f, along);
        speed = least(speed, ~Unknown150);
        Unknown150 = speed * info.Inorm;
        Unknown150.Vector.Z *= 0.1f;
        float across = side * info.Inorm;
        float height = up * info.Inorm;
        float angle = EA::Math::fATan2(height, across);
        if (EA::Math::fAbs(angle) > 2.6179938f) {
            Unknown1DC = tUnknown1DC_2;
        } else if (angle < -0.5235988f) {
            Unknown1DC = tUnknown1DC_4;
        } else if (angle > 0.5235988f) {
            Unknown1DC = tUnknown1DC_3;
        } else {
            Unknown1DC = tUnknown1DC_1;
        }
        D_00343050->Unknown6E40 = static_cast<tRailSurface>(info.Stype);
        Unknown290 = info.Stype;
        func_0011B018(Unknown5820.func_001569B0(Unknown1DC, Unknown1B4, 0));
        func_0011F610(3);
        func_0011F608(0xF);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00126250__8cBoarder);
#ifdef SKIP_ASM
// Tests the rider's collision spheres against the terrain and pushes him out of it: whether they hit it.
bool cBoarder::func_00126250()
{
    tIntersectInfo info;
    cWorldBoarder test(&Unknown470, true);
    setGround(test, Unknown2A0);
    float depth = func_0025AFF8(&D_00346488, &test, &info, 0);
    if (depth > 0.0f) {
        float along = Unknown2A0 * info.Inorm;
        if (along < 0.0f) {
            info.Inorm = !(info.Inorm - along * Unknown2A0);
        }
        func_00125C48(info.Inorm);
        t4Vector offset = 1.1f * info.Inorm * depth;
        func_001267A0(offset);
        Unknown140 += offset;
        float speed = -1.0f * info.Inorm * Unknown150;
        if (!(speed < 0.0f)) {
            float bounce = speed * 0.5f;
            if (bounce < 55.555553f) {
                bounce = 55.555553f;
            }
            Unknown150 += (speed + bounce) * info.Inorm;
            if (Unknown424 == 2) {
                func_001257A0(info.Inorm);
            }
            tAIUnknownWipeOut hit;
            hit.Unknown00 = info.Ipos;
            hit.Unknown10 = !Unknown150;
            hit.Velocity = info.Inorm;
            hit.Unknown30 = speed;
            func_00126540(hit, info.Inorm, bounce);
            if (info.Inst) {
                D_00343050->func_00216C50(this, info.Inst);
            }
            D_00343050->func_002162F0(this);
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00126540__8cBoarderRC17tAIUnknownWipeOutRC8t4Vectorf);
#ifdef SKIP_ASM
// Decides what a hit does to the rider: a fall, a bump or nothing (compare SSX 3's cRider::reactToCollision).
void cBoarder::func_00126540(const tAIUnknownWipeOut& hit, const t4Vector& normal, float speed)
{
    t4Vector up = getRow(Unknown4AA0, 2);
    float facing = up * normal;
    float limit = facing * 833.3333f;
    if (Unknown424 == 1 && ~Unknown150 < 833.3333f) {
        Unknown300 += (2.5f - facing) * (normal.Vector.Z < 0.2f ? 0.2f : normal.Vector.Z);
    }
    if (Unknown424 == 5) {
        return;
    }
    if (limit + 1944.4443f < speed) {
        func_0011D830(hit);
        func_0011B018(Unknown5820.func_00156DE0(0));
    } else if (!(facing > 0.0f && Unknown424 == 1)) {
        if (limit < speed) {
            t4Vector flat = !(normal - (normal * up) * up);
            func_00124DD0(flat, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00126748__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00126748()
{
    Unknown470.Update();
    Unknown470.GetBoundBox(reinterpret_cast<tBoundBox&>(Unknown6E0));
    D_00337C58->Unknown730->Unknown30->func_0014FE68(&Unknown700);
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_001267A0__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Moves the rider's collision spheres and box (SSX 3's cRider::moveFromCollision).
void cBoarder::func_001267A0(const t4Vector& offset)
{
    t4Vector move = offset; // retail works this out too and then moves by offset
    if (Unknown424 == 2) {
        float depth = offset * Unknown2A0;
        if (depth < 0.0f) {
            move = offset + depth * Unknown2A0;
        }
    }
    Unknown470.ApplyOffset(offset);
    static_cast<t4Vector&>(Unknown6E0[0]) += offset;
    static_cast<t4Vector&>(Unknown6E0[1]) += offset;
    D_00337C58->Unknown730->Unknown30->func_0014FE68(&Unknown700);
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", _GLOBAL_$I$func_00125088__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00125088", func_00126908);

INCLUDE_ASM("_Unknown/tu_00125088", func_00126918);
