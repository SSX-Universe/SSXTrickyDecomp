#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ai/boarderhandler.h"
#include "main/game.h"
#include "ai/computer.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"

void fSinCos(float angle, float* sine, float* cosine);

static const float SpeedTolerance = 138.88889f; // 5 km/h in cm/s (descriptive name)
#endif

INCLUDE_ASM("ai/cmpturn", calcTilt__9cComputerRC6t4vect);
#ifdef SKIP_ASM
// How steeply a direction runs along the rider's slope: removes the direction's component along the side axis,
// normalises the rest and scales its part along the second axis by the rider's setting.
float cComputer::calcTilt(const t4vect& target)
{
    const t4Vector& direction = static_cast<const t4Vector&>(target);
    t4Vector side = RiderMatrix.getXAxis();
    t4Vector up = RiderMatrix.getYAxis();
    t4Vector planar = direction - (direction * side) * side;
    float slope = !planar * up;
    if (mAccuracy != 1.0f) {
        slope *= mAccuracy / 7.8941293f;
    }
    return slope;
}
#endif

INCLUDE_ASM("ai/cmpturn", calcTurn__9cComputerRC6t4vect);
#ifdef SKIP_ASM
// The stick value that turns towards the target: the target's angle from the rider's direction, in the plane across
// the up axis, scaled, with a dead zone and a limit.
float cComputer::calcTurn(const t4vect& target)
{
    t4Vector side = RiderMatrix.getXAxis();
    t4Vector forward = RiderMatrix.getYAxis();
    t4Vector up = RiderMatrix.getZAxis();
    t4Vector dir = !(static_cast<const t4Vector&>(target) - static_cast<t4Vector&>(Position));
    dir = !(dir - (dir * up) * up);
    float angle = -EA::Math::fATan2(dir * side, dir * forward);
    float turn = EA::Math::fAbs(angle) * 6.2897024f;
    if (mAccuracy != 1.0f) {
        turn *= mAccuracy / 1.0241041f;
    }
    if (turn < 0.2f) {
        turn = 0.0f;
    } else {
        if (turn > 0.9705659f) {
            turn = 0.9705659f;
        }
        if (angle < 0.0f) {
            turn = -turn;
        }
    }
    return turn;
}
#endif

#ifdef SKIP_ASM
// Descriptive name: a value scaled by the rider's setting at 0x86C, unless that is 1. Inlined in retail; written in place,
// followPathCruise is 97.4%.
static inline float scaleSetting(float setting, float value)
{
    if (setting != 1.0f) {
        return setting / 1.4103198f * value;
    }
    return value;
}
#endif

