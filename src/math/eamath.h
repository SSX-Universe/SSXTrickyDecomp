#ifndef MATH_EAMATH_H
#define MATH_EAMATH_H

// EA's shared float math helpers, as in the SSX 3 decomp's eamath.h. They are inline: retail's callers contain
// the truncation (cvt.w.s / cvt.s.w) in place.
namespace EA {
namespace Math {

static const float kPi = 3.1415927f;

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

inline float fCeil(float x)
{
    float f = fTrunc(x);
    if (f < x) {
        f += 1.0f;
    }
    return f;
}

} // namespace Math
} // namespace EA

#endif /* MATH_EAMATH_H */
