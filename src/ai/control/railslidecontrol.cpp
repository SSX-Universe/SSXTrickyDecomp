#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#include "ai/control/railslidecontrol.h"
#endif

INCLUDE_ASM("ai/control/railslidecontrol", func_00106DC0__FP8cBoarder);
#ifdef SKIP_ASM
void func_00106DC0(cBoarder*)
{
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", gainFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::Unknown08 = 0;
    Unknown0C = 0;
    RiderMetrix.evSpin(0);
    moveBrake(0.0f);
    Unknown10 = 0;
    Unknown1F0.RateSlide(0.0f, 3.3333333f);
    RiderAnim.blendOutAll();
    if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
        if (RailslideMode == 2) {
            RailslideMode = kRSM_Riding;
        } else if (RailslideMode == 1) {
            RailslideMode = kRSM_Fakie;
        }
    }
    if (RailslideMode == 4) {
        if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
            if (!IsRidingFakie) {
                changeFakie();
                RiderAnim.changeHeadingOffset(3.1415927f);
            }
            rotateOrientation(Up, -1.5707964f);
            RiderAnim.changeHeadingOffset(1.5707964f);
            RiderAnim.setHeadingOffset(-1.5707964f);
        } else {
            if (BoardKind == kBoard_Alpine) {
                if (IsRidingFakie) {
                    changeFakie();
                    RiderAnim.changeHeadingOffset(3.1415927f);
                }
            } else if (IsRidingFakie) {
                changeFakie();
            }
            rotateOrientation(Up, 1.5707964f);
            RiderAnim.changeHeadingOffset(1.5707964f);
            RiderAnim.setHeadingOffset(1.5707964f);
        }
        RiderAnim.play(kAID_RS_BSANTIC, 0, PLAY_FROM_START);
    } else if (RailslideMode == 3) {
        if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
            if (!IsRidingFakie) {
                changeFakie();
                RiderAnim.changeHeadingOffset(3.1415927f);
            }
            rotateOrientation(Up, 1.5707964f);
            RiderAnim.changeHeadingOffset(-1.5707964f);
            RiderAnim.setHeadingOffset(1.5707964f);
        } else {
            if (BoardKind == kBoard_Alpine) {
                if (IsRidingFakie) {
                    changeFakie();
                    RiderAnim.changeHeadingOffset(3.1415927f);
                }
            } else if (IsRidingFakie) {
                changeFakie();
            }
            rotateOrientation(Up, -1.5707964f);
            RiderAnim.changeHeadingOffset(-1.5707964f);
            RiderAnim.setHeadingOffset(-1.5707964f);
        }
        RiderAnim.play(kAID_RS_FSANTIC, 0, PLAY_FROM_START);
    } else if (RailslideMode == 2) {
        if (BoardKind == kBoard_Alpine) {
            if (Entry->IsGoofy) {
                if (IsRidingFakie) {
                    changeFakie();
                    RiderAnim.setIsFlipped(true);
                    RiderAnim.changeHeadingOffset(3.1415927f);
                    RiderAnim.setHeadingOffset(0.0f);
                }
            } else if (!IsRidingFakie) {
                changeFakie();
                RiderAnim.setIsFlipped(false);
                RiderAnim.changeHeadingOffset(3.1415927f);
                RiderAnim.setHeadingOffset(3.1415927f);
            }
        } else if (!IsRidingFakie) {
            changeFakie();
            RiderAnim.changeHeadingOffset(3.1415927f);
            RiderAnim.setHeadingOffset(3.1415927f);
        }
        RiderAnim.play(kAID_RS_FAKIE, 0, PLAY_FROM_START);
    } else {
        if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
            if (!IsRidingFakie) {
                changeFakie();
                RiderAnim.changeHeadingOffset(3.1415927f);
                RiderAnim.setHeadingOffset(3.1415927f);
            }
        } else if (IsRidingFakie) {
            changeFakie();
            RiderAnim.changeHeadingOffset(3.1415927f);
            RiderAnim.setHeadingOffset(0.0f);
        }
        RiderAnim.play(kAID_RS_CYCLEBASE, 0, PLAY_FROM_START);
    }
    func_00106DC0(this);
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", update__17cRailSlideControlRC11tControlCmd);
#ifdef SKIP_ASM
void cRailSlideControl::update(const tControlCmd& cmd)
{
    setupBoostWarp(cmd.RailslideCmd.BoostHeld, false);
    float turn = cmd.RailslideCmd.getRailBalance();
    if (Unknown10) {
        Unknown10 = cmd.RailslideCmd.JumpPressed || cmd.RailslideCmd.JumpHeld;
    } else if (cmd.RailslideCmd.JumpPressed) {
        Unknown10 = 1;
    }
    if (cRailSlideControlState::Unknown08 == 0) {
        if (cmd.RailslideCmd.SpinMode || cmd.RailslideCmd.getRailSpin() != 0.0f) {
            float value = cmd.RailslideCmd.getRailSpin();
            if (value != 0.0f) {
                turn = value;
            }
            moveCrouch(0.0f);
            if (Crouch.X == 0.0f && turn != 0.0f) {
                turnOnRail(turn > 0.0f);
            }
        } else {
            setupRailBalance(turn);
            moveCrouch(cmd.RailslideCmd.getCruiseCrouch());
            if (Unknown10) {
                setControlState(CS_Prewind);
            }
        }
    } else if (RiderAnim.isCurrentAnimEndFlag(kSEQR_Body)) {
        updateTurn();
    }
    if (cmd.RailslideCmd.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", loseFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::loseFocus(int next)
{
    setupBoostWarp(false, false);
    updateTurn();
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", updateTurn__17cRailSlideControl);
#ifdef SKIP_ASM
void cRailSlideControl::updateTurn()
{
    switch (cRailSlideControlState::Unknown08) {
    case 0:
        break;
    case 3:
        RailslideMode = kRSM_Riding;
        RiderAnim.play(kAID_RS_CYCLEBASE, 0, PLAY_FROM_START);
        break;
    case 4:
        if (BoardKind == kBoard_Alpine) {
            if (Entry->IsGoofy) {
                IsRidingFakie = 0;
            } else {
                IsRidingFakie = 1;
            }
        } else {
            IsRidingFakie = 1;
            RiderAnim.IsFlipped = true;
        }
        RailslideMode = kRSM_Fakie;
        RiderAnim.play(kAID_RS_FAKIE, 0, PLAY_FROM_START);
        break;
    case 2:
        RailslideMode = kRSM_FS;
        RiderAnim.play(kAID_RS_FSANTIC, 0, PLAY_FROM_START);
        break;
    case 1:
        RailslideMode = kRSM_BS;
        RiderAnim.play(kAID_RS_BSANTIC, 0, PLAY_FROM_START);
        break;
    }
    func_00106DC0(this);
    cRailSlideControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", turnOnRail__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::turnOnRail(int arg)
{
    if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
        arg ^= 1;
    }
    if (arg) {
        RiderAnim.changeHeadingOffset(-1.5707964f);
        Unknown0C -= 90;
        RiderMetrix.evSpin(Unknown0C);
        func_00106DC0(this);
        switch (RailslideMode) {
        case 1:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(1.5707964f);
            } else {
                RiderAnim.setHeadingOffset(-1.5707964f);
            }
            RiderAnim.play(kAID_RSR_REG2FS, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 2:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                IsRidingFakie = 1;
                RiderAnim.setHeadingOffset(-1.5707964f);
            } else {
                IsRidingFakie = 0;
                RiderAnim.setIsFlipped(false);
                RiderAnim.changeIsFlipped(0);
                RiderAnim.setHeadingOffset(1.5707964f);
            }
            RiderAnim.play(kAID_RSR_FAKIE2BS, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 3:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(0.0f);
            } else {
                RiderAnim.setHeadingOffset(3.1415927f);
            }
            RiderAnim.play(kAID_RSR_FS2FAKIE, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 4;
            break;
        case 4:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(3.1415927f);
            } else {
                RiderAnim.setHeadingOffset(0.0f);
            }
            RiderAnim.play(kAID_RSR_BS2REG, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 3;
            break;
        }
    } else {
        RiderAnim.changeHeadingOffset(1.5707964f);
        Unknown0C += 90;
        RiderMetrix.evSpin(Unknown0C);
        func_00106DC0(this);
        switch (RailslideMode) {
        case 1:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(-1.5707964f);
            } else {
                RiderAnim.setHeadingOffset(1.5707964f);
            }
            RiderAnim.play(kAID_RSR_REG2BS, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 2:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                IsRidingFakie = 1;
                RiderAnim.setHeadingOffset(1.5707964f);
            } else {
                IsRidingFakie = 0;
                RiderAnim.setIsFlipped(false);
                RiderAnim.changeIsFlipped(0);
                RiderAnim.setHeadingOffset(-1.5707964f);
            }
            RiderAnim.play(kAID_RSR_FAKIE2FS, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 3:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(3.1415927f);
            } else {
                RiderAnim.setHeadingOffset(0.0f);
            }
            RiderAnim.play(kAID_RSR_FS2REG, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 3;
            break;
        case 4:
            if (BoardKind == kBoard_Alpine && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(0.0f);
            } else {
                RiderAnim.setHeadingOffset(3.1415927f);
            }
            RiderAnim.play(kAID_RSR_BS2FAKIE, 0, PLAY_FROM_START);
            cRailSlideControlState::Unknown08 = 4;
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", changeFakie__17cRailSlideControl);
#ifdef SKIP_ASM
void cRailSlideControl::changeFakie()
{
    IsRidingFakie = !IsRidingFakie;
    rotateOrientation(Up, 3.1415927f);
    cBoarder* rider = this;
    rider->Lean.X = -rider->Lean.X;
    rider->RiderAnim.IsFlipped = rider->IsRidingFakie;
    rider->Unknown244.X = -rider->Unknown244.X;
    rider->AirAdjRotFB = -rider->AirAdjRotFB;
    rider->AirAdjRotLR = -rider->AirAdjRotLR;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", writeToReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideControlState& state = *this;
    state.StateMarker = 0xDEADBF14;
    state.StateSize = sizeof(cRailSlideControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", readFromReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", _GLOBAL_$I$func_00106DC0__FP8cBoarder);
