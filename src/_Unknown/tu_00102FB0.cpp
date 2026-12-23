#include "common.h"
#include "_Unknown/tu_002307F0.h"
#include "ai/boarderhandler.h"
#include "bx/bxutil.h"

INCLUDE_ASM("_Unknown/tu_00102FB0", gainFocus__14cCruiseControli);
#ifdef SKIP_ASM
void cCruiseControl::gainFocus(int previous)
{
    Unknown10 = 0;
    Unknown1DC = 0;
    Unknown0C = 0.0f;
    cCruiseControlState::Unknown08 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__14cCruiseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cCruiseControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_0015FDD0(0);
    if (Unknown418 >= 0 && id != 0x221) {
        func_0011F608(6);
        return;
    }
    func_0011D038(cmd.CruiseCmd.Unknown3, cmd.CruiseCmd.Unknown4);
    float crouch = cmd.CruiseCmd.getUnknown11();
    if (Unknown420 == 2 && Unknown46C0.func_0015EEC0(1) != 8) {
        crouch = crouch < 0.5f ? crouch : 0.5f;
    }
    func_00126948(cmd.CruiseCmd.getUnknown5());
    func_00126B38(crouch, cmd.CruiseCmd.getUnknown17());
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
        Unknown268.RateSlide(Unknown214.X, 2.0f);
        if (!unknown && Unknown10) {
            func_00126C78(0.0f);
            if (Unknown1FC.X == 0.0f) {
                func_0011F608(0xE);
                func_00122D90(1);
                return;
            }
        } else if (Unknown208.X > 0.0f && EA::Math::fAbs(Unknown214.X) < 0.2f && Unknown1FC.X == 0.0f &&
                   ~Unknown150 < 833.3333f) {
            Unknown46C0.func_0015FCF8(0x221, 0, 5);
        }
    }
    func_00127918(cmd.CruiseCmd.getUnknown23(), cmd.CruiseCmd.getUnknown25());
    func_00128150();
    func_00127E80();
    func_00103660();
    func_001033D0();
    func_00103B88();
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__14cCruiseControli);
#ifdef SKIP_ASM
void cCruiseControl::loseFocus(int next)
{
    func_0011D038(false, false);
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", func_001033D0__14cCruiseControl);
#ifdef SKIP_ASM
// Once a second, looks for a rider close behind to turn the head to.
void cCruiseControl::func_001033D0()
{
    if (Unknown46C0.func_0015EEC0(1) != 8) {
        cCruiseControlState::Unknown08 = 0.0f;
        return;
    }
    cCruiseControlState::Unknown08 += 1.0f / 60.0f;
    if (cCruiseControlState::Unknown08 < 1.0f) {
        return;
    }
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        if (i != Unknown460) {
            float angle = minradian(Slots[i].Unknown04 - Unknown1B0);
            if (Slots[i].Unknown00 < 1477.6294f && EA::Math::fAbs(angle) > 2.0943952f) {
                Unknown46C0.setGraftingMask(Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 3) |
                    Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 4) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 9) |
                    Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 5));
                if ((angle < 0.0f) == Unknown1B4) {
                    Unknown46C0.func_0015FCF8(0x210, 0, 5);
                } else {
                    Unknown46C0.func_0015FCF8(0x20F, 0, 5);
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
    if (Unknown46C0.func_0015EEC0(1) != 8) {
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
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        if (i != Unknown460) {
            bool isClose = Unknown118 && Unknown120 == i && Unknown124 < 3 && Unknown124 >= 0;
            if (isClose) {
                float angle = minradian(Slots[i].Unknown04 - Unknown1B0);
                if (Slots[i].Unknown00 < 1000.13214f && EA::Math::fAbs(angle) > 1.0471976f) {
                    Unknown46C0.setGraftingMask(Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 3) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 4) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 9) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 10) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 11) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 12) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 5) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 6) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 7) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 8) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 1) |
                        Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 2));
                    func_00234F68(D_00343050, this, D_00337C58->Unknown730->func_001814A8(i));
                    if (EA::Math::fAbs(angle) > 2.3561945f) {
                        Unknown46C0.func_0015FCF8(0x211, 0, 5);
                    } else if ((angle < 0.0f) == Unknown1B4) {
                        Unknown46C0.func_0015FCF8(0x213, 0, 5);
                    } else {
                        Unknown46C0.func_0015FCF8(0x212, 0, 5);
                    }
                    Unknown46C0.clearGraftingMask();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", func_00103B88__14cCruiseControl);
