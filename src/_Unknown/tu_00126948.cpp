#include "common.h"
#include "ai/ai.h"
#include "ai/boarderhandler.h"

INCLUDE_ASM("_Unknown/tu_00126948", setupLean__8cBoarderf);
#ifdef SKIP_ASM
// SSX 3's cRider::setupLean: leans towards value, less below full speed and slower in deep snow.
void cBoarder::setupLean(float value)
{
    if (Unknown130 == 0.0f) {
        value = bracket(-0.90518558f, value, 0.90518558f);
    }
    float fullSpeed = 1138.2727f;
    if (Unknown420 != 2) {
        fullSpeed = 1119.0095f;
        if (Unknown420 == 0) {
            fullSpeed = 1134.9739f;
        }
    }
    float speedScale = ~Unknown150 / fullSpeed;
    if (speedScale < 1.0f) {
        value *= speedScale;
    }
    float rate = bracket(0.1f, EA::Math::fAbs(value - Unknown214.X) * 7.0173593f, 8.0183487f);
    if (Unknown290 == 3 || Unknown290 == 4) {
        rate *= 0.59997261f;
    }
    Unknown214.RateSlide(value, rate);
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", setupRailBalance__8cBoarderf);
#ifdef SKIP_ASM
// Like SSX 3's cRider::setupRailBalance.
void cBoarder::setupRailBalance(float value)
{
    Unknown214.RateSlide(value, bracket(0.1f, EA::Math::fAbs(value - Unknown214.X) * 7.0173593f, 8.0183487f));
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", setupCrouchBrake__8cBoarderff);
#ifdef SKIP_ASM
// SSX 3's cRider::setupCrouchBrake: one of the two must be back at zero before the other moves.
void cBoarder::setupCrouchBrake(float first, float second)
{
    if (first > 0.0f && Unknown1FC.X != 0.0f) {
        Unknown1FC.RateSlide(0.0f, 5.0353317f);
    } else if (second != 0.0f && Unknown208.X > 0.0f) {
        Unknown208.RateSlide(0.0f, 5.0024881f);
    } else {
        moveCrouch(first);
        moveBrake(second);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", moveCrouch__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::moveCrouch(float value)
{
    if (value > 0.0f && Unknown1FC.X != 0.0f) {
        value = 0.0f;
    }
    float distance = EA::Math::fAbs(value - Unknown208.X);
    float rate = distance < 0.1f ? 0.1f : distance;
    Unknown208.RateSlide(value, rate * 5.0024881f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", moveBrake__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::moveBrake(float value)
{
    if (Unknown130 == 0.0f && Unknown428 != 6) {
        value = bracket(-1.0f, value, 1.0f);
    }
    float target = value;
    float lean = Unknown214.X;
    float leanTarget = Unknown214.Z;
    if (target != 0.0f && Unknown208.X > 0.0f) {
        target = 0.0f;
    }
    if ((leanTarget < 0.0f && target > 0.0f) || (leanTarget > 0.0f && target < 0.0f)) {
        target = -value;
        if ((lean > 0.0f && leanTarget < 0.0f) || (lean < 0.0f && leanTarget > 0.0f)) {
            leanTarget = EA::Math::fAbs(Unknown214.Y * Unknown1FC.X / lean);
            Unknown1FC.RateSlide(target, leanTarget);
        }
    }
    float distance = EA::Math::fAbs(target - Unknown1FC.X);
    float rate = distance < 0.1f ? 0.1f : distance;
    if (target == 0.0f) {
        rate = 1.1f - rate;
    }
    Unknown1FC.RateSlide(target, rate * 5.0353317f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", leavePrewind__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::leavePrewind()
{
    func_0012BEE0();
    switch (Unknown46C0.getCurrentAnimID(0)) {
    case 0x218:
        Unknown1F0.set(1.0f - Unknown208.X);
        // fall through
    case 0x260:
    case 0x261: {
        playJumpAnim();
        cSpinControlState& spin = *Unknown5AE0;
        spin.Unknown76C = 0.0f;
        spin.Unknown770 = 0.0f;
        spin.Unknown58 = 0;
        setControlState(0x10);
        break;
    }
    default: {
        float amount = (Unknown464->Unknown0E[12] * 0.67417812f * (1.0f / 255.0f) + 0.54491389f) * 11.5171995f;
        float turn = amount * Unknown220.X;
        float flip = amount * (2.0f / 3.0f) * Unknown22C.X;
        if (Unknown420 == 2) {
            turn *= 2.0f / 3.0f;
        }
        if (Unknown1B4 != 0) {
            flip = -flip;
        }
        cSpinControlState& spin = *Unknown5AE0;
        spin.Unknown76C = turn;
        spin.Unknown770 = flip;
        spin.Unknown58 = 0;
        playPrewindAnim();
        setControlState(0x10);
        break;
    }
    }
    Unknown220.clear();
    Unknown22C.clear();
}
#endif
