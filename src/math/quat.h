// Descriptive file name (the real one isn't known).
#ifndef MATH_QUAT_H
#define MATH_QUAT_H

#include "math/vector.h"

float func_00250D60(float angle); // the sine
void func_00250C10(float angle, float* sine, float* cosine);
t3Vector func_00102F80(const t3Vector& v, float scale);

// A quaternion, real part first (PSP name). Its product, setter and prerotateto are real functions in retail.
struct tquat {
    tquat() {}
    tquat(float w, float x, float y, float z)
    {
        W = w;
        V.Vector.X = x;
        V.Vector.Y = y;
        V.Vector.Z = z;
    }
    tquat& func_0010C120(float w, float x, float y, float z); // sets the four, out of line
    tquat& operator=(const tquat& q)
    {
        V.Vector.X = q.V.Vector.X;
        V.Vector.Y = q.V.Vector.Y;
        V.Vector.Z = q.V.Vector.Z;
        W = q.W;
        return *this;
    }
    inline void normalize(); // PSP name
    void prerotateto(const t4Vector& from, const t4Vector& to); // turns it by the turn from one vector to the other (PSP name)
    inline void prerotate(const t4Vector& axis, float angle); // PSP name
    inline t4Vector xform(const t4Vector& v) const; // PSP name
    inline tquat invert() const; // PSP name
    inline void getAngleAxis(float& angle, t4Vector& axis) const; // PSP name

    /* 0x0 */ float W;
    /* 0x4 */ t3Vector V;
};
tquat func_00102E80(const tquat& a, const tquat& b); // the product a * b

// Descriptive name: makes it no rotation. With the call written in place the function drops to 97%: retail makes the
// zeros and the address again after it, as after an inline function.
inline tquat& identity(tquat& q)
{
    q.func_0010C120(1.0f, 0.0f, 0.0f, 0.0f);
    return q;
}

// Descriptive name: func_00102E80 in line.
inline tquat multiply(const tquat& a, const tquat& b)
{
    tquat result;
    result.W = a.W * b.W - a.V.Vector.X * b.V.Vector.X - a.V.Vector.Y * b.V.Vector.Y - a.V.Vector.Z * b.V.Vector.Z;
    result.V.Vector.X = a.W * b.V.Vector.X + a.V.Vector.X * b.W + a.V.Vector.Y * b.V.Vector.Z - a.V.Vector.Z * b.V.Vector.Y;
    result.V.Vector.Y = a.W * b.V.Vector.Y + a.V.Vector.Y * b.W + a.V.Vector.Z * b.V.Vector.X - a.V.Vector.X * b.V.Vector.Z;
    result.V.Vector.Z = a.W * b.V.Vector.Z + a.V.Vector.Z * b.W + a.V.Vector.X * b.V.Vector.Y - a.V.Vector.Y * b.V.Vector.X;
    return result;
}

// The five below are tquat's, with SSX 3's names.
inline void tquat::normalize()
{
    float length = EA::Math::fSqrt(V.Vector.X * V.Vector.X + V.Vector.Y * V.Vector.Y + V.Vector.Z * V.Vector.Z + W * W);
    if (length != 0.0f) {
        float scale = 1.0f / length;
        W *= scale;
        V.Vector.X *= scale;
        V.Vector.Y *= scale;
        V.Vector.Z *= scale;
    } else {
        W = 1.0f;
    }
}
inline void tquat::prerotate(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00250C10(angle * 0.5f, &sine, &cosine);
    *this = func_00102E80(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z), *this);
}
inline t4Vector tquat::xform(const t4Vector& v) const
{
    const t3Vector& axis = V;
    const t3Vector& p = reinterpret_cast<const t3Vector&>(v);
    t3Vector cross = axis % p;
    t3Vector cross2 = axis % cross;
    return t4Vector(p + func_00102F80(cross, W + W) + func_00102F80(cross2, 2.0f), 0.0f);
}
inline tquat tquat::invert() const
{
    tquat result = *this;
    result.V.Vector.X = -result.V.Vector.X;
    result.V.Vector.Y = -result.V.Vector.Y;
    result.V.Vector.Z = -result.V.Vector.Z;
    return result;
}
inline void tquat::getAngleAxis(float& angle, t4Vector& axis) const
{
    if (W > 0.0f) {
        angle = 2.0f * EA::Math::fACos(1.0f < W ? 1.0f : W);
        axis = t4Vector(V.Vector.X, V.Vector.Y, V.Vector.Z, 0.0f) / func_00250D60(angle * 0.5f);
    } else {
        angle = 2.0f * EA::Math::fACos(-(W < -1.0f ? -1.0f : W));
        axis = t4Vector(V.Vector.X, V.Vector.Y, V.Vector.Z, 0.0f) / func_00250D60(angle * -0.5f);
    }
}

#endif /* MATH_QUAT_H */
