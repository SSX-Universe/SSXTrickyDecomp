#include "common.h"
#include "ai/boarderhandler.h"
#include "main/lessonman.h"
#include "ui/overlayman_callees.h"

INCLUDE_RODATA("_Unknown/tu_00106668", D_00361350);

INCLUDE_ASM("_Unknown/tu_00106668", update__18cFinishLineControlRC11tControlCmd);
#ifdef SKIP_ASM
void cFinishLineControl::update(const tControlCmd& cmd)
{
    Unknown0C++;
    bool isLate = Unknown0C > 300;
    switch (cFinishLineControlState::Unknown08) {
    case 0:
        setupCrouchBrake(0.0f, 1.0f);
        if (isLate || EA::Math::fAbs(Unknown1FC.X) == 1.0f || ~Unknown150 < 277.77777f) {
            setupLean(0.0f);
            cFinishLineControlState::Unknown08 = 1;
        }
        break;
    case 1:
        moveCrouch(0.0f);
        setupLean(0.0f);
        moveBrake(0.0f);
        Unknown150 *= 0.93f;
        if (isLate || (Unknown1FC.X == 0.0f && Unknown214.X == 0.0f)) {
            Unknown46C0.play(0x2EE, 0, 5);
            cFinishLineControlState::Unknown08 = 2;
            Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        }
        break;
    case 2:
        Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        if (isLate || Unknown46C0.isCurrentAnimEndFlag(0)) {
            tAIUnknownTable& data = D_0032B390;
            tAIUnknownRoster& roster = data.Roster;
            if (roster.Unknown320 == 5 || roster.Unknown320 == 3) {
                if (func_0016BAA8(Unknown5820.Unknown74.Unknown7C, roster.Unknown31C) == 3) {
                    scheduleBadReaction(1);
                } else {
                    scheduleGoodReaction(1, 0.0f);
                }
            } else if (roster.Unknown320 == 7) {
                if (Unknown110 == 0 && static_cast<float>(Unknown418) < static_cast<float>(roster.Unknown32C)) {
                    scheduleGoodReaction(1, 0.0f);
                } else {
                    scheduleBadReaction(1);
                }
            } else if (roster.Unknown320 == 6) {
                if (cAppMan::TheAppMan->Unknown730->LessonMan->Unknown64) {
                    scheduleGoodReaction(1, 0.0f);
                } else {
                    scheduleBadReaction(1);
                }
            } else {
                if (Unknown110 < (data.Roster.Count + 1) / 2) {
                    scheduleGoodReaction(1, 0.0f);
                } else {
                    scheduleBadReaction(1);
                }
            }
            Unknown46C0.play(0x2EF, 0, 5);
            Unknown46C0.Unknown018 = 0.5f;
            playGoodReaction();
            playBadReaction();
            Unknown46C0.Unknown018 = 1.0f;
            setMotionState(4);
            cFinishLineControlState::Unknown08 = 3;
        }
        break;
    case 3:
        if (Unknown46C0.getCurrentAnimCategory(1) == 8) {
            cFinishLineControlState::Unknown08 = 4;
        }
        break;
    case 4:
        break;
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00106668", D_00361378);

