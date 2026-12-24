#include "common.h"
#include "_Unknown/tu_002307F0.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", gainFocus__14cCruiseControli);
#ifdef SKIP_ASM
void cCruiseControl::gainFocus(int previous)
{
    cCruiseControlState::Unknown08 = 0.0f;
    Unknown0C = 0.0f;
    Unknown1DC = tUnknown1DC_0;
    Unknown10 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__14cCruiseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cCruiseControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.getCurrentAnimID(0);
    if (Unknown418 >= 0 && id != 0x221) {
        setControlState(CS_FinishLine);
        return;
    }
    setupBoostWarp(cmd.CruiseCmd.Unknown3, cmd.CruiseCmd.Unknown4);
    float crouch = cmd.CruiseCmd.getUnknown11();
    if (Unknown420 == 2 && Unknown46C0.getCurrentAnimCategory(1) != 8) {
        crouch = crouch < 0.5f ? crouch : 0.5f;
    }
    setupLean(cmd.CruiseCmd.getUnknown5());
    setupCrouchBrake(crouch, cmd.CruiseCmd.getUnknown17());
    if (Unknown10) {
        Unknown10 = cmd.CruiseCmd.Unknown1 || cmd.CruiseCmd.Unknown2;
    } else if (cmd.CruiseCmd.Unknown1) {
        Unknown10 = 1;
    }
    cPrewindControl& prewind = *Unknown5AE0;
    int unknown = prewind.getUnknown08();
    if (unknown && !Unknown10) {
        prewind.setUnknown08(0);
    }
    if (id == 0x221) {
        Unknown268.RateSlide(0.0f, 2.0f);
    } else {
        Unknown268.RateSlide(Lean.X, 2.0f);
        if (!unknown && Unknown10) {
            moveBrake(0.0f);
            if (Brake.X == 0.0f) {
                setControlState(CS_Prewind);
                func_00122D90(1);
                return;
            }
        } else if (Unknown208.X > 0.0f && EA::Math::fAbs(Lean.X) < 0.2f && Brake.X == 0.0f &&
                   ~Velocity < 833.3333f) {
            Unknown46C0.play(0x221, 0, 5);
        }
    }
    func_00127918(cmd.CruiseCmd.getUnknown23(), cmd.CruiseCmd.getUnknown25());
    playGoodReaction();
    playBadReaction();
    func_00103660();
    lookBehind();
    playLeanAnim();
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__14cCruiseControli);
#ifdef SKIP_ASM
void cCruiseControl::loseFocus(int next)
{
    setupBoostWarp(false, false);
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", lookBehind__14cCruiseControl);
#ifdef SKIP_ASM
// Once a second, looks for a rider close behind to turn the head to.
void cCruiseControl::lookBehind()
{
    if (Unknown46C0.getCurrentAnimCategory(1) != 8) {
        cCruiseControlState::Unknown08 = 0.0f;
        return;
    }
    cCruiseControlState::Unknown08 += 1.0f / 60.0f;
    if (cCruiseControlState::Unknown08 < 1.0f) {
        return;
    }
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88; i++) {
        if (i != Unknown460) {
            float angle = minradian(Slots[i].Theta - Unknown1B0);
            if (Slots[i].XYDist < 1477.6294f && EA::Math::fAbs(angle) > 2.0943952f) {
                Unknown46C0.setGraftingMask(Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 3) |
                    Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 4) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 9) |
                    Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 5));
                if ((angle < 0.0f) == Unknown1B4) {
                    Unknown46C0.play(0x210, 0, 5);
                } else {
                    Unknown46C0.play(0x20F, 0, 5);
                }
                Unknown46C0.clearGraftingMask();
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", func_00103660__14cCruiseControl);
#ifdef SKIP_ASM
void cCruiseControl::func_00103660()
{
    if (Unknown46C0.getCurrentAnimCategory(1) != 8) {
        Unknown0C = 0.0f;
        return;
    }
    Unknown0C += 1.0f / 60.0f;
    if (Unknown0C < 1.0253273f) {
        return;
    }
    int chance = func_0023D4D8() % 100;
    if (chance > 90) {
        return;
    }
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88; i++) {
        if (i != Unknown460) {
            bool isClose = Unknown118 && Unknown120 == i && Unknown124 < 3 && Unknown124 >= 0;
            if (isClose) {
                float angle = minradian(Slots[i].Theta - Unknown1B0);
                if (Slots[i].XYDist < 1000.13214f && EA::Math::fAbs(angle) > 1.0471976f) {
                    Unknown46C0.setGraftingMask(Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 3) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 4) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 9) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 10) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 11) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 12) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 5) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 6) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 7) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 8) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 1) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 2));
                    SayToRider(gpBXAudio, this, cAppMan::TheAppMan->Unknown730->getRider(i));
                    if (EA::Math::fAbs(angle) > 2.3561945f) {
                        Unknown46C0.play(0x211, 0, 5);
                    } else if ((angle < 0.0f) == Unknown1B4) {
                        Unknown46C0.play(0x213, 0, 5);
                    } else {
                        Unknown46C0.play(0x212, 0, 5);
                    }
                    Unknown46C0.clearGraftingMask();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", playLeanAnim__14cCruiseControl);
