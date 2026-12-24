#include "common.h"
#include "ai/boarderhandler.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", gainFocus__18cNaturalAirControli);
#ifdef SKIP_ASM
void cNaturalAirControl::gainFocus(int previous)
{
    cBoarder* rider = this;
    rider->Brake.RateSlide(0.0f, 4.0f);
    cNaturalAirControlState::Unknown08 = rider->Lean.X;
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", update__18cNaturalAirControlRC11tControlCmd);
#ifdef SKIP_ASM
void cNaturalAirControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.getCurrentAnimID(0);
    if (id == 0x224) {
        cBoarder* rider = this;
        rider->Unknown208.set(1.0f);
    } else {
        moveCrouch(cmd.NaturalAirCmd.getUnknown2());
    }
    func_00127918(cmd.NaturalAirCmd.getUnknown26(), cmd.NaturalAirCmd.getUnknown28());
    func_00127D08();
    int isPressed = cmd.NaturalAirCmd.Unknown0;
    if (id == 0x224) {
        cBoarder* rider = this;
        rider->Unknown1F0.clear();
    } else if (Brake.X == 0.0f && Lean.X == 0.0f && Unknown268.X == 0.0f &&
               Unknown220.X == 0.0f && Unknown22C.X == 0.0f) {
        if (cmd.NaturalAirCmd.getUnknown8() != 0.0f || Unknown208.X < 0.5f || isPressed) {
            Unknown1F0.set(1.0f - Unknown208.X);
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
        Unknown268.RateSlide(0.0f, 4.0f);
        Unknown220.RateSlide(0.0f, 4.0f);
        Unknown22C.RateSlide(0.0f, 4.0f);
    } else if (Lean.Z == 0.0f) {
        Lean.RateSlide(0.0f, 4.0f);
        Unknown268.RateSlide(0.0f, 4.0f);
        if (Unknown220.X != 0.0f && cmd.NaturalAirCmd.getUnknown14() == 0.0f) {
            Unknown220.RateSlide(0.0f, 4.0f);
        }
        if (Unknown22C.X != 0.0f && cmd.NaturalAirCmd.getUnknown20() == 0.0f) {
            Unknown22C.RateSlide(0.0f, 4.0f);
        }
    } else {
        setupLean(cmd.NaturalAirCmd.getUnknown8());
        if (EA::Math::fAbs(cNaturalAirControlState::Unknown08) <= EA::Math::fAbs(Lean.X)) {
            Lean.X = cNaturalAirControlState::Unknown08;
        } else {
            Lean.RateSlide(0.0f, 4.0f);
        }
        if (id == 0x1FF) {
            Unknown268.RateSlide(Lean.X, 2.0f);
        } else {
            Unknown268.RateSlide(0.0f, 2.0f);
        }
    }
    if (cmd.NaturalAirCmd.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", writeToReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cNaturalAirControlState& state = *this;
    state.StateMarker = 0xDEADBF0F;
    state.StateSize = sizeof(cNaturalAirControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", readFromReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cNaturalAirControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", gainFocus__12cSpinControli);
#ifdef SKIP_ASM
void cSpinControl::gainFocus(int previous)
{
    if (Unknown138 > 0.0f) {
        cSpinControlState::Unknown76C *= 1.6f;
        cSpinControlState::Unknown770 *= 1.6f;
    }
    if (Unknown1B4 != Unknown464->Unknown40) {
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
    Unknown278 = 0.0f;
    Unknown274 = 0.0f;
    if (Unknown46C0.getCurrentAnimCategory(0) == 0xB) {
        cSpinControlState::Unknown08 = 0;
    } else {
        cSpinControlState::Unknown08 = 2;
    }
    getAirTurn(cSpinControlState::Unknown40, cSpinControlState::Unknown34);
    if (!Unknown1DC || Unknown1A0.Vector.Z > 0.0f) {
        t4Vector up = !(AirPredictor.Unknown30 + t4Vector(0.0f, 0.0f, AirPredictor.Unknown30.Vector.Z * 0.5f, 0.0f));
        float angle = EA::Math::fAbs(cSpinControlState::Unknown34);
        float limit = up.Vector.Z * 2.0943952f;
        if (angle > (limit < 1.3962634f ? 1.3962634f : limit)) {
            cSpinControlState::Unknown34 = 0.0f;
        }
    }
    cBoarder* rider = this;
    rider->Lean.RateSlide(0.0f, 4.0f);
    rider->Unknown268.clear();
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

INCLUDE_ASM("_Unknown/tu_001000B8", update__12cSpinControlRC11tControlCmd);
#ifdef SKIP_ASM
void cSpinControl::update(const tControlCmd& cmd)
{
    float time = Unknown12C * (1.0f / 60.0f);
    float left = AirPredictor.Unknown08;
    if (left > 0.0f && cSpinControlState::Unknown34 != 0.0f) {
        float turn = bracket(left * -1.3962634f, cSpinControlState::Unknown34, left * 1.3962634f);
        float share = time / (left < time ? time : left);
        turn *= share;
        cSpinControlState::Unknown34 -= turn;
        float sine;
        float cosine;
        fSinCos(turn * 0.5f, &sine, &cosine);
        Unknown170 *= tquat(cosine, sine * Unknown40.Vector.X, sine * Unknown40.Vector.Y, sine * Unknown40.Vector.Z);
        updateOrientationImplicit();
    }
    SpinAngle += cSpinControlState::Unknown76C * time;
    FlipAngle += cSpinControlState::Unknown770 * time;
    Unknown5820.evSpin(static_cast<int>(Unknown464->Unknown40 ? -SpinAngle * 57.295776f : SpinAngle * 57.295776f));
    Unknown5820.evFlip(static_cast<int>(FlipAngle * 57.295776f));

    float spin = cmd.SpinCmd.getUnknown12();
    float flip = cmd.SpinCmd.getUnknown14();
    if (Unknown58 && !cmd.SpinCmd.Unknown10) {
        spin = cmd.SpinCmd.getUnknown16();
        flip = cmd.SpinCmd.getUnknown18();
    }
    if ((spin == 0.0f && flip == 0.0f) || cSpinControlState::Unknown08 == 2) {
        if (cSpinControlState::Unknown08 != 2) {
            func_00102800();
            cSpinControlState::Unknown08 = 2;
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
            int id = Unknown46C0.getCurrentAnimID(0);
            if (id == 0x23C || id == 0x23D) {
                Unknown0C = 0.0f;
                Unknown10 = 3.1415927f;
                if (Unknown1B4) {
                    Unknown10 = -Unknown10;
                }
                if (id == 0x23D) {
                    Unknown10 = -Unknown10;
                }
            } else {
                Unknown10 = 0.0f;
            }
            Unknown54 = Unknown50 = 6.2831855f;
        } else {
            int id = Unknown46C0.getCurrentAnimID(0);
            if (id == 0x23C || id == 0x23D) {
                float progress = Unknown46C0.getCurrentAnimFramePercent(0);
                float turn = (progress - Unknown0C) * 3.1415927f;
                Unknown0C = progress;
                if (Unknown1B4) {
                    turn = -turn;
                }
                if (id == 0x23D) {
                    turn = -turn;
                }
                SpinAngle += turn;
                Unknown10 -= turn;
            }
        }
        float angle = SpinAngle + Unknown10;
        float spinLeft = minradian(angle);
        float off = EA::Math::fAbs(minradian(angle - Unknown274 * 2.0943952f));
        if (off < 0.6981317f) {
            spinLeft = -spinLeft;
        } else if (off > 2.443461f) {
            spinLeft = -minradian(spinLeft - 3.1415927f);
        } else if (Unknown14 > 0.0f) {
            if (spinLeft < 0.0f) {
                spinLeft += 3.1415927f;
            }
        } else if (spinLeft > 0.0f) {
            spinLeft -= 3.1415927f;
        }
        float flipLeft = minradian(FlipAngle);
        if (EA::Math::fAbs(minradian(FlipAngle - Unknown278 * 2.0943952f)) < 0.6981317f) {
            flipLeft = -flipLeft;
        } else if (cSpinControlState::Unknown20 > 0.0f) {
            if (flipLeft < 0.0f) {
                flipLeft += 6.2831855f;
            }
        } else if (flipLeft > 0.0f) {
            flipLeft -= 6.2831855f;
        }
        if (EA::Math::fAbs(spinLeft) < Unknown50) {
            Unknown50 = EA::Math::fAbs(spinLeft);
        }
        float spinStep = bracket(-Unknown50, spinLeft, Unknown50);
        if (EA::Math::fAbs(flipLeft) < Unknown54) {
            Unknown54 = EA::Math::fAbs(flipLeft);
        }
        float flipStep = bracket(-Unknown54, flipLeft, Unknown54);
        float rate = (Unknown464->Unknown0E[12] * 0.6741781f * (1.0f / 255.0f) + 0.5449139f) * 150.53665f;
        cSpinControlState::Unknown76C = rate * spinStep * time;
        cSpinControlState::Unknown770 = rate * flipStep * time;
    } else {
        spin *= EA::Math::fAbs(cSpinControlState::Unknown18 + Unknown14);
        flip *= -EA::Math::fAbs(cSpinControlState::Unknown24 + cSpinControlState::Unknown20);
        cSpinControlState::Unknown76C = rateslide(cSpinControlState::Unknown76C, spin, time * 75.0f);
        cSpinControlState::Unknown770 = rateslide(cSpinControlState::Unknown770, flip, time * 75.0f);
    }

    float damping = Unknown464->Unknown0E[12] * 0.002014339f * (1.0f / 255.0f) + 0.9930117f;
    cSpinControlState::Unknown18 *= damping;
    Unknown14 *= damping;
    cSpinControlState::Unknown20 *= damping;
    cSpinControlState::Unknown24 *= damping;
    keepRange(cSpinControlState::Unknown18, Unknown14, cSpinControlState::Unknown1C);
    keepRange(cSpinControlState::Unknown24, cSpinControlState::Unknown20, cSpinControlState::Unknown28);
    cSpinControlState::Unknown76C = bracket(cSpinControlState::Unknown18, cSpinControlState::Unknown76C, Unknown14);
    cSpinControlState::Unknown770 = bracket(cSpinControlState::Unknown24, cSpinControlState::Unknown770, cSpinControlState::Unknown20);

    switch (cSpinControlState::Unknown08) {
    case 0:
        if (updateTweak(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0) || Unknown46C0.getCurrentAnimCategory(0) == 0xC) {
            cSpinControlState::Unknown08 = 1;
        } else {
            func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        }
        break;
    case 2: {
        if (updateTweak(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0)) {
            Unknown5C = 0;
            Unknown1F0.RateSlide(0.0f, 3.3333333f);
            break;
        }
        func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        int id = Unknown46C0.getCurrentAnimID(0);
        if (id == 0x23C || id == 0x23D || id == 0x225) {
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
                if (Unknown1F0.X == 0.0f && Unknown420 != 2) {
                    t4Vector ahead = AirPredictor.Unknown20;
                    t4Vector up = AirPredictor.Unknown30;
                    t4Vector forward = Unknown4AA0.getYAxis();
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
                        Unknown170 *= rotation;
                        updateOrientationImplicit();
                        t4Vector pivot(0.0f, 0.0f, Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108().Vector.Z, 0.0f);
                        Position -= Unknown170.xform(pivot - rotation.xform(pivot));
                        Unknown1B4 = !Unknown1B4;
                        Unknown46C0.changeHeadingOffset(3.1415927f);
                        Unknown46C0.setHeadingOffset(Unknown1B4 ? 3.1415927f : 0.0f);
                        Unknown46C0.setUnknown014(Unknown1B4);
                        Unknown46C0.play(0x225, 0, 5);
                        Unknown64 ^= 1;
                        if (cSpinControlState::Unknown34 != 0.0f) {
                            getAirTurn(Unknown40, cSpinControlState::Unknown34);
                        }
                        break;
                    }
                }
                func_00127D08();
                if (id == 0x223) {
                    if (Velocity.Vector.Z > 0.0f) {
                        Unknown1F0.RateSlide(0.0f, 2.1666667f);
                    } else {
                        const cAirPredictor& air = AirPredictor;
                        float rest = air.Unknown08 - 0.25f;
                        if (rest > 0.0f) {
                            Unknown1F0.RateSlide(1.0f - rest / (rest + EA::Math::fAbs(air.Unknown50)), 3.3333333f);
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
            float step = (Unknown464->Unknown0E[2] * 0.6545031f * (1.0f / 255.0f) + 0.54741764f) * 1.3750083f * time;
            if (adjustSpin != 0.0f) {
                float previous = Unknown274;
                float value = rateslide(previous, adjustSpin, step);
                Unknown274 = value;
                SpinAngle += (value - previous) * 2.0943952f;
            }
            if (adjustFlip != 0.0f) {
                if (Unknown60) {
                    adjustFlip = -adjustFlip;
                }
                float previous = Unknown278;
                float value = rateslide(previous, -adjustFlip, step);
                Unknown278 = value;
                FlipAngle += (value - previous) * 2.0943952f;
            }
            func_00127D08();
        } else if (adjustSpin != 0.0f || adjustFlip != 0.0f) {
            Unknown274 = 0.0f;
            Unknown278 = 0.0f;
            Unknown46C0.play(0x222, 0, 5);
            func_00127D08();
            Unknown5C = 1;
            Unknown60 = isStill && EA::Math::fAbs(minradian(SpinAngle)) > 1.5707964f;
            if (Unknown64) {
                Unknown60 ^= 1;
            }
        }
        break;
    }
    case 1:
        if (updateTweak(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0)) {
            Unknown1F0.RateSlide(0.0f, 3.3333333f);
            Unknown274 = 0.0f;
            Unknown278 = 0.0f;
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

INCLUDE_ASM("_Unknown/tu_001000B8", startGrabSpin__12cSpinControlRC11tControlCmd);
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
        if (Unknown1B4) {
            flip = -flip;
        }
        float rate = Unknown464->Unknown0E[12] * 0.6741781f * (1.0f / 255.0f) + 0.5449139f;
        float spinRate = rate * spin * 5.2530804f;
        float flipRate = rate * flip * 5.2530804f;
        if (Unknown1B4) {
            flipRate = -flipRate;
        }
        cSpinControlState::Unknown76C = spinRate;
        cSpinControlState::Unknown770 = flipRate;
        Unknown58 = 1;
        float angle;
        if (Unknown1B4) {
            angle = EA::Math::fATan2(-flip, -spin);
        } else {
            angle = EA::Math::fATan2(flip, spin);
        }
        Unknown46C0.func_0015F050();
        if (angle > 2.3561945f || angle < -2.3561945f) {
            Unknown46C0.play(0x22D, 0, 5);
        } else if (angle > 1.5707964f && angle < 3.1415927f) {
            Unknown46C0.play(0x229, 0, 5);
        } else if (angle > 0.7853982f && angle < 2.3561945f) {
            Unknown46C0.play(0x227, 0, 5);
        } else if (angle > 0.0f && angle < 1.5707964f) {
            Unknown46C0.play(0x228, 0, 5);
        } else if (angle > -0.7853982f && angle < 0.7853982f) {
            Unknown46C0.play(0x22C, 0, 5);
        } else if (angle > -1.5707964f && angle < 0.0f) {
            Unknown46C0.play(0x22A, 0, 5);
        } else if (angle > -2.3561945f && angle < -0.7853982f) {
            Unknown46C0.play(0x226, 0, 5);
        } else if (angle > -3.1415927f && angle < -1.5707964f) {
            Unknown46C0.play(0x22B, 0, 5);
        }
        flagEventBoostPowerUp(Unknown5820.evLateSpin(Unknown1B4));
        setControlState(CS_Void);
        setControlState(CS_Spin);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_RODATA("_Unknown/tu_001000B8", D_0035F700);

INCLUDE_ASM("_Unknown/tu_001000B8", func_00102800__12cSpinControl);
#ifdef SKIP_ASM
void cSpinControl::func_00102800()
{
    cAIUnknown46C0* animation = &Unknown46C0;
    animation->Unknown018 = Unknown464->Unknown0E[12] * 0.6741781f * (1.0f / 255.0f) + 0.5449139f;
    switch (animation->getCurrentAnimID(0)) {
    case 0x227:
        Unknown46C0.play(0x237, 0, 5);
        break;
    case 0x226:
        Unknown46C0.play(0x236, 0, 5);
        break;
    case 0x228:
        Unknown46C0.play(0x238, 0, 5);
        break;
    case 0x229:
        Unknown46C0.play(0x239, 0, 5);
        break;
    case 0x22A:
        Unknown46C0.play(0x23A, 0, 5);
        break;
    case 0x22B:
        Unknown46C0.play(0x23B, 0, 5);
        break;
    case 0x22D:
        Unknown46C0.play(0x23D, 0, 5);
        break;
    case 0x270:
        Unknown46C0.play(0x23D, 0, 5);
        break;
    case 0x272:
        Unknown46C0.play(0x237, 0, 5);
        break;
    case 0x273:
        Unknown46C0.play(0x236, 0, 5);
        break;
    case 0x274:
        Unknown46C0.play(0x23D, 0, 5);
        break;
    case 0x276:
        Unknown46C0.play(0x237, 0, 5);
        break;
    case 0x277:
        Unknown46C0.play(0x236, 0, 5);
        break;
    case 0x22F:
        Unknown46C0.play(0x237, 0, 5);
        break;
    case 0x22E:
        Unknown46C0.play(0x236, 0, 5);
        break;
    case 0x230:
        Unknown46C0.play(0x238, 0, 5);
        break;
    case 0x231:
        Unknown46C0.play(0x239, 0, 5);
        break;
    case 0x232:
        Unknown46C0.play(0x23A, 0, 5);
        break;
    case 0x233:
        Unknown46C0.play(0x23B, 0, 5);
        break;
    case 0x22C:
    case 0x234:
    case 0x271:
    case 0x275:
        Unknown46C0.play(0x23C, 0, 5);
        break;
    case 0x235:
        Unknown46C0.play(0x23D, 0, 5);
        break;
    }
    Unknown46C0.Unknown018 = 1.0f;
}
#endif

INCLUDE_RODATA("_Unknown/tu_001000B8", D_0035F858);

INCLUDE_ASM("_Unknown/tu_001000B8", loseFocus__12cSpinControli);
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
        Unknown170 *= rotation;
        updateOrientationImplicit();
        t4Vector pivot(0.0f, 0.0f, Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108().Vector.Z, 0.0f);
        Position += Unknown170.xform(rotation.invxform(pivot) - pivot);
        SpinAngle = 0.0f;
        FlipAngle = 0.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", writeToReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cSpinControlState& state = *this;
    state.StateMarker = 0xDEADBF19;
    state.StateSize = sizeof(cSpinControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", readFromReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cSpinControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", _GLOBAL_$I$gainFocus__18cNaturalAirControli);

INCLUDE_ASM("_Unknown/tu_001000B8", multiplyQuats__FRC5tquatT0);
#ifdef SKIP_ASM
tquat multiplyQuats(const tquat& a, const tquat& b)
{
    tquat q(a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z,
            a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y,
            a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z,
            a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X);
    return q;
}
#endif

// A copy of the inline operator (math/vector.h).
INCLUDE_ASM("_Unknown/tu_001000B8", __ml__FRC8t4Vectorf);

INCLUDE_ASM("_Unknown/tu_001000B8", scaled__FRC8t3Vectorf);
#ifdef SKIP_ASM
t3Vector scaled(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
#endif
