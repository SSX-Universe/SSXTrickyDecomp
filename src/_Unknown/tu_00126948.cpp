#include "common.h"
#include "ai/ai.h"
#include "ai/boarderhandler.h"

#ifdef SKIP_ASM
// x kept between lo and hi (a global helper in the PSP build; SSX 3's name).
static inline float bracket(float lo, float x, float hi) { return x < lo ? lo : (hi < x ? hi : x); }
#endif

INCLUDE_ASM("_Unknown/tu_00126948", func_00126948__8cBoarderf);
#ifdef SKIP_ASM
// SSX 3's cRider::setupLean: leans towards value, less below full speed and slower in deep snow.
void cBoarder::func_00126948(float value)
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
    float rate = bracket(0.1f, EA::Math::fAbs(value - Unknown214.Vector.X) * 7.0173593f, 8.0183487f);
    if (Unknown290 == 3 || Unknown290 == 4) {
        rate *= 0.59997261f;
    }
    Unknown214.RateSlide(value, rate);
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", func_00126AC8__8cBoarderf);
#ifdef SKIP_ASM
// Like SSX 3's cRider::setupRailBalance.
void cBoarder::func_00126AC8(float value)
{
    Unknown214.RateSlide(value, bracket(0.1f, EA::Math::fAbs(value - Unknown214.Vector.X) * 7.0173593f, 8.0183487f));
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", func_00126B38__8cBoarderff);
#ifdef SKIP_ASM
// SSX 3's cRider::setupCrouchBrake: one of the two must be back at zero before the other moves.
void cBoarder::func_00126B38(float first, float second)
{
    if (first > 0.0f && Unknown1FC.Vector.X != 0.0f) {
        Unknown1FC.RateSlide(0.0f, 5.0353317f);
    } else if (second != 0.0f && Unknown208.Vector.X > 0.0f) {
        Unknown208.RateSlide(0.0f, 5.0024881f);
    } else {
        func_00126C00(first);
        func_00126C78(second);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", func_00126C00__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_00126C00(float value)
{
    if (value > 0.0f && Unknown1FC.Vector.X != 0.0f) {
        value = 0.0f;
    }
    float distance = EA::Math::fAbs(value - Unknown208.Vector.X);
    float rate = distance < 0.1f ? 0.1f : distance;
    Unknown208.RateSlide(value, rate * 5.0024881f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", func_00126C78__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_00126C78(float value)
{
    if (Unknown130 == 0.0f && Unknown428 != 6) {
        value = bracket(-1.0f, value, 1.0f);
    }
    float target = value;
    float lean = Unknown214.Vector.X;
    float leanTarget = Unknown214.Vector.Z;
    if (target != 0.0f && Unknown208.Vector.X > 0.0f) {
        target = 0.0f;
    }
    if ((leanTarget < 0.0f && target > 0.0f) || (leanTarget > 0.0f && target < 0.0f)) {
        target = -value;
        if ((lean > 0.0f && leanTarget < 0.0f) || (lean < 0.0f && leanTarget > 0.0f)) {
            leanTarget = EA::Math::fAbs(Unknown214.Vector.Y * Unknown1FC.Vector.X / lean);
            Unknown1FC.RateSlide(target, leanTarget);
        }
    }
    float distance = EA::Math::fAbs(target - Unknown1FC.Vector.X);
    float rate = distance < 0.1f ? 0.1f : distance;
    if (target == 0.0f) {
        rate = 1.1f - rate;
    }
    Unknown1FC.RateSlide(target, rate * 5.0353317f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00126948", func_00126E30__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00126E30()
{
    func_0012BEE0();
    switch (Unknown46C0.func_0015FDD0(0)) {
    case 0x218:
        Unknown1F0.set(1.0f - Unknown208.Vector.X);
        // fall through
    case 0x260:
    case 0x261: {
        func_00127298();
        cSpinControlState& spin = *Unknown5AE0;
        spin.Unknown2C = 0.0f;
        spin.Unknown30 = 0.0f;
        spin.Unknown58 = 0;
        func_0011F608(0x10);
        break;
    }
    default: {
        float amount = (Unknown464->Unknown1A * 0.67417812f * (1.0f / 255.0f) + 0.54491389f) * 11.5171995f;
        float turn = amount * Unknown220.Vector.X;
        float flip = amount * (2.0f / 3.0f) * Unknown22C.Vector.X;
        if (Unknown420 == 2) {
            turn *= 2.0f / 3.0f;
        }
        if (Unknown1B4 != 0) {
            flip = -flip;
        }
        cSpinControlState& spin = *Unknown5AE0;
        spin.Unknown2C = turn;
        spin.Unknown30 = flip;
        spin.Unknown58 = 0;
        func_00126FC0();
        func_0011F608(0x10);
        break;
    }
    }
    Unknown220.clear();
    Unknown22C.clear();
}
#endif
