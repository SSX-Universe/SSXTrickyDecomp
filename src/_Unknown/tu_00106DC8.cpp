#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_00106DC8", gainFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::Unknown08 = 0;
    Unknown0C = 0;
    RiderMetrix.evSpin(0);
    moveBrake(0.0f);
    Unknown10 = 0;
    Unknown1F0.RateSlide(0.0f, 3.3333333f);
    RiderAnim.func_0015F050();
    if (BoardKind == 2 && Entry->IsGoofy) {
        if (RailslideMode == 2) {
            RailslideMode = tUnknown1DC_1;
        } else if (RailslideMode == 1) {
            RailslideMode = tUnknown1DC_2;
        }
    }
    if (RailslideMode == 4) {
        if (BoardKind == 2 && Entry->IsGoofy) {
            if (!IsRidingFakie) {
                changeFakie();
                RiderAnim.changeHeadingOffset(3.1415927f);
            }
            rotateOrientation(Up, -1.5707964f);
            RiderAnim.changeHeadingOffset(1.5707964f);
            RiderAnim.setHeadingOffset(-1.5707964f);
        } else {
            if (BoardKind == 2) {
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
        RiderAnim.play(0x257, 0, 5);
    } else if (RailslideMode == 3) {
        if (BoardKind == 2 && Entry->IsGoofy) {
            if (!IsRidingFakie) {
                changeFakie();
                RiderAnim.changeHeadingOffset(3.1415927f);
            }
            rotateOrientation(Up, 1.5707964f);
            RiderAnim.changeHeadingOffset(-1.5707964f);
            RiderAnim.setHeadingOffset(1.5707964f);
        } else {
            if (BoardKind == 2) {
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
        RiderAnim.play(0x256, 0, 5);
    } else if (RailslideMode == 2) {
        if (BoardKind == 2) {
            if (Entry->IsGoofy) {
                if (IsRidingFakie) {
                    changeFakie();
                    RiderAnim.setUnknown014(1);
                    RiderAnim.changeHeadingOffset(3.1415927f);
                    RiderAnim.setHeadingOffset(0.0f);
                }
            } else if (!IsRidingFakie) {
                changeFakie();
                RiderAnim.setUnknown014(0);
                RiderAnim.changeHeadingOffset(3.1415927f);
                RiderAnim.setHeadingOffset(3.1415927f);
            }
        } else if (!IsRidingFakie) {
            changeFakie();
            RiderAnim.changeHeadingOffset(3.1415927f);
            RiderAnim.setHeadingOffset(3.1415927f);
        }
        RiderAnim.play(0x255, 0, 5);
    } else {
        if (BoardKind == 2 && Entry->IsGoofy) {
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
        RiderAnim.play(0x254, 0, 5);
    }
    func_00106DC0(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00106DC8", update__17cRailSlideControlRC11tControlCmd);
#ifdef SKIP_ASM
void cRailSlideControl::update(const tControlCmd& cmd)
{
    setupBoostWarp(cmd.CruiseCmd.Unknown4, false);
    float turn = cmd.CruiseCmd.getUnknown5();
    if (Unknown10) {
        Unknown10 = cmd.CruiseCmd.Unknown1 || cmd.CruiseCmd.Unknown2;
    } else if (cmd.CruiseCmd.Unknown1) {
        Unknown10 = 1;
    }
    if (cRailSlideControlState::Unknown08 == 0) {
        if (cmd.CruiseCmd.Unknown3 || cmd.CruiseCmd.getUnknown17() != 0.0f) {
            float value = cmd.CruiseCmd.getUnknown17();
            if (value != 0.0f) {
                turn = value;
            }
            moveCrouch(0.0f);
            if (Crouch.X == 0.0f && turn != 0.0f) {
                turnOnRail(turn > 0.0f);
            }
        } else {
            setupRailBalance(turn);
            moveCrouch(cmd.CruiseCmd.getUnknown11());
            if (Unknown10) {
                setControlState(CS_Prewind);
            }
        }
    } else if (RiderAnim.isCurrentAnimEndFlag(0)) {
        updateTurn();
    }
    if (cmd.CruiseCmd.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00106DC8", loseFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::loseFocus(int next)
{
    setupBoostWarp(false, false);
    updateTurn();
}
#endif
