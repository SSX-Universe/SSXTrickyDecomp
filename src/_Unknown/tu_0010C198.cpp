#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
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
    setupBody();
    Unknown1B4 = Unknown464->Unknown40 && Unknown420 == 2;
    float heading = Unknown1B4 ? 3.1415927f : 0.0f;
    Unknown46C0.setHeadingOffset(heading);
    Unknown46C0.setUnknown014(Unknown1B4);
    Unknown46C0.func_0015F050();
    cWipeoutMotionState::Unknown08 = 0.0f;
    cWipeoutMotionState::Unknown0C = 0.0f;
    cWipeoutMotionState::Unknown10 = 0.0f;
    Unknown310 = SurfaceType;
    SurfaceType = 10;
    Unknown1DC = tUnknown1DC_0;
    playFallAnim();
    cBoarder* rider = this;
    rider->Unknown208.RateSlide(0.0f, 2.0f);
    rider->Brake.RateSlide(0.0f, 2.0f);
    rider->Lean.RateSlide(0.0f, 2.0f);
    rider->Unknown268.RateSlide(0.0f, 2.0f);
    rider->Unknown244.RateSlide(0.0f, 2.0f);
    rider->Unknown1F0.RateSlide(0.0f, 2.0f);
    gpBXAudio->func_00218318(rider);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", resolve__14cWipeOutMotion);
#ifdef SKIP_ASM
// Descriptive name: The rider's collision spheres tested while getting up.
extern unsigned int kGetUpSphereMask; // the spheres to test while he gets up

// Descriptive name: cBoarder::func_00122CE0 in line.
static inline bool isSafeSurface(int type) { return type != 6 && type != 10; }

