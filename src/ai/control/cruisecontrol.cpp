#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "main/lessonman.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "main/memcard.h"
#include "sound/ssxSpeech.h"
#include "bx/bxutil.h"
#include "ui/overlaycolours.h"
#include "math/eamath.h"
#endif

INCLUDE_ASM("ai/control/cruisecontrol", gainFocus__14cCruiseControli);
#ifdef SKIP_ASM
void cCruiseControl::gainFocus(int previous)
{
    LookBehindSec = 0.0f;
    TauntSec = 0.0f;
    RailslideMode = kRSM_None;
    IsJumpHeld = 0;
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__14cCruiseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cCruiseControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
    if (FinishTime >= 0 && id != kAID_J_2GO) {
        setControlState(CS_FinishLine);
        return;
    }
    setupBoostWarp(cmd.CruiseCmd.BoostHeld, cmd.CruiseCmd.BoostPressed);
    float crouch = cmd.CruiseCmd.getCruiseCrouch();
    if (BoardKind == kBoard_Alpine && RiderAnim.getCurrentAnimCategory(kSEQR_Graft) != kANCAT_None) {
        crouch = crouch < 0.5f ? crouch : 0.5f;
    }
    setupLean(cmd.CruiseCmd.getCruiseTurn());
    setupCrouchBrake(crouch, cmd.CruiseCmd.getCruiseBrake());
    if (IsJumpHeld) {
        IsJumpHeld = cmd.CruiseCmd.JumpPressed || cmd.CruiseCmd.JumpHeld;
    } else if (cmd.CruiseCmd.JumpPressed) {
        IsJumpHeld = 1;
    }
    cPrewindControl& prewind = *Handler;
    int isAborted = prewind.isAborted();
    if (isAborted && !IsJumpHeld) {
        prewind.setAborted(false);
    }
    if (id == kAID_J_2GO) {
        AnimLean.RateSlide(0.0f, 2.0f);
    } else {
        AnimLean.RateSlide(Lean.X, 2.0f);
        if (!isAborted && IsJumpHeld) {
            moveBrake(0.0f);
            if (Brake.X == 0.0f) {
                setControlState(CS_Prewind);
                beginHighlight(kHighlight_Trick);
                return;
            }
        } else if (Crouch.X > 0.0f && EA::Math::fAbs(Lean.X) < 0.2f && Brake.X == 0.0f &&
                   ~Velocity < kph2cps(30.0f)) {
            RiderAnim.play(kAID_J_2GO, 0, PLAY_FROM_START);
        }
    }
    playPunchAnim(cmd.CruiseCmd.getShoveSide(), cmd.CruiseCmd.getShoveFwd());
    playGoodReaction();
    playBadReaction();
    tauntRider();
    lookBehind();
    playLeanAnim();
    if (cmd.CruiseCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.CruiseCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__14cCruiseControli);
#ifdef SKIP_ASM
void cCruiseControl::loseFocus(int next)
{
    setupBoostWarp(false, false);
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", lookBehind__14cCruiseControl);
#ifdef SKIP_ASM
// Once a second, looks for a rider close behind to turn the head to.
void cCruiseControl::lookBehind()
{
    if (RiderAnim.getCurrentAnimCategory(kSEQR_Graft) != kANCAT_None) {
        LookBehindSec = 0.0f;
        return;
    }
    LookBehindSec += 1.0f / 60.0f;
    if (LookBehindSec < 1.0f) {
        return;
    }
    for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
        if (i != AIIndex) {
            float angle = minradian(Slots[i].Theta - Heading);
            if (Slots[i].XYDist < 1477.6294f && EA::Math::fAbs(angle) > deg2rad(120.0f)) {
                RiderAnim.setGraftingMask(boneMask(kRiderJoint_Spine3) | boneMask(kRiderJoint_Head) |
                                          boneMask(kRiderJoint_Shoulder1) | boneMask(kRiderJoint_Shoulder0));
                if ((angle < 0.0f) == IsRidingFakie) {
                    RiderAnim.play(kAID_R_HEADCHECKHS, 0, PLAY_FROM_START);
                } else {
                    RiderAnim.play(kAID_R_HEADCHECKTS, 0, PLAY_FROM_START);
                }
                RiderAnim.clearGraftingMask();
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", tauntRider__14cCruiseControl);
#ifdef SKIP_ASM
// Once a second a rider who is angry with another one near them, but not straight ahead, may turn and shout at them.
void cCruiseControl::tauntRider()
{
    if (RiderAnim.getCurrentAnimCategory(kSEQR_Graft) != kANCAT_None) {
        TauntSec = 0.0f;
        return;
    }
    TauntSec += 1.0f / 60.0f;
    if (TauntSec < 1.0253273f) {
        return;
    }
    int chance = _AIrand() % 100;
    if (chance > 90) {
        return;
    }
    for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
        if (i != AIIndex) {
            bool isRival = PissedOff && PissedAIIndex == i && PissedOffType <= kAnger_High && PissedOffType >= kAnger_Low;
            if (isRival) {
                float angle = minradian(Slots[i].Theta - Heading);
                if (Slots[i].XYDist < 1000.13214f && EA::Math::fAbs(angle) > deg2rad(60.0f)) {
                    RiderAnim.setGraftingMask(boneMask(kRiderJoint_Spine3) | boneMask(kRiderJoint_Head) |
                                              boneMask(kRiderJoint_Shoulder1) | boneMask(kRiderJoint_Elbow1) |
                                              boneMask(kRiderJoint_Wrist1) | boneMask(kRiderJoint_Hand1) |
                                              boneMask(kRiderJoint_Shoulder0) | boneMask(kRiderJoint_Elbow0) |
                                              boneMask(kRiderJoint_Wrist0) | boneMask(kRiderJoint_Hand0) |
                                              boneMask(kRiderJoint_Spine1) | boneMask(kRiderJoint_Spine2));
                    SayToRider(gpBXAudio, this, cAppMan::TheAppMan->Game->getRider(i));
                    if (EA::Math::fAbs(angle) > deg2rad(135.0f)) {
                        RiderAnim.play(kAID_RT_AITAUNT, 0, PLAY_FROM_START);
                    } else if ((angle < 0.0f) == IsRidingFakie) {
                        RiderAnim.play(kAID_RT_TAUNTHS, 0, PLAY_FROM_START);
                    } else {
                        RiderAnim.play(kAID_RT_TAUNTTS, 0, PLAY_FROM_START);
                    }
                    RiderAnim.clearGraftingMask();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", playLeanAnim__14cCruiseControl);
#ifdef SKIP_ASM
void cCruiseControl::playLeanAnim()
{
    if (RiderAnim.getCurrentAnimCategory(kSEQR_Graft) == kANCAT_None) {
        float lean = EA::Math::fAbs(Lean.X);
        if (lean > 0.5502836f && Lean.X * Lean.Y > 0.0f && _AIrand() % 96 == 0) {
            RiderAnim.setGraftingMask(boneMask(kRiderJoint_Shoulder1) | boneMask(kRiderJoint_Elbow1) |
                                      boneMask(kRiderJoint_Wrist1) | boneMask(kRiderJoint_Hand1) |
                                      boneMask(kRiderJoint_Shoulder0) | boneMask(kRiderJoint_Elbow0) |
                                      boneMask(kRiderJoint_Wrist0) | boneMask(kRiderJoint_Hand0));
            if (Crouch.X < 0.2f) {
                if (lean > 0.8000276f) {
                    RiderAnim.play(kAID_R_BOBBLEL, 0, PLAY_FROM_START);
                } else {
                    RiderAnim.play(kAID_R_BOBBLEM, 0, PLAY_FROM_START);
                }
            } else if (Crouch.X > 0.9f) {
                RiderAnim.play(kAID_R_BOBBLESM, 0, PLAY_FROM_START);
            }
            RiderAnim.clearGraftingMask();
        }
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", writeToReplayFrame__14cCruiseControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCruiseControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cCruiseControlState& state = *this;
    state.StateMarker = kStateMarker_CruiseControl;
    state.StateSize = sizeof(cCruiseControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cCruiseControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", readFromReplayFrame__14cCruiseControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCruiseControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cCruiseControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cCruiseControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", gainFocus__19cChangeFakieControli);
#ifdef SKIP_ASM
void cChangeFakieControl::gainFocus(int previous)
{
    IsRidingFakie = !IsRidingFakie;
    rotateOrientation(Up, EA::Math::kPi);
    RiderAnim.changeHeadingOffset(EA::Math::kPi);
    cBoarder* rider = this;
    bool isFakie = rider->IsRidingFakie;
    float heading = isFakie ? EA::Math::kPi : 0.0f;
    cBoarderAnim* animation = &rider->RiderAnim;
    animation->setHeadingOffset(heading);
    rider->Lean.X = -rider->Lean.X;
    rider->LeanOffset.X = -rider->LeanOffset.X;
    rider->AnimLean.RateSlide(0.0f, 2.0f);
    if (rider->BoardKind == kBoard_Alpine) {
        if (isFakie != rider->Entry->IsGoofy) {
            animation->play(kAID_R_SWITCH, 0, PLAY_FROM_START);
        } else {
            animation->play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
        }
    } else {
        animation->IsFlipped = isFakie;
        animation->play(kAID_R_SWITCH, 0, PLAY_FROM_START);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__19cChangeFakieControlRC11tControlCmd);
#ifdef SKIP_ASM
void cChangeFakieControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
    if (id == kAID_R_FAKIECRUISE) {
        setControlState(CS_FakieCruise);
    } else if (id == kAID_RL_BASECYCLEFAST || id == kAID_J_2GO) {
        if (cmd.CruiseCmd.JumpHeld) {
            setControlState(CS_Prewind);
        } else {
            setControlState(CS_Cruise);
        }
    }
    setupLean(cmd.CruiseCmd.getCruiseTurn());
    moveCrouch(cmd.CruiseCmd.getCruiseCrouch());
    if (cmd.CruiseCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.CruiseCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__19cChangeFakieControli);
#ifdef SKIP_ASM
void cChangeFakieControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Brake.clear();
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", gainFocus__12cBumpControli);
#ifdef SKIP_ASM
void cBumpControl::gainFocus(int previous)
{
    AnimLean.RateSlide(0.0f, 2.0f);
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__12cBumpControlRC11tControlCmd);
#ifdef SKIP_ASM
void cBumpControl::update(const tControlCmd& cmd)
{
    setupLean(cmd.CruiseCmd.getCruiseTurn());
    setupCrouchBrake(0.0f, cmd.CruiseCmd.getCruiseBrake());
    playPunchAnim(cmd.CruiseCmd.getShoveSide(), cmd.CruiseCmd.getShoveFwd());
    if (RiderAnim.getCurrentAnimCategory(kSEQR_Body) == kANCAT_Bump) {
        float angle = BumpAngle * RiderAnim.getCurrentAnimFramePercent(kSEQR_Body);
        rotateOrientation(Up, BumpAngleDone - angle);
        BumpAngleDone = angle;
    } else if (cmd.CruiseCmd.JumpHeld) {
        setControlState(CS_Prewind);
    } else {
        setControlState(CS_Cruise);
    }
    if (cmd.CruiseCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.CruiseCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__12cBumpControli);
#ifdef SKIP_ASM
void cBumpControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Crouch.clear();
    rider->Brake.clear();
    BumpAngle = 0.0f;
    BumpAngleDone = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", writeToReplayFrame__12cBumpControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBumpControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBumpControlState& state = *this;
    state.StateMarker = kStateMarker_BumpControl;
    state.StateSize = sizeof(cBumpControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cBumpControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", readFromReplayFrame__12cBumpControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBumpControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cBumpControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cBumpControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__19cFakieCruiseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cFakieCruiseControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
    if (id == kAID_R_SWITCH180HS || id == kAID_R_SWITCH180TS) {
        Velocity *= 0.99f;
    } else if (id == kAID_R_FAKIECRUISE) {
        float turn = cmd.CruiseCmd.getCruiseTurn();
        if (FinishTime >= 0) {
            turn = 1.0f;
        }
        if (EA::Math::fAbs(turn) > 0.5f || Forward * Velocity < 0.0f) {
            IsRidingFakie = !IsRidingFakie;
            RiderAnim.setHeadingOffset(IsRidingFakie ? EA::Math::kPi : 0.0f);
            RiderAnim.setIsFlipped(IsRidingFakie);
            if (Entry->IsGoofy) {
                turn = -turn;
            }
            if (turn > 0.5f) {
                RiderAnim.play(kAID_R_SWITCH180HS, 0, PLAY_FROM_START);
            } else if (turn < -0.5f) {
                RiderAnim.play(kAID_R_SWITCH180TS, 0, PLAY_FROM_START);
            } else {
                rotateOrientation(Up, EA::Math::kPi);
                RiderAnim.play(kAID_R_UNSWITCH, 0, PLAY_FROM_START);
            }
        }
    } else if (id == kAID_RL_BASECYCLEFAST || id == kAID_J_2GO) {
        setControlState(CS_Cruise);
    }
    if (cmd.CruiseCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.CruiseCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__19cFakieCruiseControli);
#ifdef SKIP_ASM
void cFakieCruiseControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Brake.clear();
    rider->Crouch.clear();
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__12cJumpControlRC11tControlCmd);
#ifdef SKIP_ASM
void cJumpControl::update(const tControlCmd& cmd)
{
    if (Crouch.X == 0.0f) {
        applyJumpPop(630.8786f);
        setMotionState(MS_Air);
        leavePrewind();
    } else {
        setupLean(0.0f);
    }
    if (cmd.CruiseCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.CruiseCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__12cJumpControli);
#ifdef SKIP_ASM
void cJumpControl::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", gainFocus__16cLandHardControli);
#ifdef SKIP_ASM
void cLandHardControl::gainFocus(int previous)
{
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__16cLandHardControli);
#ifdef SKIP_ASM
void cLandHardControl::loseFocus(int next)
{
    endHighlight();
    cBoarder* rider = this;
    rider->Crouch.clear();
    rider->Brake.clear();
    rider->AnimLean.clear();
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__16cLandHardControlRC11tControlCmd);
#ifdef SKIP_ASM
void cLandHardControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
    if (id == kAID_RL_BASECYCLEFAST) {
        if (cmd.CruiseCmd.JumpHeld) {
            setControlState(CS_Prewind);
        } else {
            setControlState(CS_Cruise);
        }
    } else if (id == kAID_R_FAKIECRUISE) {
        setControlState(CS_FakieCruise);
    }
    if (Velocity * Forward < 0.0f) {
        setupLean(-cmd.CruiseCmd.getCruiseTurn());
    } else {
        setupLean(cmd.CruiseCmd.getCruiseTurn());
    }
    setupCrouchBrake(0.0f, cmd.CruiseCmd.getCruiseBrake());
    if (cmd.CruiseCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.CruiseCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", setLandCrouch__18cLandNormalControlf);
#ifdef SKIP_ASM
void cLandNormalControl::setLandCrouch(float speed)
{
    speed *= -0.00045000002f;
    LandCrouch = speed;
    LandCrouch = bracket(0.25f, speed, 1.0f);
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", gainFocus__18cLandNormalControli);
#ifdef SKIP_ASM
void cLandNormalControl::gainFocus(int previous)
{
    if (LandCrouch > 0.25f) {
        RiderAnim.setGraftingMask(boneMask(kRiderJoint_Spine3) | boneMask(kRiderJoint_Head) | boneMask(kRiderJoint_Shoulder1) |
                                  boneMask(kRiderJoint_Elbow1) | boneMask(kRiderJoint_Wrist1) | boneMask(kRiderJoint_Hand1) |
                                  boneMask(kRiderJoint_Shoulder0) | boneMask(kRiderJoint_Elbow0) |
                                  boneMask(kRiderJoint_Wrist0) | boneMask(kRiderJoint_Hand0) | boneMask(kRiderJoint_Spine1) |
                                  boneMask(kRiderJoint_Spine2));
        t4Vector direction = !Velocity;
        direction = !(direction - direction * Up * Up);
        if (EA::Math::fAbs(Forward * direction) > 0.866f) {
            RiderAnim.play(kAID_L_ARMS, 0, PLAY_FROM_START);
        } else {
            float side = Side * direction;
            if (IsRidingFakie) {
                side = -side;
            }
            if (side > 0.0f) {
                RiderAnim.play(kAID_L_TS, 0, PLAY_FROM_START);
            } else {
                RiderAnim.play(kAID_L_HS, 0, PLAY_FROM_START);
            }
        }
        RiderAnim.clearGraftingMask();
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__18cLandNormalControli);
#ifdef SKIP_ASM
void cLandNormalControl::loseFocus(int next)
{
    endHighlight();
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__18cLandNormalControlRC11tControlCmd);
#ifdef SKIP_ASM
void cLandNormalControl::update(const tControlCmd& cmd)
{
    if (LandCrouch <= Crouch.X) {
        if (cmd.CruiseCmd.JumpHeld) {
            setControlState(CS_Prewind);
        } else {
            setControlState(CS_Cruise);
        }
    }
    if (!cmd.CruiseCmd.JumpHeld) {
        if (Velocity * Forward < 0.0f) {
            setupLean(-cmd.CruiseCmd.getCruiseTurn());
        } else {
            setupLean(cmd.CruiseCmd.getCruiseTurn());
        }
    }
    if (Brake.X == 0.0f) {
        float crouch = cmd.CruiseCmd.getCruiseCrouch();
        Crouch.RateSlide(crouch < LandCrouch ? LandCrouch : crouch, 8.333334f);
    }
    if (cmd.CruiseCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.CruiseCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", writeToReplayFrame__18cLandNormalControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cLandNormalControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cLandNormalControlState& state = *this;
    state.StateMarker = kStateMarker_LandNormalControl;
    state.StateSize = sizeof(cLandNormalControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cLandNormalControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", readFromReplayFrame__18cLandNormalControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cLandNormalControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cLandNormalControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cLandNormalControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", gainFocus__15cPrewindControli);
#ifdef SKIP_ASM
void cPrewindControl::gainFocus(int previous)
{
    cBoarder* rider = this;
    rider->Lean.RateSlide(0.0f, 6.6666665f);
    rider->AnimLean.RateSlide(0.0f, 6.6666665f);
    rider->Brake.RateSlide(0.0f, 6.6666665f);
    rider->RiderAnim.blendOutAll();
    RiderAnim.play(kAID_J_PWDFWD, 0, PLAY_FROM_START);
    IsAborted = 0;
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__15cPrewindControlRC11tControlCmd);
#ifdef SKIP_ASM
void cPrewindControl::update(const tControlCmd& cmd)
{
    if (RailslideMode == kRSM_None && (cmd.PrewindCmd.JumpAbort || IsAborted || FinishTime >= 0)) {
        PrewindSpin.RateSlide(0.0f, 2.000505f);
        PrewindFlip.RateSlide(0.0f, 2.000505f);
        IsAborted = 1;
        if (PrewindSpin.X == 0.0f && PrewindFlip.X == 0.0f) {
            RiderAnim.play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
            setControlState(CS_Cruise);
            return;
        }
    } else if (!cmd.PrewindCmd.JumpHeld) {
        Crouch.RateSlide(0.0f, 13.333333f);
        LaunchAmount = Crouch.X;
        float spin = EA::Math::fAbs(PrewindSpin.X);
        float flip = EA::Math::fAbs(PrewindFlip.X);
        if (spin < 0.2f) {
            PrewindSpin.clear();
            spin = 0.0f;
        }
        if (flip < 0.2f) {
            PrewindFlip.clear();
            flip = 0.0f;
        }
        if (spin != 0.0f || flip != 0.0f) {
            float angle = EA::Math::fATan2(flip, spin);
            if (angle > 1.3962256f) {
                PrewindSpin.clear();
            } else if (angle < 0.17457072f) {
                PrewindFlip.clear();
            }
        }
        playPrewindAnim();
        setControlState(CS_Jump);
        return;
    } else {
        setupBoostWarp(cmd.PrewindCmd.BoostHeld, false);
        moveCrouch(1.0f);
        float turn = cmd.PrewindCmd.getPrewindTurn();
        if (cmd.PrewindCmd.TurnMode) {
            turn = -cmd.PrewindCmd.getPrewindSpin();
        } else {
            float rate = RailslideMode ? 4.00101f : 2.000505f;
            slidePrewind(cmd.PrewindCmd.getPrewindSpin(), 0, &PrewindSpin, rate);
            slidePrewind(cmd.PrewindCmd.getPrewindFlip(), !IsRidingFakie, &PrewindFlip, rate);
        }
        turn = bracket(-0.5f, turn, 0.5f);
        if (Velocity * Forward > 0.0f) {
            setupLean(turn);
        } else if (turn != 0.0f) {
            IsAborted = 1;
        }
    }
    if (cmd.PrewindCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.PrewindCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__15cPrewindControli);
#ifdef SKIP_ASM
void cPrewindControl::loseFocus(int next)
{
    setupBoostWarp(false, false);
    cBoarder* rider = this;
    rider->Brake.clear();
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", playPrewindAnim__15cPrewindControl);
#ifdef SKIP_ASM
// Starts the animation for the direction of the prewind: a row for none and each of the eight directions, a column for each
// RailslideMode.
void cPrewindControl::playPrewindAnim()
{
    int animations[9][5] = {
        {kAID_J_TAKEOFF, kAID_J_TAKEOFF, kAID_J_TAKEOFF, kAID_RSJ_FSTAKEOFF, kAID_RSJ_BSTAKEOFF},
        {kAID_J_TAKEOFFSPINFS, kAID_RSJ_TOFSROT, kAID_RSJ_TOFSROT, kAID_RSJ_FS_TOFSROT, kAID_RSJ_BS_TOFSROT},
        {kAID_J_TAKEOFFMISTYFS, kAID_J_TAKEOFFMISTYFS, kAID_J_TAKEOFFMISTYFS, kAID_RSJ_FS_TOFSROT, kAID_RSJ_BS_TOFSROT},
        {kAID_J_TAKEOFFFLIPFWD, kAID_RSJ_TOFLIPFWD, kAID_RSJ_TOFLIPFWD, kAID_RSJ_FS_TOFLIPFWD, kAID_RSJ_BS_TOFLIPBWD},
        {kAID_J_TAKEOFFMISTYBS, kAID_J_TAKEOFFMISTYBS, kAID_J_TAKEOFFMISTYBS, kAID_RSJ_FS_TOBSROT, kAID_RSJ_BS_TOBSROT},
        {kAID_J_TAKEOFFRODEOFS, kAID_J_TAKEOFFRODEOFS, kAID_J_TAKEOFFRODEOFS, kAID_RSJ_FS_TOFSROT, kAID_RSJ_BS_TOFSROT},
        {kAID_J_TAKEOFFFLIPBWD, kAID_RSJ_TOFLIPBWD, kAID_RSJ_TOFLIPBWD, kAID_RSJ_FS_TOFLIPBWD, kAID_RSJ_BS_TOFLIPFWD},
        {kAID_J_TAKEOFFRODEOBS, kAID_J_TAKEOFFRODEOBS, kAID_J_TAKEOFFRODEOBS, kAID_RSJ_FS_TOBSROT, kAID_RSJ_BS_TOBSROT},
        {kAID_J_TAKEOFFSPINBS, kAID_RSJ_TOBSROT, kAID_RSJ_TOBSROT, kAID_RSJ_FS_TOBSROT, kAID_RSJ_BS_TOBSROT},
    };
    float angle;
    if (IsRidingFakie) {
        angle = EA::Math::fATan2(-PrewindFlip.X, -PrewindSpin.X);
    } else {
        angle = EA::Math::fATan2(PrewindFlip.X, PrewindSpin.X);
    }
    if (PrewindFlip.X == 0.0f && PrewindSpin.X == 0.0f) {
        RiderAnim.play(animations[0][RailslideMode], 0, PLAY_FROM_START);
    } else if (EA::Math::fAbs(angle) > deg2rad(157.5f)) {
        RiderAnim.play(animations[1][RailslideMode], 0, PLAY_FROM_START);
    } else if (angle > deg2rad(112.5f)) {
        RiderAnim.play(animations[2][RailslideMode], 0, PLAY_FROM_START);
    } else if (angle > deg2rad(67.5f)) {
        RiderAnim.play(animations[3][RailslideMode], 0, PLAY_FROM_START);
    } else if (angle > deg2rad(22.5f)) {
        RiderAnim.play(animations[4][RailslideMode], 0, PLAY_FROM_START);
    } else if (angle < deg2rad(-112.5f)) {
        RiderAnim.play(animations[5][RailslideMode], 0, PLAY_FROM_START);
    } else if (angle < deg2rad(-67.5f)) {
        RiderAnim.play(animations[6][RailslideMode], 0, PLAY_FROM_START);
    } else if (angle < deg2rad(-22.5f)) {
        RiderAnim.play(animations[7][RailslideMode], 0, PLAY_FROM_START);
    } else {
        RiderAnim.play(animations[8][RailslideMode], 0, PLAY_FROM_START);
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", slidePrewind__15cPrewindControlfiP13tBoarderValuef);
#ifdef SKIP_ASM
void cPrewindControl::slidePrewind(float target, int flip, tBoarderValue* value, float rate)
{
    if (flip) {
        target = -target;
    }
    value->RateSlide(target, rate * EA::Math::fAbs(target - value->X) *
                                 (Entry->Stats[kAbility_Prewind] * 0.32901537f * (1.0f / 255.0f) + 0.8124317f));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", writeToReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPrewindControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    state.StateMarker = kStateMarker_PrewindControl;
    state.StateSize = sizeof(cPrewindControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cPrewindControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", readFromReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPrewindControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cPrewindControlState));
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", _GLOBAL_$I$gainFocus__14cCruiseControli);

INCLUDE_ASM("ai/control/cruisecontrol", func_00105B90__FfRC8t4Vector);