#ifdef SKIP_ASM
void cCruiseControl::playLeanAnim()
{
    if (Unknown46C0.getCurrentAnimCategory(1) == 8) {
        float lean = EA::Math::fAbs(Lean.X);
        if (lean > 0.5502836f && Lean.X * Lean.Y > 0.0f && func_0023D4D8() % 96 == 0) {
            Unknown46C0.setGraftingMask(Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 9) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 10) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 11) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 12) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 5) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 6) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 7) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 8));
            if (Unknown208.X < 0.2f) {
                if (lean > 0.8000276f) {
                    Unknown46C0.play(0x20B, 0, 5);
                } else {
                    Unknown46C0.play(0x20A, 0, 5);
                }
            } else if (Unknown208.X > 0.9f) {
                Unknown46C0.play(0x209, 0, 5);
            }
            Unknown46C0.clearGraftingMask();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", writeToReplayFrame__14cCruiseControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCruiseControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cCruiseControlState& state = *this;
    state.StateMarker = 0xDEADBF07;
    state.StateSize = sizeof(cCruiseControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cCruiseControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", readFromReplayFrame__14cCruiseControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCruiseControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cCruiseControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cCruiseControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", gainFocus__19cChangeFakieControli);
#ifdef SKIP_ASM
void cChangeFakieControl::gainFocus(int previous)
{
    Unknown1B4 = !Unknown1B4;
    rotateOrientation(Unknown1A0, 3.1415927f);
    Unknown46C0.changeHeadingOffset(3.1415927f);
    cBoarder* rider = this;
    bool isFakie = rider->Unknown1B4;
    float heading = isFakie ? 3.1415927f : 0.0f;
    cAIUnknown46C0* animation = &rider->Unknown46C0;
    animation->setHeadingOffset(heading);
    rider->Lean.X = -rider->Lean.X;
    rider->Unknown244.X = -rider->Unknown244.X;
    rider->Unknown268.RateSlide(0.0f, 2.0f);
    if (rider->Unknown420 == 2) {
        if (isFakie != rider->Unknown464->Unknown40) {
            animation->play(0x200, 0, 5);
        } else {
            animation->play(0x1FF, 0, 5);
        }
    } else {
        animation->Unknown014 = isFakie;
        animation->play(0x200, 0, 5);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__19cChangeFakieControlRC11tControlCmd);
#ifdef SKIP_ASM
void cChangeFakieControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.getCurrentAnimID(0);
    if (id == 0x202) {
        setControlState(CS_FakieCruise);
    } else if (id == 0x1FF || id == 0x221) {
        if (cmd.CruiseCmd.Unknown2) {
            setControlState(CS_Prewind);
        } else {
            setControlState(CS_Cruise);
        }
    }
    setupLean(cmd.CruiseCmd.getUnknown5());
    moveCrouch(cmd.CruiseCmd.getUnknown11());
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__19cChangeFakieControli);
#ifdef SKIP_ASM
void cChangeFakieControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Brake.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", gainFocus__12cBumpControli);
#ifdef SKIP_ASM
void cBumpControl::gainFocus(int previous)
{
    Unknown268.RateSlide(0.0f, 2.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__12cBumpControlRC11tControlCmd);
#ifdef SKIP_ASM
void cBumpControl::update(const tControlCmd& cmd)
{
    setupLean(cmd.CruiseCmd.getUnknown5());
    setupCrouchBrake(0.0f, cmd.CruiseCmd.getUnknown17());
    func_00127918(cmd.CruiseCmd.getUnknown23(), cmd.CruiseCmd.getUnknown25());
    if (Unknown46C0.getCurrentAnimCategory(0) == 1) {
        float angle = cBumpControlState::Unknown08 * Unknown46C0.getCurrentAnimFramePercent(0);
        rotateOrientation(Unknown1A0, Unknown0C - angle);
        Unknown0C = angle;
    } else if (cmd.CruiseCmd.Unknown2) {
        setControlState(CS_Prewind);
    } else {
        setControlState(CS_Cruise);
    }
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__12cBumpControli);
#ifdef SKIP_ASM
void cBumpControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown208.clear();
    rider->Brake.clear();
    cBumpControlState::Unknown08 = 0.0f;
    Unknown0C = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", writeToReplayFrame__12cBumpControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBumpControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBumpControlState& state = *this;
    state.StateMarker = 0xDEADBF06;
    state.StateSize = sizeof(cBumpControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cBumpControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", readFromReplayFrame__12cBumpControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBumpControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cBumpControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cBumpControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__19cFakieCruiseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cFakieCruiseControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.getCurrentAnimID(0);
    if (id == 0x203 || id == 0x204) {
        Velocity *= 0.99f;
    } else if (id == 0x202) {
        float turn = cmd.CruiseCmd.getUnknown5();
        if (Unknown418 >= 0) {
            turn = 1.0f;
        }
        if (EA::Math::fAbs(turn) > 0.5f || Unknown180 * Velocity < 0.0f) {
            Unknown1B4 = !Unknown1B4;
            Unknown46C0.setHeadingOffset(Unknown1B4 ? 3.1415927f : 0.0f);
            Unknown46C0.setUnknown014(Unknown1B4);
            if (Unknown464->Unknown40) {
                turn = -turn;
            }
            if (turn > 0.5f) {
                Unknown46C0.play(0x203, 0, 5);
            } else if (turn < -0.5f) {
                Unknown46C0.play(0x204, 0, 5);
            } else {
                rotateOrientation(Unknown1A0, 3.1415927f);
                Unknown46C0.play(0x201, 0, 5);
            }
        }
    } else if (id == 0x1FF || id == 0x221) {
        setControlState(CS_Cruise);
    }
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__19cFakieCruiseControli);
#ifdef SKIP_ASM
void cFakieCruiseControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Brake.clear();
    rider->Unknown208.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__12cJumpControlRC11tControlCmd);