// Lets the rider fall, or slide on his back or belly, until he can get up.
void cWipeOutMotion::resolve()
{
    float time = Unknown12C * (1.0f / 60.0f);
    Unknown0C += time;
    int animation = Unknown46C0.getCurrentAnimID(0);
    if (animation == 0x2DC || animation == 0x2DD) {
        Unknown10 += time;
        const tAIUnknown24* surface = &cAppMan::TheAppMan->Unknown730->Unknown24->Unknown000[SurfaceType];
        float along = GroundNormal.Vector.Z * surface->Gravity;
        t4Vector accel(GroundNormal.Vector.X * along, GroundNormal.Vector.Y * along, along - surface->Gravity, 0.0f);
        Position += Velocity * (1.0f / 60.0f);
        Velocity += accel * (1.0f / 60.0f);
        Velocity *= 0.98333335f;
        float offset = bracket(-8.333333f, SnowOffset + PowderDepth1G, 8.333333f);
        Position -= offset * GroundNormal;
        SnowOffset -= offset;
        Velocity -= GroundNormal * (Velocity * GroundNormal);
        if (!findGround() || GroundNormal.Vector.Z < 0.3f || !isSafeSurface(SurfaceType)) {
            Unknown46C0.play(0x2DE, 0, 5);
            WipeOut.Unknown00 = Position;
            WipeOut.Unknown10 = GroundNormal;
            WipeOut.Velocity = GroundNormal;
            WipeOut.Unknown30 = ~Velocity;
            setupBody();
        }
        t4Vector side = GroundNormal % Unknown180;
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
            rotateOrientation(side, angle);
        }
        float slow = Unknown10 * 694.4444f + 833.3333f;
        slow = slow > 2222.2222f ? 2222.2222f : slow;
        if (sine < 0.1f && ~Velocity < slow && EA::Math::fAbs(Unknown180 * GroundNormal) > 0.9f && updateGround()) {
            playGetUpAnim();
        } else {
            Unknown470.sphMask = kGetUpSphereMask;
            checkObjectCollisions();
            checkTerrainCollision();
            Unknown470.sphMask = 0xFFFFFFFF;
        }
        return;
    }
    bool damped = true;
    t4Vector push;
    float height = (PowderDepth1G + 10.0f) * 0.5f * (GroundNormal.Vector.Z < 0.0f ? 0.0f : GroundNormal.Vector.Z);
    if (height <= 0.0f) {
        height = 0.0f;
    } else {
        push = height * GroundNormal;
        moveFromCollision(push);
    }
    tIntersectInfo info;
    stepBody(time, &info);
    if (height > 0.0f) {
        moveFromCollision(-1.0f * push);
    }
    bool grounded = findGround();
    Unknown2E0 = info.HitType;
    if (info.HitType != tUnknown2E0_3) {
        if (!grounded || info.Inorm.Vector.Z > GroundNormal.Vector.Z) {
            GroundNormal = info.Inorm;
        }
        if (info.HitType == tUnknown2E0_0 || info.HitType == tUnknown2E0_2) {
            SurfaceType = info.Stype;
        } else {
            SurfaceType = 10;
        }
        if ((Unknown10 == 0.0f && animation == 0x2DF) || animation == 0x2DE || animation == 0x2E0) {
            playFallAnim();
            AirPredictor.land();
        }
        Unknown08 = 0.0f;
        Unknown10 += time;
    } else {
        if (Unknown08 > 0.1f) {
            if (animation == 0x2DF) {
                Unknown46C0.play(0x2E0, 0, 5);
                AirPredictor.func_00123B10();
            } else {
                AirPredictor.updateTimes();
            }
            if (AirPredictor.getUnknown08() > 0.1f && isSafeSurface(AirPredictor.getUnknown40())) {
                const t4Vector& landing = AirPredictor.Unknown20;
                const t4Vector& normal = AirPredictor.Unknown30;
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
                        Unknown46C0.play(0x224, 0, 5);
                        setMotionState(1);
                        setControlState(CS_NaturalAir);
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
    if (grounded && Unknown10 > 0.25f && isSafeSurface(SurfaceType)) {
        float up = Unknown180 * GroundNormal;
        gpBXAudio->WipeoutSlideStart(this);
        if (GroundNormal.Vector.Z > 0.34906584f) {
            if (up > 0.75f) {
                Unknown46C0.play(0x2DC, 0, 5);
            } else if (up < -0.75f) {
                Unknown46C0.play(0x2DD, 0, 5);
            } else {
                t4Vector torque = Unknown180 % GroundNormal;
                torque *= time * (up < 0.0f ? -400000.0f : 400000.0f) * Unknown70.getM();
                Unknown70.setL(Unknown70.getL() + torque);
            }
        }
    }
    if (Unknown0C > 0.5f && Unknown10 > 0.1f && isSafeSurface(SurfaceType) && ~Unknown70.getW() < 7.0f
        && GroundNormal.Vector.Z > 0.34906584f) {
        t4Vector toPath = !(IntersectPos - Position);
        if (EA::Math::fAbs(toPath * Unknown180) > 0.8f && Unknown1A0 * GroundNormal > 0.85f && updateGround()
            && isSafeSurface(SurfaceType)) {
            if (Unknown46C0.getCurrentAnimCategory(0) == 0x11) {
                Unknown46C0.play(0x250, 0, 5);
            } else {
                Unknown46C0.play(0x251, 0, 5);
            }
            setMotionState(2);
            setControlState(CS_Cruise);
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
            if (Unknown180 * GroundNormal > 0.0f) {
                Unknown46C0.play(0x2DC, 0, 5);
            } else {
                Unknown46C0.play(0x2DD, 0, 5);
            }
            playGetUpAnim();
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
    gpBXAudio->WipeoutSlideEnd(this);
    if (next != 6) {
        gpBXAudio->func_00218B68(this);
    }
    func_00122D70();
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", setupMass__14cWipeOutMotion);
#ifdef SKIP_ASM
void func_00236530(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia);

t4Vector cWipeOutMotion::setupMass()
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

INCLUDE_ASM("_Unknown/tu_0010C198", setupBody__14cWipeOutMotion);
#ifdef SKIP_ASM
void cWipeOutMotion::setupBody()
{
    tPose pose;
    // The centre has a name of its own, as in stepBody; with the call in place the function drops to 88.6%.
    t4Vector centre = setupMass();
    pose.Q = Unknown170;
    pose.P = centre;
    Unknown70.Pose = pose;
    Unknown70.setV(Velocity);
    Unknown70.setW(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    WipeOut.Velocity *= -1.0f;
    Unknown2F0 = WipeOut.Velocity;
    if (Unknown70.pointVelocity(WipeOut.Unknown00) * WipeOut.Velocity < 0.0f) {
        Unknown70.rigidImpact(0.15f, 0.0f, WipeOut.Unknown00, WipeOut.Velocity);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", stepBody__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
void cWipeOutMotion::stepBody(float time, tIntersectInfo* info)
{
    t4Vector centre = setupMass();
    float damping = 0.5f;
    t4Vector force = t4Vector(0.0f, 0.0f, -1900.8359f / Unknown70.getInvM(), 0.0f) - damping * Unknown70.getP();
    t4Vector torque = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - damping * Unknown70.getL();
    if (Unknown08 < 0.15f) {
        t4Vector toPath = PathPos - centre;
        toPath = !(toPath - GroundNormal * (toPath * GroundNormal));
        force += 600.0f / Unknown70.getInvM() * toPath;
    }
    Unknown70.stepMotion(time, force, torque);
    Unknown70.updateImplicit();
    resolveBody(time, info);
    t4Vector offset =
        Unknown170.invxform(t4Vector(centre.Vector.X, centre.Vector.Y, centre.Vector.Z, 1.0f) - Position);
    Unknown170 = Unknown70.Pose.Q;
    Position = Unknown70.Pose.P - Unknown170.xform(offset);
    Velocity = Unknown70.Vel;
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", resolveBody__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
// Descriptive name: The rider's collision spheres tested while lying down.
extern int kLyingSphereMask; // the spheres to test while he lies

// Moves the body out of the ground and off the instances it hits.
void cWipeOutMotion::resolveBody(float time, tIntersectInfo* result)
{
    Unknown470.setSphMask(kLyingSphereMask);
    result->HitType = tUnknown2E0_3;
    tIntersectInfo info;
    cWorldBoarder world(&Unknown470, false);
    float depth = terrainIntersect(&gCourseData, &world, &info, 0);
    if (depth > 0.0f) {
        t4Vector push = depth * info.Inorm;
        Unknown70.func_00110830(push);
        Unknown470.ApplyOffset(push);
        t4Vector velocity = Unknown70.pointVelocity(info.Ipos);
        if (velocity * info.Inorm < 0.0f) {
            addNormalDivergence(info.Inorm);
            rumbleOnHit(info.Ipos, Unknown70.Vel, info.Inorm);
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
        depth = terrainIntersect(&gCourseData, &world, &info, 0);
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
                addNormalDivergence(info.Inorm);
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
    depth = staticObjectIntersect(&gCourseData, &world, &info);
    if (depth > 0.0f) {
        info.Inorm = !(info.Inorm - info.Inorm * GroundNormal * GroundNormal);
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
            onInstanceCollide(inst, reinterpret_cast<tScriptRider*>(static_cast<cBoarder*>(this)),
                          reinterpret_cast<const tScriptPose*>(&collide), reinterpret_cast<const tScriptPose*>(&info));
            if (inst->m_iFlags & 0x80) {
                addNormalDivergence(info.Inorm);
                Unknown70.rigidImpact(0.5f, 0.0f, info.Ipos, info.Inorm);
            }
            gpBXAudio->CollisionSound(this, inst);
        }
    }
    for (cBroadPhasePair* pair = Unknown700.Pairs; pair; pair = pair->Next[pair->isSecond(&Unknown700)]) {
        int other = !pair->isSecond(&Unknown700);
        cBxSortObjNode* node = pair->Boxes[other]->Owner;
        switch (node->ObjNodeType) {
        case 0:
            hitRoller(static_cast<cRollerNode*>(node));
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

INCLUDE_ASM("_Unknown/tu_0010C198", hitNode__14cWipeOutMotionP15cControllerNode);
#ifdef SKIP_ASM
// The body against an object that a controller node drives.
void cWipeOutMotion::hitNode(cControllerNode* node)
{
    tIntersectInfo info;
    cWorldBoarder world(&Unknown470, true);
    if (node->intersectInstance(&world, &info) > 0.0f) {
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

INCLUDE_ASM("_Unknown/tu_0010C198", hitRoller__14cWipeOutMotionP11cRollerNode);
#ifdef SKIP_ASM
// The body against a roller: both bounce off, and the roller is set off.
void cWipeOutMotion::hitRoller(cRollerNode* roller)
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
            roller->startRolling(0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", playGetUpAnim__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the animation for getting up. It depends on how he lies to the point he is to face; the rotation and the
// place are changed so that he doesn't jump.
void cWipeOutMotion::playGetUpAnim()
{
    const float limit = 0.70710677f;
    t4Vector pivot(Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108(), 0.0f);
    t4Vector before = Unknown170.xform(pivot);
    t4Vector ahead = !(IntersectPos - Position);
    float side = Unknown1A0 * ahead;
    float front = Unknown190 * ahead;
    if (Unknown46C0.getCurrentAnimID(0) == 0x2DD) {
        rotateOrientation(Unknown190, 1.5707964f);
        if (side > limit) {
            Unknown46C0.play(0x24E, 0, 5);
        } else if (front > limit) {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                rotateOrientation(Unknown1A0, 1.5707964f);
                Unknown46C0.setHeadingOffset(0.0f);
                Unknown1B4 = 0;
            } else {
                rotateOrientation(Unknown1A0, -1.5707964f);
                Unknown46C0.setHeadingOffset(3.1415927f);
                Unknown1B4 = 1;
            }
            if (Unknown420 == 2) {
                Unknown46C0.play(0x253, 0, 5);
            } else {
                Unknown46C0.setUnknown014(1);
                Unknown46C0.play(0x24F, 0, 5);
            }
        } else if (side < -limit) {
            rotateOrientation(Unknown1A0, 3.1415927f);
            Unknown46C0.play(0x24D, 0, 5);
        } else {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                rotateOrientation(Unknown1A0, -1.5707964f);
            } else {
                rotateOrientation(Unknown1A0, 1.5707964f);
            }
            Unknown46C0.play(0x24F, 0, 5);
        }
    } else {
        rotateOrientation(Unknown190, -1.5707964f);
        if (side > limit) {
            rotateOrientation(Unknown1A0, 3.1415927f);
            Unknown46C0.play(0x24A, 0, 5);
        } else if (front > limit) {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                rotateOrientation(Unknown1A0, 1.5707964f);
                Unknown46C0.setHeadingOffset(0.0f);
                Unknown1B4 = 0;
            } else {
                rotateOrientation(Unknown1A0, -1.5707964f);
                Unknown46C0.setHeadingOffset(3.1415927f);
                Unknown1B4 = 1;
            }
            if (Unknown420 == 2) {
                Unknown46C0.play(0x252, 0, 5);
            } else {
                Unknown46C0.setUnknown014(1);
                Unknown46C0.play(0x24C, 0, 5);
            }
        } else if (side < -limit) {
            Unknown46C0.play(0x24B, 0, 5);
        } else {
            if (Unknown464->Unknown40 && Unknown420 == 2) {
                rotateOrientation(Unknown1A0, -1.5707964f);
            } else {
                rotateOrientation(Unknown1A0, 1.5707964f);
            }
            Unknown46C0.play(0x24C, 0, 5);
        }
    }
    t4Vector moved = Unknown46C0.getCurrentAnimPosition(0);
    t4Vector after = Unknown170.xform(moved);
    Position += before - after;
    setMotionState(6);
    setControlState(CS_WipeoutRecover);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", playFallAnim__14cWipeOutMotion);
#ifdef SKIP_ASM
void cWipeOutMotion::playFallAnim()
{
    int lying = Unknown46C0.getCurrentAnimCategory(0) == 0x11;
    float along = Unknown1A0 * GroundNormal;
    gpBXAudio->WipeoutHit(this);
    if (along < -0.7f) {
        if (lying) {
            Unknown46C0.play(0x2E4, 0, 5);
        } else {
            Unknown46C0.play(0x2EB, 0, 5);
        }
        return;
    }
    if (along > 0.7f) {
        if (lying) {
            Unknown46C0.play(0x2E3, 0, 5);
        } else {
            Unknown46C0.play(0x2EA, 0, 5);
        }
        return;
    }
    along = Unknown190 * GroundNormal;
    if (along > 0.7f) {
        if (lying) {
            Unknown46C0.play(0x2E5, 0, 5);
        } else {
            Unknown46C0.play(0x2EC, 0, 5);
        }
        return;
    }
    if (along < -0.7f) {
        if (lying) {
            Unknown46C0.play(0x2E6, 0, 5);
        } else {
            Unknown46C0.play(0x2ED, 0, 5);
        }
        return;
    }
    along = Unknown180 * GroundNormal;
    if (along > 0.0f) {
        if (lying) {
            Unknown46C0.play(0x2E1, 0, 5);
        } else {
            Unknown46C0.play(0x2E8, 0, 5);
        }
    } else {
        if (lying) {
            Unknown46C0.play(0x2E2, 0, 5);
        } else {
            Unknown46C0.play(0x2E9, 0, 5);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", getSnowForce__14cWipeOutMotionPC12tAIUnknown24ff);
#ifdef SKIP_ASM
extern float D_0031D304;

// The snow's push on the body at a depth, like cGroundMotion::getSnowForce.
float cWipeOutMotion::getSnowForce(const tAIUnknown24* surface, float depth, float depthSpeed)
{
    float force;
    if (depth > 0.0f) {
        force = -(surface->Gravity / D_0031D304) * depth;
        if (depthSpeed > 0.0f) {
            force += -surface->PowderDamping * depthSpeed;
        }
    } else if (depth > -PowderDepth1G) {
        force = -surface->Gravity * depth / PowderDepth1G;
        force += -surface->PowderDamping * depthSpeed;
    } else {
        force = surface->Gravity * (1.0f - (depth + PowderDepth1G) / (PowderDepth3G - PowderDepth1G));
        if (depthSpeed < 0.0f) {
            force += -depthSpeed * 60.0f;
        } else {
            force += -surface->PowderDamping * depthSpeed;
        }
    }
    return force;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", findGround__14cWipeOutMotion);
#ifdef SKIP_ASM
// Looks for the ground under the body, 400 either way along the old normal.
bool cWipeOutMotion::findGround()
{
    tIntersectInfo info;
    t4Vector reach = 400.0f * GroundNormal;
    t4Vector offset = Unknown170.xform(t4Vector(Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108(), 0.0f));
    t4Vector centre = Position + offset - offset * GroundNormal * GroundNormal;
    cWorldLine line(centre - reach, centre + reach, 0.5f, kIntPrecision_Med);
    if (terrainIntersect(&gCourseData, &line, &info, 0) < 0.0f) {
        GroundNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
        SlipDir = !(Unknown1A0 - Unknown1A0 * GroundNormal * GroundNormal);
        Unknown2B0 = Unknown1A0;
        Unknown2E0 = tUnknown2E0_3;
        return false;
    } else {
        SurfaceType = info.Stype;
        Unknown2E0 = info.HitType;
        GroundNormal = info.Inorm;
        SlipDir = !(Unknown1A0 - Unknown1A0 * GroundNormal * GroundNormal);
        SnowOffset = (Position - info.Ipos) * GroundNormal;
        Unknown2B0 = func_00128A18(GroundNormal, Unknown1A0);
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
    updateGround();
    Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", loseFocus__21cWipeOutRecoverMotioni);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::loseFocus(int next)
{
    updateGround();
    Unknown08 = 0;
    gpBXAudio->func_00218B68(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010C198", resolve__21cWipeOutRecoverMotion);
#ifdef SKIP_ASM
// Lets the rider slide on the ground while he gets up, and turns him to face down the course.
void cWipeOutRecoverMotion::resolve()
{
    const tAIUnknown24* surface = &cAppMan::TheAppMan->Unknown730->Unknown24->Unknown000[SurfaceType];
    float along = GroundNormal.Vector.Z * surface->Gravity;
    t4Vector accel(GroundNormal.Vector.X * along, GroundNormal.Vector.Y * along, along - surface->Gravity, 0.0f);
    Position += Velocity * (1.0f / 60.0f);
    Velocity += accel * (1.0f / 60.0f);
    Velocity *= 0.98333335f;
    updateGround();
    float offset = bracket(-8.333333f, SnowOffset + PowderDepth1G, 8.333333f);
    Position -= scaled(GroundNormal, offset);
    SnowOffset -= offset;
    Velocity -= GroundNormal * (Velocity * GroundNormal);
    tquat rotation;
    identity(rotation);
    rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), GroundNormal);
    t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
    t4Vector facing = IntersectPos - Position;
    facing = !(facing - GroundNormal * (facing * GroundNormal));
    rotation.prerotateto(rotation.xform(ahead), facing);
    Unknown170 = func_00250A48(Unknown170, rotation, 1.0f / 12.0f);
    updateOrientationImplicit();
    Unknown470.sphMask = kGetUpSphereMask;
    checkObjectCollisions();
    checkTerrainCollision();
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

INCLUDE_ASM("_Unknown/tu_0010C198", isSecond__15cBroadPhasePairP14cBroadPhaseBox);
#ifdef SKIP_ASM
int cBroadPhasePair::isSecond(cBroadPhaseBox* box)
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

INCLUDE_ASM("_Unknown/tu_0010C198", addTo__FR8t4VectorRC8t4Vector);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
unsigned int kGetUpSphereMask = 0xFC3; // the spheres to test while he gets up
int kLyingSphereMask = 0x273C3;        // the spheres to test while he lies
