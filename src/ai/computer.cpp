#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "ai/computer.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "string.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "math/eamath.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"
#include "bx/bxutil.h"


// Descriptive name: whether a roll of 0 to 99, less 16, comes out below a rider's skill.
static inline bool rollSkill(int skill)
{
    return static_cast<int>(_AIrand() % 100 - 16) < skill;
}

// Descriptive name: -1, 0 or 1, for a direction's sign with a dead zone of a half around zero.
static inline int direction(float value)
{
    return value < -0.5f ? -1 : (value > 0.5f ? 1 : 0);
}

// Descriptive name: a value kept inside a range, as clampTrack in object/railmannode.cpp does for integers.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}

#endif

INCLUDE_ASM("ai/computer", __9cComputerii);
#ifdef SKIP_ASM
cComputer::cComputer(const int bucket) : cBoarderHandler(bucket)
{
    Init();
}
#endif

INCLUDE_ASM("ai/computer", Init__9cComputer);
#ifdef SKIP_ASM
void cComputer::Init()
{
    mIsSpinTrick = 0;
    Unknown880 = 0;
    mIsNaturalAir = 0;
    Driver = kDriver_Computer;
    mSpinAxis = 0.0f;
    mFlipAxis = 0.0f;
    mGrabID = 26;
    mDesiredSpeed = 0.0f;
    mWanderTime = 0;
    mBadHeadingTime = 0;
    initSkill();
    mTargetID = -1;
    mAccuracy = BaseAccuracy;
    CurrentHandler = mCruiseLogic[1];
    HandlerIndex = 1;
}
#endif

INCLUDE_ASM("ai/computer", initAlways__9cComputer);
#ifdef SKIP_ASM
void cComputer::initAlways()
{
    Init();
    cBoarder::initAlways();
}
#endif

INCLUDE_ASM("ai/computer", getSkill__9cComputer);
#ifdef SKIP_ASM
float cComputer::getSkill()
{
    if (gGameData.Roster.Difficulty == kDifficultyEasy) {
        return 0.0f;
    }
    if (mAccuracy != 1.0f) {
        return mAccuracy / 1.104f;
    }
    return 1.0f;
}
#endif

INCLUDE_ASM("ai/computer", getControlCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getControlCmd(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tComputerInput));
    updateTimeWarp(setupWarp());
    switch (ControlState) {
    case CS_FakieCruise:
        input->Air.Unknown5 = 31;
        break;
    case CS_Bump:
    case CS_Cruise:
    case CS_ChangeFakie:
    case CS_Gate2Base:
    case CS_LandHard:
    case CS_LandNormal:
    case CS_GetupFromSit:
        getCruiseCmd(input);
        break;
    case CS_Prewind:
        getPrewindCmd(input);
        break;
    case CS_NaturalAir:
        getNaturalAirCmd(input);
        break;
    case CS_Jump:
        func_001389C0(input);
        break;
    case CS_Spin:
        getSpinCmd(input);
        break;
    case CS_Wipeout:
        getWipeoutCmd(input);
        break;
    case CS_WipeoutRecover:
        input->Ground.Unknown0 = checkForReset();
        break;
    case CS_Railslide:
        getRailslideCmd(input);
        break;
    case CS_GateAnticipate:
        getGateCmd(input);
        break;
    case CS_GateLaunch:
    case CS_SitAndWait:
        input->Rail.Unknown0 = 31;
        break;
    case CS_Void:
    case CS_FinishLine:
    case CS_LessonWait:
    case CS_ResetWait:
        break;
    }
    updateSkill();
}
#endif

