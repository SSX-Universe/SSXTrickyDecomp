#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/game.h"
#include "object/objunknown346488.h"
#include "intersect/worldboarder.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"
#include "sound/ssxSpeech.h"
#endif

INCLUDE_ASM("ai/motion/airmotion", gainFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(int previous)
{
    AirPredictor.func_00123B10();
    cBoarder* rider = this;
    rider->Unknown1E4 = 0x1A;
    rider->Unknown1E8 = 0;
    rider->Unknown1EC = 0;
    gpBXAudio->Lift(rider, rider->ControlState == CS_NaturalAir);
}
#endif

INCLUDE_ASM("ai/motion/airmotion", loseFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown13C = 0;
    rider->Unknown138 = 0.0f;
}
#endif

INCLUDE_ASM("ai/motion/airmotion", resolve__10cAirMotion);
#ifdef SKIP_ASM
// Moves the rider one frame through the air, and lets him land, knock against something or fall.
void cAirMotion::resolve()
{
    predictFlight(TimeWarp * (1.0f / 60.0f), Position, Velocity, 0);
    AirPredictor.updateTimes();
    if (AirPredictor.GuessLandSurface != eST_Undefined) {
        if (SurfaceType != AirPredictor.GuessLandSurface) {
            SurfaceType = AirPredictor.GuessLandSurface;
            Unknown29C = 0x80000001;
        } else if (Unknown29C >= 0) {
            Unknown29C = 0;
        }
    }
    tIntersectInfo info;
    int inAir = 1;
    float closing = 0.0f;
    const t4Vector& up = RiderMatrix.getZAxis();
    t4Vector offset(-Model.Skeletons[Model.PartSkeletons[0]].getUnknown108(), 1.0f);
    t4Vector base = RiderMatrix * offset;
    t4Vector start = base + -100.0f * up;
    t4Vector end = base + 200.0f * up;
    cWorldLine line(start, end, 0.5f, kIntPrecision_Med);
    float depth = terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&Unknown430));
    if (depth >= 0.0f) {
        GroundNormal = info.Inorm;
        closing = GroundNormal * Velocity;
        if (closing < 0.0f) {
            tquat turned = Rotation;
            t4Vector position = Position;
            float sine;
            float cosine;
            fSinCos(SpinAngle * -0.5f, &sine, &cosine);
            tquat lean(cosine, 0.0f, 0.0f, sine);
            fSinCos(FlipAngle * -0.5f, &sine, &cosine);
            lean *= tquat(cosine, sine, 0.0f, 0.0f);
            turned *= lean;
            t4Vector foot(0.0f, 0.0f, Model.Skeletons[Model.PartSkeletons[0]].getUnknown108().Vector.Z, 0.0f);
            t4Vector offset = turned.xform(lean.invxform(foot) - foot);
            Position += offset;
            bool free = updateGround();
            Position = position;
            if (free) {
                closing = GroundNormal * Velocity;
                if (SnowOffset < cAppMan::TheAppMan->Game->SnowCache->SurfData[SurfaceType].AirHeight * 0.5f) {
                    inAir = 0;
                    if (SnowOffset < 0.0f) {
                        Position = SurfacePos - offset;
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
                        Rotation = multiply(turn, Rotation);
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
                    flagEventBoostPowerUp(RiderMetrix.evWipeout(0));
                }
            }
        }
        Unknown470.sphMask = 0xFFFFFFFF;
    } else {
        AirPredictor.land();
        Unknown5AE0->cLandNormalControl::func_001049A0(closing);
        // The factor is 0xBA3CBE63, one step from -0.00072 (-1 over 50 km/h in cm/s), which gives 0xBA3CBE62.
        rumble(closing * -0.00072000007f);
        if (RiderAnim.getCurrentAnimCategory(kSEQR_Graft) == kANCAT_LandBobble) {
            RiderAnim.blendOutAll();
        }
        float first;
        float second;
        if (checkLanding(GroundNormal, first, second)) {
            LastLandSpeed = -closing;
            bool fakie = IsRidingFakie != Entry->IsGoofy;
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
            int tricks = RiderMetrix.Totals.NumUberTricks;
            float points = RiderMetrix.evLand(0, fakie, GroundNormal.Vector.Z < 0.7f);
            flagEventBoostPowerUp(points);
            float levels[10] = { 0.75f, 0.68f, 0.6f, 0.55f, 0.5f, 0.45f, 0.4f, 0.35f, 0.3f, 0.25f };
            if (RiderMetrix.Totals.NumUberTricks > tricks) {
                func_00122D88(2.0f);
                scheduleGoodReaction(1, 100.0f);
                if (func_0011F430() && tricks < 6) {
                    SayUberTrick(gpBXAudio, this);
                }
                Unknown28 = (Unknown28 + 1) % 4;
            } else if (points > levels[Entry->Rank]) {
                scheduleGoodReaction(1, points);
            }
            Unknown5AE0->addLanding(closing);
            gpBXAudio->Land(this, points);
        } else {
            LastLandSpeed = -closing;
            tAIUnknownWipeOut wipeOut;
            wipeOut.Unknown00 = info.Ipos;
            wipeOut.Unknown10 = !Velocity;
            wipeOut.Velocity = info.Inorm;
            wipeOut.Unknown30 = closing;
            rumbleOnHit(info.Ipos, Velocity, info.Inorm);
            flagEventWipeout(wipeOut);
            flagEventBoostPowerUp(RiderMetrix.evWipeout(0));
        }
        func_00122D70();
    }
}
#endif

