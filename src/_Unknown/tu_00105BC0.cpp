#include "common.h"
#include "ai/boarderhandler.h"
#include "camera/camera.h"
#include "sound/soundsys.h" // retail has cSoundManager's type name in this file

INCLUDE_RODATA("_Unknown/tu_00105BC0", D_00360610);

INCLUDE_ASM("_Unknown/tu_00105BC0", update__18cSitAndWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = D_00337C58->Unknown730;
    if (game->Unknown1C->CurrentAIState == 4) {
        if (Unknown38 >= 0) {
            (game->Views + Unknown38)->Unknown10->func_00175DE0("RaceStarted2", 0);
        }
        Unknown46C0.func_0015FCF8(0x1FE, 0, 5);
        func_0011F610(6);
        func_0011F608(0x12);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00105BC0", update__20cGetupFromSitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_0015FDD0(0);
    if (id == 0x1FF || id == 0x221 || Unknown46C0.func_0015FF40(0)) {
        if (id != 0x221) {
            Unknown46C0.func_0015FCF8(0x221, 0, 5);
        }
        func_0011F608(3);
        func_0011F610(2);
        cBoarder* rider = this;
        rider->Unknown150 += rider->Unknown180 * 416.66666f;
    } else {
        Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    cBoarder* rider = this;
    rider->Unknown208.clear();
    rider->Unknown1FC.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00105BC0", gainFocus__17cGate2BaseControli);
#ifdef SKIP_ASM
void cGate2BaseControl::gainFocus(int previous)
{
    if (Unknown38 >= 0) {
        (D_00337C58->Unknown730->Views + Unknown38)->Unknown10->func_00175DE0("RaceStarted", 0);
    }
}
#endif