#ifdef SKIP_ASM
void cJumpControl::update(const tControlCmd& cmd)
{
    if (Unknown208.X == 0.0f) {
        applyJumpPop(630.8786f);
        setMotionState(1);
        leavePrewind();
    } else {
        setupLean(0.0f);
    }
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__12cJumpControli);
#ifdef SKIP_ASM
void cJumpControl::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", gainFocus__16cLandHardControli);
#ifdef SKIP_ASM
void cLandHardControl::gainFocus(int previous)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__16cLandHardControli);
#ifdef SKIP_ASM
void cLandHardControl::loseFocus(int next)
{
    func_00122D70();
    cBoarder* rider = this;
    rider->Unknown208.clear();
    rider->Brake.clear();
    rider->Unknown268.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__16cLandHardControlRC11tControlCmd);
#ifdef SKIP_ASM
void cLandHardControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.getCurrentAnimID(0);
    if (id == 0x1FF) {
        if (cmd.CruiseCmd.Unknown2) {
            setControlState(CS_Prewind);
        } else {
            setControlState(CS_Cruise);
        }
    } else if (id == 0x202) {
        setControlState(CS_FakieCruise);
    }
    if (Velocity * Unknown180 < 0.0f) {
        setupLean(-cmd.CruiseCmd.getUnknown5());
    } else {
        setupLean(cmd.CruiseCmd.getUnknown5());
    }
    setupCrouchBrake(0.0f, cmd.CruiseCmd.getUnknown17());
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", func_001049A0__18cLandNormalControlf);
#ifdef SKIP_ASM
void cLandNormalControl::func_001049A0(float speed)
{
    speed *= -0.00045000002f;
    cLandNormalControlState::Unknown08 = speed;
    cLandNormalControlState::Unknown08 = bracket(0.25f, speed, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", gainFocus__18cLandNormalControli);
#ifdef SKIP_ASM
void cLandNormalControl::gainFocus(int previous)
{
    if (cLandNormalControlState::Unknown08 > 0.25f) {
        Unknown46C0.setGraftingMask(Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 3) |
            Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 4) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 9) |
            Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 10) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 11) |
            Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 12) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 5) |
            Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 6) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 7) |
            Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 8) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 1) |
            Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 2));
        t4Vector direction = !Velocity;
        direction = !(direction - direction * Unknown1A0 * Unknown1A0);
        if (EA::Math::fAbs(Unknown180 * direction) > 0.866f) {
            Unknown46C0.play(0x20C, 0, 5);
        } else {
            float side = Unknown190 * direction;
            if (Unknown1B4) {
                side = -side;
            }
            if (side > 0.0f) {
                Unknown46C0.play(0x20D, 0, 5);
            } else {
                Unknown46C0.play(0x20E, 0, 5);
            }
        }
        Unknown46C0.clearGraftingMask();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__18cLandNormalControli);
