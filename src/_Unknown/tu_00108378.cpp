#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#ifdef SKIP_ASM
#include "sound/bxaudio.h"
#include "object/objunknown346488.h"
#include "intersect/worldboarder.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"

void func_00233448(cBXAudio* audio, cBoarder* rider);
#endif

INCLUDE_ASM("_Unknown/tu_00108378", resolve__10cAirMotion);
#ifdef SKIP_ASM
// Moves the rider one frame through the air, and lets him land, knock against something or fall.
void cAirMotion::resolve()
{
    predictFlight(Unknown12C * (1.0f / 60.0f), Position, Velocity, 0);
    AirPredictor.updateTimes();
    if (AirPredictor.Unknown40 != -1) {
        if (SurfaceType != AirPredictor.Unknown40) {
            SurfaceType = AirPredictor.Unknown40;
            Unknown29C = 0x80000001;
        } else if (Unknown29C >= 0) {
            Unknown29C = 0;
        }
    }
    tIntersectInfo info;
    int inAir = 1;
    float closing = 0.0f;
    const t4Vector& up = Unknown4AA0.getZAxis();
    t4Vector offset(-Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108(), 1.0f);
    t4Vector base = Unknown4AA0 * offset;
    t4Vector start = base + -100.0f * up;
    t4Vector end = base + 200.0f * up;
    cWorldLine line(start, end, 0.5f, kIntPrecision_Med);
    float depth = terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&Unknown430));
    if (depth >= 0.0f) {
        GroundNormal = info.Inorm;
        closing = GroundNormal * Velocity;
        if (closing < 0.0f) {
            tquat turned = Unknown170;
            t4Vector position = Position;
            float sine;
            float cosine;
            fSinCos(SpinAngle * -0.5f, &sine, &cosine);
            tquat lean(cosine, 0.0f, 0.0f, sine);
            fSinCos(FlipAngle * -0.5f, &sine, &cosine);
            lean *= tquat(cosine, sine, 0.0f, 0.0f);
            turned *= lean;
            t4Vector foot(0.0f, 0.0f, Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108().Vector.Z, 0.0f);
            t4Vector offset = turned.xform(lean.invxform(foot) - foot);
            Position += offset;
            bool free = updateGround();
            Position = position;
            if (free) {
                closing = GroundNormal * Velocity;
                if (SnowOffset < cAppMan::TheAppMan->Unknown730->Unknown24->Unknown000[SurfaceType].AirHeight * 0.5f) {
                    inAir = 0;
                    if (SnowOffset < 0.0f) {
                        Position = Unknown2D0 - offset;
                        SnowOffset = 0.0f;
                    }
                }
            }
        }
    }
    if (inAir) {
        checkRailBoardCollisions();
        checkObjectCollisions();
        Unknown470.setSphMask(0xCF);
        cWorldBoarder test(&Unknown470, false);
        float hit = terrainIntersect(&gCourseData, &test, &info, 0);
        if (hit > 0.0f) {
            t4Vector push = 1.1f * info.Inorm * hit;
            moveFromCollision(push);
            Position += push;
            closing = info.Inorm * Velocity;
            if (closing < 0.0f) {
                float limit = closing * (-1.0f / (80.0f * (100000.0f / 3600.0f)));
                limit = (limit > 1.0f ? 1.0f : limit) * 0.3f + 0.6f;
                if (info.Inorm * up > limit) {
                    t4Vector cross = up % info.Inorm;
                    float length = ~cross;
                    if (EA::Math::fAbs(length) > 0.00001f) {
                        cross /= length;
                        float angle = EA::Math::fASin(length);
                        if (angle > 0.104719758f) {
                            angle = 0.104719758f;
                        }
                        float sine;
                        float cosine;
                        fSinCos(angle * 0.5f, &sine, &cosine);
                        tquat turn(cosine, sine * cross.Vector.X, sine * cross.Vector.Y, sine * cross.Vector.Z);
                        Unknown170 = multiply(turn, Unknown170);
                        updateOrientationImplicit();
                    }
                    Velocity -= closing * info.Inorm;
                } else {
                    tAIUnknownWipeOut wipeOut;
                    wipeOut.Unknown00 = info.Ipos;
                    wipeOut.Unknown10 = !Velocity;
                    wipeOut.Velocity = info.Inorm;
                    wipeOut.Unknown30 = closing;
                    rumbleOnHit(info.Ipos, Velocity, info.Inorm);
                    flagEventWipeout(wipeOut);
                    flagEventBoostPowerUp(Unknown5820.evWipeout(0));
                }
            }
        }
        Unknown470.sphMask = 0xFFFFFFFF;
    } else {
        AirPredictor.land();
        Unknown5AE0->cLandNormalControl::func_001049A0(closing);
        // The factor is 0xBA3CBE63, one step from -0.00072 (-1 over 50 km/h in cm/s), which gives 0xBA3CBE62.
        rumble(closing * -0.00072000007f);
        if (Unknown46C0.getCurrentAnimCategory(1) == 0x1A) {
            Unknown46C0.func_0015F050();
        }
        float first;
        float second;
        if (checkLanding(GroundNormal, first, second)) {
            Unknown798 = -closing;
            bool fakie = Unknown1B4 != Unknown464->Unknown40;
            if (EA::Math::fAbs(first) > 1.57079637f) {
                fakie = !fakie;
            }
            playLandAnim(first, second, closing);
            second = bracket(0.261799395f, EA::Math::fAbs(second), 0.87266463f);
            if (second > 0.261799395f) {
                Velocity *= second * -0.245418459f + 1.06425035f;
            }
            first = bracket(0.436332315f, EA::Math::fAbs(first), 1.39626336f);
            if (first > 0.436332315f) {
                Velocity *= first * -0.260324538f + 1.11358798f;
            }
            int tricks = Unknown5820.Unknown74.Unknown14;
            float points = Unknown5820.evLand(0, fakie, GroundNormal.Vector.Z < 0.7f);
            flagEventBoostPowerUp(points);
            float levels[10] = { 0.75f, 0.68f, 0.6f, 0.55f, 0.5f, 0.45f, 0.4f, 0.35f, 0.3f, 0.25f };
            if (Unknown5820.Unknown74.Unknown14 > tricks) {
                func_00122D88(2.0f);
                scheduleGoodReaction(1, 100.0f);
                if (func_0011F430() && tricks < 6) {
                    func_00233448(gpBXAudio, this);
                }
                Unknown28 = (Unknown28 + 1) % 4;
            } else if (points > levels[Unknown464->Unknown74]) {
                scheduleGoodReaction(1, points);
            }
            Unknown5AE0->addLanding(closing);
            gpBXAudio->Land(this, points);
        } else {
            Unknown798 = -closing;
            tAIUnknownWipeOut wipeOut;
            wipeOut.Unknown00 = info.Ipos;
            wipeOut.Unknown10 = !Velocity;
            wipeOut.Velocity = info.Inorm;
            wipeOut.Unknown30 = closing;
            rumbleOnHit(info.Ipos, Velocity, info.Inorm);
            flagEventWipeout(wipeOut);
            flagEventBoostPowerUp(Unknown5820.evWipeout(0));
        }
        func_00122D70();
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00108378", D_003625B8);

INCLUDE_RODATA("_Unknown/tu_00108378", D_003625C8);

#ifdef SKIP_ASM
// As in ai/boarderrender.cpp: with the product written in place, playLandAnim keeps -1 in a saved register (96.1%).
static inline t4Vector operator-(const t4Vector& a) { return -1.0f * a; }
#endif

INCLUDE_ASM("_Unknown/tu_00108378", playLandAnim__10cAirMotionfff);
#ifdef SKIP_ASM
// Starts the landing: picks the animation by how far the rider is turned and leans, and how fast he falls.
void cAirMotion::playLandAnim(float turn, float lean, float fall)
{
    bool backwards = 1.5707964f < EA::Math::fAbs(turn);
    bool leaning = lean < -0.7853982f;
    bool hard = fall < -2777.1052f;
    setMotionState(2);
    if (Unknown46C0.getCurrentAnimCategory(0) == 0xE) {
        cBoarder* rider = this;
        rider->Unknown208.set(1.0f);
        rider->Brake.clear();
        rider->Lean.clear();
        rider->Unknown268.clear();
        rider->Unknown46C0.play(0x1FF, 0, 5);
        setControlState(CS_LandNormal);
    } else if (Unknown420 == 2) {
        if (backwards) {
            Unknown1B4 = !Unknown1B4;
            float direction = Unknown1B4 ? 3.1415927f : 0.0f;
            cAIUnknown46C0* animation = &Unknown46C0;
            animation->Unknown020 = minradian(direction);
            rotateOrientation(Unknown1A0, 3.1415927f);
            Unknown46C0.changeHeadingOffset(-3.1415927f);
            SlipDir = -SlipDir;
            DigDir = -DigDir;
            if (Unknown1B4 != Unknown464->Unknown40) {
                Unknown46C0.play(0x240, 0, 5);
            } else {
                Unknown46C0.play(0x1FF, 0, 5);
            }
            setControlState(CS_LandHard);
        } else if (Unknown1B4 != Unknown464->Unknown40) {
            Unknown46C0.play(0x240, 0, 5);
            setControlState(CS_LandHard);
        } else if (hard) {
            Unknown46C0.play(0x23E, 0, 5);
            setControlState(CS_LandHard);
        } else if (leaning) {
            Unknown46C0.play(0x242, 0, 5);
            setControlState(CS_LandHard);
        } else {
            Unknown46C0.play(0x1FF, 0, 5);
            setControlState(CS_LandNormal);
        }
    } else if (leaning || hard) {
        if (backwards) {
            if (leaning) {
                Unknown46C0.play(0x243, 0, 5);
            } else {
                Unknown46C0.play(0x23F, 0, 5);
            }
        } else if (leaning) {
            Unknown46C0.play(0x242, 0, 5);
        } else {
            Unknown46C0.play(0x23E, 0, 5);
        }
        setControlState(CS_LandHard);
    } else {
        Unknown46C0.play(0x1FF, 0, 5);
        setControlState(CS_LandNormal);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00108378", writeToReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cAirMotionState* state = this;
    state->StateSize = sizeof(cAirMotionState);
    state->StateMarker = 0xDEADBEF0;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00108378", readFromReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00108378", _GLOBAL_$I$resolve__10cAirMotion);

INCLUDE_ASM("_Unknown/tu_00108378", func_00109728);

INCLUDE_ASM("_Unknown/tu_00108378", func_001097F8);

INCLUDE_ASM("_Unknown/tu_00108378", func_00109828);
