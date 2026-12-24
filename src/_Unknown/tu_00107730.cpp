#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00107730", turnOnRail__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::turnOnRail(int arg)
{
    if (BoardKind == 2 && Entry->IsGoofy) {
        arg ^= 1;
    }
    if (arg) {
        RiderAnim.changeHeadingOffset(-1.5707964f);
        Unknown0C -= 90;
        RiderMetrix.evSpin(Unknown0C);
        func_00106DC0(this);
        switch (RailslideMode) {
        case 1:
            if (BoardKind == 2 && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(1.5707964f);
            } else {
                RiderAnim.setHeadingOffset(-1.5707964f);
            }
            RiderAnim.play(0x258, 0, 5);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 2:
            if (BoardKind == 2 && Entry->IsGoofy) {
                IsRidingFakie = 1;
                RiderAnim.setHeadingOffset(-1.5707964f);
            } else {
                IsRidingFakie = 0;
                RiderAnim.setUnknown014(0);
                RiderAnim.changeIsFlipped(0);
                RiderAnim.setHeadingOffset(1.5707964f);
            }
            RiderAnim.play(0x25B, 0, 5);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 3:
            if (BoardKind == 2 && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(0.0f);
            } else {
                RiderAnim.setHeadingOffset(3.1415927f);
            }
            RiderAnim.play(0x25D, 0, 5);
            cRailSlideControlState::Unknown08 = 4;
            break;
        case 4:
            if (BoardKind == 2 && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(3.1415927f);
            } else {
                RiderAnim.setHeadingOffset(0.0f);
            }
            RiderAnim.play(0x25E, 0, 5);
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
            if (BoardKind == 2 && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(-1.5707964f);
            } else {
                RiderAnim.setHeadingOffset(1.5707964f);
            }
            RiderAnim.play(0x25A, 0, 5);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 2:
            if (BoardKind == 2 && Entry->IsGoofy) {
                IsRidingFakie = 1;
                RiderAnim.setHeadingOffset(1.5707964f);
            } else {
                IsRidingFakie = 0;
                RiderAnim.setUnknown014(0);
                RiderAnim.changeIsFlipped(0);
                RiderAnim.setHeadingOffset(-1.5707964f);
            }
            RiderAnim.play(0x259, 0, 5);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 3:
            if (BoardKind == 2 && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(3.1415927f);
            } else {
                RiderAnim.setHeadingOffset(0.0f);
            }
            RiderAnim.play(0x25C, 0, 5);
            cRailSlideControlState::Unknown08 = 3;
            break;
        case 4:
            if (BoardKind == 2 && Entry->IsGoofy) {
                RiderAnim.setHeadingOffset(0.0f);
            } else {
                RiderAnim.setHeadingOffset(3.1415927f);
            }
            RiderAnim.play(0x25F, 0, 5);
            cRailSlideControlState::Unknown08 = 4;
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00107730", changeFakie__17cRailSlideControl);
#ifdef SKIP_ASM
void cRailSlideControl::changeFakie()
{
    IsRidingFakie = !IsRidingFakie;
    rotateOrientation(Up, 3.1415927f);
    cBoarder* rider = this;
    rider->Lean.X = -rider->Lean.X;
    rider->RiderAnim.Unknown014 = rider->IsRidingFakie;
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

INCLUDE_ASM("_Unknown/tu_00107730", _GLOBAL_$I$turnOnRail__17cRailSlideControli);