#ifdef SKIP_ASM
void cLandNormalControl::loseFocus(int next)
{
    func_00122D70();
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__18cLandNormalControlRC11tControlCmd);
#ifdef SKIP_ASM
void cLandNormalControl::update(const tControlCmd& cmd)
{
    if (cLandNormalControlState::Unknown08 <= Unknown208.X) {
        if (cmd.CruiseCmd.Unknown2) {
            setControlState(CS_Prewind);
        } else {
            setControlState(CS_Cruise);
        }
    }
    if (!cmd.CruiseCmd.Unknown2) {
        if (Velocity * Unknown180 < 0.0f) {
            setupLean(-cmd.CruiseCmd.getUnknown5());
        } else {
            setupLean(cmd.CruiseCmd.getUnknown5());
        }
    }
    if (Brake.X == 0.0f) {
        float crouch = cmd.CruiseCmd.getUnknown11();
        Unknown208.RateSlide(crouch < cLandNormalControlState::Unknown08 ? cLandNormalControlState::Unknown08 : crouch, 8.333334f);
    }
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", writeToReplayFrame__18cLandNormalControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cLandNormalControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cLandNormalControlState& state = *this;
    state.StateMarker = 0xDEADBF0C;
    state.StateSize = sizeof(cLandNormalControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cLandNormalControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", readFromReplayFrame__18cLandNormalControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cLandNormalControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cLandNormalControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cLandNormalControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", gainFocus__15cPrewindControli);
#ifdef SKIP_ASM
void cPrewindControl::gainFocus(int previous)
{
    cBoarder* rider = this;
    rider->Lean.RateSlide(0.0f, 6.6666665f);
    rider->Unknown268.RateSlide(0.0f, 6.6666665f);
    rider->Brake.RateSlide(0.0f, 6.6666665f);
    rider->Unknown46C0.func_0015F050();
    Unknown46C0.play(0x217, 0, 5);
    cPrewindControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__15cPrewindControlRC11tControlCmd);
#ifdef SKIP_ASM
void cPrewindControl::update(const tControlCmd& cmd)
{
    if (Unknown1DC == 0 && (cmd.CruiseCmd.Unknown2 || cPrewindControlState::Unknown08 || Unknown418 >= 0)) {
        Unknown220.RateSlide(0.0f, 2.000505f);
        Unknown22C.RateSlide(0.0f, 2.000505f);
        cPrewindControlState::Unknown08 = 1;
        if (Unknown220.X == 0.0f && Unknown22C.X == 0.0f) {
            Unknown46C0.play(0x1FF, 0, 5);
            setControlState(CS_Cruise);
            return;
        }
    } else if (!cmd.CruiseCmd.Unknown1) {
        Unknown208.RateSlide(0.0f, 13.333333f);
        Unknown1C8 = Unknown208.X;
        float spin = EA::Math::fAbs(Unknown220.X);
        float flip = EA::Math::fAbs(Unknown22C.X);
        if (spin < 0.2f) {
            Unknown220.clear();
            spin = 0.0f;
        }
        if (flip < 0.2f) {
            Unknown22C.clear();
            flip = 0.0f;
        }
        if (spin != 0.0f || flip != 0.0f) {
            float angle = EA::Math::fATan2(flip, spin);
            if (angle > 1.3962256f) {
                Unknown220.clear();
            } else if (angle < 0.17457072f) {
                Unknown22C.clear();
            }
        }
        playPrewindAnim();
        setControlState(CS_Jump);
        return;
    } else {
        setupBoostWarp(cmd.CruiseCmd.Unknown3, false);
        moveCrouch(1.0f);
        float turn = cmd.CruiseCmd.getUnknown17();
        if (cmd.CruiseCmd.Unknown4) {
            turn = -cmd.CruiseCmd.getUnknown5();
        } else {
            float rate = Unknown1DC ? 4.00101f : 2.000505f;
            slidePrewind(cmd.CruiseCmd.getUnknown5(), 0, &Unknown220, rate);
            slidePrewind(cmd.CruiseCmd.getUnknown11(), !Unknown1B4, &Unknown22C, rate);
        }
        turn = bracket(-0.5f, turn, 0.5f);
        if (Velocity * Unknown180 > 0.0f) {
            setupLean(turn);
        } else if (turn != 0.0f) {
            cPrewindControlState::Unknown08 = 1;
        }
    }
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__15cPrewindControli);
#ifdef SKIP_ASM
void cPrewindControl::loseFocus(int next)
{
    setupBoostWarp(false, false);
    cBoarder* rider = this;
    rider->Brake.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", playPrewindAnim__15cPrewindControl);
#ifdef SKIP_ASM
// Starts the animation for the direction of the prewind, one column for each value of Unknown1DC.
void cPrewindControl::playPrewindAnim()
{
    int animations[9][5] = {
        { 0x218, 0x218, 0x218, 0x261, 0x260 },
        { 0x220, 0x262, 0x262, 0x268, 0x26C },
        { 0x21C, 0x21C, 0x21C, 0x268, 0x26C },
        { 0x21A, 0x264, 0x264, 0x266, 0x26B },
        { 0x21B, 0x21B, 0x21B, 0x269, 0x26D },
        { 0x21E, 0x21E, 0x21E, 0x268, 0x26C },
        { 0x219, 0x265, 0x265, 0x267, 0x26A },
        { 0x21D, 0x21D, 0x21D, 0x269, 0x26D },
        { 0x21F, 0x263, 0x263, 0x269, 0x26D },
    };
    float angle;
    if (Unknown1B4) {
        angle = EA::Math::fATan2(-Unknown22C.X, -Unknown220.X);
    } else {
        angle = EA::Math::fATan2(Unknown22C.X, Unknown220.X);
    }
    if (Unknown22C.X == 0.0f && Unknown220.X == 0.0f) {
        Unknown46C0.play(animations[0][Unknown1DC], 0, 5);
    } else if (EA::Math::fAbs(angle) > 2.7488935f) {
        Unknown46C0.play(animations[1][Unknown1DC], 0, 5);
    } else if (angle > 1.9634954f) {
        Unknown46C0.play(animations[2][Unknown1DC], 0, 5);
    } else if (angle > 1.1780972f) {
        Unknown46C0.play(animations[3][Unknown1DC], 0, 5);
    } else if (angle > 0.3926991f) {
        Unknown46C0.play(animations[4][Unknown1DC], 0, 5);
    } else if (angle < -1.9634954f) {
        Unknown46C0.play(animations[5][Unknown1DC], 0, 5);
    } else if (angle < -1.1780972f) {
        Unknown46C0.play(animations[6][Unknown1DC], 0, 5);
    } else if (angle < -0.3926991f) {
        Unknown46C0.play(animations[7][Unknown1DC], 0, 5);
    } else {
        Unknown46C0.play(animations[8][Unknown1DC], 0, 5);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00102FB0", D_0035FEC0);

INCLUDE_RODATA("_Unknown/tu_00102FB0", D_0035FED0);

INCLUDE_ASM("_Unknown/tu_00102FB0", slidePrewind__15cPrewindControlfiP13tBoarderValuef);
#ifdef SKIP_ASM
void cPrewindControl::slidePrewind(float target, int flip, tBoarderValue* value, float rate)
{
    if (flip) {
        target = -target;
    }
    value->RateSlide(target, rate * EA::Math::fAbs(target - value->X) *
                                 (Unknown464->Unknown0E[10] * 0.32901537f * (1.0f / 255.0f) + 0.8124317f));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", writeToReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPrewindControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    state.StateMarker = 0xDEADBF12;
    state.StateSize = sizeof(cPrewindControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cPrewindControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", readFromReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPrewindControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cPrewindControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", _GLOBAL_$I$gainFocus__14cCruiseControli);

INCLUDE_ASM("_Unknown/tu_00102FB0", func_00105B90__FfRC8t4Vector);
#ifdef SKIP_ASM
// A second copy of __ml__FfRC8t4Vector, probably of the same inline function.
t4Vector func_00105B90(float scale, const t4Vector& a) { return a * scale; }
#endif
