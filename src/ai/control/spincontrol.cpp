#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "main/lessonman.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "math/eamath.h"
#endif

INCLUDE_ASM("ai/control/spincontrol", gainFocus__18cNaturalAirControli);
#ifdef SKIP_ASM
void cNaturalAirControl::gainFocus(int previous)
{
    cBoarder* rider = this;
    rider->Brake.RateSlide(0.0f, 4.0f);
    cNaturalAirControlState::Unknown08 = rider->Lean.X;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", update__18cNaturalAirControlRC11tControlCmd);
#ifdef SKIP_ASM
void cNaturalAirControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
    if (id == kAID_A_FALLRECOVER) {
        cBoarder* rider = this;
        rider->Crouch.set(1.0f);
    } else {
        moveCrouch(cmd.NaturalAirCmd.getUnknown2());
    }
    func_00127918(cmd.NaturalAirCmd.getUnknown26(), cmd.NaturalAirCmd.getUnknown28());
    func_00127D08();
    int isPressed = cmd.NaturalAirCmd.Unknown0;
    if (id == kAID_A_FALLRECOVER) {
        cBoarder* rider = this;
        rider->Unknown1F0.clear();
    } else if (Brake.X == 0.0f && Lean.X == 0.0f && AnimLean.X == 0.0f &&
               PrewindSpin.X == 0.0f && PrewindFlip.X == 0.0f) {
        if (cmd.NaturalAirCmd.getUnknown8() != 0.0f || Crouch.X < 0.5f || isPressed) {
            Unknown1F0.set(1.0f - Crouch.X);
            if (AirPredictor.getUnknown44() > 0.35f) {
                playJumpAnim();
            }
            cSpinControl& spin = *Unknown5AE0;
            spin.cSpinControlState::Unknown76C = 0.0f;
            spin.cSpinControlState::Unknown770 = 0.0f;
            spin.Unknown58 = 0;
            setControlState(CS_Spin);
        }
    } else if (isPressed) {
        Lean.RateSlide(0.0f, 4.0f);
        AnimLean.RateSlide(0.0f, 4.0f);
        PrewindSpin.RateSlide(0.0f, 4.0f);
        PrewindFlip.RateSlide(0.0f, 4.0f);
    } else if (Lean.Z == 0.0f) {
        Lean.RateSlide(0.0f, 4.0f);
        AnimLean.RateSlide(0.0f, 4.0f);
        if (PrewindSpin.X != 0.0f && cmd.NaturalAirCmd.getUnknown14() == 0.0f) {
            PrewindSpin.RateSlide(0.0f, 4.0f);
        }
        if (PrewindFlip.X != 0.0f && cmd.NaturalAirCmd.getUnknown20() == 0.0f) {
            PrewindFlip.RateSlide(0.0f, 4.0f);
        }
    } else {
        setupLean(cmd.NaturalAirCmd.getUnknown8());
        if (EA::Math::fAbs(cNaturalAirControlState::Unknown08) <= EA::Math::fAbs(Lean.X)) {
            Lean.X = cNaturalAirControlState::Unknown08;
        } else {
            Lean.RateSlide(0.0f, 4.0f);
        }
        if (id == kAID_RL_BASECYCLEFAST) {
            AnimLean.RateSlide(Lean.X, 2.0f);
        } else {
            AnimLean.RateSlide(0.0f, 2.0f);
        }
    }
    if (cmd.NaturalAirCmd.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", writeToReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cNaturalAirControlState& state = *this;
    state.StateMarker = 0xDEADBF0F;
    state.StateSize = sizeof(cNaturalAirControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", readFromReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cNaturalAirControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", gainFocus__12cSpinControli);
#ifdef SKIP_ASM
void cSpinControl::gainFocus(int previous)
{
    if (Unknown138 > 0.0f) {
        cSpinControlState::Unknown76C *= 1.6f;
        cSpinControlState::Unknown770 *= 1.6f;
    }
    if (IsRidingFakie != Entry->IsGoofy) {
        cSpinControlState::Unknown76C *= 0.8f;
        cSpinControlState::Unknown770 *= 0.8f;
    }
    if (cSpinControlState::Unknown76C > 0.0f) {
        cSpinControlState::Unknown14 = cSpinControlState::Unknown76C;
        cSpinControlState::Unknown18 = cSpinControlState::Unknown76C * 0.3f;
        cSpinControlState::Unknown1C = cSpinControlState::Unknown76C < 1.3962634f ? cSpinControlState::Unknown76C : 1.3962634f;
    } else if (cSpinControlState::Unknown76C < 0.0f) {
        cSpinControlState::Unknown18 = cSpinControlState::Unknown76C;
        cSpinControlState::Unknown14 = cSpinControlState::Unknown76C * 0.3f;
        cSpinControlState::Unknown1C = -cSpinControlState::Unknown76C < 1.3962634f ? -cSpinControlState::Unknown76C : 1.3962634f;
    } else {
        cSpinControlState::Unknown18 = cSpinControlState::Unknown14 = cSpinControlState::Unknown1C = 0.0f;
    }
    if (cSpinControlState::Unknown770 > 0.0f) {
        cSpinControlState::Unknown20 = cSpinControlState::Unknown770;
        cSpinControlState::Unknown24 = cSpinControlState::Unknown770 * 0.3f;
        cSpinControlState::Unknown28 = cSpinControlState::Unknown770 < 1.3962634f ? cSpinControlState::Unknown770 : 1.3962634f;
    } else if (cSpinControlState::Unknown770 < 0.0f) {
        cSpinControlState::Unknown24 = cSpinControlState::Unknown770;
        cSpinControlState::Unknown20 = cSpinControlState::Unknown770 * 0.3f;
        cSpinControlState::Unknown28 = -cSpinControlState::Unknown770 < 1.3962634f ? -cSpinControlState::Unknown770 : 1.3962634f;
    } else {
        cSpinControlState::Unknown24 = cSpinControlState::Unknown20 = cSpinControlState::Unknown28 = 0.0f;
    }
    cSpinControlState::Unknown0C = 0.0f;
    cSpinControlState::Unknown10 = 0.0f;
    Unknown5C = 0;
    Unknown64 = 0;
    Unknown60 = 0;
    AirAdjTargetFB = 0.0f;
    AirAdjTargetLR = 0.0f;
    if (RiderAnim.getCurrentAnimCategory(kSEQR_Body) == kANCAT_SpinChange) {
        SpinStep = kSpinStep_Start;
    } else {
        SpinStep = kSpinStep_Settle;
    }
    getAirTurn(cSpinControlState::Unknown40, cSpinControlState::Unknown34);
    if (!RailslideMode || Up.Vector.Z > 0.0f) {
        t4Vector up =
            !(AirPredictor.GuessLandNormal + t4Vector(0.0f, 0.0f, AirPredictor.GuessLandNormal.Vector.Z * 0.5f, 0.0f));
        float angle = EA::Math::fAbs(cSpinControlState::Unknown34);
        float limit = up.Vector.Z * 2.0943952f;
        if (angle > (limit < 1.3962634f ? 1.3962634f : limit)) {
            cSpinControlState::Unknown34 = 0.0f;
        }
    }
    cBoarder* rider = this;
    rider->Lean.RateSlide(0.0f, 4.0f);
    rider->AnimLean.clear();
    Unknown50 = 0.0f;
    Unknown54 = 0.0f;
}
#endif

#ifdef SKIP_ASM
// Descriptive name: keeps a speed range at least least wide on its larger side.
static inline void keepRange(float& low, float& high, float least)
{
    if (low < 0.0f) {
        if (-least < high) {
            high = -least;
            if (-least < low) {
                low = -least;
            }
        }
    } else if (low < least) {
        low = least;
        if (high < least) {
            high = least;
        }
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", update__12cSpinControlRC11tControlCmd);
#ifdef SKIP_ASM
void cSpinControl::update(const tControlCmd& cmd)
{
    float time = TimeWarp * (1.0f / 60.0f);
    float left = AirPredictor.AirTimeLeft;
    if (left > 0.0f && cSpinControlState::Unknown34 != 0.0f) {
        float turn = bracket(left * -1.3962634f, cSpinControlState::Unknown34, left * 1.3962634f);
        float share = time / (left < time ? time : left);
        turn *= share;
        cSpinControlState::Unknown34 -= turn;
        float sine;
        float cosine;
        fSinCos(turn * 0.5f, &sine, &cosine);
        Rotation *= tquat(cosine, sine * Unknown40.Vector.X, sine * Unknown40.Vector.Y, sine * Unknown40.Vector.Z);
        updateOrientationImplicit();
    }
    SpinAngle += cSpinControlState::Unknown76C * time;
    FlipAngle += cSpinControlState::Unknown770 * time;
    RiderMetrix.evSpin(static_cast<int>(Entry->IsGoofy ? -SpinAngle * (180.0f / EA::Math::kPi)
                                                 : SpinAngle * (180.0f / EA::Math::kPi)));
    RiderMetrix.evFlip(static_cast<int>(FlipAngle * (180.0f / EA::Math::kPi)));

    float spin = cmd.SpinCmd.getUnknown12();
    float flip = cmd.SpinCmd.getUnknown14();
    if (Unknown58 && !cmd.SpinCmd.Unknown10) {
        spin = cmd.SpinCmd.getUnknown16();
        flip = cmd.SpinCmd.getUnknown18();
    }
    if ((spin == 0.0f && flip == 0.0f) || SpinStep == kSpinStep_Settle) {
        if (SpinStep != kSpinStep_Settle) {
            func_00102800();
            SpinStep = kSpinStep_Settle;
            Unknown5C = 0;
            Unknown1F0.clear();
            if (Unknown14 < 0.0f) {
                Unknown14 = 0.0f;
            } else {
                cSpinControlState::Unknown18 = 0.0f;
            }
            cSpinControlState::Unknown1C = 0.0f;
            if (cSpinControlState::Unknown20 < 0.0f) {
                cSpinControlState::Unknown20 = 0.0f;
            } else {
                cSpinControlState::Unknown24 = 0.0f;
            }
            cSpinControlState::Unknown28 = 0.0f;
            int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
            if (id == kAID_A_OUTOFSPINBS || id == kAID_A_OUTOFSPINFS) {
                Unknown0C = 0.0f;
                Unknown10 = EA::Math::kPi;
                if (IsRidingFakie) {
                    Unknown10 = -Unknown10;
                }
                if (id == kAID_A_OUTOFSPINFS) {
                    Unknown10 = -Unknown10;
                }
            } else {
                Unknown10 = 0.0f;
            }
            Unknown54 = Unknown50 = 2.0f * EA::Math::kPi;
        } else {
            int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
            if (id == kAID_A_OUTOFSPINBS || id == kAID_A_OUTOFSPINFS) {
                float progress = RiderAnim.getCurrentAnimFramePercent(kSEQR_Body);
                float turn = (progress - Unknown0C) * EA::Math::kPi;
                Unknown0C = progress;
                if (IsRidingFakie) {
                    turn = -turn;
                }
                if (id == kAID_A_OUTOFSPINFS) {
                    turn = -turn;
                }
                SpinAngle += turn;
                Unknown10 -= turn;
            }
        }
        float angle = SpinAngle + Unknown10;
        float spinLeft = minradian(angle);
        float off = EA::Math::fAbs(minradian(angle - AirAdjTargetLR * 2.0943952f));
        if (off < 0.6981317f) {
            spinLeft = -spinLeft;
        } else if (off > 2.443461f) {
            spinLeft = -minradian(spinLeft - EA::Math::kPi);
        } else if (Unknown14 > 0.0f) {
            if (spinLeft < 0.0f) {
                spinLeft += EA::Math::kPi;
            }
        } else if (spinLeft > 0.0f) {
            spinLeft -= EA::Math::kPi;
        }
        float flipLeft = minradian(FlipAngle);
        if (EA::Math::fAbs(minradian(FlipAngle - AirAdjTargetFB * 2.0943952f)) < 0.6981317f) {
            flipLeft = -flipLeft;
        } else if (cSpinControlState::Unknown20 > 0.0f) {
            if (flipLeft < 0.0f) {
                flipLeft += 2.0f * EA::Math::kPi;
            }
        } else if (flipLeft > 0.0f) {
            flipLeft -= 2.0f * EA::Math::kPi;
        }
        if (EA::Math::fAbs(spinLeft) < Unknown50) {
            Unknown50 = EA::Math::fAbs(spinLeft);
        }
        float spinStep = bracket(-Unknown50, spinLeft, Unknown50);
        if (EA::Math::fAbs(flipLeft) < Unknown54) {
            Unknown54 = EA::Math::fAbs(flipLeft);
        }
        float flipStep = bracket(-Unknown54, flipLeft, Unknown54);
        float rate = (Entry->Stats[12] * 0.6741781f * (1.0f / 255.0f) + 0.5449139f) * 150.53665f;
        cSpinControlState::Unknown76C = rate * spinStep * time;
        cSpinControlState::Unknown770 = rate * flipStep * time;
    } else {
        spin *= EA::Math::fAbs(cSpinControlState::Unknown18 + Unknown14);
        flip *= -EA::Math::fAbs(cSpinControlState::Unknown24 + cSpinControlState::Unknown20);
        cSpinControlState::Unknown76C = rateslide(cSpinControlState::Unknown76C, spin, time * 75.0f);
        cSpinControlState::Unknown770 = rateslide(cSpinControlState::Unknown770, flip, time * 75.0f);
    }

    float damping = Entry->Stats[12] * 0.002014339f * (1.0f / 255.0f) + 0.9930117f;
    cSpinControlState::Unknown18 *= damping;
    Unknown14 *= damping;
    cSpinControlState::Unknown20 *= damping;
    cSpinControlState::Unknown24 *= damping;
    keepRange(cSpinControlState::Unknown18, Unknown14, cSpinControlState::Unknown1C);
    keepRange(cSpinControlState::Unknown24, cSpinControlState::Unknown20, cSpinControlState::Unknown28);
    cSpinControlState::Unknown76C = bracket(cSpinControlState::Unknown18, cSpinControlState::Unknown76C, Unknown14);
    cSpinControlState::Unknown770 = bracket(cSpinControlState::Unknown24, cSpinControlState::Unknown770,
                                            cSpinControlState::Unknown20);

    switch (SpinStep) {
    case kSpinStep_Start:
        if (updateTweak(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0) ||
            RiderAnim.getCurrentAnimCategory(kSEQR_Body) == kANCAT_SpinCycle) {
            SpinStep = kSpinStep_Cycle;
        } else {
            func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        }
        break;
    case kSpinStep_Settle: {
        if (updateTweak(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0)) {
            Unknown5C = 0;
            Unknown1F0.RateSlide(0.0f, 3.3333333f);
            break;
        }
        func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
        if (id == kAID_A_OUTOFSPINBS || id == kAID_A_OUTOFSPINFS || id == kAID_A_FAKIETOAIR) {
            break;
        }
        bool isStill = false;
        if (EA::Math::fAbs(cSpinControlState::Unknown76C) < 0.7f &&
            EA::Math::fAbs(cSpinControlState::Unknown770) < 0.7f) {
            isStill = true;
        }
        if (isStill) {
            if (startGrabSpin(cmd)) {
                return;
            }
            if (!Unknown5C) {
                if (Unknown1F0.X == 0.0f && BoardKind != kBoard_Alpine) {
                    t4Vector ahead = AirPredictor.GuessLandVelocity;
                    t4Vector up = AirPredictor.GuessLandNormal;
                    t4Vector forward = RiderMatrix.getYAxis();
                    t4Vector flat = !(forward - forward * up * up);
                    if (flat * ahead < 0.0f && forward * Velocity < 277.77777f) {
                        float spinSine;
                        float spinCosine;
                        float flipSine;
                        float flipCosine;
                        fSinCos(SpinAngle * -0.5f, &spinSine, &spinCosine);
                        fSinCos(FlipAngle * -0.5f, &flipSine, &flipCosine);
                        tquat rotation(spinCosine, 0.0f, 0.0f, spinSine);
                        rotation *= tquat(flipCosine, flipSine, 0.0f, 0.0f);
                        rotation *= tquat(0.0f, 0.0f, 0.0f, 1.0f);
                        rotation *= tquat(flipCosine, -flipSine, 0.0f, 0.0f);
                        rotation *= tquat(spinCosine, 0.0f, 0.0f, -spinSine);
                        Rotation *= rotation;
                        updateOrientationImplicit();
                        t4Vector pivot(0.0f, 0.0f, Model.Skeletons[Model.PartSkeletons[0]].getUnknown108().Vector.Z,
                            0.0f);
                        Position -= Rotation.xform(pivot - rotation.xform(pivot));
                        IsRidingFakie = !IsRidingFakie;
                        RiderAnim.changeHeadingOffset(EA::Math::kPi);
                        RiderAnim.setHeadingOffset(IsRidingFakie ? EA::Math::kPi : 0.0f);
                        RiderAnim.setIsFlipped(IsRidingFakie);
                        RiderAnim.play(kAID_A_FAKIETOAIR, 0, PLAY_FROM_START);
                        Unknown64 ^= 1;
                        if (cSpinControlState::Unknown34 != 0.0f) {
                            getAirTurn(Unknown40, cSpinControlState::Unknown34);
                        }
                        break;
                    }
                }
                func_00127D08();
                if (id == kAID_J_AIRT2S) {
                    if (Velocity.Vector.Z > 0.0f) {
                        Unknown1F0.RateSlide(0.0f, 2.1666667f);
                    } else {
                        const cAirPredictor& air = AirPredictor;
                        float rest = air.AirTimeLeft - 0.25f;
                        if (rest > 0.0f) {
                            Unknown1F0.RateSlide(1.0f - rest / (rest + EA::Math::fAbs(air.ApexTimeLeft)), 3.3333333f);
                        } else {
                            Unknown1F0.RateSlide(1.0f, 3.3333333f);
                        }
                    }
                }
            }
        }
        float adjustSpin = cmd.SpinCmd.getUnknown20();
        float adjustFlip = cmd.SpinCmd.getUnknown22();
        if (Unknown5C) {
            float step = (Entry->Stats[2] * 0.6545031f * (1.0f / 255.0f) + 0.54741764f) * 1.3750083f * time;
            if (adjustSpin != 0.0f) {
                float previous = AirAdjTargetLR;
                float value = rateslide(previous, adjustSpin, step);
                AirAdjTargetLR = value;
                SpinAngle += (value - previous) * 2.0943952f;
            }
            if (adjustFlip != 0.0f) {
                if (Unknown60) {
                    adjustFlip = -adjustFlip;
                }
                float previous = AirAdjTargetFB;
                float value = rateslide(previous, -adjustFlip, step);
                AirAdjTargetFB = value;
                FlipAngle += (value - previous) * 2.0943952f;
            }
            func_00127D08();
        } else if (adjustSpin != 0.0f || adjustFlip != 0.0f) {
            AirAdjTargetLR = 0.0f;
            AirAdjTargetFB = 0.0f;
            RiderAnim.play(kAID_AA_BWD, 0, PLAY_FROM_START);
            func_00127D08();
            Unknown5C = 1;
            Unknown60 = isStill && EA::Math::fAbs(minradian(SpinAngle)) > EA::Math::kPi / 2.0f;
            if (Unknown64) {
                Unknown60 ^= 1;
            }
        }
        break;
    }
    case kSpinStep_Cycle:
        if (updateTweak(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0)) {
            Unknown1F0.RateSlide(0.0f, 3.3333333f);
            AirAdjTargetLR = 0.0f;
            AirAdjTargetFB = 0.0f;
        } else {
            func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        }
        break;
    }
    if (cmd.SpinCmd.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", startGrabSpin__12cSpinControlRC11tControlCmd);
#ifdef SKIP_ASM
// Starts a grab spin in the direction of the stick, if there is one. The animation goes by the eighth it points to.
int cSpinControl::startGrabSpin(const tControlCmd& cmd)
{
    float spin = 0.0f;
    float flip = 0.0f;
    if (cmd.SpinCmd.Unknown10) {
        spin = cmd.SpinCmd.getUnknown12();
        flip = -cmd.SpinCmd.getUnknown14();
    } else {
        spin = cmd.SpinCmd.getUnknown16();
        flip = -cmd.SpinCmd.getUnknown18();
    }
    if (spin != 0.0f || flip != 0.0f) {
        float slope = EA::Math::fATan2(EA::Math::fAbs(flip), EA::Math::fAbs(spin));
        if (slope > 1.3962256f) {
            spin = 0.0f;
        } else if (slope < 0.17457072f) {
            flip = 0.0f;
        }
        if (IsRidingFakie) {
            flip = -flip;
        }
        float rate = Entry->Stats[12] * 0.6741781f * (1.0f / 255.0f) + 0.5449139f;
        float spinRate = rate * spin * 5.2530804f;
        float flipRate = rate * flip * 5.2530804f;
        if (IsRidingFakie) {
            flipRate = -flipRate;
        }
        cSpinControlState::Unknown76C = spinRate;
        cSpinControlState::Unknown770 = flipRate;
        Unknown58 = 1;
        float angle;
        if (IsRidingFakie) {
            angle = EA::Math::fATan2(-flip, -spin);
        } else {
            angle = EA::Math::fATan2(flip, spin);
        }
        RiderAnim.blendOutAll();
        if (angle > 2.3561945f || angle < -2.3561945f) {
            RiderAnim.play(kAID_A_INTOSPINFS, 0, PLAY_FROM_START);
        } else if (angle > EA::Math::kPi / 2.0f && angle < EA::Math::kPi) {
            RiderAnim.play(kAID_A_INTOMISTYFS, 0, PLAY_FROM_START);
        } else if (angle > 0.7853982f && angle < 2.3561945f) {
            RiderAnim.play(kAID_A_INTOFLIPFWD, 0, PLAY_FROM_START);
        } else if (angle > 0.0f && angle < EA::Math::kPi / 2.0f) {
            RiderAnim.play(kAID_A_INTOMISTYBS, 0, PLAY_FROM_START);
        } else if (angle > -0.7853982f && angle < 0.7853982f) {
            RiderAnim.play(kAID_A_INTOSPINBS, 0, PLAY_FROM_START);
        } else if (angle > -EA::Math::kPi / 2.0f && angle < 0.0f) {
            RiderAnim.play(kAID_A_INTORODEOBS, 0, PLAY_FROM_START);
        } else if (angle > -2.3561945f && angle < -0.7853982f) {
            RiderAnim.play(kAID_A_INTOFLIPBWD, 0, PLAY_FROM_START);
        } else if (angle > -EA::Math::kPi && angle < -EA::Math::kPi / 2.0f) {
            RiderAnim.play(kAID_A_INTORODEOFS, 0, PLAY_FROM_START);
        }
        flagEventBoostPowerUp(RiderMetrix.evLateSpin(IsRidingFakie));
        setControlState(CS_Void);
        setControlState(CS_Spin);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", func_00102800__12cSpinControl);
#ifdef SKIP_ASM
void cSpinControl::func_00102800()
{
    cBoarderAnim* animation = &RiderAnim;
    animation->FrameRateFactor = Entry->Stats[12] * 0.6741781f * (1.0f / 255.0f) + 0.5449139f;
    switch (animation->getCurrentAnimID(kSEQR_Body)) {
    case kAID_A_INTOFLIPFWD:
        RiderAnim.play(kAID_A_OUTOFFLIPFWD, 0, PLAY_FROM_START);
        break;
    case kAID_A_INTOFLIPBWD:
        RiderAnim.play(kAID_A_OUTOFFLIPBWD, 0, PLAY_FROM_START);
        break;
    case kAID_A_INTOMISTYBS:
        RiderAnim.play(kAID_A_OUTOFMISTYBS, 0, PLAY_FROM_START);
        break;
    case kAID_A_INTOMISTYFS:
        RiderAnim.play(kAID_A_OUTOFMISTYFS, 0, PLAY_FROM_START);
        break;
    case kAID_A_INTORODEOBS:
        RiderAnim.play(kAID_A_OUTOFRODEOBS, 0, PLAY_FROM_START);
        break;
    case kAID_A_INTORODEOFS:
        RiderAnim.play(kAID_A_OUTOFRODEOFS, 0, PLAY_FROM_START);
        break;
    case kAID_A_INTOSPINFS:
        RiderAnim.play(kAID_A_OUTOFSPINFS, 0, PLAY_FROM_START);
        break;
    case kAID_RSA_FS_INTOFSROT:
        RiderAnim.play(kAID_A_OUTOFSPINFS, 0, PLAY_FROM_START);
        break;
    case kAID_RSA_FS_INTOFLIPFWD:
        RiderAnim.play(kAID_A_OUTOFFLIPFWD, 0, PLAY_FROM_START);
        break;
    case kAID_RSA_FS_INTOFLIPBWD:
        RiderAnim.play(kAID_A_OUTOFFLIPBWD, 0, PLAY_FROM_START);
        break;
    case kAID_RSA_BS_INTOFSROT:
        RiderAnim.play(kAID_A_OUTOFSPINFS, 0, PLAY_FROM_START);
        break;
    case kAID_RSA_BS_INTOFLIPFWD:
        RiderAnim.play(kAID_A_OUTOFFLIPFWD, 0, PLAY_FROM_START);
        break;
    case kAID_RSA_BS_INTOFLIPBWD:
        RiderAnim.play(kAID_A_OUTOFFLIPBWD, 0, PLAY_FROM_START);
        break;
    case kAID_A_FLIPCYCLEFWD:
        RiderAnim.play(kAID_A_OUTOFFLIPFWD, 0, PLAY_FROM_START);
        break;
    case kAID_A_FLIPCYCLEBWD:
        RiderAnim.play(kAID_A_OUTOFFLIPBWD, 0, PLAY_FROM_START);
        break;
    case kAID_A_MISTYCYCLEBS:
        RiderAnim.play(kAID_A_OUTOFMISTYBS, 0, PLAY_FROM_START);
        break;
    case kAID_A_MISTYCYCLEFS:
        RiderAnim.play(kAID_A_OUTOFMISTYFS, 0, PLAY_FROM_START);
        break;
    case kAID_A_RODEOCYCLEBS:
        RiderAnim.play(kAID_A_OUTOFRODEOBS, 0, PLAY_FROM_START);
        break;
    case kAID_A_RODEOCYCLEFS:
        RiderAnim.play(kAID_A_OUTOFRODEOFS, 0, PLAY_FROM_START);
        break;
    case kAID_A_INTOSPINBS:
    case kAID_A_SPINCYCLEBS:
    case kAID_RSA_FS_INTOBSROT:
    case kAID_RSA_BS_INTOBSROT:
        RiderAnim.play(kAID_A_OUTOFSPINBS, 0, PLAY_FROM_START);
        break;
    case kAID_A_SPINCYCLEFS:
        RiderAnim.play(kAID_A_OUTOFSPINFS, 0, PLAY_FROM_START);
        break;
    }
    RiderAnim.FrameRateFactor = 1.0f;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", loseFocus__12cSpinControli);
#ifdef SKIP_ASM
// Takes the spin and the flip into the rider's own rotation, about the bone's height.
void cSpinControl::loseFocus(int next)
{
    if (SpinAngle != 0.0f || FlipAngle != 0.0f) {
        float sine;
        float cosine;
        fSinCos(SpinAngle * -0.5f, &sine, &cosine);
        tquat rotation(cosine, 0.0f, 0.0f, sine);
        fSinCos(FlipAngle * -0.5f, &sine, &cosine);
        rotation *= tquat(cosine, sine, 0.0f, 0.0f);
        Rotation *= rotation;
        updateOrientationImplicit();
        t4Vector pivot(0.0f, 0.0f, Model.Skeletons[Model.PartSkeletons[0]].getUnknown108().Vector.Z, 0.0f);
        Position += Rotation.xform(rotation.invxform(pivot) - pivot);
        SpinAngle = 0.0f;
        FlipAngle = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", writeToReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cSpinControlState& state = *this;
    state.StateMarker = 0xDEADBF19;
    state.StateSize = sizeof(cSpinControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", readFromReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cSpinControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", _GLOBAL_$I$gainFocus__18cNaturalAirControli);

// Retail's copy of multiplyQuats (math/quat.h).
INCLUDE_ASM("ai/control/spincontrol", multiplyQuats__FRC5tquatT0);

// A copy of the inline operator (math/vector.h).
INCLUDE_ASM("ai/control/spincontrol", __ml__FRC8t4Vectorf);

INCLUDE_ASM("ai/control/spincontrol", scaled__FRC8t3Vectorf);
