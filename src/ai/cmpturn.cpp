#include "common.h"
#ifdef SKIP_ASM
#include "ai/computer.h"
#include "ai/ai.h"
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
    t4Vector side = Unknown4AA0.getXAxis();
    t4Vector up = Unknown4AA0.getYAxis();
    t4Vector planar = direction - (direction * side) * side;
    float slope = !planar * up;
    if (Unknown86C != 1.0f) {
        slope *= Unknown86C / 7.8941293f;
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
    t4Vector side = Unknown4AA0.getXAxis();
    t4Vector forward = Unknown4AA0.getYAxis();
    t4Vector up = Unknown4AA0.getZAxis();
    t4Vector dir = !(static_cast<const t4Vector&>(target) - static_cast<t4Vector&>(Unknown140));
    dir = !(dir - (dir * up) * up);
    float angle = -EA::Math::fATan2(dir * side, dir * forward);
    float turn = EA::Math::fAbs(angle) * 6.2897024f;
    if (Unknown86C != 1.0f) {
        turn *= Unknown86C / 1.0241041f;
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
    input->Air.Unknown5 = static_cast<int>(calcTurn(Unknown360) * 31.0f);

    int inZone;
    if (checkForSpeedZone(&Unknown868, &inZone)) {
        float speed = ~static_cast<t4Vector&>(Unknown150);
        if (Unknown868 + SpeedTolerance < speed) {
            if (inZone) {
                input->Air.Unknown17 = 31;
            }
        } else if (speed < scaleSetting(Unknown86C, Unknown868 - SpeedTolerance)) {
            if (inZone) {
                setupRecklessCrouch(input);
            } else {
                setupCrouch(input);
            }
        }
    } else {
        float level = cBoarderState::Unknown1C;
        if (Unknown86C != 1.0f ? level * (Unknown86C / 1.4103198f) >= 1.0f : level >= 1.0f) {
            input->Air.Unknown3 = 1;
        }
        setupCrouch(input);
    }

    int passed;
    int left;
    int right;
    int attack;
    if (checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        Unknown890 = -1;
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
    if (!checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        setCruiseLogic(1);
        followPathCruise(input);
        return;
    }

    float turn = calcTurn(Unknown360);
    input->Air.Unknown5 = static_cast<int>(turn * 31.0f);
    float speed = ~static_cast<t4Vector&>(Unknown150);
    if (passed && Unknown348 < 153.10213f && EA::Math::fAbs(turn) < 0.53616524f) {
        setupPrewindState(left, right);
        input->Air.Unknown1 = 1;
    } else if (speed < Unknown868 - SpeedTolerance) {
        setupRecklessCrouch(input);
    } else if (Unknown868 + SpeedTolerance < speed) {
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
    cBoarder* target = cAppMan::TheAppMan->Unknown730->getRider(Unknown890);
    float angle = minradian(Slots[Unknown890].Unknown04 - Unknown370);
    float speed = ~static_cast<t4Vector&>(Unknown150);
    float targetSpeed = ~static_cast<t4Vector&>(target->Unknown150);
    float turn;
    if (EA::Math::fAbs(angle) > 3.1415927f / 2.0f) {
        turn = calcTurn(Unknown360);
        if (Slots[Unknown890].Unknown00 > 200.0f && targetSpeed + 0.0f < speed) {
            input->Air.Unknown17 = 31;
        }
    } else {
        t4Vector dir = !static_cast<t4Vector&>(target->Unknown150);
        t4Vector aim = static_cast<t4Vector&>(target->Unknown140) + 300.0f * dir;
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
    if (checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        Unknown890 = -1;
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
    cBoarder* target = cAppMan::TheAppMan->Unknown730->getRider(Unknown890);
    float angle = minradian(Slots[Unknown890].Unknown04 - Unknown370);
    float targetSpeed = ~static_cast<t4Vector&>(target->Unknown150);
    float speed = ~static_cast<t4Vector&>(Unknown150);
    float turn;
    if (EA::Math::fAbs(angle) > 3.1415927f / 2.0f) {
        turn = calcTurn(Unknown360);
        if (speed < targetSpeed) {
            setupRecklessCrouch(input);
        } else {
            setupCrouch(input);
        }
    } else {
        float miss = EA::Math::fATan2(150.0f, Slots[Unknown890].Unknown00);
        if (miss < EA::Math::fAbs(angle) || speed <= targetSpeed) {
            turn = calcTurn(Unknown360);
            setupCrouch(input);
        } else {
            miss = angle > 0.0f ? angle - miss : miss - angle;
            float sine;
            float cosine;
            fSinCos(miss, &sine, &cosine);
            float dx = Unknown360.Vector.X - Unknown140.Vector.X;
            float dy = Unknown360.Vector.Y - Unknown140.Vector.Y;
            t4vect aim;
            aim.Vector.X = Unknown140.Vector.X + dx * cosine - dy * sine;
            aim.Vector.Y = Unknown140.Vector.Y + dx * sine + dy * cosine;
            aim.Vector.Z = Unknown360.Vector.Z;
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
    if (checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        Unknown890 = -1;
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
cComputer::Handler D_0031D318[4] = {
    &cComputer::jumpSetupCruise,
    &cComputer::followPathCruise,
    &cComputer::avoidTargetCruise,
    &cComputer::attackTargetCruise,
};
