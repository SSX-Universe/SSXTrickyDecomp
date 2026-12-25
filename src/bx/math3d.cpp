#include "common.h"

#ifdef SKIP_ASM
#include "math/eamath.h"
#include "math/matrix.h"
#include "math/matrix3.h"
#include "math/quat.h"

const t3Matrix t3Matrix::Identity(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
const t4Matrix t4Matrix::Identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                  0.0f, 1.0f);

// Descriptive name: the coefficients of the arc sine's polynomial, for fASin and fATan. In small data, for the match.
float kASinCoeff[4] __attribute__((section(".sdata"))) =
    { 0.167702273f, 0.0676585063f, 0.0520050302f, 0.0549847297f };
#endif

INCLUDE_ASM("bx/math3d", toMatrix__C5tPose);
#ifdef SKIP_ASM
// The rotation as a matrix, moved to the position.
t4Matrix tPose::toMatrix() const return m
{
    // x2, y2 and z2 are twice the component; xx is x * x2, and so on.
    float x2 = Q.X + Q.X;
    float y2 = Q.Y + Q.Y;
    float z2 = Q.Z + Q.Z;
    float xx = Q.X * x2;
    float xy = Q.X * y2;
    float xz = Q.X * z2;
    float yy = Q.Y * y2;
    float yz = Q.Y * z2;
    float zz = Q.Z * z2;
    float wx = Q.W * x2;
    float wy = Q.W * y2;
    float wz = Q.W * z2;
    m.Rows[0].Vector.X = 1.0f - yy - zz;
    m.Rows[1].Vector.X = xy - wz;
    m.Rows[2].Vector.X = xz + wy;
    m.Rows[3].Vector.X = P.Vector.X;
    m.Rows[0].Vector.Y = xy + wz;
    m.Rows[1].Vector.Y = 1.0f - xx - zz;
    m.Rows[2].Vector.Y = yz - wx;
    m.Rows[3].Vector.Y = P.Vector.Y;
    m.Rows[0].Vector.Z = xz - wy;
    m.Rows[1].Vector.Z = yz + wx;
    m.Rows[2].Vector.Z = 1.0f - xx - yy;
    m.Rows[3].Vector.Z = P.Vector.Z;
    m.Rows[0].Vector.W = 0.0f;
    m.Rows[1].Vector.W = 0.0f;
    m.Rows[2].Vector.W = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
}
#endif

INCLUDE_ASM("bx/math3d", __5tPoseRC8t4Matrix);
#ifdef SKIP_ASM
// The rotation as a quaternion: from the trace when positive, otherwise from the largest diagonal term.
tPose::tPose(const t4Matrix& m)
{
    P = t4Vector(m.Rows[3].Vector.X, m.Rows[3].Vector.Y, m.Rows[3].Vector.Z, m.Rows[3].Vector.W);
    float trace = m.Rows[0].Vector.X + m.Rows[1].Vector.Y + m.Rows[2].Vector.Z;
    if (0.0f < trace) {
        float scale = EA::Math::fSqrt(trace + 1.0f);
        Q.W = scale * 0.5f;
        scale = 0.5f / scale;
        Q.X = (m.Rows[1].Vector.Z - m.Rows[2].Vector.Y) * scale;
        Q.Y = (m.Rows[2].Vector.X - m.Rows[0].Vector.Z) * scale;
        Q.Z = (m.Rows[0].Vector.Y - m.Rows[1].Vector.X) * scale;
    } else {
        // i is the axis with the largest term, j and k are the two after it.
        float quat[4];
        int i = 0;
        if (m.Rows[0].Vector.X < m.Rows[1].Vector.Y) {
            i = 1;
        }
        if (m.Rows[i].Array.M[i] < m.Rows[2].Vector.Z) {
            i = 2;
        }
        int j = (i + 1) % 3;
        int k = (j + 1) % 3;
        float scale = EA::Math::fSqrt(m.Rows[i].Array.M[i] - m.Rows[j].Array.M[j] - m.Rows[k].Array.M[k] + 1.0f);
        quat[i] = scale * 0.5f;
        if (scale != 0.0f) {
            scale = 0.5f / scale;
        }
        quat[3] = (m.Rows[j].Array.M[k] - m.Rows[k].Array.M[j]) * scale;
        quat[j] = (m.Rows[i].Array.M[j] + m.Rows[j].Array.M[i]) * scale;
        quat[k] = (m.Rows[i].Array.M[k] + m.Rows[k].Array.M[i]) * scale;
        Q.X = quat[0];
        Q.Y = quat[1];
        Q.Z = quat[2];
        Q.W = quat[3];
    }
}
#endif

