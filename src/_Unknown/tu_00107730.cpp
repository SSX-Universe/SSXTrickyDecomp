#include "common.h"
#include "ai/boarderhandler.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00107730", func_00107730__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::func_00107730(int arg)
{
    if (Unknown420 == 2 && Unknown464->Unknown40) {
        arg ^= 1;
    }
    if (arg) {
        Unknown46C0.func_0015EEF8(-1.5707964f);
        Unknown0C -= 90;
        Unknown5820.func_00155E00(Unknown0C);
        func_00106DC0(this);
        switch (Unknown1DC) {
        case 1:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(1.5707964f);
            } else {
                Unknown46C0.setHeadingOffset(-1.5707964f);
            }
            Unknown46C0.func_0015FCF8(0x258, 0, 5);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 2:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown1B4 = 1;
                Unknown46C0.setHeadingOffset(-1.5707964f);
            } else {
                Unknown1B4 = 0;
                Unknown46C0.setUnknown014(0);
                Unknown46C0.func_0015EF48(0);
                Unknown46C0.setHeadingOffset(1.5707964f);
            }
            Unknown46C0.func_0015FCF8(0x25B, 0, 5);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 3:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(0.0f);
            } else {
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
            Unknown46C0.func_0015FCF8(0x25D, 0, 5);
            cRailSlideControlState::Unknown08 = 4;
            break;
        case 4:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(3.1415927f);
            } else {
                Unknown46C0.setHeadingOffset(0.0f);
            }
            Unknown46C0.func_0015FCF8(0x25E, 0, 5);
            cRailSlideControlState::Unknown08 = 3;
            break;
        }
    } else {
        Unknown46C0.func_0015EEF8(1.5707964f);
        Unknown0C += 90;
        Unknown5820.func_00155E00(Unknown0C);
        func_00106DC0(this);
        switch (Unknown1DC) {
        case 1:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(-1.5707964f);
            } else {
                Unknown46C0.setHeadingOffset(1.5707964f);
            }
            Unknown46C0.func_0015FCF8(0x25A, 0, 5);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 2:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown1B4 = 1;
                Unknown46C0.setHeadingOffset(1.5707964f);
            } else {
                Unknown1B4 = 0;
                Unknown46C0.setUnknown014(0);
                Unknown46C0.func_0015EF48(0);
                Unknown46C0.setHeadingOffset(-1.5707964f);
            }
            Unknown46C0.func_0015FCF8(0x259, 0, 5);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 3:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(3.1415927f);
            } else {
                Unknown46C0.setHeadingOffset(0.0f);
            }
            Unknown46C0.func_0015FCF8(0x25C, 0, 5);
            cRailSlideControlState::Unknown08 = 3;
            break;
        case 4:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(0.0f);
            } else {
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
            Unknown46C0.func_0015FCF8(0x25F, 0, 5);
            cRailSlideControlState::Unknown08 = 4;
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00107730", func_00107FC8__17cRailSlideControl);
#ifdef SKIP_ASM
void cRailSlideControl::func_00107FC8()
{
    Unknown1B4 = !Unknown1B4;
    func_00128E90(Unknown1A0, 3.1415927f);
    cBoarder* rider = this;
    rider->Unknown214.X = -rider->Unknown214.X;
    rider->Unknown46C0.Unknown014 = rider->Unknown1B4;
    rider->Unknown244.X = -rider->Unknown244.X;
    rider->Unknown280 = -rider->Unknown280;
    rider->Unknown27C = -rider->Unknown27C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00107730", writeToReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideControlState& state = *this;
    state.StateMarker = 0xDEADBF14;
    state.StateSize = sizeof(cRailSlideControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00107730", readFromReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00107730", _GLOBAL_$I$func_00107730__17cRailSlideControli);
