#include "common.h"
#include "ai/boarderhandler.h"

INCLUDE_ASM("_Unknown/tu_001000B8", gainFocus__18cNaturalAirControli);
#ifdef SKIP_ASM
void cNaturalAirControl::gainFocus(int previous)
{
    cBoarder* rider = this;
    rider->Unknown1FC.RateSlide(0.0f, 4.0f);
    cNaturalAirControlState::Unknown08 = rider->Unknown214.X;
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", update__18cNaturalAirControlRC11tControlCmd);
#ifdef SKIP_ASM
// 97.7%, see doc/problematic_functions.md
void cNaturalAirControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_0015FDD0(0);
    if (id == 0x224) {
        cBoarder* rider = this;
        rider->Unknown208.set(1.0f);
    } else {
        func_00126C00(cmd.NaturalAirCmd.getUnknown2());
    }
    func_00127918(cmd.NaturalAirCmd.getUnknown26(), cmd.NaturalAirCmd.getUnknown28());
    func_00127D08();
    int isPressed = cmd.NaturalAirCmd.Unknown0;
    if (id == 0x224) {
        cBoarder* rider = this;
        rider->Unknown1F0.clear();
    } else if (Unknown1FC.X == 0.0f && Unknown214.X == 0.0f && Unknown268.X == 0.0f &&
               Unknown220.X == 0.0f && Unknown22C.X == 0.0f) {
        if (cmd.NaturalAirCmd.getUnknown8() != 0.0f || Unknown208.X < 0.5f || isPressed) {
            Unknown1F0.set(1.0f - Unknown208.X);
            if (Unknown57B0.Unknown44 > 0.35f) {
                func_00127298();
            }
            cSpinControl& spin = *Unknown5AE0;
            spin.cSpinControlState::Unknown76C = 0.0f;
            spin.cSpinControlState::Unknown770 = 0.0f;
            spin.Unknown58 = 0;
            func_0011F608(0x10);
        }
    } else if (isPressed) {
        Unknown214.RateSlide(0.0f, 4.0f);
        Unknown268.RateSlide(0.0f, 4.0f);
        Unknown220.RateSlide(0.0f, 4.0f);
        Unknown22C.RateSlide(0.0f, 4.0f);
    } else if (Unknown214.Z == 0.0f) {
        Unknown214.RateSlide(0.0f, 4.0f);
        Unknown268.RateSlide(0.0f, 4.0f);
        if (Unknown220.X != 0.0f && cmd.NaturalAirCmd.getUnknown14() == 0.0f) {
            Unknown220.RateSlide(0.0f, 4.0f);
        }
        if (Unknown22C.X != 0.0f && cmd.NaturalAirCmd.getUnknown20() == 0.0f) {
            Unknown22C.RateSlide(0.0f, 4.0f);
        }
    } else {
        func_00126948(cmd.NaturalAirCmd.getUnknown8());
        if (EA::Math::fAbs(cNaturalAirControlState::Unknown08) <= EA::Math::fAbs(Unknown214.X)) {
            Unknown214.X = cNaturalAirControlState::Unknown08;
        } else {
            Unknown214.RateSlide(0.0f, 4.0f);
        }
        if (id == 0x1FF) {
            Unknown268.RateSlide(Unknown214.X, 2.0f);
        } else {
            Unknown268.RateSlide(0.0f, 2.0f);
        }
    }
    if (cmd.NaturalAirCmd.Reset) {
        func_00118F10(101.46069f);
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
    if (Unknown46C0.func_0015EEC0(0) == 0xB) {
        cSpinControlState::Unknown08 = 0;
    } else {
        cSpinControlState::Unknown08 = 2;
    }
    func_0011DB00(cSpinControlState::Unknown40, cSpinControlState::Unknown34);
    if (!Unknown1DC || Unknown1A0.Vector.Z > 0.0f) {
        t4Vector up = !(Unknown57B0.Unknown30 + t4Vector(0.0f, 0.0f, Unknown57B0.Unknown30.Vector.Z * 0.5f, 0.0f));
        float angle = EA::Math::fAbs(cSpinControlState::Unknown34);
        float limit = up.Vector.Z * 2.0943952f;
        if (angle > (limit < 1.3962634f ? 1.3962634f : limit)) {
            cSpinControlState::Unknown34 = 0.0f;
        }
    }
    cBoarder* rider = this;
    rider->Unknown214.RateSlide(0.0f, 4.0f);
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
// 99.1%, see doc/problematic_functions.md
void cSpinControl::update(const tControlCmd& cmd)
{
    float time = Unknown12C * (1.0f / 60.0f);
    float left = Unknown57B0.Unknown08;
    if (left > 0.0f && cSpinControlState::Unknown34 != 0.0f) {
        float turn = bracket(left * -1.3962634f, cSpinControlState::Unknown34, left * 1.3962634f);
        float share = time / (left < time ? time : left);
        turn *= share;
        cSpinControlState::Unknown34 -= turn;
        float sine;
        float cosine;
        func_00250C10(turn * 0.5f, &sine, &cosine);
        Unknown170 *= tquat(cosine, sine * Unknown40.Vector.X, sine * Unknown40.Vector.Y, sine * Unknown40.Vector.Z);
        func_00129008();
    }
    Unknown1D0 += cSpinControlState::Unknown76C * time;
    Unknown1D4 += cSpinControlState::Unknown770 * time;
    Unknown5820.func_00155E00(static_cast<int>(Unknown464->Unknown40 ? -Unknown1D0 * 57.295776f : Unknown1D0 * 57.295776f));
    Unknown5820.func_00155E68(static_cast<int>(Unknown1D4 * 57.295776f));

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
            cBoarder* rider = this;
            Unknown5C = 0;
            rider->Unknown1F0.clear();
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
            int id = rider->Unknown46C0.func_0015FDD0(0);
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
            int id = Unknown46C0.func_0015FDD0(0);
            if (id == 0x23C || id == 0x23D) {
                float progress = Unknown46C0.func_0015FE70(0);
                float turn = (progress - Unknown0C) * 3.1415927f;
                Unknown0C = progress;
                if (Unknown1B4) {
                    turn = -turn;
                }
                if (id == 0x23D) {
                    turn = -turn;
                }
                Unknown1D0 += turn;
                Unknown10 -= turn;
            }
        }
        float angle = Unknown1D0 + Unknown10;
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
        float flipLeft = minradian(Unknown1D4);
        if (EA::Math::fAbs(minradian(Unknown1D4 - Unknown278 * 2.0943952f)) < 0.6981317f) {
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
        if (func_001272E8(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0) || Unknown46C0.func_0015EEC0(0) == 0xC) {
            cSpinControlState::Unknown08 = 1;
        } else {
            func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        }
        break;
    case 2: {
        if (func_001272E8(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0)) {
            Unknown5C = 0;
            Unknown1F0.RateSlide(0.0f, 3.3333333f);
            break;
        }
        func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        int id = Unknown46C0.func_0015FDD0(0);
        if (id == 0x23C || id == 0x23D || id == 0x225) {
            break;
        }
        bool isStill = false;
        if (EA::Math::fAbs(cSpinControlState::Unknown76C) < 0.7f &&
            EA::Math::fAbs(cSpinControlState::Unknown770) < 0.7f) {
            isStill = true;
        }
        if (isStill) {
            if (func_00102158(cmd)) {
                return;
            }
            if (!Unknown5C) {
                if (Unknown1F0.X == 0.0f && Unknown420 != 2) {
                    t4Vector ahead = Unknown57B0.Unknown20;
                    t4Vector up = Unknown57B0.Unknown30;
                    t4Vector forward = getRow(Unknown4AA0, 1);
                    t4Vector flat = !(forward - forward * up * up);
                    if (flat * ahead < 0.0f && forward * Unknown150 < 277.77777f) {
                        float spinSine;
                        float spinCosine;
                        float flipSine;
                        float flipCosine;
                        func_00250C10(Unknown1D0 * -0.5f, &spinSine, &spinCosine);
                        func_00250C10(Unknown1D4 * -0.5f, &flipSine, &flipCosine);
                        tquat rotation(spinCosine, 0.0f, 0.0f, spinSine);
                        rotation *= tquat(flipCosine, flipSine, 0.0f, 0.0f);
                        rotation *= tquat(0.0f, 0.0f, 0.0f, 1.0f);
                        rotation *= tquat(flipCosine, -flipSine, 0.0f, 0.0f);
                        rotation *= tquat(spinCosine, 0.0f, 0.0f, -spinSine);
                        Unknown170 *= rotation;
                        func_00129008();
                        t4Vector pivot(0.0f, 0.0f, Unknown79C.Unknown24[Unknown79C.Unknown3D3C].getUnknown108().Vector.Z, 0.0f);
                        Unknown140 -= Unknown170.xform(pivot - rotation.xform(pivot));
                        Unknown1B4 ^= 1;
                        Unknown46C0.func_0015EEF8(3.1415927f);
                        float heading = Unknown1B4 ? 3.1415927f : 0.0f;
                        cAIUnknown46C0* animation = &Unknown46C0;
                        animation->setHeadingOffset(heading);
                        animation->Unknown014 = Unknown1B4;
                        Unknown46C0.func_0015FCF8(0x225, 0, 5);
                        Unknown64 ^= 1;
                        if (cSpinControlState::Unknown34 != 0.0f) {
                            func_0011DB00(Unknown40, cSpinControlState::Unknown34);
                        }
                        break;
                    }
                }
                func_00127D08();
                if (id == 0x223) {
                    if (Unknown150.Vector.Z > 0.0f) {
                        Unknown1F0.RateSlide(0.0f, 2.1666667f);
                    } else {
                        const cAIUnknown57B0& air = Unknown57B0;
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
                Unknown1D0 += (value - previous) * 2.0943952f;
            }
            if (adjustFlip != 0.0f) {
                if (Unknown60) {
                    adjustFlip = -adjustFlip;
                }
                float previous = Unknown278;
                float value = rateslide(previous, -adjustFlip, step);
                Unknown278 = value;
                Unknown1D4 += (value - previous) * 2.0943952f;
            }
            func_00127D08();
        } else if (adjustSpin != 0.0f || adjustFlip != 0.0f) {
            Unknown274 = 0.0f;
            Unknown278 = 0.0f;
            Unknown46C0.func_0015FCF8(0x222, 0, 5);
            func_00127D08();
            Unknown5C = 1;
            Unknown60 = isStill && EA::Math::fAbs(minradian(Unknown1D0)) > 1.5707964f;
            if (Unknown64) {
                Unknown60 ^= 1;
            }
        }
        break;
    }
    case 1:
        if (func_001272E8(cmd.SpinCmd.Unknown9, cmd.SpinCmd.Unknown0)) {
            cBoarder* rider = this;
            rider->Unknown1F0.RateSlide(0.0f, 3.3333333f);
            rider->Unknown274 = 0.0f;
            rider->Unknown278 = 0.0f;
        } else {
            func_00127918(cmd.SpinCmd.getUnknown24(), cmd.SpinCmd.getUnknown26());
        }
        break;
    }
    if (cmd.SpinCmd.Reset) {
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001000B8", func_00102158__12cSpinControlRC11tControlCmd);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
// Starts a grab spin in the direction of the stick, if there is one. The animation goes by the eighth it points to.
int cSpinControl::func_00102158(const tControlCmd& cmd)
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
            Unknown46C0.func_0015FCF8(0x22D, 0, 5);
        } else if (angle > 1.5707964f && angle < 3.1415927f) {
            Unknown46C0.func_0015FCF8(0x229, 0, 5);
        } else if (angle > 0.7853982f && angle < 2.3561945f) {
            Unknown46C0.func_0015FCF8(0x227, 0, 5);
        } else if (angle > 0.0f && angle < 1.5707964f) {
            Unknown46C0.func_0015FCF8(0x228, 0, 5);
        } else if (angle > -0.7853982f && angle < 0.7853982f) {
            Unknown46C0.func_0015FCF8(0x22C, 0, 5);
        } else if (angle > -1.5707964f && angle < 0.0f) {
            Unknown46C0.func_0015FCF8(0x22A, 0, 5);
        } else if (angle > -2.3561945f && angle < -0.7853982f) {
            Unknown46C0.func_0015FCF8(0x226, 0, 5);
        } else if (angle > -3.1415927f && angle < -1.5707964f) {
            Unknown46C0.func_0015FCF8(0x22B, 0, 5);
        }
        func_0011B018(Unknown5820.func_00156568(Unknown1B4));
        func_0011F608(1);
        func_0011F608(0x10);
        return 1;
    }
    return 0;
}
#endif