INCLUDE_ASM("bx/math3d", rotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// Turns it by the shortest rotation that takes the direction from to the direction to.
void tquat::rotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
        // Rounding may have made it longer than 1, which has no arc sine.
        if (limit < len) {
            len = limit;
        }
        float angle;
        if (from * to < 0.0f) {
            angle = EA::Math::kPi - EA::Math::fASin(len);
        } else {
            angle = EA::Math::fASin(len);
        }
        rotate(axis, angle);
    }
}
#endif

INCLUDE_ASM("bx/math3d", prerotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// The same turn applied on the left.
void tquat::prerotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
        // Rounding may have made it longer than 1, which has no arc sine.
        if (limit < len) {
            len = limit;
        }
        float angle;
        if (from * to < 0.0f) {
            angle = EA::Math::kPi - EA::Math::fASin(len);
        } else {
            angle = EA::Math::fASin(len);
        }
        prerotate(axis, angle);
    }
}
#endif

INCLUDE_ASM("bx/math3d", slerp__FRC5tquatT0f);
#ifdef SKIP_ASM
// Spherical interpolation from one quaternion (amount = 0) to another (amount = 1) along the shorter arc; nearly parallel ones
// fall back to a linear blend.
tquat slerp(const tquat& from, const tquat& to, float amount)
{
    float dot = from.X * to.X + from.Y * to.Y + from.Z * to.Z
        + from.W * to.W;
    tquat target;
    if (dot < 0.0f) {
        target.X = -to.X;
        target.Y = -to.Y;
        target.Z = -to.Z;
        target.W = -to.W;
        dot = -dot;
    } else {
        target.X = to.X;
        target.Y = to.Y;
        target.Z = to.Z;
        target.W = to.W;
    }
    float scaleFrom;
    float scaleTo;
    if (1.0f - dot > 0.001f) {
        float angle = EA::Math::kPi / 2.0f - EA::Math::fASin(dot);
        float sine = fSin(angle);
        scaleFrom = fSin((1.0f - amount) * angle) / sine;
        scaleTo = fSin(amount * angle) / sine;
    } else {
        scaleFrom = 1.0f - amount;
        scaleTo = amount;
    }
    tquat result;
    result.X = scaleFrom * from.X + scaleTo * target.X;
    result.Y = scaleFrom * from.Y + scaleTo * target.Y;
    result.Z = scaleFrom * from.Z + scaleTo * target.Z;
    result.W = scaleFrom * from.W + scaleTo * target.W;
    return result;
}
#endif

