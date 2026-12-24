#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "main/lessonman.h"
#include "camera/bxcamera.h"
#include "main/memcard.h"
#include "main/game.h"
#endif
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
            RiderAnim.play(0x2EE, 0, 5);
            cFinishLineControlState::Unknown08 = 2;
            Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        }
        break;
    case 2:
        Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        if (isLate || RiderAnim.isCurrentAnimEndFlag(0)) {
            cGameData& data = gGameData;
            tRaceRoster& roster = data.Roster;
            if (roster.Mode == 5 || roster.Mode == 3) {
                if (getShowoffMedal(RiderMetrix.Totals.TotalPoints, roster.Course) == 3) {
                    scheduleBadReaction(1);
                } else {
                    scheduleGoodReaction(1, 0.0f);
                }
            } else if (roster.Mode == 7) {
                if (RaceRanking == 0 && static_cast<float>(FinishTime) < static_cast<float>(roster.TimeToBeat)) {
                    scheduleGoodReaction(1, 0.0f);
                } else {
                    scheduleBadReaction(1);
                }
            } else if (roster.Mode == 6) {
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
            RiderAnim.play(0x2EF, 0, 5);
            RiderAnim.FrameRateFactor = 0.5f;
            playGoodReaction();
            playBadReaction();
            RiderAnim.FrameRateFactor = 1.0f;
            setMotionState(4);
            cFinishLineControlState::Unknown08 = 3;
        }
        break;
    case 3:
        if (RiderAnim.getCurrentAnimCategory(1) == 8) {
            cFinishLineControlState::Unknown08 = 4;
        }
        break;
    case 4:
        break;
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00106668", D_00361378);

