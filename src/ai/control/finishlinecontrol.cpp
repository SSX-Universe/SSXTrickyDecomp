#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "main/lessonman.h"
#include "bx/appman.h"
#include "camera/bxcamera.h"
#include "main/memcard.h"
#include "main/game.h"
#include "replay/replay.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include "camera/camcontrol.h"
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isFinishWaitOver__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::isFinishWaitOver()
{
    return cFinishLineControlState::Unknown08 > 1 && Unknown0C > 0xF0;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isReactionDone__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::isReactionDone()
{
    return cFinishLineControlState::Unknown08 == 4;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__18cFinishLineControli);
#ifdef SKIP_ASM
void cFinishLineControl::gainFocus(int previous)
{
    if (~Velocity > 277.77777f) {
        cFinishLineControlState::Unknown08 = 0;
    } else {
        cFinishLineControlState::Unknown08 = 1;
    }
    Unknown0C = 0;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__18cFinishLineControlRC11tControlCmd);
#ifdef SKIP_ASM
void cFinishLineControl::update(const tControlCmd& cmd)
{
    Unknown0C++;
    bool isLate = Unknown0C > 300;
    switch (cFinishLineControlState::Unknown08) {
    case 0:
        setupCrouchBrake(0.0f, 1.0f);
        if (isLate || EA::Math::fAbs(Brake.X) == 1.0f || ~Velocity < 277.77777f) {
            setupLean(0.0f);
            cFinishLineControlState::Unknown08 = 1;
        }
        break;
    case 1:
        moveCrouch(0.0f);
        setupLean(0.0f);
        moveBrake(0.0f);
        Velocity *= 0.93f;
        if (isLate || (Brake.X == 0.0f && Lean.X == 0.0f)) {
            RiderAnim.play(kAID_R_CRUISE2FINISH, 0, PLAY_FROM_START);
            cFinishLineControlState::Unknown08 = 2;
            Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        }
        break;
    case 2:
        Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        if (isLate || RiderAnim.isCurrentAnimEndFlag(kSEQR_Body)) {
            cGameData& data = gGameData;
            tRaceRoster& roster = data.Roster;
            if (roster.Mode == kGameModeCircuitShowoff || roster.Mode == kGameModePracticeShowoff) {
                if (getShowoffMedal(RiderMetrix.Totals.TotalPoints, roster.Course) == kMedalNone) {
                    scheduleBadReaction(1);
                } else {
                    scheduleGoodReaction(1, 0.0f);
                }
            } else if (roster.Mode == kGameModePracticeTimedRace) {
                if (RaceRanking == 0 && static_cast<float>(FinishTime) < static_cast<float>(roster.TimeToBeat)) {
                    scheduleGoodReaction(1, 0.0f);
                } else {
                    scheduleBadReaction(1);
                }
            } else if (roster.Mode == kGameModeLesson) {
                if (cAppMan::TheAppMan->Game->LessonMan->Unknown64) {
                    scheduleGoodReaction(1, 0.0f);
                } else {
                    scheduleBadReaction(1);
                }
            } else {
                if (RaceRanking < (data.Roster.Count + 1) / 2) {
                    scheduleGoodReaction(1, 0.0f);
                } else {
                    scheduleBadReaction(1);
                }
            }
            RiderAnim.play(kAID_FL_FINISHCYCLE, 0, PLAY_FROM_START);
            RiderAnim.FrameRateFactor = 0.5f;
            playGoodReaction();
            playBadReaction();
            RiderAnim.FrameRateFactor = 1.0f;
            setMotionState(MS_Static);
            cFinishLineControlState::Unknown08 = 3;
        }
        break;
    case 3:
        if (RiderAnim.getCurrentAnimCategory(kSEQR_Graft) == kANCAT_None) {
            cFinishLineControlState::Unknown08 = 4;
        }
        break;
    case 4:
        break;
    }
}
#endif

#ifdef SKIP_ASM
// Here and not on top: retail has this header's strings (0x361378) behind the jump table of update.
#include "ui/resultsoverlay.h"
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", writeToReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cFinishLineControlState& state = *this;
    state.StateMarker = 0xDEADBF0A;
    state.StateSize = sizeof(cFinishLineControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", readFromReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cFinishLineControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__12cVoidControlRC11tControlCmd);
#ifdef SKIP_ASM
void cVoidControl::update(const tControlCmd& cmd)
{
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", loseFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown448 = 1.0f;
    rider->FadeAlpha = 0.0f;
    if (rider->ViewIndex >= 0) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayBlackFade, rider->ViewIndex);
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::gainFocus(int previous)
{
    cResetWaitControlState::Unknown08 = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__17cResetWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// Fades the picture out and in again around the reset.
void cResetWaitControl::update(const tControlCmd& cmd)
{
    cResetWaitControlState::Unknown08 += 1.0f / 60.0f;
    float level = (0.5f - cResetWaitControlState::Unknown08) * 2.0f;
    Unknown448 = bracket(0.0f, level, 1.0f);
    if (cResetWaitControlState::Unknown08 > 0.2f) {
        if (ViewIndex >= 0) {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayBlackFade, ViewIndex);
        }
        float alpha = 1.0f - (0.5f - cResetWaitControlState::Unknown08) / 0.3f;
        FadeAlpha = bracket(0.0f, alpha, 1.0f);
    }
    if (cResetWaitControlState::Unknown08 > 0.8f) {
        cReplay* replay = cAppMan::TheAppMan->Game->Replay;
        if (replay && replay->isPlayback() && gReplayCameraRider == AIIndex) {
            if (gReplayCamera.isScriptPlaying() || gReplayCamera.Unknown03C) {
                gReplayCamera.stopScript(1);
            }
            if (cAppMan::TheAppMan->Game->Views[0].Camera->isScriptPlaying() ||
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

INCLUDE_ASM("ai/control/finishlinecontrol", writeToReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cResetWaitControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cResetWaitControlState& state = *this;
    state.StateMarker = 0xDEADBF0B;
    state.StateSize = sizeof(cResetWaitControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", readFromReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cResetWaitControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cResetWaitControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", _GLOBAL_$I$isFinishWaitOver__18cFinishLineControl);
