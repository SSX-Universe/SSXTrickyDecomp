#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_00106DC8", gainFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::Unknown08 = 0;
    Unknown0C = 0;
    Unknown5820.evSpin(0);
    moveBrake(0.0f);
    Unknown10 = 0;
    Unknown1F0.RateSlide(0.0f, 3.3333333f);
    Unknown46C0.func_0015F050();
    if (Unknown420 == 2 && Unknown464->Unknown40) {
        if (Unknown1DC == 2) {
            Unknown1DC = tUnknown1DC_1;
        } else if (Unknown1DC == 1) {
            Unknown1DC = tUnknown1DC_2;
        }
    }
    if (Unknown1DC == 4) {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                changeFakie();
                Unknown46C0.changeHeadingOffset(3.1415927f);
            }
            rotateOrientation(Unknown1A0, -1.5707964f);
            Unknown46C0.changeHeadingOffset(1.5707964f);
            Unknown46C0.setHeadingOffset(-1.5707964f);
        } else {
            if (Unknown420 == 2) {
                if (Unknown1B4) {
                    changeFakie();
                    Unknown46C0.changeHeadingOffset(3.1415927f);
                }
            } else if (Unknown1B4) {
                changeFakie();
            }
            rotateOrientation(Unknown1A0, 1.5707964f);
            Unknown46C0.changeHeadingOffset(1.5707964f);
            Unknown46C0.setHeadingOffset(1.5707964f);
        }
        Unknown46C0.play(0x257, 0, 5);
    } else if (Unknown1DC == 3) {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                changeFakie();
                Unknown46C0.changeHeadingOffset(3.1415927f);
            }
            rotateOrientation(Unknown1A0, 1.5707964f);
            Unknown46C0.changeHeadingOffset(-1.5707964f);
            Unknown46C0.setHeadingOffset(1.5707964f);
        } else {
            if (Unknown420 == 2) {
                if (Unknown1B4) {
                    changeFakie();
                    Unknown46C0.changeHeadingOffset(3.1415927f);
                }
            } else if (Unknown1B4) {
                changeFakie();
            }
            rotateOrientation(Unknown1A0, -1.5707964f);
            Unknown46C0.changeHeadingOffset(-1.5707964f);
            Unknown46C0.setHeadingOffset(-1.5707964f);
        }
        Unknown46C0.play(0x256, 0, 5);
    } else if (Unknown1DC == 2) {
        if (Unknown420 == 2) {
            if (Unknown464->Unknown40) {
                if (Unknown1B4) {
                    changeFakie();
                    Unknown46C0.setUnknown014(1);
                    Unknown46C0.changeHeadingOffset(3.1415927f);
                    Unknown46C0.setHeadingOffset(0.0f);
                }
            } else if (!Unknown1B4) {
                changeFakie();
                Unknown46C0.setUnknown014(0);
                Unknown46C0.changeHeadingOffset(3.1415927f);
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
        } else if (!Unknown1B4) {
            changeFakie();
            Unknown46C0.changeHeadingOffset(3.1415927f);
            Unknown46C0.setHeadingOffset(3.1415927f);
        }
        Unknown46C0.play(0x255, 0, 5);
    } else {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                changeFakie();
                Unknown46C0.changeHeadingOffset(3.1415927f);
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
        } else if (Unknown1B4) {
            changeFakie();
            Unknown46C0.changeHeadingOffset(3.1415927f);
            Unknown46C0.setHeadingOffset(0.0f);
        }
        Unknown46C0.play(0x254, 0, 5);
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
            if (Unknown208.X == 0.0f && turn != 0.0f) {
                turnOnRail(turn > 0.0f);
            }
        } else {
            setupRailBalance(turn);
            moveCrouch(cmd.CruiseCmd.getUnknown11());
            if (Unknown10) {
                setControlState(CS_Prewind);
            }
        }
    } else if (Unknown46C0.isCurrentAnimEndFlag(0)) {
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
