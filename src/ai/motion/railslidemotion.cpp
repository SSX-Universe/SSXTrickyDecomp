#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ai/boarderhandler.h"
#include "sound/bxaudio.h"
#include "ai/aiworld.h"
#include "main/game.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "object/objunknown346488.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("ai/motion/railslidemotion", gainFocus__16cRailSlideMotioni);
#ifdef SKIP_ASM
void cRailSlideMotion::gainFocus(int previous)
{
    RailLeanAngle = 0.0f;
    RailTime = 0.0f;
    RailBoardTolScale.RateSlide(0.0f, 1.6666666f);
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", loseFocus__16cRailSlideMotioni);
#ifdef SKIP_ASM
void cRailSlideMotion::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->RailBoardTolScale.set(-0.25f);
    rider->RailBoardTolScale.RateSlide(1.0f, 1.6666666f);
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", resolve__16cRailSlideMotion);
#ifdef SKIP_ASM
// Moves the rider one frame along the rail, or away from it when they're too far off.
void cRailSlideMotion::resolve()
{
    bool onRail = false;
    float time = TimeWarp * (1.0f / 60.0f);
    tIntersectInfo info;
    t4Vector direction = !Velocity;
    const t4Vector& boardPos = BoardMatrix.getOffset();
    const t4Vector& side = BoardMatrix.getXAxis();
    const t4Vector& front = BoardMatrix.getYAxis();
    const t4Vector& up = BoardMatrix.getZAxis();
    if (splineIntersect(&gCourseData, boardPos, direction, &info)) {
        SurfaceType = info.Stype;
        SurfacePos = info.Ipos;
        if (direction * info.Inorm < 0.0f) {
            info.Inorm *= -1.0f;
        }
        float relSpeed;
        float speed = ~Velocity;
        if (speed < kph2cps(20.0f)) {
            relSpeed = 0.5f;
        } else {
            relSpeed = speed * 0.00090000004f;
        }
        t4Vector offset = info.Ipos - boardPos;
        float relSpeedSq = relSpeed * relSpeed;
        t4Vector foot = offset;
        foot += front * -30.0f;
        float sideDistance = side * foot;
        float frontDistance = front * foot;
        float upDistance = up * foot;
        float scale = RailBoardTolScale.X;
        if (RailTime < 0.6f) {
            RailBoardTolScale.X = 1.0f;
            scale = 1.0f;
        }
        float maxSide = scale * 150.0f + (1.0f - scale) * 80.0f;
        float maxFront = scale * 50.0f + (1.0f - scale) * 50.0f;
        float maxUp = scale * 50.0f + (1.0f - scale) * 30.0f;
        if (EA::Math::fAbs(sideDistance) < maxSide && EA::Math::fAbs(frontDistance) < maxFront &&
            EA::Math::fAbs(upDistance) < maxUp) {
            float sideOffset = Side * offset;
            onRail = true;
            RailTime += time;

            // Snap the height toward the rail and turn the velocity onto it.
            float upOffset = bracket(-8.333333f, offset * Up, 8.333333f);
            Position += scaled(Up, upOffset);
            float along = Velocity * info.Inorm;
            t4Vector railVelocity = scaled(info.Inorm, along);
            float blend = time * 30.0f;
            Velocity = scaled(railVelocity, blend) + scaled(Velocity, 1.0f - blend);

            static t4Vector gravity(0.0f, 0.0f, -980.0f, 0.0f);
            t4Vector accel = info.Inorm * (gravity * info.Inorm) - scaled(railVelocity, 0.0f);
            if (BoostWarp > 0.0f) {
                accel += scaled(info.Inorm, BoostWarp * (along > 0.0f ? 2450.8232f : -2450.8232f));
            }
            Velocity += accel * time;
            Position += Velocity * time;

            // Slide sideways by the lean, with a drift that pulls back to the rail early on or on steep rails and
            // otherwise pushes outward.
            float turnRate = bracket(0.5f, relSpeed, 2.0f) * 145.07674f;
            float slide = (Up.Vector.Z < 0.0f ? Lean.X : -Lean.X) * turnRate;
            bool steep = EA::Math::fAbs(info.Inorm.Vector.Z) > 0.92f;
            float drift;
            if (RailTime < 0.6f || steep) {
                drift = -5.0f;
            } else {
                drift = 1.8153523f;
            }
            if (EA::Math::fAbs(sideOffset) < 2.5000005f) {
                drift = -1.0f < drift ? -1.0f : drift;
            }
            float pull = drift * bracket(1.0f, 1.0f / relSpeedSq, 4.0f);
            float driftOffset = sideOffset;
            if (drift >= 0.0f) {
                driftOffset = bracket(-20.0f, sideOffset, 20.0f);
            }
            slide -= driftOffset * pull;
            if (Up.Vector.Z < 0.0f && EA::Math::fAbs(sideOffset) < 20.0f) {
                if (sideOffset > 0.0f) {
                    slide = -290.15347f < slide ? -290.15347f : slide;
                } else {
                    slide = slide < 290.15347f ? 290.15347f : slide;
                }
            }
            Position += scaled(Side, slide * time);

            // Lean with the distance from the rail.
            float lean;
            if (RailslideMode == kRSM_FS || RailslideMode == kRSM_BS) {
                lean = sideOffset * deg2rad(40.0f) * 0.0125f;
            } else {
                lean = sideOffset * deg2rad(20.0f) * (1.0f / 30.0f);
            }
            if (Up.Vector.Z < 0.0f) {
                lean = -lean;
            }
            RailLeanAngle = rateslide(RailLeanAngle, lean, 5.0f);
            float sine;
            float cosine;
            fSinCos(RailLeanAngle, &sine, &cosine);
            t4Vector upNormal;
            if (!steep) {
                upNormal = !(t4Vector(0.0f, 0.0f, 1.0f, 0.0f) - info.Inorm * info.Inorm.Vector.Z);
                if (upNormal * Up < 0.0f) {
                    upNormal *= -1.0f;
                }
            } else {
                t4Vector sideways = !(Up % info.Inorm);
                t4Vector upward = info.Inorm % sideways;
                upNormal = scaled(upward, cosine) - scaled(sideways, sine);
            }
            GroundNormal = upNormal;
            t4Vector sideNormal = upNormal % info.Inorm;
            t4Vector leanUp = scaled(upNormal, cosine) + scaled(sideNormal, sine);
            tquat rotation;
            identity(rotation);
            rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), leanUp);
            t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
            rotation.prerotateto(rotation.xform(ahead), info.Inorm);
            Rotation = slerp(Rotation, rotation, 1.0f / 12.0f);
            updateOrientationImplicit();
        } else {
            // Push the rider off the rail, away from it.
            t4Vector push = !offset;
            if (EA::Math::fAbs(push * info.Inorm) > 0.5f) {
                push = info.Inorm;
            }
            if (Velocity * push < 0.0f) {
                t4Vector heading = !Velocity;
                push = !(push - heading * (push * heading));
            }
            Velocity -= scaled(push, kph2cps(10.0f));
        }
    }
    if (!onRail) {
        Lean.clear();
        flagEventBoostPowerUp(RiderMetrix.evTakeoff(IsRidingFakie != Entry->IsGoofy, RailslideMode, 0, 0));
        endRailslide();
        playJumpAnim();
        setMotionState(MS_Air);
        cSpinControlState& spin = *Handler;
        spin.SpinSpeed = 0.0f;
        spin.FlipSpeed = 0.0f;
        spin.IsLateSpin = false;
        setControlState(CS_Spin);
    } else {
        SphereTree.sphMask = 3; // the body and the head
        checkObjectCollisions();
        checkTerrainCollision();
        SphereTree.sphMask = 0xFFFFFFFF;
    }
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", writeToReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideMotionState* state = this;
    state->StateSize = sizeof(cRailSlideMotionState);
    state->StateMarker = kStateMarker_RailSlideMotion;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideMotionState*>(this)), sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", _GLOBAL_$I$gainFocus__16cRailSlideMotioni);

INCLUDE_ASM("ai/motion/railslidemotion", set__5tquatffff);

INCLUDE_ASM("ai/motion/railslidemotion", func_0010C138);

INCLUDE_ASM("ai/motion/railslidemotion", func_0010C168);
