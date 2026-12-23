#include "common.h"
#include "ai/boarderhandler.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", update__17cGate2BaseControlRC11tControlCmd);
#ifdef SKIP_ASM
// 94.9%, see doc/problematic_functions.md
void cGate2BaseControl::update(const tControlCmd& cmd)
{
    func_0011D038(cmd.CruiseCmd.Unknown3, cmd.CruiseCmd.Unknown4);
    func_00126948(cmd.CruiseCmd.getUnknown5());
    func_00127918(cmd.CruiseCmd.getUnknown23(), cmd.CruiseCmd.getUnknown25());
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    } else if (Unknown46C0.func_0015FDD0(0) != 0x1FD) {
        func_0011F610(2);
        func_0011F608(3);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", gainFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
void cGateAnticipateControl::gainFocus(int previous)
{
    HeldAtExtremeSec = 0.0f;
    CurThrustMin = 0.0f;
    CurThrustMax = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", update__22cGateAnticipateControlRC11tControlCmd);
#ifdef SKIP_ASM
// Rocks back and forth in the gate with the stick, and keeps the last two ends (SSX 3's cGateControl::doGateRock).
void cGateAnticipateControl::update(const tControlCmd& cmd)
{
    float previous = Unknown238.X;
    float highest = Unknown46C0.func_0015FDE0(1, 0);
    float target;
    if (cmd.GateCmd.getUnknown0() > 0.0f) {
        target = highest;
    } else if (cmd.GateCmd.getUnknown0() < 0.0f) {
        target = 0.0f;
    } else {
        target = highest * 0.5f;
    }
    Unknown1C0 = func_0011E9D8();
    cBoarder* rider = this;
    float rate = (rider->Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f;
    float difference = EA::Math::fAbs(target - rider->Unknown238.X);
    rider->Unknown238.RateSlide(target, rate * (difference < 0.2146618f ? 0.2146618f : difference));
    rider->Unknown238.update();
    float current = rider->Unknown238.X;
    if (previous == current) {
        HeldAtExtremeSec += 1.0f / 60.0f;
    } else {
        HeldAtExtremeSec = 0.0f;
        if (previous < current) {
            CurThrustMax = current;
        } else {
            CurThrustMin = current;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", loseFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
void cGateAnticipateControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown1C8 = 555.55554f;
    if (rider->Unknown238.Z < 0.5f && HeldAtExtremeSec < 1.0f / 150.0f) {
        rider->Unknown1C8 = (CurThrustMax - CurThrustMin) * 2024.8037f * (1.0f - rider->Unknown238.X) /
            (HeldAtExtremeSec + 1.0f);
        if (rider->Unknown1C8 < 555.55554f) {
            rider->Unknown1C8 = 555.55554f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", writeToReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cGateAnticipateControlState& state = *this;
    state.StateMarker = 0xDEADBF08;
    state.StateSize = sizeof(cGateAnticipateControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", readFromReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cGateAnticipateControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", gainFocus__18cGateLaunchControli);
#ifdef SKIP_ASM
void cGateLaunchControl::gainFocus(int previous)
{
    Unknown238.RateSlide(1.0f, (Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f * 0.2146618f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", update__18cGateLaunchControlRC11tControlCmd);
#ifdef SKIP_ASM
// 98.8%, see doc/problematic_functions.md
void cGateLaunchControl::update(const tControlCmd& cmd)
{
    Unknown238.update();
    cBoarder* rider = this;
    if (~Unknown150 == 0.0f) {
        if (rider->Unknown46C0.func_0015FDE0(2, 0) <= rider->Unknown238.X) {
            cBoarder* mover = this;
            mover->Unknown150 = mover->Unknown180 *
                ((mover->Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * mover->Unknown1C8);
            func_0011F610(2);
        }
        rider = this;
    }
    if (rider->Unknown238.X == 1.0f) {
        if (rider->Unknown424 != 2) {
            rider->func_0011F610(2);
            rider = this;
        }
        rider->Unknown46C0.func_0015FCF8(0x1FD, 0, 5);
        func_0011F608(7);
    }
    Unknown1C0 = func_0011E9D8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00105DC0", _GLOBAL_$I$update__17cGate2BaseControlRC11tControlCmd);