#ifdef SKIP_ASM
void cCruiseControl::func_00103B88()
{
    if (Unknown46C0.func_0015EEC0(1) == 8) {
        float lean = EA::Math::fAbs(Unknown214.X);
        if (lean > 0.5502836f && Unknown214.X * Unknown214.Y > 0.0f && func_0023D4D8() % 96 == 0) {
            Unknown46C0.setGraftingMask(Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 9) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 10) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 11) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 12) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 5) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 6) | Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 7) |
                Unknown79C.getMask(Unknown79C.Unknown3D3C[0], 8));
            if (Unknown208.X < 0.2f) {
                if (lean > 0.8000276f) {
                    Unknown46C0.func_0015FCF8(0x20B, 0, 5);
                } else {
                    Unknown46C0.func_0015FCF8(0x20A, 0, 5);
                }
            } else if (Unknown208.X > 0.9f) {
                Unknown46C0.func_0015FCF8(0x209, 0, 5);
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
    Unknown1B4 ^= 1;
    func_00128E90(Unknown1A0, 3.1415927f);
    Unknown46C0.func_0015EEF8(3.1415927f);
    cBoarder* rider = this;
    int isFakie = rider->Unknown1B4;
    float heading = isFakie ? 3.1415927f : 0.0f;
    cAIUnknown46C0* animation = &rider->Unknown46C0;
    animation->setHeadingOffset(heading);
    rider->Unknown214.X = -rider->Unknown214.X;
    rider->Unknown244.X = -rider->Unknown244.X;
    rider->Unknown268.RateSlide(0.0f, 2.0f);
    if (rider->Unknown420 == 2) {
        if (isFakie != rider->Unknown464->Unknown40) {
            animation->func_0015FCF8(0x200, 0, 5);
        } else {
            animation->func_0015FCF8(0x1FF, 0, 5);
        }
    } else {
        animation->Unknown014 = isFakie;
        animation->func_0015FCF8(0x200, 0, 5);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__19cChangeFakieControlRC11tControlCmd);
#ifdef SKIP_ASM
void cChangeFakieControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_0015FDD0(0);
    if (id == 0x202) {
        func_0011F608(5);
    } else if (id == 0x1FF || id == 0x221) {
        if (cmd.CruiseCmd.Unknown2) {
            func_0011F608(0xE);
        } else {
            func_0011F608(3);
        }
    }
    func_00126948(cmd.CruiseCmd.getUnknown5());
    func_00126C00(cmd.CruiseCmd.getUnknown11());
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__19cChangeFakieControli);
#ifdef SKIP_ASM
void cChangeFakieControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown1FC.clear();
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
    func_00126948(cmd.CruiseCmd.getUnknown5());
    func_00126B38(0.0f, cmd.CruiseCmd.getUnknown17());
    func_00127918(cmd.CruiseCmd.getUnknown23(), cmd.CruiseCmd.getUnknown25());
    if (Unknown46C0.func_0015EEC0(0) == 1) {
        float angle = cBumpControlState::Unknown08 * Unknown46C0.func_0015FE70(0);
        func_00128E90(Unknown1A0, Unknown0C - angle);
        Unknown0C = angle;
    } else if (cmd.CruiseCmd.Unknown2) {
        func_0011F608(0xE);
    } else {
        func_0011F608(3);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__12cBumpControli);
#ifdef SKIP_ASM
void cBumpControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown208.clear();
    rider->Unknown1FC.clear();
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
// 96.8%, see doc/problematic_functions.md
void cFakieCruiseControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_0015FDD0(0);
    if (id == 0x203 || id == 0x204) {
        cBoarder* rider = this;
        rider->Unknown150 *= 0.99f;
    } else if (id == 0x202) {
        float turn = cmd.CruiseCmd.getUnknown5();
        if (Unknown418 >= 0) {
            turn = 1.0f;
        }
        if (EA::Math::fAbs(turn) > 0.5f || Unknown180 * Unknown150 < 0.0f) {
            int isFakie = Unknown1B4 ^ 1;
            Unknown1B4 = isFakie;
            float heading = isFakie ? 3.1415927f : 0.0f;
            cAIUnknown46C0* animation = &Unknown46C0;
            animation->setHeadingOffset(heading);
            animation->Unknown014 = isFakie;
            if (Unknown464->Unknown40) {
                turn = -turn;
            }
            if (turn > 0.5f) {
                Unknown46C0.func_0015FCF8(0x203, 0, 5);
            } else if (turn < -0.5f) {
                Unknown46C0.func_0015FCF8(0x204, 0, 5);
            } else {
                func_00128E90(Unknown1A0, 3.1415927f);
                Unknown46C0.func_0015FCF8(0x201, 0, 5);
            }
        }
    } else if (id == 0x1FF || id == 0x221) {
        func_0011F608(3);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__19cFakieCruiseControli);
#ifdef SKIP_ASM
void cFakieCruiseControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown1FC.clear();
    rider->Unknown208.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__12cJumpControlRC11tControlCmd);