INCLUDE_ASM("ai/computer", getGateCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Leans one way before the start, the other for the second half of the countdown, then away from the last side.
void cComputer::getGateCmd(tComputerInput* input)
{
    float left = -cAppMan::TheAppMan->Game->AI->Unknown08;
    if (left < (mAccuracy == 1.0f ? 30.0f : mAccuracy / 3.2585914f * 30.0f)) {
        input->Rail.Unknown0 = 31;
        return;
    }
    if (left < (mAccuracy == 1.0f ? 60.0f : mAccuracy / 3.2585914f * 60.0f)) {
        input->Rail.Unknown0 = -31;
        return;
    }
    if (GateRock.X == GateRock.Z || mDesiredSpeed == 0.0f) {
        if (GateRock.X > 0.0f) {
            mDesiredSpeed = -1.0f;
        } else {
            mDesiredSpeed = 1.0f;
        }
    }
    input->Rail.Unknown0 = static_cast<int>(mDesiredSpeed * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", getPrewindCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getPrewindCmd(tComputerInput* input)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 50.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_Jump) {
            if (mask & (1 << PE_Jump)) {
                if (~static_cast<t4Vector&>(Velocity) < mDesiredSpeed - 138.88889f) {
                    input->Air.Unknown3 = 1;
                }
                input->Air.Unknown1 = 1;
            }
            break;
        }
    }
    input->Air.Unknown17 = static_cast<int>(calcTurn(IntersectPos) * 31.0f);
    input->Air.Unknown5 = static_cast<int>(mSpinAxis * 31.0f);
    input->Air.Unknown11 = static_cast<int>(mFlipAxis * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", func_001389C0__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_001389C0(tComputerInput* input)
{
}
#endif

INCLUDE_ASM("ai/computer", getCruiseCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getCruiseCmd(tComputerInput* input)
{
    input->Ground.Unknown0 = checkForReset();
    int value;
    if (checkForPunching(&value)) {
        if (value) {
            input->setAttack(3);
        } else {
            input->setAttack(1);
        }
    }
    (this->*CurrentHandler)(input);
}
#endif

INCLUDE_ASM("ai/computer", getNaturalAirCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getNaturalAirCmd(tComputerInput* input)
{
    mIsNaturalAir = 1;
    mIsSpinTrick = 0;
    Unknown880 = 0;
    if (AirPredictor.AirTimeLeft < 0.5f) {
        input->Sit.Unknown8 = static_cast<int>(-calcTurn(IntersectPos) * 31.0f);
        mGrabID = 26;
    }
}
#endif

INCLUDE_ASM("ai/computer", getWipeoutCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getWipeoutCmd(tComputerInput* input)
{
    input->Ground.Unknown1 = 0;
    input->Ground.Unknown7 = 0;
    input->Ground.Unknown0 = checkForReset();
}
#endif

INCLUDE_ASM("ai/computer", getRailslideCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getRailslideCmd(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right) && passed) {
        input->Air.Unknown1 = 1;
        setupPrewindState(left, right);
        return;
    }
    float turn = clamp(-Side.Vector.Z * 2.0f, -1.0f, 1.0f);
    float size = EA::Math::fAbs(turn);
    if (size > 0.1f) {
        input->Air.Unknown5 = static_cast<int>(turn * 31.0f);
    } else if (rollSkill(Entry->Stats[15])) {
        input->Air.Unknown3 = 1;
        if (mSpinAxis == 0.0f) {
            mSpinAxis = turn;
        }
        float away = mSpinAxis < 0.0f ? 1.0f : -1.0f;
        input->Air.Unknown5 = static_cast<int>(away * 31.0f);
    }
}
#endif

INCLUDE_ASM("ai/computer", getSpinCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Holds the spin and flip until there is only time left to land them, picks the trick, and steers when neither is on.
void cComputer::getSpinCmd(tComputerInput* input)
{
    float time = AirPredictor.AirTimeLeft;
    if (mIsSpinTrick) {
        if (mFlipAxis != 0.0f) {
            int angle = static_cast<int>(FlipAngle * (180.0f / EA::Math::kPi));
            if (angle < 0) {
                angle = -angle;
            }
            angle %= 360;
            if (angle < 5 || angle > 340) {
                if (time < 2.0f * EA::Math::kPi / __builtin_fabsf(Unknown5AE0->Unknown770)) {
                    mFlipAxis = 0.0f;
                }
            }
        }
        if (mSpinAxis != 0.0f) {
            int half = BoardKind == kBoard_Alpine ? 360 : 180;
            int angle = static_cast<int>(SpinAngle * (180.0f / EA::Math::kPi));
            if (angle < 0) {
                angle = -angle;
            }
            angle %= half;
            if (angle > half - 20 || angle < 5) {
                if (time < half * (EA::Math::kPi / 180.0f) / EA::Math::fAbs(Unknown5AE0->Unknown76C)) {
                    mSpinAxis = 0.0f;
                }
            }
        }
    }
    if (mGrabID == 26) {
        if (mIsNaturalAir) {
            float limit = 0.8f / (Entry->Stats[6] * 0.8057834f * 0.003921569f + 0.78212035f);
            if (AirPredictor.CurAirTime > limit && time > limit) {
                mGrabID = chooseRandomGrab();
                mIsNaturalAir = 0;
            }
        }
    } else if (Unknown880) {
        if (time < 0.3f) {
            mGrabID = 26;
        }
    } else {
        if (time < 0.8f / (Entry->Stats[6] * 0.8057834f * 0.003921569f + 0.78212035f)) {
            mGrabID = 26;
        }
    }
    input->Spin.Unknown12 = direction(mSpinAxis);
    input->Spin.Unknown14 = direction(mFlipAxis);
    input->Spin.Unknown0 = mGrabID;
    if (mGrabID == 26 && mSpinAxis == 0.0f && mFlipAxis == 0.0f) {
        input->Spin.Unknown20 = direction(-calcTurn(IntersectPos));
        t4Vector vector = AirPredictor.GuessLandNormal;
        input->Spin.Unknown22 = direction(-calcTilt(vector));
    }
}
#endif

INCLUDE_ASM("ai/computer", checkForRail__9cComputer);
#ifdef SKIP_ASM
int cComputer::checkForRail()
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 0.0f,
                                                     &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_Railslide) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", checkForJumpEvent__9cComputerPfPiT2T2);
#ifdef SKIP_ASM
bool cComputer::checkForJumpEvent(float* angle, int* passed, int* left, int* right)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 300.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_Jump) {
            int arg = events[i]->Arg;
            *angle = (arg >> 2) * 27.777777f;
            *left = (arg >> 1) & 1;
            *right = arg & 1;
            *passed = events[i]->ParamStart <= PathParam;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForSpeedZone__9cComputerPfPi);
#ifdef SKIP_ASM
bool cComputer::checkForSpeedZone(float* angle, int* passed)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 600.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_SpeedZone) {
            *angle = events[i]->Arg * 27.777777f;
            *passed = PathParam >= events[i]->ParamStart;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForPunching__9cComputerPi);
#ifdef SKIP_ASM
// Whether another rider is close enough beside this one, and on which side.
bool cComputer::checkForPunching(int* value)
{
    if (RiderAnim.getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Punch) {
        return false;
    }
    cGame* game = cAppMan::TheAppMan->Game;
    if (game->AI->Tick % 6) {
        return false;
    }
    for (int i = 0; i < game->AI->NumberOfRidersAllocated; i++) {
        if (i != AIIndex && Slots[i].XYDist < 200.0f) {
            float angle = minradian(Heading - Slots[i].Theta);
            float size = __builtin_fabsf(angle);
            if (size > 0.5235988f && size < 2.6179938f) {
                bool busy = false;
                if (PissedOff && PissedAIIndex == i) {
                    // Retail has the empty case 0: without it the test for values below 1 is gone.
                    switch (PissedOffType) {
                    case kAnger_Low:
                        break;
                    case kAnger_Medium:
                        busy = true;
                        break;
                    case kAnger_High:
                        busy = true;
                        break;
                    }
                }
                if (busy) {
                    *value = angle > 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForTargets__9cComputerPi);
#ifdef SKIP_ASM
// Keeps or picks the rider to go for: the nearest one, with those behind counted as further away.
bool cComputer::checkForTargets(int* value)
{
    if (mTargetID >= 0) {
        if (Slots[mTargetID].XYDist > 1050.0f || PathDistXY > 600.0f) {
            mTargetID = -1;
        }
    }
    if (mTargetID < 0 && PathDistXY < 540.0f && cAppMan::TheAppMan->Game->AI->Tick % 12 == 0) {
        float best = 1e10f;
        for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
            if (i != AIIndex) {
                float distance = Slots[i].XYDist;
                if (!(distance > 700.0f)) {
                    int hit = checkForAttack(i);
                    float ahead = fCos(minradian(Slots[i].Theta - Heading));
                    if (hit) {
                        distance *= __builtin_fabsf(ahead) + 1.0f;
                    } else {
                        distance *= 1.0f - ahead;
                    }
                    if (distance <= best) {
                        *value = hit;
                        best = distance;
                        mTargetID = i;
                    }
                }
            }
        }
    }
    return mTargetID >= 0;
}
#endif

INCLUDE_ASM("ai/computer", checkForAttack__9cComputeri);
#ifdef SKIP_ASM
bool cComputer::checkForAttack(int index)
{
    if (gGameData.Roster.Mode == kGameModePracticeKnockdown) {
        return true;
    }
    bool ret = false;
    if (PissedOff && PissedAIIndex == index) {
        switch (PissedOffType) {
        case kAnger_Low:
            break;
        case kAnger_Medium:
            if (Unknown128 == 0) {
                ret = true;
            }
            break;
        case kAnger_High:
            ret = true;
            break;
        }
    }
    return ret;
}
#endif

INCLUDE_ASM("ai/computer", isFarBehind__9cComputer);
#ifdef SKIP_ASM
int cComputer::isFarBehind()
{
    int index = Unknown100;
    if (index >= 0) {
        tOpponentInfo* slot = &Slots[index];
        if (slot->XYDist * fCos(slot->Theta - PathHeading + EA::Math::kPi) < LoCheckOffset) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", isFarAhead__9cComputer);
#ifdef SKIP_ASM
int cComputer::isFarAhead()
{
    int index = Unknown100;
    if (index >= 0) {
        tOpponentInfo* slot = &Slots[index];
        if (slot->XYDist * fCos(slot->Theta - PathHeading + EA::Math::kPi) > HiCheckOffset) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", checkForReset__9cComputer);
#ifdef SKIP_ASM
// Whether the rider has been stuck, or going the wrong way, for long enough to be put back on the course.
bool cComputer::checkForReset()
{
    float angle = minradian(PathHeading - Heading);
    if (mTargetID < 0 && EA::Math::fAbs(angle) > 1.0471976f) {
        mBadHeadingTime++;
    } else {
        mBadHeadingTime = 0;
    }
    bool wrong = mBadHeadingTime > 60;
    if (MotionState == MS_Wipeout) {
        wrong = false;
        mWanderTime++;
    } else if (MotionState == MS_Railslide && mBadHeadingTime > 0) {
        return true;
    } else if (gGameData.Roster.Mode == kGameModePracticeKnockdown) {
        if (PathDistXY < 1500.0f) {
            mWanderTime = 0;
        } else {
            mWanderTime++;
        }
    } else if (MotionState == MS_Air || MotionState == MS_WipeoutRecover || PathDistXY < 1000.0f) {
        wrong = false;
        mWanderTime = 0;
        if (MotionState == MS_Air && AirPredictor.CurAirTime > 30.0f) {
            return true;
        }
    } else {
        mWanderTime++;
    }
    bool stuck = false;
    if (wrong) {
        stuck = true;
    } else {
        float time = mWanderTime;
        if ((mAccuracy == 1.0f ? time : time * (mAccuracy / 31.410845f)) > 222.0f) {
            stuck = true;
        }
    }
    switch (ControlState) {
    case CS_Wipeout:
    case CS_WipeoutRecover:
        stuck = (stuck || isFarBehind()) && !isFarAhead();
        break;
    default:
        stuck = stuck && mTargetID < 0;
        break;
    }
    return stuck;
}
#endif

INCLUDE_ASM("ai/computer", setupPrewindState__9cComputerii);
#ifdef SKIP_ASM
// Picks what the rider does in the next jump: a trick for the better riders, and which ways it spins.
void cComputer::setupPrewindState(int left, int right)
{
    int spin = 0;
    mGrabID = 26;
    if (left || right) {
        spin = rollSkill(Entry->Stats[15]);
    }
    mIsSpinTrick = spin;
    Unknown880 = (_AIrand() % 100) * (mAccuracy == 1.0f ? 0.0f : 1.0f - mAccuracy / 14.454015f) > 20.0f;
    mIsNaturalAir = 0;
    if (rollSkill(Entry->Stats[15])) {
        mGrabID = chooseRandomGrab();
    } else {
        mGrabID = 26;
    }
    if (mIsSpinTrick) {
        mSpinAxis = left ? 1.0f : 0.0f;
        mFlipAxis = right ? 1.0f : 0.0f;
        if (_AIrand() & 1) {
            mSpinAxis = -mSpinAxis;
        }
        if (_AIrand() & 1) {
            mFlipAxis = -mFlipAxis;
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", setupCrouch__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::setupCrouch(tComputerInput* input)
{
    float scale;
    if (mAccuracy == 1.0f) {
        scale = 1.0f;
    } else {
        scale = mAccuracy / 2.211699f;
    }
    if (~static_cast<t4Vector&>(Velocity) < 833.3333f) {
        scale = 1.0f;
    }
    input->Air.Unknown11 = static_cast<int>(scale * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", setupRecklessCrouch__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::setupRecklessCrouch(tComputerInput* input)
{
    float scale;
    if (mAccuracy == 1.0f) {
        scale = 1.0f;
    } else {
        scale = mAccuracy / 2.211699f;
    }
    if (~static_cast<t4Vector&>(Velocity) < 833.3333f) {
        scale = 1.0f;
    }
    input->Air.Unknown11 = static_cast<int>(scale * 31.0f);
    input->Air.Unknown3 = 1;
}
#endif

INCLUDE_ASM("ai/computer", setupWarp__9cComputer);
#ifdef SKIP_ASM
// How fast the rider should go for how far ahead the rider he follows is.
float cComputer::setupWarp()
{
    int index = Unknown100;
    if (index < 0) {
        return 1.0f;
    }
    tOpponentInfo* slot = &Slots[index];
    float ahead = -slot->XYDist * fCos(slot->Theta - PathHeading);
    float speed;
    if (ahead < LoCheckOffset) {
        speed = ((ahead - LoCheckOffset) / LoCheckOffset + 1.0f) * 1.1359849f;
    } else if (ahead > HiCheckOffset) {
        speed = 1.0f / (ahead - HiCheckOffset);
        speed *= 2.0487268f;
    } else {
        speed = 1.0f;
    }
    return clamp(speed, 0.70005476f, 1.5022597f);
}
#endif

INCLUDE_ASM("ai/computer", updateSkill__9cComputer);
#ifdef SKIP_ASM
void cComputer::updateSkill()
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game->AI->Tick % 60 == 0) {
        int index = Unknown100;
        if (index < 0) {
            mAccuracy = BaseAccuracy;
        } else if (game->getRider(index)->RaceRanking < RaceRanking) {
            mAccuracy = BaseAccuracy;
        } else {
            mAccuracy = Unknown874;
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", initSkill__9cComputer);
#ifdef SKIP_ASM
// The rider's two skill factors for the mode, the round and the difficulty.
void cComputer::initSkill()
{
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Mode == kGameModeCircuitRace) {
        int heat = roster->HeatAndCourse & 0xFFFF;
        unsigned int event = static_cast<unsigned int>(roster->HeatAndCourse) >> 16;
        if (heat == kHeat_QuarterFinal) {
            Unknown874 = 0.40481392f;
            BaseAccuracy = 0.75485283f;
        } else if (heat == kHeat_SemiFinal) {
            Unknown874 = 0.7084023f;
            BaseAccuracy = 0.9092155f;
        } else {
            Unknown874 = 0.95130837f;
            BaseAccuracy = 1.0f;
        }
        float scale = 1.0f;
        // Retail has all eight cases, with the same value: its jump table has eight equal entries, and with the labels
        // stacked on one body the compiler makes no table.
        switch (event) {
        case 0:
            scale = 1.0f;
            break;
        case 1:
            scale = 1.0f;
            break;
        case 2:
            scale = 1.0f;
            break;
        case 3:
            scale = 1.0f;
            break;
        case 4:
            scale = 1.0f;
            break;
        case 5:
            scale = 1.0f;
            break;
        case 6:
            scale = 1.0f;
            break;
        case 7:
            scale = 1.0f;
            break;
        }
        Unknown874 *= scale;
        BaseAccuracy *= scale;
    } else if (roster->Mode == kGameModePracticeRace) {
        if (roster->Difficulty == kDifficultyEasy) {
            Unknown874 = 0.27413622f;
            BaseAccuracy = 0.6069216f;
        } else if (roster->Difficulty == kDifficultyMedium) {
            Unknown874 = 0.65664715f;
            BaseAccuracy = 0.87232536f;
        } else {
            Unknown874 = 0.94908917f;
            BaseAccuracy = 1.0f;
        }
    } else {
        Unknown874 = 0.50875026f;
        BaseAccuracy = 1.0f;
    }
    if (Unknown874 > 1.0f) {
        Unknown874 = 1.0f;
    }
    if (BaseAccuracy > 1.0f) {
        BaseAccuracy = 1.0f;
    }
}
#endif

INCLUDE_ASM("ai/computer", writeToReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cComputer::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::writeToReplayFrame(data);
    cComputerState* state = this;
    state->StateSize = sizeof(cComputerState);
    state->StateMarker = 0xDEADBEFD;
    data->write(reinterpret_cast<const char*>(state), sizeof(cComputerState));
}
#endif

INCLUDE_ASM("ai/computer", readFromReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cComputer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(static_cast<cComputerState*>(this)), sizeof(cComputerState));
    setCruiseLogic(HandlerIndex);
}
#endif

INCLUDE_ASM("ai/computer", _GLOBAL_$I$__9cComputerii);

INCLUDE_ASM("ai/computer", setCruiseLogic__9cComputeri);

INCLUDE_RODATA("ai/computer", D_0036A910);

INCLUDE_RODATA("ai/computer", D_0036A9C0);

INCLUDE_ASM("ai/computer", __tf9cComputer);

INCLUDE_ASM("ai/computer", _$_9cComputer);

INCLUDE_ASM("ai/computer", func_0013A758);

INCLUDE_ASM("ai/computer", func_0013A760);

INCLUDE_ASM("ai/computer", func_0013A768);

INCLUDE_ASM("ai/computer", func_0013A770);

INCLUDE_ASM("ai/computer", func_0013A778);

INCLUDE_ASM("ai/computer", func_0013A780);

INCLUDE_ASM("ai/computer", func_0013A788);

INCLUDE_RODATA("ai/computer", D_0036AA88);

INCLUDE_ASM("ai/computer", __tf14cComputerState);