INCLUDE_ASM("ai/cmpturn", followPathCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Follows the path: steers along it, keeps to a speed zone's speed and boosts when it can. A jump event ahead
// switches to the jump setup; a rider near by switches to attacking or avoiding him.
void cComputer::followPathCruise(tComputerInput* input)
{
    input->Air.Unknown5 = static_cast<int>(calcTurn(IntersectPos) * 31.0f);

    int inZone;
    if (checkForSpeedZone(&mDesiredSpeed, &inZone)) {
        float speed = ~static_cast<t4Vector&>(Velocity);
        if (mDesiredSpeed + SpeedTolerance < speed) {
            if (inZone) {
                input->Air.Unknown17 = 31;
            }
        } else if (speed < scaleSetting(mAccuracy, mDesiredSpeed - SpeedTolerance)) {
            if (inZone) {
                setupRecklessCrouch(input);
            } else {
                setupCrouch(input);
            }
        }
    } else {
        float level = cBoarderState::BoostPowerBar;
        if (mAccuracy != 1.0f ? level * (mAccuracy / 1.4103198f) >= 1.0f : level >= 1.0f) {
            input->Air.Unknown3 = 1;
        }
        setupCrouch(input);
    }

    int passed;
    int left;
    int right;
    int attack;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
        mTargetID = -1;
        setCruiseLogic(0);
    } else if (checkForTargets(&attack)) {
        if (attack) {
            setCruiseLogic(3);
        } else {
            setCruiseLogic(2);
        }
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", jumpSetupCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Heads for the jump: with no jump event ahead it goes back to following the path. When the jump is close and
// straight ahead it prewinds; otherwise it crouches or brakes to reach the jump's speed.
void cComputer::jumpSetupCruise(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (!checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
        setCruiseLogic(1);
        followPathCruise(input);
        return;
    }

    float turn = calcTurn(IntersectPos);
    input->Air.Unknown5 = static_cast<int>(turn * 31.0f);
    float speed = ~static_cast<t4Vector&>(Velocity);
    if (passed && PathDistXY < 153.10213f && EA::Math::fAbs(turn) < 0.53616524f) {
        setupPrewindState(left, right);
        input->Air.Unknown1 = 1;
    } else if (speed < mDesiredSpeed - SpeedTolerance) {
        setupRecklessCrouch(input);
    } else if (mDesiredSpeed + SpeedTolerance < speed) {
        input->Air.Unknown17 = 31;
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", attackTargetCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Chases the target rider. More than 90 degrees off, it follows the path and brakes when the target is over 200 away
// and slower; otherwise it steers at a point 300 ahead of the target along its velocity.
void cComputer::attackTargetCruise(tComputerInput* input)
{
    cBoarder* target = cAppMan::TheAppMan->Game->getRider(mTargetID);
    float angle = minradian(Slots[mTargetID].Theta - PathHeading);
    float speed = ~static_cast<t4Vector&>(Velocity);
    float targetSpeed = ~static_cast<t4Vector&>(target->Velocity);
    float turn;
    if (EA::Math::fAbs(angle) > 3.1415927f / 2.0f) {
        turn = calcTurn(IntersectPos);
        if (Slots[mTargetID].XYDist > 200.0f && targetSpeed + 0.0f < speed) {
            input->Air.Unknown17 = 31;
        }
    } else {
        t4Vector dir = !static_cast<t4Vector&>(target->Velocity);
        t4Vector aim = static_cast<t4Vector&>(target->Position) + 300.0f * dir;
        if (EA::Math::fAbs(angle) < 0.87266463f) {
            if (EA::Math::fAbs(angle) < 0.2617994f) {
                setupRecklessCrouch(input);
            } else {
                setupCrouch(input);
            }
        } else if (speed < targetSpeed - 0.0f) {
            setupCrouch(input);
        } else if (targetSpeed + 0.0f < speed) {
            input->Air.Unknown17 = 31;
        }
        turn = calcTurn(aim);
    }
    input->Air.Unknown5 = static_cast<int>(turn * 31.0f);

    int passed;
    int left;
    int right;
    int attack = 1;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
        mTargetID = -1;
        setCruiseLogic(0);
    } else if (!checkForTargets(&attack)) {
        setCruiseLogic(1);
    } else if (!attack) {
        setCruiseLogic(2);
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", avoidTargetCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Keeps out of the target rider's way. More than 90 degrees off, or when the target isn't in the way or is faster, it
// follows the path; otherwise it steers past him, at the path's point turned by the angle that misses him by 150.
void cComputer::avoidTargetCruise(tComputerInput* input)
{
    cBoarder* target = cAppMan::TheAppMan->Game->getRider(mTargetID);
    float angle = minradian(Slots[mTargetID].Theta - PathHeading);
    float targetSpeed = ~static_cast<t4Vector&>(target->Velocity);
    float speed = ~static_cast<t4Vector&>(Velocity);
    float turn;
    if (EA::Math::fAbs(angle) > 3.1415927f / 2.0f) {
        turn = calcTurn(IntersectPos);
        if (speed < targetSpeed) {
            setupRecklessCrouch(input);
        } else {
            setupCrouch(input);
        }
    } else {
        float miss = EA::Math::fATan2(150.0f, Slots[mTargetID].XYDist);
        if (miss < EA::Math::fAbs(angle) || speed <= targetSpeed) {
            turn = calcTurn(IntersectPos);
            setupCrouch(input);
        } else {
            miss = angle > 0.0f ? angle - miss : miss - angle;
            float sine;
            float cosine;
            fSinCos(miss, &sine, &cosine);
            float dx = IntersectPos.Vector.X - Position.Vector.X;
            float dy = IntersectPos.Vector.Y - Position.Vector.Y;
            t4vect aim;
            aim.Vector.X = Position.Vector.X + dx * cosine - dy * sine;
            aim.Vector.Y = Position.Vector.Y + dx * sine + dy * cosine;
            aim.Vector.Z = IntersectPos.Vector.Z;
            aim.Vector.W = 1.0f;
            turn = calcTurn(aim);
            setupRecklessCrouch(input);
        }
    }
    input->Air.Unknown5 = static_cast<int>(turn * 31.0f);

    int passed;
    int left;
    int right;
    int attack = 0;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
        mTargetID = -1;
        setCruiseLogic(0);
    } else if (!checkForTargets(&attack)) {
        setCruiseLogic(1);
    } else if (attack) {
        setCruiseLogic(3);
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", _GLOBAL_$I$calcTilt__9cComputerRC6t4vect);

INCLUDE_ASM("ai/cmpturn", func_001381E0);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "ai/computer.h"

// The handlers a computer rider switches between.
cComputer::Handler cComputer::mCruiseLogic[4] = {
    &cComputer::jumpSetupCruise,
    &cComputer::followPathCruise,
    &cComputer::avoidTargetCruise,
    &cComputer::attackTargetCruise,
};
