#include "common.h"
#include "ai/boarderhandler.h"

INCLUDE_ASM("_Unknown/tu_00106DC8", gainFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::Unknown08 = 0;
    Unknown0C = 0;
    Unknown5820.func_00155E00(0);
    func_00126C78(0.0f);
    Unknown10 = 0;
    Unknown1F0.RateSlide(0.0f, 3.3333333f);
    Unknown46C0.func_0015F050();
    if (Unknown420 == 2 && Unknown464->Unknown40) {
        if (Unknown1DC == 2) {
            Unknown1DC = 1;
        } else if (Unknown1DC == 1) {
            Unknown1DC = 2;
        }
    }
    if (Unknown1DC == 4) {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.func_0015EEF8(3.1415927f);
            }
            func_00128E90(Unknown1A0, -1.5707964f);
            Unknown46C0.func_0015EEF8(1.5707964f);
            Unknown46C0.setHeadingOffset(-1.5707964f);
        } else {
            if (Unknown420 == 2) {
                if (Unknown1B4) {
                    func_00107FC8();
                    Unknown46C0.func_0015EEF8(3.1415927f);
                }
            } else if (Unknown1B4) {
                func_00107FC8();
            }
            func_00128E90(Unknown1A0, 1.5707964f);
            Unknown46C0.func_0015EEF8(1.5707964f);
            Unknown46C0.setHeadingOffset(1.5707964f);
        }
        Unknown46C0.func_0015FCF8(0x257, 0, 5);
    } else if (Unknown1DC == 3) {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.func_0015EEF8(3.1415927f);
            }
            func_00128E90(Unknown1A0, 1.5707964f);
            Unknown46C0.func_0015EEF8(-1.5707964f);
            Unknown46C0.setHeadingOffset(1.5707964f);
        } else {
            if (Unknown420 == 2) {
                if (Unknown1B4) {
                    func_00107FC8();
                    Unknown46C0.func_0015EEF8(3.1415927f);
                }
            } else if (Unknown1B4) {
                func_00107FC8();
            }
            func_00128E90(Unknown1A0, -1.5707964f);
            Unknown46C0.func_0015EEF8(-1.5707964f);
            Unknown46C0.setHeadingOffset(-1.5707964f);
        }
        Unknown46C0.func_0015FCF8(0x256, 0, 5);
    } else if (Unknown1DC == 2) {
        if (Unknown420 == 2) {
            if (Unknown464->Unknown40) {
                if (Unknown1B4) {
                    func_00107FC8();
                    Unknown46C0.setUnknown014(1);
                    Unknown46C0.func_0015EEF8(3.1415927f);
                    Unknown46C0.setHeadingOffset(0.0f);
                }
            } else if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.setUnknown014(0);
                Unknown46C0.func_0015EEF8(3.1415927f);
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
        } else if (!Unknown1B4) {
            func_00107FC8();
            Unknown46C0.func_0015EEF8(3.1415927f);
            Unknown46C0.setHeadingOffset(3.1415927f);
        }
        Unknown46C0.func_0015FCF8(0x255, 0, 5);
    } else {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.func_0015EEF8(3.1415927f);
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
        } else if (Unknown1B4) {
            func_00107FC8();
            Unknown46C0.func_0015EEF8(3.1415927f);
            Unknown46C0.setHeadingOffset(0.0f);
        }
        Unknown46C0.func_0015FCF8(0x254, 0, 5);
    }
    func_00106DC0(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00106DC8", update__17cRailSlideControlRC11tControlCmd);
#ifdef SKIP_ASM
// 94.7%, see doc/problematic_functions.md
void cRailSlideControl::update(const tControlCmd& cmd)
{
    func_0011D038(cmd.CruiseCmd.Unknown4, false);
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
            func_00126C00(0.0f);
            if (Unknown208.X == 0.0f && turn != 0.0f) {
                func_00107730(turn > 0.0f);
            }
        } else {
            func_00126AC8(turn);
            func_00126C00(cmd.CruiseCmd.getUnknown11());
            if (Unknown10) {
                func_0011F608(0xE);
            }
        }
    } else if (Unknown46C0.func_0015FF40(0)) {
        func_00107628();
    }
    if (cmd.CruiseCmd.Reset) {
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00106DC8", loseFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::loseFocus(int next)
{
    func_0011D038(false, false);
    func_00107628();
}
#endif
