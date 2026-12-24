#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "camera/bxcamera.h"
#include "sound/soundsys.h" // retail has cSoundManager's type name in this file

INCLUDE_RODATA("_Unknown/tu_00105BC0", D_00360610);

INCLUDE_ASM("_Unknown/tu_00105BC0", update__18cSitAndWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (game->Unknown1C->CurrentAIState == 4) {
        if (Unknown38 >= 0) {
            (game->Views + Unknown38)->Unknown10->startScript("RaceStarted2", 0);
        }
        Unknown46C0.play(0x1FE, 0, 5);
        setMotionState(6);
        setControlState(CS_GetupFromSit);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00105BC0", update__20cGetupFromSitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.getCurrentAnimID(0);
    if (id == 0x1FF || id == 0x221 || Unknown46C0.isCurrentAnimEndFlag(0)) {
        if (id != 0x221) {
            Unknown46C0.play(0x221, 0, 5);
        }
        setControlState(CS_Cruise);
        setMotionState(2);
        cBoarder* rider = this;
        rider->Velocity += rider->Unknown180 * 416.66666f;
    } else {
        Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    cBoarder* rider = this;
    rider->Unknown208.clear();
    rider->Brake.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00105BC0", gainFocus__17cGate2BaseControli);
#ifdef SKIP_ASM
void cGate2BaseControl::gainFocus(int previous)
{
    if (Unknown38 >= 0) {
        (cAppMan::TheAppMan->Unknown730->Views + Unknown38)->Unknown10->startScript("RaceStarted", 0);
    }
}
#endif
