#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "camera/bxcamera.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__18cSitAndWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game->AI->CurrentAIState == 4) {
        if (ViewIndex >= 0) {
            (game->Views + ViewIndex)->Camera->startScript("RaceStarted2", 0);
        }
        RiderAnim.play(kAID_SG_FREERIDEGU, 0, 5);
        setMotionState(MS_WipeoutRecover);
        setControlState(CS_GetupFromSit);
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__20cGetupFromSitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(0);
    if (id == kAID_RL_BASECYCLEFAST || id == kAID_J_2GO || RiderAnim.isCurrentAnimEndFlag(0)) {
        if (id != kAID_J_2GO) {
            RiderAnim.play(kAID_J_2GO, 0, 5);
        }
        setControlState(CS_Cruise);
        setMotionState(MS_Ground);
        cBoarder* rider = this;
        rider->Velocity += rider->Forward * 416.66666f;
    } else {
        Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    cBoarder* rider = this;
    rider->Crouch.clear();
    rider->Brake.clear();
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__17cGate2BaseControli);
#ifdef SKIP_ASM
void cGate2BaseControl::gainFocus(int previous)
{
    if (ViewIndex >= 0) {
        (cAppMan::TheAppMan->Game->Views + ViewIndex)->Camera->startScript("RaceStarted", 0);
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__17cGate2BaseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGate2BaseControl::update(const tControlCmd& cmd)
{
    setupBoostWarp(cmd.CruiseCmd.Unknown3, cmd.CruiseCmd.Unknown4);
    setupLean(cmd.CruiseCmd.getUnknown5());
    func_00127918(cmd.CruiseCmd.getUnknown23(), cmd.CruiseCmd.getUnknown25());
    if (cmd.CruiseCmd.Reset || !SurfaceType) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    } else if (RiderAnim.getCurrentAnimID(0) != kAID_G_GATE2BASE) {
        setMotionState(MS_Ground);
        setControlState(CS_Cruise);
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
void cGateAnticipateControl::gainFocus(int previous)
{
    HeldAtExtremeSec = 0.0f;
    CurThrustMin = 0.0f;
    CurThrustMax = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__22cGateAnticipateControlRC11tControlCmd);
#ifdef SKIP_ASM
// Rocks back and forth in the gate with the stick, and keeps the last two ends (SSX 3's cGateControl::doGateRock).
void cGateAnticipateControl::update(const tControlCmd& cmd)
{
    float previous = Unknown238.X;
    float highest = RiderAnim.getCurrentAnimMarkTime(1, 0);
    float target;
    if (cmd.GateCmd.getUnknown0() > 0.0f) {
        target = highest;
    } else if (cmd.GateCmd.getUnknown0() < 0.0f) {
        target = 0.0f;
    } else {
        target = highest * 0.5f;
    }
    KneeOffset = getStartGateKneeOffset();
    cBoarder* rider = this;
    float rate = (rider->Entry->Stats[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f;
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

INCLUDE_ASM("ai/control/gatecontrol", loseFocus__22cGateAnticipateControli);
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

INCLUDE_ASM("ai/control/gatecontrol", writeToReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cGateAnticipateControlState& state = *this;
    state.StateMarker = 0xDEADBF08;
    state.StateSize = sizeof(cGateAnticipateControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", readFromReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cGateAnticipateControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__18cGateLaunchControli);
#ifdef SKIP_ASM
void cGateLaunchControl::gainFocus(int previous)
{
    Unknown238.RateSlide(1.0f, (Entry->Stats[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f * 0.2146618f);
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__18cGateLaunchControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGateLaunchControl::update(const tControlCmd& cmd)
{
    Unknown238.update();
    if (~Velocity == 0.0f) {
        if (Unknown238.X >= RiderAnim.getCurrentAnimMarkTime(2, 0)) {
            Velocity = Forward * ((Entry->Stats[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * Unknown1C8);
            setMotionState(MS_Ground);
        }
    }
    if (Unknown238.X == 1.0f) {
        if (MotionState != MS_Ground) {
            setMotionState(MS_Ground);
        }
        RiderAnim.play(kAID_G_GATE2BASE, 0, 5);
        setControlState(CS_Gate2Base);
    }
    KneeOffset = getStartGateKneeOffset();
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", _GLOBAL_$I$update__18cSitAndWaitControlRC11tControlCmd);