#ifdef SKIP_ASM
void cJumpControl::update(const tControlCmd& cmd)
{
    if (Unknown208.X == 0.0f) {
        func_001284E0(630.8786f);
        func_0011F610(1);
        func_00126E30();
    } else {
        func_00126948(0.0f);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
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
    rider->Unknown1FC.clear();
    rider->Unknown268.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__16cLandHardControlRC11tControlCmd);
#ifdef SKIP_ASM
void cLandHardControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_0015FDD0(0);
    if (id == 0x1FF) {
        if (cmd.CruiseCmd.Unknown2) {
            func_0011F608(0xE);
        } else {
            func_0011F608(3);
        }
    } else if (id == 0x202) {
        func_0011F608(5);
    }
    if (Unknown150 * Unknown180 < 0.0f) {
        func_00126948(-cmd.CruiseCmd.getUnknown5());
    } else {
        func_00126948(cmd.CruiseCmd.getUnknown5());
    }
    func_00126B38(0.0f, cmd.CruiseCmd.getUnknown17());
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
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
        t4Vector direction = !Unknown150;
        direction = !(direction - direction * Unknown1A0 * Unknown1A0);
        if (EA::Math::fAbs(Unknown180 * direction) > 0.866f) {
            Unknown46C0.func_0015FCF8(0x20C, 0, 5);
        } else {
            float side = Unknown190 * direction;
            if (Unknown1B4) {
                side = -side;
            }
            if (side > 0.0f) {
                Unknown46C0.func_0015FCF8(0x20D, 0, 5);
            } else {
                Unknown46C0.func_0015FCF8(0x20E, 0, 5);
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
            func_0011F608(0xE);
        } else {
            func_0011F608(3);
        }
    }
    if (!cmd.CruiseCmd.Unknown2) {
        if (Unknown150 * Unknown180 < 0.0f) {
            func_00126948(-cmd.CruiseCmd.getUnknown5());
        } else {
            func_00126948(cmd.CruiseCmd.getUnknown5());
        }
    }
    if (Unknown1FC.X == 0.0f) {
        float crouch = cmd.CruiseCmd.getUnknown11();
        Unknown208.RateSlide(crouch < cLandNormalControlState::Unknown08 ? cLandNormalControlState::Unknown08 : crouch, 8.333334f);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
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
    rider->Unknown214.RateSlide(0.0f, 6.6666665f);
    rider->Unknown268.RateSlide(0.0f, 6.6666665f);
    rider->Unknown1FC.RateSlide(0.0f, 6.6666665f);
    rider->Unknown46C0.func_0015F050();
    Unknown46C0.func_0015FCF8(0x217, 0, 5);
    cPrewindControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", update__15cPrewindControlRC11tControlCmd);
#ifdef SKIP_ASM
// 99.6%, see doc/problematic_functions.md
void cPrewindControl::update(const tControlCmd& cmd)
{
    if (Unknown1DC == 0 && (cmd.CruiseCmd.Unknown2 || cPrewindControlState::Unknown08 || Unknown418 >= 0)) {
        cBoarder* rider = this;
        rider->Unknown220.RateSlide(0.0f, 2.000505f);
        rider->Unknown22C.RateSlide(0.0f, 2.000505f);
        cPrewindControlState::Unknown08 = 1;
        if (rider->Unknown220.X == 0.0f && rider->Unknown22C.X == 0.0f) {
            rider->Unknown46C0.func_0015FCF8(0x1FF, 0, 5);
            func_0011F608(3);
            return;
        }
    } else if (!cmd.CruiseCmd.Unknown1) {
        cBoarder* rider = this;
        rider->Unknown208.RateSlide(0.0f, 13.333333f);
        float spin = EA::Math::fAbs(rider->Unknown220.X);
        float flip = EA::Math::fAbs(rider->Unknown22C.X);
        rider->Unknown1C8 = rider->Unknown208.X;
        if (spin < 0.2f) {
            tBoarderValue& value = rider->Unknown220;
            value.clear();
            spin = value.Y;
        }
        if (flip < 0.2f) {
            tBoarderValue& value = rider->Unknown22C;
            value.clear();
            flip = value.Y;
        }
        if (spin != 0.0f || flip != 0.0f) {
            float angle = EA::Math::fATan2(flip, spin);
            if (angle > 1.3962256f) {
                Unknown220.clear();
            } else if (angle < 0.17457072f) {
                Unknown22C.clear();
            }
        }
        func_001055F0();
        func_0011F608(0xA);
        return;
    } else {
        func_0011D038(cmd.CruiseCmd.Unknown3, false);
        func_00126C00(1.0f);
        float turn = cmd.CruiseCmd.getUnknown17();
        if (cmd.CruiseCmd.Unknown4) {
            turn = -cmd.CruiseCmd.getUnknown5();
        } else {
            float rate = Unknown1DC ? 4.00101f : 2.000505f;
            func_00105A60(cmd.CruiseCmd.getUnknown5(), 0, &Unknown220, rate);
            func_00105A60(cmd.CruiseCmd.getUnknown11(), Unknown1B4 ^ 1, &Unknown22C, rate);
        }
        turn = bracket(-0.5f, turn, 0.5f);
        if (Unknown150 * Unknown180 > 0.0f) {
            func_00126948(turn);
        } else if (turn != 0.0f) {
            cPrewindControlState::Unknown08 = 1;
        }
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00102FB0", loseFocus__15cPrewindControli);
#ifdef SKIP_ASM
void cPrewindControl::loseFocus(int next)
{
    func_0011D038(false, false);
    cBoarder* rider = this;
    rider->Unknown1FC.clear();
}
#endif