#ifdef SKIP_ASM
// As in ai/boarderrender.cpp: with the product written in place, playLandAnim keeps -1 in a saved register (96.1%).
static inline t4Vector operator-(const t4Vector& a) { return -1.0f * a; }
#endif

INCLUDE_ASM("ai/motion/airmotion", playLandAnim__10cAirMotionfff);
#ifdef SKIP_ASM
// Starts the landing: picks the animation by how far the rider is turned and leans, and how fast he falls.
void cAirMotion::playLandAnim(float turn, float lean, float fall)
{
    bool backwards = EA::Math::kPi / 2.0f < EA::Math::fAbs(turn);
    bool leaning = lean < -0.7853982f;
    bool hard = fall < -2777.1052f;
    setMotionState(MS_Ground);
    if (RiderAnim.getCurrentAnimCategory(kSEQR_Body) == kANCAT_Grab) {
        cBoarder* rider = this;
        rider->Crouch.set(1.0f);
        rider->Brake.clear();
        rider->Lean.clear();
        rider->AnimLean.clear();
        rider->RiderAnim.play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
        setControlState(CS_LandNormal);
    } else if (BoardKind == kBoard_Alpine) {
        if (backwards) {
            IsRidingFakie = !IsRidingFakie;
            float direction = IsRidingFakie ? EA::Math::kPi : 0.0f;
            cBoarderAnim* animation = &RiderAnim;
            animation->HeadingOffset = minradian(direction);
            rotateOrientation(Up, EA::Math::kPi);
            RiderAnim.changeHeadingOffset(-EA::Math::kPi);
            SlipDir = -SlipDir;
            DigDir = -DigDir;
            if (IsRidingFakie != Entry->IsGoofy) {
                RiderAnim.play(kAID_L_FAKIE, 0, PLAY_FROM_START);
            } else {
                RiderAnim.play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
            }
            setControlState(CS_LandHard);
        } else if (IsRidingFakie != Entry->IsGoofy) {
            RiderAnim.play(kAID_L_FAKIE, 0, PLAY_FROM_START);
            setControlState(CS_LandHard);
        } else if (hard) {
            RiderAnim.play(kAID_L_ATOMIC, 0, PLAY_FROM_START);
            setControlState(CS_LandHard);
        } else if (leaning) {
            RiderAnim.play(kAID_L_TAIL, 0, PLAY_FROM_START);
            setControlState(CS_LandHard);
        } else {
            RiderAnim.play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
            setControlState(CS_LandNormal);
        }
    } else if (leaning || hard) {
        if (backwards) {
            if (leaning) {
                RiderAnim.play(kAID_L_TAILBWD, 0, PLAY_FROM_START);
            } else {
                RiderAnim.play(kAID_L_ATOMICBWD, 0, PLAY_FROM_START);
            }
        } else if (leaning) {
            RiderAnim.play(kAID_L_TAIL, 0, PLAY_FROM_START);
        } else {
            RiderAnim.play(kAID_L_ATOMIC, 0, PLAY_FROM_START);
        }
        setControlState(CS_LandHard);
    } else {
        RiderAnim.play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
        setControlState(CS_LandNormal);
    }
}
#endif

INCLUDE_ASM("ai/motion/airmotion", writeToReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cAirMotionState* state = this;
    state->StateSize = sizeof(cAirMotionState);
    state->StateMarker = 0xDEADBEF0;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("ai/motion/airmotion", readFromReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("ai/motion/airmotion", _GLOBAL_$I$gainFocus__10cAirMotioni);

INCLUDE_ASM("ai/motion/airmotion", func_00109728);

INCLUDE_ASM("ai/motion/airmotion", func_001097F8);

INCLUDE_ASM("ai/motion/airmotion", func_00109828);
