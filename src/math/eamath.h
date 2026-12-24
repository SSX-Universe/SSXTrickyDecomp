#ifndef MATH_EAMATH_H
#define MATH_EAMATH_H

// EA's shared float math helpers, as in the SSX 3 decomp's eamath.h. They are inline: retail's callers contain
// the truncation (cvt.w.s / cvt.s.w) in place.

namespace EA {
namespace Math {

static const float kPi = 3.1415927f;
float fASin(float x); // a real function (0x00250FD0)
float fATan(float x); // a real function (0x002510F8)
// The arc cosine, as pi/2 less the arc sine (SSX 3's inline).
inline float fACos(float x) { return kPi / 2.0f - fASin(x); }

inline float fAbs(float x)
{
    float r;
    asm("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

// The bare instruction: retail's callers have no test for a NaN and no call to sqrtf (SSX 3's name and body).
inline float fSqrt(float x)
{
    float r;
    asm("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

// Truncates towards zero without leaving the FPU.
inline float fTrunc(float x)
{
    float r;
    asm("cvt.w.s %0, %1\n\tcvt.s.w %0, %0" : "=f"(r) : "f"(x));
    return r;
}

inline float fFloor(float x)
{
    float f = fTrunc(x);
    if (x < f) {
        f -= 1.0f;
    }
    return f;
}

inline float fCeil(float x)
{
    float f = fTrunc(x);
    if (f < x) {
        f += 1.0f;
    }
    return f;
}

// REVISIT (user-approved exception, 2026-12-23; doc/styleguide.md): the asm hard-codes $f4, which is close to a
// register pin. Retail has this pair of instructions at 173 sites in 73 functions, and our compiler never picks $f4
// for a cast; that the original was inline asm too is a reasoned guess. Use it only where retail has `cvt.w.s $f4`
// with the mfc1 right after it, and a plain cast everywhere else. See "REVISIT: $f4 float-to-int helper" in
// doc/problematic_functions.md.
// Descriptive name: truncates towards zero to an int.
inline int floatToInt(float x)
{
    int r;
    asm volatile("cvt.w.s $f4, %1\n\tmfc1 %0, $f4" : "=r"(r) : "f"(x) : "$f4");
    return r;
}

// The next random number of VU0's R register after seeding it with seed; the result is in [1, 2) (SSX 3's name and body).
inline float fVURandom(float seed)
{
    float result;
    asm volatile("qmtc2.ni %1, $vf3\n"
                 "vrinit R, $vf3x\n"
                 "vrnext.x $vf3, R\n"
                 "qmfc2.ni %0, $vf3"
                 : "=r"(result)
                 : "r"(seed));
    return result;
}

// The angle of (x, y) (SSX 3's inline).
inline float fATan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) {
            return y;
        }
        if (y >= 0.0f) {
            return kPi / 2.0f;
        }
        return -(kPi / 2.0f);
    }

    float angle = fATan(y / x);
    if (x < 0.0f) {
        if (y > 0.0f) {
            angle += kPi;
        } else {
            angle -= kPi;
        }
    }
    return angle;
}

} // namespace Math
} // namespace EA

// Wraps an angle in radians into [-pi, pi) (SSX 3's name and body).
inline float minradian(float angle)
{
    return angle - EA::Math::fFloor(angle * 0.15915494f + 0.5f) * (2.0f * EA::Math::kPi);
}

// Clamps x to [lo, hi] (a global helper in the PSP build). SSX 3's name; its body takes the upper clamp with the g++
// minimum operator, while Tricky's callers compare and branch. A conditional expression, as in the int overload: with
// two returns cHUDOverlay::updateOverlay doesn't match.
inline float bracket(float lo, float x, float hi) { return x < lo ? lo : hi < x ? hi : x; }

// The int overload (SSX 3's name and body): a conditional expression with the g++ minimum.
inline int bracket(int lo, int x, int hi) { return lo <= x ? (x <? hi) : lo; }

// Moves cur towards target by at most rate (SSX 3's, from the PSP build, which has these two overloads).
inline float rateslide(float cur, float target, float rate)
{
    if (cur > target + rate) {
        return cur - rate;
    }
    if (cur < target - rate) {
        return cur + rate;
    }
    return target;
}

inline int rateslide(int cur, int target, int rate)
{
    if (cur > target + rate) {
        return cur - rate;
    }
    if (cur < target - rate) {
        return cur + rate;
    }
    return target;
}

// Degrees to radians (SSX 3's name, from its PSP build). SSX 3's factor is 3.141593 / 180, one bit more: the
// constants for 80, 40 and 140 degrees only come out with this one, and not with degrees * kPi / 180 either.
inline float deg2rad(float degrees) { return degrees * (EA::Math::kPi / 180.0f); }

#endif /* MATH_EAMATH_H */
