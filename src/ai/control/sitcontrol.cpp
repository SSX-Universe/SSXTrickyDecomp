#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "camera/bxcamera.h"
#include "sound/soundsys.h" // retail has cSoundManager's type name in this file

INCLUDE_RODATA("ai/control/sitcontrol", D_00360610);

INCLUDE_ASM("ai/control/sitcontrol", update__18cSitAndWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game->AI->CurrentAIState == 4) {
        if (ViewIndex >= 0) {
            (game->Views + ViewIndex)->Camera->startScript("RaceStarted2", 0);
        }
        RiderAnim.play(0x1FE, 0, 5);
        setMotionState(6);
        setControlState(CS_GetupFromSit);
    }
}
#endif

INCLUDE_ASM("ai/control/sitcontrol", update__20cGetupFromSitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(0);
    if (id == 0x1FF || id == 0x221 || RiderAnim.isCurrentAnimEndFlag(0)) {
        if (id != 0x221) {
            RiderAnim.play(0x221, 0, 5);
        }
        setControlState(CS_Cruise);
        setMotionState(2);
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

INCLUDE_ASM("ai/control/sitcontrol", gainFocus__17cGate2BaseControli);
#ifdef SKIP_ASM
void cGate2BaseControl::gainFocus(int previous)
{
    if (ViewIndex >= 0) {
        (cAppMan::TheAppMan->Game->Views + ViewIndex)->Camera->startScript("RaceStarted", 0);
    }
}
#endif