INCLUDE_ASM("bx/math3d", fSinCos__FfPfT1);
#ifdef SKIP_ASM
// The quarter-turn reduction of fSin, then the sine polynomial once. The cosine is sqrt(1 - sine^2), and the quadrant
// picks which is which and their signs.
void fSinCos(float angle, float* sine, float* cosine)
{
    float turns = angle * (2.0f / EA::Math::kPi);
    if (angle < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    angle -= turns * (EA::Math::kPi / 2.0f);
    float angleSq = angle * angle;
    float s = angleSq * (1.0f / 362880.0f);
    s = (s + -1.0f / 5040.0f) * angleSq;
    s = (s + 1.0f / 120.0f) * angleSq;
    s = (s + -1.0f / 6.0f) * angleSq;
    s = (s + 1.0f) * angle;
    float c = EA::Math::fSqrt(1.0f - s * s);
    switch (quadrant & 3) {
    case 0:
        *sine = s;
        *cosine = c;
        break;
    case 1:
        *sine = c;
        *cosine = -s;
        break;
    case 2:
        *sine = -s;
        *cosine = -c;
        break;
    case 3:
        *sine = -c;
        *cosine = s;
        break;
    }
}
#endif

INCLUDE_ASM("bx/math3d", fSin__Ff);
#ifdef SKIP_ASM
// Reduces to the nearest quarter turn, then uses a Taylor polynomial: the cosine's
// for odd quadrants, the sine's for even ones.
float fSin(float angle)
{
    float turns = angle * (2.0f / EA::Math::kPi);
    if (angle < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    // Truncates in the FPU, keeping both the integer and its float.
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    angle -= turns * (EA::Math::kPi / 2.0f);
    float angleSq = angle * angle;
    float result;
    if (quadrant & 1) {
        result = angleSq * (1.0f / 40320.0f);
        result = (result + -1.0f / 720.0f) * angleSq;
        result = (result + 1.0f / 24.0f) * angleSq;
        result = (result + -0.5f) * angleSq;
        result += 1.0f;
    } else {
        result = angleSq * (1.0f / 362880.0f);
        result = (result + -1.0f / 5040.0f) * angleSq;
        result = (result + 1.0f / 120.0f) * angleSq;
        result = (result + -1.0f / 6.0f) * angleSq;
        result = result * angle + angle;
    }
    if (quadrant & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("bx/math3d", fCos__Ff);
#ifdef SKIP_ASM
// fSin's reduction, one quadrant on.
float fCos(float angle)
{
    float turns = angle * (2.0f / EA::Math::kPi);
    if (angle < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    angle -= turns * (EA::Math::kPi / 2.0f);
    float angleSq = angle * angle;
    float result;
    if (quadrant & 1) {
        result = angleSq * (1.0f / 362880.0f);
        result = (result + -1.0f / 5040.0f) * angleSq;
        result = (result + 1.0f / 120.0f) * angleSq;
        result = (result + -1.0f / 6.0f) * angleSq;
        result = result * angle + angle;
    } else {
        result = angleSq * (1.0f / 40320.0f);
        result = (result + -1.0f / 720.0f) * angleSq;
        result = (result + 1.0f / 24.0f) * angleSq;
        result = (result + -0.5f) * angleSq;
        result += 1.0f;
    }
    if ((quadrant + 1) & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("bx/math3d", fASin__Q22EA4Mathf);
#ifdef SKIP_ASM
// Beyond 1/sqrt(2) in magnitude it works from sqrt(1 - x*x) and measures from a quarter turn.
float EA::Math::fASin(float x)
{
    if (x < -0.70710677f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 0.70710677f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = kASinCoeff[0];
    float c1 = kASinCoeff[1];
    float c2 = kASinCoeff[2];
    float c3 = kASinCoeff[3];
    float t = x * x;
    return t * (c0 + t * (c1 + t * (c2 + t * c3))) * x + x;
}
#endif

INCLUDE_ASM("bx/math3d", fATan__Q22EA4Mathf);
#ifdef SKIP_ASM
// The arc sine of x / sqrt(1 + x*x). Beyond 1 in magnitude it works from the complement,
// 1 / sqrt(1 + x*x), and measures from a quarter turn.
float EA::Math::fATan(float x)
{
    if (x < -1.0f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 1.0f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = kASinCoeff[0];
    float c1 = kASinCoeff[1];
    float c2 = kASinCoeff[2];
    float c3 = kASinCoeff[3];
    float xSq = x * x;
    float t = xSq / (xSq + 1.0f);
    float root = fSqrt(t);
    float result = root * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    if (x < 0.0f) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("bx/math3d", _GLOBAL_$I$_8t3Matrix$Identity);

// The copy of multiplyQuats (math/quat.h).
INCLUDE_ASM("bx/math3d", func_002512C0__FRC5tquatT0);
