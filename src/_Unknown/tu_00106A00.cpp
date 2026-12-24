#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "camera/bxcamera.h"
#include "replay/replay.h"
#include "ui/overlayman.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

extern int D_00337770;
extern cBxCamera D_003368B0;

INCLUDE_ASM("_Unknown/tu_00106A00", writeToReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cFinishLineControlState& state = *this;
    state.StateMarker = 0xDEADBF0A;
    state.StateSize = sizeof(cFinishLineControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", readFromReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cFinishLineControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", update__12cVoidControlRC11tControlCmd);
#ifdef SKIP_ASM
void cVoidControl::update(const tControlCmd& cmd)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", loseFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown448 = 1.0f;
    rider->FadeAlpha = 0.0f;
    if (rider->ViewIndex >= 0) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(0xC, rider->ViewIndex);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", gainFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::gainFocus(int previous)
{
    cResetWaitControlState::Unknown08 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", update__17cResetWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// Fades the picture out and in again around the reset.
void cResetWaitControl::update(const tControlCmd& cmd)
{
    cResetWaitControlState::Unknown08 += 1.0f / 60.0f;
    float level = (0.5f - cResetWaitControlState::Unknown08) * 2.0f;
    Unknown448 = bracket(0.0f, level, 1.0f);
    if (cResetWaitControlState::Unknown08 > 0.2f) {
        if (ViewIndex >= 0) {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(0xC, ViewIndex);
        }
        float alpha = 1.0f - (0.5f - cResetWaitControlState::Unknown08) / 0.3f;
        FadeAlpha = bracket(0.0f, alpha, 1.0f);
    }
    if (cResetWaitControlState::Unknown08 > 0.8f) {
        cReplay* replay = cAppMan::TheAppMan->Game->Replay;
        if (replay && replay->isPlayback() && D_00337770 == AIIndex) {
            if (D_003368B0.func_00175E50() || D_003368B0.Unknown03C) {
                D_003368B0.stopScript(1);
            }
            if (cAppMan::TheAppMan->Game->Views[0].Camera->func_00175E50() ||
                cAppMan::TheAppMan->Game->Views[0].Camera->Unknown03C) {
                cAppMan::TheAppMan->Game->Views[0].Camera->stopScript(1);
            }
        }
        func_00118C08(Unknown10);
        putAtPath(Unknown0C, 0);
    }
    if (cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->AutoReplay) {
        FadeAlpha = 0.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", writeToReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cResetWaitControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cResetWaitControlState& state = *this;
    state.StateMarker = 0xDEADBF0B;
    state.StateSize = sizeof(cResetWaitControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", readFromReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cResetWaitControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cResetWaitControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00106A00", _GLOBAL_$I$writeToReplayFrame__18cFinishLineControlP14cBxReplayFrame);
