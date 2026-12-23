#include "common.h"

#ifdef SKIP_ASM
#include "math/eamath.h"
#include "math/matrix3.h"
#include "object/railmannode.h"

float func_00250D60(float x);

const t3Matrix t3Matrix::Identity(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
const t4Matrix t4Matrix::Identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                  0.0f, 1.0f);

// The coefficients of the arc sine's polynomial, for fASin and fATan (SSX 3 has the same values). They are in small data:
// retail reads them relative to $gp, which the game's -G0 only does for a variable placed there.
float D_003BB900[4] __attribute__((section(".sdata"))) = { 0.167702273f, 0.0676585063f, 0.0520050302f, 0.0549847297f };
#endif

INCLUDE_ASM("_Unknown/tu_00250428", func_00250428__C5tPose);
#ifdef SKIP_ASM
// The rotation as a matrix, moved to the position.
t4Matrix tPose::func_00250428() const return m
{
    float x2 = Q.V.Vector.X + Q.V.Vector.X;
    float y2 = Q.V.Vector.Y + Q.V.Vector.Y;
    float z2 = Q.V.Vector.Z + Q.V.Vector.Z;
    float xx = Q.V.Vector.X * x2;
    float xy = Q.V.Vector.X * y2;
    float xz = Q.V.Vector.X * z2;
    float yy = Q.V.Vector.Y * y2;
    float yz = Q.V.Vector.Y * z2;
    float zz = Q.V.Vector.Z * z2;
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

INCLUDE_ASM("_Unknown/tu_00250428", __5tPoseRC8t4Matrix);
#ifdef SKIP_ASM
// The rotation as a quaternion: from the trace when positive, otherwise from the largest diagonal term (SSX 3's
// matrixToQuat, which stands in a function of its own there).
tPose::tPose(const t4Matrix& m)
{
    P = t4Vector(m.Rows[3].Vector.X, m.Rows[3].Vector.Y, m.Rows[3].Vector.Z, m.Rows[3].Vector.W);
    float tr = m.Rows[0].Array.M[0] + m.Rows[1].Array.M[1] + m.Rows[2].Array.M[2];
    if (0.0f < tr) {
        float scale = EA::Math::fSqrt(tr + 1.0f);
        Q.W = scale * 0.5f;
        scale = 0.5f / scale;
        Q.V.Vector.X = (m.Rows[1].Array.M[2] - m.Rows[2].Array.M[1]) * scale;
        Q.V.Vector.Y = (m.Rows[2].Array.M[0] - m.Rows[0].Array.M[2]) * scale;
        Q.V.Vector.Z = (m.Rows[0].Array.M[1] - m.Rows[1].Array.M[0]) * scale;
    } else {
        float quat[4];
        int i = 0;
        if (m.Rows[0].Array.M[0] < m.Rows[1].Array.M[1]) {
            i = 1;
        }
        if (m.Rows[i].Array.M[i] < m.Rows[2].Array.M[2]) {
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
        Q.V.Vector.X = quat[0];
        Q.V.Vector.Y = quat[1];
        Q.V.Vector.Z = quat[2];
        Q.W = quat[3];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00250428", rotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// Turns it by the shortest rotation that takes the direction from to the direction to.
void tquat::rotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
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

INCLUDE_ASM("_Unknown/tu_00250428", prerotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// The same turn applied on the left.
void tquat::prerotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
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

INCLUDE_ASM("_Unknown/tu_00250428", func_00250A48__FRC5tquatT0f);
#ifdef SKIP_ASM
// Spherical interpolation from one quaternion (t = 0) to another (t = 1) along the shorter arc; nearly parallel ones
// fall back to a linear blend. SSX 3's tquat::slerp.
tquat func_00250A48(const tquat& from, const tquat& to, float t)
{
    float dot = from.V.Vector.X * to.V.Vector.X + from.V.Vector.Y * to.V.Vector.Y + from.V.Vector.Z * to.V.Vector.Z
        + from.W * to.W;
    tquat target;
    if (dot < 0.0f) {
        target.V.Vector.X = -to.V.Vector.X;
        target.V.Vector.Y = -to.V.Vector.Y;
        target.V.Vector.Z = -to.V.Vector.Z;
        target.W = -to.W;
        dot = -dot;
    } else {
        target.V.Vector.X = to.V.Vector.X;
        target.V.Vector.Y = to.V.Vector.Y;
        target.V.Vector.Z = to.V.Vector.Z;
        target.W = to.W;
    }
    float scaleFrom;
    float scaleTo;
    if (1.0f - dot > 0.001f) {
        float angle = EA::Math::kPi / 2.0f - EA::Math::fASin(dot);
        float sine = func_00250D60(angle);
        scaleFrom = func_00250D60((1.0f - t) * angle) / sine;
        scaleTo = func_00250D60(t * angle) / sine;
    } else {
        scaleFrom = 1.0f - t;
        scaleTo = t;
    }
    tquat result;
    result.V.Vector.X = scaleFrom * from.V.Vector.X + scaleTo * target.V.Vector.X;
    result.V.Vector.Y = scaleFrom * from.V.Vector.Y + scaleTo * target.V.Vector.Y;
    result.V.Vector.Z = scaleFrom * from.V.Vector.Z + scaleTo * target.V.Vector.Z;
    result.W = scaleFrom * from.W + scaleTo * target.W;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00250428", func_00250C10__FfPfT1);
#ifdef SKIP_ASM
// The sine and cosine of an angle (SSX 3's EA::Math::fSinCos, which takes references): the quarter-turn reduction of
// func_00250D60, then the sine polynomial once. The cosine is sqrt(1 - sine^2), and the quadrant picks which is which
// and their signs.
void func_00250C10(float angle, float* sine, float* cosine)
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
    float x2 = angle * angle;
    float s = x2 * (1.0f / 362880.0f);
    s = (s + -1.0f / 5040.0f) * x2;
    s = (s + 1.0f / 120.0f) * x2;
    s = (s + -1.0f / 6.0f) * x2;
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

INCLUDE_ASM("_Unknown/tu_00250428", func_00250D60__Ff);
#ifdef SKIP_ASM
// The sine (SSX 3's EA::Math::fSin). Reduces to the nearest quarter turn, then uses a Taylor polynomial: the cosine's
// for odd quadrants, the sine's for even ones.
float func_00250D60(float x)
{
    float turns = x * (2.0f / EA::Math::kPi);
    if (x < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    // Truncates in the FPU, keeping both the integer and its float (inline asm in SSX 3 too: the three instructions
    // stand together and reuse the register).
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    x -= turns * (EA::Math::kPi / 2.0f);
    float x2 = x * x;
    float result;
    if (quadrant & 1) {
        result = x2 * (1.0f / 40320.0f);
        result = (result + -1.0f / 720.0f) * x2;
        result = (result + 1.0f / 24.0f) * x2;
        result = (result + -0.5f) * x2;
        result += 1.0f;
    } else {
        result = x2 * (1.0f / 362880.0f);
        result = (result + -1.0f / 5040.0f) * x2;
        result = (result + 1.0f / 120.0f) * x2;
        result = (result + -1.0f / 6.0f) * x2;
        result = result * x + x;
    }
    if (quadrant & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00250428", func_00250E98__Ff);
#ifdef SKIP_ASM
// The cosine (SSX 3's EA::Math::fCos): func_00250D60's reduction, one quadrant on.
float func_00250E98(float x)
{
    float turns = x * (2.0f / EA::Math::kPi);
    if (x < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    x -= turns * (EA::Math::kPi / 2.0f);
    float x2 = x * x;
    float result;
    if (quadrant & 1) {
        result = x2 * (1.0f / 362880.0f);
        result = (result + -1.0f / 5040.0f) * x2;
        result = (result + 1.0f / 120.0f) * x2;
        result = (result + -1.0f / 6.0f) * x2;
        result = result * x + x;
    } else {
        result = x2 * (1.0f / 40320.0f);
        result = (result + -1.0f / 720.0f) * x2;
        result = (result + 1.0f / 24.0f) * x2;
        result = (result + -0.5f) * x2;
        result += 1.0f;
    }
    if ((quadrant + 1) & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00250428", fASin__Q22EA4Mathf);
#ifdef SKIP_ASM
// SSX 3's name and body: beyond 1/sqrt(2) in magnitude it works from sqrt(1 - x*x) and measures from a quarter turn.
float EA::Math::fASin(float x)
{
    if (x < -0.70710677f) {
        float c0 = D_003BB900[0];
        float c1 = D_003BB900[1];
        float c2 = D_003BB900[2];
        float c3 = D_003BB900[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 0.70710677f) {
        float c0 = D_003BB900[0];
        float c1 = D_003BB900[1];
        float c2 = D_003BB900[2];
        float c3 = D_003BB900[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = D_003BB900[0];
    float c1 = D_003BB900[1];
    float c2 = D_003BB900[2];
    float c3 = D_003BB900[3];
    float t = x * x;
    return t * (c0 + t * (c1 + t * (c2 + t * c3))) * x + x;
}
#endif

INCLUDE_ASM("_Unknown/tu_00250428", fATan__Q22EA4Mathf);
#ifdef SKIP_ASM
// SSX 3's name and body: the arc sine of x / sqrt(1 + x*x). Beyond 1 in magnitude it works from the complement,
// 1 / sqrt(1 + x*x), and measures from a quarter turn.
float EA::Math::fATan(float x)
{
    if (x < -1.0f) {
        float c0 = D_003BB900[0];
        float c1 = D_003BB900[1];
        float c2 = D_003BB900[2];
        float c3 = D_003BB900[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 1.0f) {
        float c0 = D_003BB900[0];
        float c1 = D_003BB900[1];
        float c2 = D_003BB900[2];
        float c3 = D_003BB900[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = D_003BB900[0];
    float c1 = D_003BB900[1];
    float c2 = D_003BB900[2];
    float c3 = D_003BB900[3];
    float x2 = x * x;
    float t = x2 / (x2 + 1.0f);
    float root = fSqrt(t);
    float result = root * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    if (x < 0.0f) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00250428", _GLOBAL_$I$_8t3Matrix$Identity);

INCLUDE_ASM("_Unknown/tu_00250428", func_002512C0__FRC5tquatT0);
#ifdef SKIP_ASM
// The product a * b, the same code as func_00102E80.
tquat func_002512C0(const tquat& a, const tquat& b)
{
    tquat result(a.W * b.W - a.V.Vector.X * b.V.Vector.X - a.V.Vector.Y * b.V.Vector.Y - a.V.Vector.Z * b.V.Vector.Z,
                 a.W * b.V.Vector.X + a.V.Vector.X * b.W + a.V.Vector.Y * b.V.Vector.Z - a.V.Vector.Z * b.V.Vector.Y,
                 a.W * b.V.Vector.Y + a.V.Vector.Y * b.W + a.V.Vector.Z * b.V.Vector.X - a.V.Vector.X * b.V.Vector.Z,
                 a.W * b.V.Vector.Z + a.V.Vector.Z * b.W + a.V.Vector.X * b.V.Vector.Y - a.V.Vector.Y * b.V.Vector.X);
    return result;
}
#endif
