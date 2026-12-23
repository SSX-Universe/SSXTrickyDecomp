#include "common.h"
#include "ai/boarderhandler.h"
#ifdef SKIP_ASM
#include "ai/aiworld.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "object/objunknown346488.h"
#include "ui/overlaycolours.h"

tquat func_00250A48(const tquat& from, const tquat& to, float amount);
#endif

INCLUDE_ASM("_Unknown/tu_0010B068", gainFocus__16cRailSlideMotioni);
#ifdef SKIP_ASM
void cRailSlideMotion::gainFocus(int previous)
{
    Unknown08 = 0.0f;
    Unknown0C = 0.0f;
    Unknown284.RateSlide(0.0f, 1.6666666f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010B068", loseFocus__16cRailSlideMotioni);
#ifdef SKIP_ASM
void cRailSlideMotion::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown284.set(-0.25f);
    rider->Unknown284.RateSlide(1.0f, 1.6666666f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010B068", resolve__16cRailSlideMotion);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
// Descriptive name: a row of a matrix, by value.
static inline t4Vector row(const t4Matrix& m, int i)
{
    return m.Rows[i];
}

// Moves the rider one frame along the rail, or away from it when he's too far off.
void cRailSlideMotion::resolve()
{
    bool onRail = false;
    float time = Unknown12C * (1.0f / 60.0f);
    tIntersectInfo info;
    t4Vector direction = !Unknown150;
    const t4Vector& boardPos = row(Unknown4A60, 3);
    const t4Vector& side = row(Unknown4A60, 0);
    const t4Vector& front = row(Unknown4A60, 1);
    const t4Vector& up = row(Unknown4A60, 2);
    if (func_00259330(&D_00346488, boardPos, direction, &info)) {
        Unknown290 = info.Stype;
        Unknown2D0 = info.Ipos;
        if (direction * info.Inorm < 0.0f) {
            info.Inorm *= -1.0f;
        }
        float relSpeed;
        float speed = ~Unknown150;
        if (speed < 555.55554f) {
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
        float scale = Unknown284.X;
        if (Unknown0C < 0.6f) {
            Unknown284.X = 1.0f;
            scale = 1.0f;
        }
        float maxSide = scale * 150.0f + (1.0f - scale) * 80.0f;
        float maxFront = scale * 50.0f + (1.0f - scale) * 50.0f;
        float maxUp = scale * 50.0f + (1.0f - scale) * 30.0f;
        if (EA::Math::fAbs(sideDistance) < maxSide && EA::Math::fAbs(frontDistance) < maxFront &&
            EA::Math::fAbs(upDistance) < maxUp) {
            float sideOffset = Unknown190 * offset;
            onRail = true;
            Unknown0C += time;

            // Snap the height toward the rail and turn the velocity onto it.
            float upOffset = bracket(-8.333333f, offset * Unknown1A0, 8.333333f);
            Unknown140 += scaled(Unknown1A0, upOffset);
            float along = Unknown150 * info.Inorm;
            t4Vector railVelocity = scaled(info.Inorm, along);
            float blend = time * 30.0f;
            Unknown150 = scaled(railVelocity, blend) + scaled(Unknown150, 1.0f - blend);

            static t4Vector gravity(0.0f, 0.0f, -980.0f, 0.0f);
            t4Vector accel = info.Inorm * (gravity * info.Inorm) - scaled(railVelocity, 0.0f);
            if (Unknown130 > 0.0f) {
                accel += scaled(info.Inorm, Unknown130 * (along > 0.0f ? 2450.8232f : -2450.8232f));
            }
            Unknown150 += accel * time;
            Unknown140 += Unknown150 * time;

            // Slide sideways by the lean, with a drift that pulls back to the rail early on or on steep rails and
            // otherwise pushes outward.
            float turnRate = bracket(0.5f, relSpeed, 2.0f) * 145.07674f;
            float slide = (Unknown1A0.Vector.Z < 0.0f ? Unknown214.X : -Unknown214.X) * turnRate;
            bool steep = EA::Math::fAbs(info.Inorm.Vector.Z) > 0.92f;
            float drift;
            if (Unknown0C < 0.6f || steep) {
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
            if (Unknown1A0.Vector.Z < 0.0f && EA::Math::fAbs(sideOffset) < 20.0f) {
                if (sideOffset > 0.0f) {
                    slide = -290.15347f < slide ? -290.15347f : slide;
                } else {
                    slide = slide < 290.15347f ? 290.15347f : slide;
                }
            }
            Unknown140 += scaled(Unknown190, slide * time);

            // Lean with the distance from the rail.
            float lean;
            if (Unknown1DC == 3 || Unknown1DC == 4) {
                lean = sideOffset * 0.6981317f * 0.0125f;
            } else {
                lean = sideOffset * 0.34906584f * (1.0f / 30.0f);
            }
            if (Unknown1A0.Vector.Z < 0.0f) {
                lean = -lean;
            }
            Unknown08 = rateslide(Unknown08, lean, 5.0f);
            float sine;
            float cosine;
            func_00250C10(Unknown08, &sine, &cosine);
            t4Vector upNormal;
            if (!steep) {
                upNormal = !(t4Vector(0.0f, 0.0f, 1.0f, 0.0f) - info.Inorm * info.Inorm.Vector.Z);
                if (upNormal * Unknown1A0 < 0.0f) {
                    upNormal *= -1.0f;
                }
            } else {
                t4Vector sideways = !(Unknown1A0 % info.Inorm);
                t4Vector upward = info.Inorm % sideways;
                upNormal = scaled(upward, cosine) - scaled(sideways, sine);
            }
            Unknown2A0 = upNormal;
            t4Vector sideNormal = upNormal % info.Inorm;
            t4Vector leanUp = scaled(upNormal, cosine) + scaled(sideNormal, sine);
            tquat rotation;
            identity(rotation);
            rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), leanUp);
            t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
            rotation.prerotateto(rotation.xform(ahead), info.Inorm);
            Unknown170 = func_00250A48(Unknown170, rotation, 1.0f / 12.0f);
            func_00129008();
        } else {
            // Push the rider off the rail, away from it.
            t4Vector push = !offset;
            if (EA::Math::fAbs(push * info.Inorm) > 0.5f) {
                push = info.Inorm;
            }
            if (Unknown150 * push < 0.0f) {
                t4Vector heading = !Unknown150;
                push = !(push - heading * (push * heading));
            }
            Unknown150 -= scaled(push, 277.77777f);
        }
    }
    if (!onRail) {
        Unknown214.clear();
        func_0011B018(Unknown5820.func_00156618(Unknown1B4 != Unknown464->Unknown40, Unknown1DC, 0, 0));
        func_0012BEE0();
        func_00127298();
        func_0011F610(1);
        cSpinControlState& spin = *Unknown5AE0;
        spin.Unknown76C = 0.0f;
        spin.Unknown770 = 0.0f;
        spin.Unknown58 = 0;
        func_0011F608(0x10);
    } else {
        Unknown470.Unknown24 = 3;
        func_00125088();
        func_00126250();
        Unknown470.Unknown24 = 0xFFFFFFFF;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010B068", writeToReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideMotionState* state = this;
    state->StateSize = sizeof(cRailSlideMotionState);
    state->StateMarker = 0xDEADBF15;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0010B068", readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideMotionState*>(this)), sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0010B068", _GLOBAL_$I$gainFocus__16cRailSlideMotioni);

INCLUDE_ASM("_Unknown/tu_0010B068", func_0010C120__5tquatffff);

INCLUDE_ASM("_Unknown/tu_0010B068", func_0010C138);

INCLUDE_ASM("_Unknown/tu_0010B068", func_0010C168);
