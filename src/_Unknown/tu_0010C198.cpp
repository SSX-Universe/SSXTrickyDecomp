#include "common.h"
#include "ai/boarderhandler.h"
#include "sound/bxaudio.h"
#ifdef SKIP_ASM
#include "math/quat.h"
#include "object/scriptnode.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#include "intersect/worldboarder.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"

t4Vector func_00128A18(const t4Vector& direction, const t4Vector& other);
tquat func_00250A48(const tquat& from, const tquat& to, float amount);
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", gainFocus__14cWipeOutMotioni);
#ifdef SKIP_ASM
void cWipeOutMotion::gainFocus(int previous)
{
    func_0010DAD8();
    Unknown1B4 = Unknown464->Unknown40 && Unknown420 == 2;
    float heading = Unknown1B4 ? 3.1415927f : 0.0f;
    Unknown46C0.setHeadingOffset(heading);
    Unknown46C0.setUnknown014(Unknown1B4);
    Unknown46C0.func_0015F050();
    cWipeoutMotionState::Unknown08 = 0.0f;
    cWipeoutMotionState::Unknown0C = 0.0f;
    cWipeoutMotionState::Unknown10 = 0.0f;
    Unknown310 = Unknown290;
    Unknown290 = 10;
    Unknown1DC = tUnknown1DC_0;
    func_0010F9A0();
    cBoarder* rider = this;
    rider->Unknown208.RateSlide(0.0f, 2.0f);
    rider->Unknown1FC.RateSlide(0.0f, 2.0f);
    rider->Unknown214.RateSlide(0.0f, 2.0f);
    rider->Unknown268.RateSlide(0.0f, 2.0f);
    rider->Unknown244.RateSlide(0.0f, 2.0f);
    rider->Unknown1F0.RateSlide(0.0f, 2.0f);
    D_00343050->func_00218318(rider);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", resolve__14cWipeOutMotion);
#ifdef SKIP_ASM
extern unsigned int D_0031D310; // the spheres to test while he gets up

// Descriptive name: cBoarder::func_00122CE0 in line.
static inline bool isSafeSurface(int type) { return type != 6 && type != 10; }

// Lets the rider fall, or slide on his back or belly, until he can get up.
void cWipeOutMotion::resolve()
{
    float time = Unknown12C * (1.0f / 60.0f);
    Unknown0C += time;
    int animation = Unknown46C0.func_0015FDD0(0);
    if (animation == 0x2DC || animation == 0x2DD) {
        Unknown10 += time;
        const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[Unknown290];
        float along = Unknown2A0.Vector.Z * surface->Unknown00;
        t4Vector accel(Unknown2A0.Vector.X * along, Unknown2A0.Vector.Y * along, along - surface->Unknown00, 0.0f);
        Unknown140 += Unknown150 * (1.0f / 60.0f);
        Unknown150 += accel * (1.0f / 60.0f);
        Unknown150 *= 0.98333335f;
        float offset = bracket(-8.333333f, Unknown1BC + Unknown294, 8.333333f);
        Unknown140 -= offset * Unknown2A0;
        Unknown1BC -= offset;
        Unknown150 -= Unknown2A0 * (Unknown150 * Unknown2A0);
        if (!func_0010FD58() || Unknown2A0.Vector.Z < 0.3f || !isSafeSurface(Unknown290)) {
            Unknown46C0.func_0015FCF8(0x2DE, 0, 5);
            WipeOut.Unknown00 = Unknown140;
            WipeOut.Unknown10 = Unknown2A0;
            WipeOut.Velocity = Unknown2A0;
            WipeOut.Unknown30 = ~Unknown150;
            func_0010DAD8();
        }
        t4Vector side = Unknown2A0 % Unknown180;
        if (animation == 0x2DD) {
            side = -1.0f * side;
        }
        float sine = ~side;
        if (sine > 0.00001f) {
            side /= sine;
            if (sine > 0.99999f) {
                sine = 0.99999f;
            }
            float angle = -EA::Math::fASin(sine) * (1.0f / 12.0f);
            func_00128E90(side, angle);
        }
        float slow = Unknown10 * 694.4444f + 833.3333f;
        slow = slow > 2222.2222f ? 2222.2222f : slow;
        if (sine < 0.1f && ~Unknown150 < slow && EA::Math::fAbs(Unknown180 * Unknown2A0) > 0.9f && func_00128AE8()) {
            func_0010F178();
        } else {
            Unknown470.sphMask = D_0031D310;
            func_00125088();
            func_00126250();
            Unknown470.sphMask = 0xFFFFFFFF;
        }
        return;
    }
    bool damped = true;
    t4Vector push;
    float height = (Unknown294 + 10.0f) * 0.5f * (Unknown2A0.Vector.Z < 0.0f ? 0.0f : Unknown2A0.Vector.Z);
    if (height <= 0.0f) {
        height = 0.0f;
    } else {
        push = height * Unknown2A0;
        func_001267A0(push);
    }
    tIntersectInfo info;
    func_0010DCA8(time, &info);
    if (height > 0.0f) {
        func_001267A0(-1.0f * push);
    }
    bool grounded = func_0010FD58();
    Unknown2E0 = info.HitType;
    if (info.HitType != tUnknown2E0_3) {
        if (!grounded || info.Inorm.Vector.Z > Unknown2A0.Vector.Z) {
            Unknown2A0 = info.Inorm;
        }
        if (info.HitType == tUnknown2E0_0 || info.HitType == tUnknown2E0_2) {
            Unknown290 = info.Stype;
        } else {
            Unknown290 = 10;
        }
        if ((Unknown10 == 0.0f && animation == 0x2DF) || animation == 0x2DE || animation == 0x2E0) {
            func_0010F9A0();
            Unknown57B0.func_00123F00();
        }
        Unknown08 = 0.0f;
        Unknown10 += time;
    } else {
        if (Unknown08 > 0.1f) {
            if (animation == 0x2DF) {
                Unknown46C0.func_0015FCF8(0x2E0, 0, 5);
                Unknown57B0.func_00123B10();
            } else {
                Unknown57B0.func_00123EC8();
            }
            if (Unknown57B0.getUnknown08() > 0.1f && isSafeSurface(Unknown57B0.getUnknown40())) {
                const t4Vector& landing = Unknown57B0.Unknown20;
                const t4Vector& normal = Unknown57B0.Unknown30;
                float facing = Unknown1A0 * normal;
                if (EA::Math::fAbs(Unknown14) < 0.5f && EA::Math::fAbs(cWipeoutMotionState::Unknown18) < 0.5f) {
                    t4Vector ahead = !(landing - landing * normal * normal);
                    float turn = Unknown180 * ahead;
                    t4Vector torque = time * 250951.34f * Unknown70.getM() * (Unknown1A0 % normal);
                    if (turn > 0.0f) {
                        torque += time * 125475.67f * Unknown70.getM() * (Unknown180 % ahead);
                    } else {
                        torque += time * -125475.67f * Unknown70.getM() * (Unknown180 % ahead);
                    }
                    Unknown70.setL((1.0f - time * 3.3475056f) * Unknown70.getL() + torque);
                    damped = false;
                    float spin = ~Unknown70.getW();
                    if (facing > 0.9f && spin < 4.0f) {
                        Unknown1F0.clear();
                        Unknown46C0.func_0015FCF8(0x224, 0, 5);
                        func_0011F610(1);
                        func_0011F608(0xD);
                        return;
                    }
                }
            }
            Unknown10 = 0.0f;
        } else if (!grounded) {
            Unknown10 = 0.0f;
        } else {
            Unknown2E0 = tUnknown2E0_0;
            Unknown10 += time;
        }
        Unknown08 += time;
    }
    if (grounded && Unknown10 > 0.25f && isSafeSurface(Unknown290)) {
        float up = Unknown180 * Unknown2A0;
        D_00343050->WipeoutSlideStart(this);
        if (Unknown2A0.Vector.Z > 0.34906584f) {
            if (up > 0.75f) {
                Unknown46C0.func_0015FCF8(0x2DC, 0, 5);
            } else if (up < -0.75f) {
                Unknown46C0.func_0015FCF8(0x2DD, 0, 5);
            } else {
                t4Vector torque = Unknown180 % Unknown2A0;
                torque *= time * (up < 0.0f ? -400000.0f : 400000.0f) * Unknown70.getM();
                Unknown70.setL(Unknown70.getL() + torque);
            }
        }
    }
    if (Unknown0C > 0.5f && Unknown10 > 0.1f && isSafeSurface(Unknown290) && ~Unknown70.getW() < 7.0f
        && Unknown2A0.Vector.Z > 0.34906584f) {
        t4Vector toPath = !(Unknown360 - Unknown140);
        if (EA::Math::fAbs(toPath * Unknown180) > 0.8f && Unknown1A0 * Unknown2A0 > 0.85f && func_00128AE8()
            && isSafeSurface(Unknown290)) {
            if (Unknown46C0.func_0015EEC0(0) == 0x11) {
                Unknown46C0.func_0015FCF8(0x250, 0, 5);
            } else {
                Unknown46C0.func_0015FCF8(0x251, 0, 5);
            }
            func_0011F610(2);
            func_0011F608(3);
            return;
        }
    }
    t4Vector torque = time * 75285.4f * Unknown70.getM() * Unknown14 * Unknown190;
    torque += time * -125475.67f * Unknown70.getM() * cWipeoutMotionState::Unknown18 * Unknown180;
    if (damped) {
        Unknown70.setL((1.0f - time * 3.3475056f) * Unknown70.getL() + torque);
    } else {
        Unknown70.setL(Unknown70.getL() + torque);
    }
    if (Unknown10 >= 3.0f || Unknown0C > 7.0f) {
        if (Unknown418 >= 0) {
            if (Unknown180 * Unknown2A0 > 0.0f) {
                Unknown46C0.func_0015FCF8(0x2DC, 0, 5);
            } else {
                Unknown46C0.func_0015FCF8(0x2DD, 0, 5);
            }
            func_0010F178();
        } else {
            Unknown2E4 = 1000000.0f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", loseFocus__14cWipeOutMotioni);
#ifdef SKIP_ASM
void cWipeOutMotion::loseFocus(int next)
{
    D_00343050->WipeoutSlideEnd(this);
    if (next != 6) {
        D_00343050->func_00218B68(this);
    }
    func_00122D70();
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010D6F8__14cWipeOutMotion);
#ifdef SKIP_ASM
void func_00236530(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia);

t4Vector cWipeOutMotion::func_0010D6F8()
{
    t4Vector centre;
    t3Matrix moi;
    float mass;
    func_00236530(&Unknown470, mass, centre, moi.M[0]);
    moi *= 1.2f;
    t3Matrix inverse = moi;
    inverse.invert();
    Unknown70.setM(mass);
    Unknown70.setInvMOI(inverse * 0.8f);
    Unknown70.updateImplicit();
    return centre;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010DAD8__14cWipeOutMotion);
#ifdef SKIP_ASM
void cWipeOutMotion::func_0010DAD8()
{
    tPose pose;
    // The centre has a name of its own, as in func_0010DCA8; with the call in place the function drops to 88.6%.
    t4Vector centre = func_0010D6F8();
    pose.Q = Unknown170;
    pose.P = centre;
    Unknown70.Pose = pose;
    Unknown70.setV(Unknown150);
    Unknown70.setW(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    WipeOut.Velocity *= -1.0f;
    Unknown2F0 = WipeOut.Velocity;
    if (Unknown70.pointVelocity(WipeOut.Unknown00) * WipeOut.Velocity < 0.0f) {
        Unknown70.rigidImpact(0.15f, 0.0f, WipeOut.Unknown00, WipeOut.Velocity);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010DCA8__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
void cWipeOutMotion::func_0010DCA8(float time, tIntersectInfo* info)
{
    t4Vector centre = func_0010D6F8();
    float damping = 0.5f;
    t4Vector force = t4Vector(0.0f, 0.0f, -1900.8359f / Unknown70.getInvM(), 0.0f) - damping * Unknown70.getP();
    t4Vector torque = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - damping * Unknown70.getL();
    if (Unknown08 < 0.15f) {
        t4Vector toPath = Unknown350 - centre;
        toPath = !(toPath - Unknown2A0 * (toPath * Unknown2A0));
        force += 600.0f / Unknown70.getInvM() * toPath;
    }
    Unknown70.stepMotion(time, force, torque);
    Unknown70.updateImplicit();
    func_0010E190(time, info);
    t4Vector offset =
        Unknown170.invxform(t4Vector(centre.Vector.X, centre.Vector.Y, centre.Vector.Z, 1.0f) - Unknown140);
    Unknown170 = Unknown70.Pose.Q;
    Unknown140 = Unknown70.Pose.P - Unknown170.xform(offset);
    Unknown150 = Unknown70.Vel;
    func_00129008();
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010E190__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
extern int D_0031D314; // the spheres to test while he lies

// Moves the body out of the ground and off the instances it hits.
void cWipeOutMotion::func_0010E190(float time, tIntersectInfo* result)
{
    Unknown470.setSphMask(D_0031D314);
    result->HitType = tUnknown2E0_3;
    tIntersectInfo info;
    cWorldBoarder world(&Unknown470, false);
    float depth = func_0025AFF8(&D_00346488, &world, &info, 0);
    if (depth > 0.0f) {
        t4Vector push = depth * info.Inorm;
        Unknown70.func_00110830(push);
        Unknown470.ApplyOffset(push);
        t4Vector velocity = Unknown70.pointVelocity(info.Ipos);
        if (velocity * info.Inorm < 0.0f) {
            func_00125C48(info.Inorm);
            func_0011A798(info.Ipos, Unknown70.Vel, info.Inorm);
            float steep = EA::Math::fAbs(info.Inorm.Vector.Z);
            float elastic = 0.8f - steep * 0.7f;
            float friction = steep * 0.15f;
            if (~Unknown70.Vel < 100.0f) {
                elastic = friction = 0.0f;
            }
            Unknown70.rigidImpact(elastic, friction, info.Ipos, info.Inorm);
            Unknown70.setP(0.95f * Unknown70.getP());
            Unknown70.setL(0.95f * Unknown70.getL());
            *result = info;
        }
        t4Vector normal = info.Inorm;
        world.setUnknown2E0(normal);
        depth = func_0025AFF8(&D_00346488, &world, &info, 0);
        if (depth > 0.0f) {
            float along = info.Inorm * normal;
            if (along < 0.0f) {
                info.Inorm = !(info.Inorm - along * normal);
            }
            t4Vector push = depth * info.Inorm;
            Unknown70.func_00110830(push);
            Unknown470.ApplyOffset(push);
            t4Vector velocity = Unknown70.pointVelocity(info.Ipos);
            if (velocity * info.Inorm < 0.0f) {
                func_00125C48(info.Inorm);
                float steep = EA::Math::fAbs(info.Inorm.Vector.Z);
                float elastic = 0.8f - steep * 0.7f;
                float friction = steep * 0.15f;
                if (~Unknown70.Vel < 100.0f) {
                    elastic = friction = 0.0f;
                }
                Unknown70.rigidImpact(elastic, friction, info.Ipos, info.Inorm);
                Unknown70.setP(0.95f * Unknown70.getP());
                Unknown70.setL(0.95f * Unknown70.getL());
                *result = info;
            }
        }
    }
    world.setUnknown2F0(1);
    depth = func_0025B878(&D_00346488, &world, &info);
    if (depth > 0.0f) {
        info.Inorm = !(info.Inorm - info.Inorm * Unknown2A0 * Unknown2A0);
        tInstanceRecord* inst = info.Inst;
        if (inst->m_iFlags & 0x80) {
            t4Vector push = depth * info.Inorm;
            Unknown70.func_00110830(push);
            Unknown470.ApplyOffset(push);
        }
        if (Unknown70.pointVelocity(info.Ipos) * info.Inorm < 0.0f) {
            tCollideInfo collide;
            collide.Pos = info.Ipos;
            collide.Direct = !Unknown70.Vel;
            collide.Reflect = info.Inorm;
            collide.Vel = ~Unknown70.Vel;
            func_0013BD40(inst, reinterpret_cast<tScriptRider*>(static_cast<cBoarder*>(this)),
                          reinterpret_cast<const tScriptPose*>(&collide), reinterpret_cast<const tScriptPose*>(&info));
            if (inst->m_iFlags & 0x80) {
                func_00125C48(info.Inorm);
                Unknown70.rigidImpact(0.5f, 0.0f, info.Ipos, info.Inorm);
            }
            D_00343050->func_00216C50(this, inst);
        }
    }
    for (cBroadPhasePair* pair = Unknown700.Pairs; pair; pair = pair->Next[pair->func_00110838(&Unknown700)]) {
        int other = !pair->func_00110838(&Unknown700);
        cBxSortObjNode* node = pair->Boxes[other]->Owner;
        switch (node->ObjNodeType) {
        case 0:
            func_0010ED68(static_cast<cRollerNode*>(node));
            break;
        case 0x3EF:
            func_0010EBC8(static_cast<cBoarderHandler*>(node));
            break;
        }
    }
    Unknown470.sphMask = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010EBC8__14cWipeOutMotionP8cBoarder);
#ifdef SKIP_ASM
void cWipeOutMotion::func_0010EBC8(cBoarder* rider)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010EBD0__14cWipeOutMotionP15cControllerNode);
#ifdef SKIP_ASM
// The body against an object that a controller node drives.
void cWipeOutMotion::func_0010EBD0(cControllerNode* node)
{
    tIntersectInfo info;
    cWorldBoarder world(&Unknown470, true);
    if (node->func_0013AAD0(&world, &info) > 0.0f) {
        float speed = Unknown70.pointVelocity(info.Ipos) * info.Inorm;
        if (speed < 0.0f) {
            Unknown70.rigidImpact(0.9f, 0.0f, info.Ipos, info.Inorm);
            if (node->func_0013B7D0()) {
                tCollideInfo collide;
                collide.Pos = info.Ipos;
                collide.Direct = info.Inorm;
                collide.Reflect = info.Inorm;
                collide.Vel = ~Unknown70.Vel;
                node->func_0013B770(&collide, reinterpret_cast<const tCollideInfo*>(&info));
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010ED68__14cWipeOutMotionP11cRollerNode);
#ifdef SKIP_ASM
// The body against a roller: both bounce off, and the roller is set off.
void cWipeOutMotion::func_0010ED68(cRollerNode* roller)
{
    t4Vector normal;
    t4Vector point;
    if (roller->Unknown150.IsRiderTreeCollision(&Unknown470, normal, point)) {
        t4Vector direction = !normal;
        t4Vector mine = Unknown70.pointVelocity(point);
        t4Vector its = roller->pointVelocity(point);
        float speed = (mine - its) * direction;
        if (speed < 0.0f) {
            t4Vector r1 = point - Unknown70.Pose.P;
            t4Vector r2 = point - roller->Pose.P;
            float mine2 = direction * ((Unknown70.getInvMOI() * (r1 % direction)) % r1);
            float its2 = direction * ((roller->getInvMOI() * (r2 % direction)) % r2);
            t4Vector impulse = speed * -1.5f / (Unknown70.getInvM() + roller->getInvM() + mine2 + its2) * direction;
            Unknown70.applyImpulse(r1, impulse);
            roller->applyImpulse(r2, -1.0f * impulse);
            roller->func_0013F448(0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010F178__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the animation for getting up. It depends on how he lies to the point he is to face; the rotation and the
// place are changed so that he doesn't jump.
void cWipeOutMotion::func_0010F178()
{
    const float limit = 0.70710677f;
    t4Vector pivot(Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108(), 0.0f);
    t4Vector before = Unknown170.xform(pivot);
    t4Vector ahead = !(Unknown360 - Unknown140);
    float side = Unknown1A0 * ahead;
    float front = Unknown190 * ahead;
    if (Unknown46C0.func_0015FDD0(0) == 0x2DD) {
        func_00128E90(Unknown190, 1.5707964f);
        if (side > limit) {
            Unknown46C0.func_0015FCF8(0x24E, 0, 5);
        } else if (front > limit) {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                func_00128E90(Unknown1A0, 1.5707964f);
                Unknown46C0.setHeadingOffset(0.0f);
                Unknown1B4 = 0;
            } else {
                func_00128E90(Unknown1A0, -1.5707964f);
                Unknown46C0.setHeadingOffset(3.1415927f);
                Unknown1B4 = 1;
            }
            if (Unknown420 == 2) {
                Unknown46C0.func_0015FCF8(0x253, 0, 5);
            } else {
                Unknown46C0.setUnknown014(1);
                Unknown46C0.func_0015FCF8(0x24F, 0, 5);
            }
        } else if (side < -limit) {
            func_00128E90(Unknown1A0, 3.1415927f);
            Unknown46C0.func_0015FCF8(0x24D, 0, 5);
        } else {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                func_00128E90(Unknown1A0, -1.5707964f);
            } else {
                func_00128E90(Unknown1A0, 1.5707964f);
            }
            Unknown46C0.func_0015FCF8(0x24F, 0, 5);
        }
    } else {
        func_00128E90(Unknown190, -1.5707964f);
        if (side > limit) {
            func_00128E90(Unknown1A0, 3.1415927f);
            Unknown46C0.func_0015FCF8(0x24A, 0, 5);
        } else if (front > limit) {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                func_00128E90(Unknown1A0, 1.5707964f);
                Unknown46C0.setHeadingOffset(0.0f);
                Unknown1B4 = 0;
            } else {
                func_00128E90(Unknown1A0, -1.5707964f);
                Unknown46C0.setHeadingOffset(3.1415927f);
                Unknown1B4 = 1;
            }
            if (Unknown420 == 2) {
                Unknown46C0.func_0015FCF8(0x252, 0, 5);
            } else {
                Unknown46C0.setUnknown014(1);
                Unknown46C0.func_0015FCF8(0x24C, 0, 5);
            }
        } else if (side < -limit) {
            Unknown46C0.func_0015FCF8(0x24B, 0, 5);
        } else {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                func_00128E90(Unknown1A0, -1.5707964f);
            } else {
                func_00128E90(Unknown1A0, 1.5707964f);
            }
            Unknown46C0.func_0015FCF8(0x24C, 0, 5);
        }
    }
    t4Vector moved = Unknown46C0.func_0015FA40(0);
    t4Vector after = Unknown170.xform(moved);
    Unknown140 += before - after;
    func_0011F610(6);
    func_0011F608(0x14);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010F9A0__14cWipeOutMotion);
#ifdef SKIP_ASM
void cWipeOutMotion::func_0010F9A0()
{
    int lying = Unknown46C0.func_0015EEC0(0) == 0x11;
    float along = Unknown1A0 * Unknown2A0;
    D_00343050->WipeoutHit(this);
    if (along < -0.7f) {
        if (lying) {
            Unknown46C0.func_0015FCF8(0x2E4, 0, 5);
        } else {
            Unknown46C0.func_0015FCF8(0x2EB, 0, 5);
        }
        return;
    }
    if (along > 0.7f) {
        if (lying) {
            Unknown46C0.func_0015FCF8(0x2E3, 0, 5);
        } else {
            Unknown46C0.func_0015FCF8(0x2EA, 0, 5);
        }
        return;
    }
    along = Unknown190 * Unknown2A0;
    if (along > 0.7f) {
        if (lying) {
            Unknown46C0.func_0015FCF8(0x2E5, 0, 5);
        } else {
            Unknown46C0.func_0015FCF8(0x2EC, 0, 5);
        }
        return;
    }
    if (along < -0.7f) {
        if (lying) {
            Unknown46C0.func_0015FCF8(0x2E6, 0, 5);
        } else {
            Unknown46C0.func_0015FCF8(0x2ED, 0, 5);
        }
        return;
    }
    along = Unknown180 * Unknown2A0;
    if (along > 0.0f) {
        if (lying) {
            Unknown46C0.func_0015FCF8(0x2E1, 0, 5);
        } else {
            Unknown46C0.func_0015FCF8(0x2E8, 0, 5);
        }
    } else {
        if (lying) {
            Unknown46C0.func_0015FCF8(0x2E2, 0, 5);
        } else {
            Unknown46C0.func_0015FCF8(0x2E9, 0, 5);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010FC88__14cWipeOutMotionPC12tAIUnknown24ff);
#ifdef SKIP_ASM
extern float D_0031D304;

// The snow's push on the body at a depth, like cGroundMotion::getSnowForce.
float cWipeOutMotion::func_0010FC88(const tAIUnknown24* surface, float depth, float depthSpeed)
{
    float force;
    if (depth > 0.0f) {
        force = -(surface->Unknown00 / D_0031D304) * depth;
        if (depthSpeed > 0.0f) {
            force += -surface->Unknown24 * depthSpeed;
        }
    } else if (depth > -Unknown294) {
        force = -surface->Unknown00 * depth / Unknown294;
        force += -surface->Unknown24 * depthSpeed;
    } else {
        force = surface->Unknown00 * (1.0f - (depth + Unknown294) / (Unknown298 - Unknown294));
        if (depthSpeed < 0.0f) {
            force += -depthSpeed * 60.0f;
        } else {
            force += -surface->Unknown24 * depthSpeed;
        }
    }
    return force;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_0010FD58__14cWipeOutMotion);
#ifdef SKIP_ASM
// Looks for the ground under the body, 400 either way along the old normal.
bool cWipeOutMotion::func_0010FD58()
{
    tIntersectInfo info;
    t4Vector reach = 400.0f * Unknown2A0;
    t4Vector offset = Unknown170.xform(t4Vector(Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108(), 0.0f));
    t4Vector centre = Unknown140 + offset - offset * Unknown2A0 * Unknown2A0;
    cWorldLine line(centre - reach, centre + reach, 0.5f, kIntPrecision_Med);
    if (func_0025AFF8(&D_00346488, &line, &info, 0) < 0.0f) {
        Unknown2A0 = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
        Unknown320 = !(Unknown1A0 - Unknown1A0 * Unknown2A0 * Unknown2A0);
        Unknown2B0 = Unknown1A0;
        Unknown2E0 = tUnknown2E0_3;
        return false;
    } else {
        Unknown290 = info.Stype;
        Unknown2E0 = info.HitType;
        Unknown2A0 = info.Inorm;
        Unknown320 = !(Unknown1A0 - Unknown1A0 * Unknown2A0 * Unknown2A0);
        Unknown1BC = (Unknown140 - info.Ipos) * Unknown2A0;
        Unknown2B0 = func_00128A18(Unknown2A0, Unknown1A0);
        Unknown2D0 = info.Ipos;
        return true;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", writeToReplayFrame__14cWipeOutMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cWipeoutMotionState& state = *this;
    state.StateMarker = 0xDEADBF24;
    state.StateSize = sizeof(cWipeoutMotionState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cWipeoutMotionState));
    Unknown70.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", readFromReplayFrame__14cWipeOutMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    cWipeoutMotionState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cWipeoutMotionState));
    Unknown70.readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", gainFocus__21cWipeOutRecoverMotioni);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::gainFocus(int previous)
{
    func_00128AE8();
    Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", loseFocus__21cWipeOutRecoverMotioni);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::loseFocus(int next)
{
    func_00128AE8();
    Unknown08 = 0;
    D_00343050->func_00218B68(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", resolve__21cWipeOutRecoverMotion);
#ifdef SKIP_ASM
// Lets the rider slide on the ground while he gets up, and turns him to face down the course.
void cWipeOutRecoverMotion::resolve()
{
    const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[Unknown290];
    float along = Unknown2A0.Vector.Z * surface->Unknown00;
    t4Vector accel(Unknown2A0.Vector.X * along, Unknown2A0.Vector.Y * along, along - surface->Unknown00, 0.0f);
    Unknown140 += Unknown150 * (1.0f / 60.0f);
    Unknown150 += accel * (1.0f / 60.0f);
    Unknown150 *= 0.98333335f;
    func_00128AE8();
    float offset = bracket(-8.333333f, Unknown1BC + Unknown294, 8.333333f);
    Unknown140 -= scaled(Unknown2A0, offset);
    Unknown1BC -= offset;
    Unknown150 -= Unknown2A0 * (Unknown150 * Unknown2A0);
    tquat rotation;
    identity(rotation);
    rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Unknown2A0);
    t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
    t4Vector facing = Unknown360 - Unknown140;
    facing = !(facing - Unknown2A0 * (facing * Unknown2A0));
    rotation.prerotateto(rotation.xform(ahead), facing);
    Unknown170 = func_00250A48(Unknown170, rotation, 1.0f / 12.0f);
    func_00129008();
    Unknown470.sphMask = D_0031D310;
    func_00125088();
    func_00126250();
    Unknown470.sphMask = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", writeToReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cWipeOutRecoverMotionState* state = this;
    state->StateSize = sizeof(cWipeOutRecoverMotionState);
    state->StateMarker = 0xDEADBF25;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cWipeOutRecoverMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", readFromReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    cWipeOutRecoverMotionState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cWipeOutRecoverMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", _GLOBAL_$I$gainFocus__14cWipeOutMotioni);

INCLUDE_ASM("_Unknown/tu_0010C198", func_00110830__10cRigidBodyRC8t4Vector);
#ifdef SKIP_ASM
void cRigidBody::func_00110830(const t4Vector& offset)
{
    func_001108D0(Pose.P, offset);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_00110838__15cBroadPhasePairP14cBroadPhaseBox);
#ifdef SKIP_ASM
int cBroadPhasePair::func_00110838(cBroadPhaseBox* box)
{
    return Boxes[1] == box;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", func_00110848);

INCLUDE_ASM("_Unknown/tu_0010C198", __5tquat);

INCLUDE_ASM("_Unknown/tu_0010C198", func_00110868);

INCLUDE_ASM("_Unknown/tu_0010C198", __8t4Vector);

INCLUDE_ASM("_Unknown/tu_0010C198", func_001108A0);

INCLUDE_ASM("_Unknown/tu_0010C198", func_001108D0__FR8t4VectorRC8t4Vector);

INCLUDE_ASM("_Unknown/tu_0010C198", func_001108D8__FR8t4VectorRC8t4Vector);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
unsigned int D_0031D310 = 0xFC3; // the spheres to test while he gets up
int D_0031D314 = 0x273C3;        // the spheres to test while he lies
