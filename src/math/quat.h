// Descriptive file name (the real one isn't known).
#ifndef MATH_QUAT_H
#define MATH_QUAT_H

#include "math/eamath.h"
#include "math/matrix.h"
#include "math/vector.h"

float func_00250D60(float angle); // the sine
void func_00250C10(float angle, float* sine, float* cosine);
t3Vector func_00102F80(const t3Vector& v, float scale);

// A quaternion, real part first (PSP name). Its product, setter and prerotateto are real functions in retail; the product
// and the setter have more copies (0x1230F0 and 0x1231C0 in ai/boarder, 0x149F08), as inline functions get.
struct tquat {
    tquat() {}
    tquat(float w, float x, float y, float z)
    {
        W = w;
        X = x;
        Y = y;
        Z = z;
    }
    tquat& func_0010C120(float w, float x, float y, float z); // sets the four, out of line
    tquat& func_001231C0(float w, float x, float y, float z); // the same (ai/boarder)
    tquat& operator=(const tquat& q)
    {
        X = q.X;
        Y = q.Y;
        Z = q.Z;
        W = q.W;
        return *this;
    }
    // Its rate of change under an angular velocity (PSP name).
    tquat deriv(const t4Vector& angVel) const
    {
        tquat r;
        r.W = (-angVel.Vector.X * X - angVel.Vector.Y * Y - angVel.Vector.Z * Z) * 0.5f;
        r.X = (angVel.Vector.X * W + angVel.Vector.Y * Z - angVel.Vector.Z * Y) * 0.5f;
        r.Y = (angVel.Vector.Y * W + angVel.Vector.Z * X - angVel.Vector.X * Z) * 0.5f;
        r.Z = (angVel.Vector.Z * W + angVel.Vector.X * Y - angVel.Vector.Y * X) * 0.5f;
        return r;
    }
    tquat operator*(float scale) const
    {
        tquat r;
        r.W = W * scale;
        r.X = X * scale;
        r.Y = Y * scale;
        r.Z = Z * scale;
        return r;
    }
    // PSP name.
    tquat& operator+=(const tquat& q)
    {
        W += q.W;
        X += q.X;
        Y += q.Y;
        Z += q.Z;
        return *this;
    }
    inline tquat& operator*=(const tquat& q); // in line in cSpinControl::loseFocus
    // Scales it to unit length, or makes it no rotation when it is all zero (PSP name).
    inline void normalize();
    inline void rotate(const t4Vector& axis, float angle); // turns it by an angle about a unit axis (PSP name)
    void prerotateto(const t4Vector& from, const t4Vector& to); // turns it by the turn from one vector to the other (PSP name)
    inline void prerotate(const t4Vector& axis, float angle); // PSP name
    inline t4Vector xform(const t4Vector& v) const; // PSP name
    inline t4Vector invxform(const t4Vector& v) const; // PSP name; the inverse rotation
    inline tquat invert() const; // PSP name
    inline void getAngleAxis(float& angle, t4Vector& axis) const; // PSP name
    // The rotation as a matrix, moved to offset (SSX 3's tquat::matrix and tPose::matrix).
    void matrix(t4Matrix& m, const t4Vector& offset) const
    {
        m.Rows[3].Vector.X = 0.0f;
        m.Rows[3].Vector.Y = 0.0f;
        m.Rows[3].Vector.Z = 0.0f;
        m.Rows[3].Vector.W = 1.0f;
        m.Rows[3] = offset;
        float x2 = X + X;
        float y2 = Y + Y;
        float z2 = Z + Z;
        float xx = X * x2;
        float xy = X * y2;
        float xz = X * z2;
        float yy = Y * y2;
        float yz = Y * z2;
        float zz = Z * z2;
        float wx = W * x2;
        float wy = W * y2;
        float wz = W * z2;
        m.Rows[0].Vector.X = 1.0f - yy - zz;
        m.Rows[1].Vector.X = xy - wz;
        m.Rows[2].Vector.X = xz + wy;
        m.Rows[0].Vector.Y = xy + wz;
        m.Rows[1].Vector.Y = 1.0f - xx - zz;
        m.Rows[2].Vector.Y = yz - wx;
        m.Rows[0].Vector.Z = xz - wy;
        m.Rows[1].Vector.Z = yz + wx;
        m.Rows[2].Vector.Z = 1.0f - xx - yy;
        m.Rows[0].Vector.W = 0.0f;
        m.Rows[1].Vector.W = 0.0f;
        m.Rows[2].Vector.W = 0.0f;
    }
    void matrix(t4Matrix& m) const
    {
        float x2 = X + X;
        float y2 = Y + Y;
        float z2 = Z + Z;
        float xx = X * x2;
        float xy = X * y2;
        float xz = X * z2;
        float yy = Y * y2;
        float yz = Y * z2;
        float zz = Z * z2;
        float wx = W * x2;
        float wy = W * y2;
        float wz = W * z2;
        m.Rows[0].Vector.X = 1.0f - yy - zz;
        m.Rows[1].Vector.X = xy - wz;
        m.Rows[2].Vector.X = xz + wy;
        m.Rows[0].Vector.Y = xy + wz;
        m.Rows[1].Vector.Y = 1.0f - xx - zz;
        m.Rows[2].Vector.Y = yz - wx;
        m.Rows[0].Vector.Z = xz - wy;
        m.Rows[1].Vector.Z = yz + wx;
        m.Rows[2].Vector.Z = 1.0f - xx - yy;
        m.Rows[3].Vector.X = 0.0f;
        m.Rows[3].Vector.Y = 0.0f;
        m.Rows[3].Vector.Z = 0.0f;
        m.Rows[3].Vector.W = 1.0f;
        m.Rows[0].Vector.W = 0.0f;
        m.Rows[1].Vector.W = 0.0f;
        m.Rows[2].Vector.W = 0.0f;
    }

    // Descriptive name: the three imaginary parts as a vector. The members are plain floats, not a t3Vector: stores through
    // that one's union keep later loads below them, and retail has them above (cSpinControl::loseFocus).
    const t3Vector& imaginary() const { return reinterpret_cast<const t3Vector&>(X); }

    /* 0x0 */ float W;
    /* 0x4 */ float X;
    /* 0x8 */ float Y;
    /* 0xC */ float Z;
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
    result.W = a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z;
    result.X = a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y;
    result.Y = a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z;
    result.Z = a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X;
    return result;
}

inline tquat& tquat::operator*=(const tquat& q)
{
    return *this = func_00102E80(*this, q);
}

// Those below are tquat's, with SSX 3's names.
inline void tquat::normalize()
{
    float length = EA::Math::fSqrt(X * X + Y * Y + Z * Z + W * W);
    if (length != 0.0f) {
        float scale = 1.0f / length;
        W *= scale;
        X *= scale;
        Y *= scale;
        Z *= scale;
    } else {
        W = 1.0f;
    }
}
inline void tquat::rotate(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00250C10(angle * 0.5f, &sine, &cosine);
    tquat rotation(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z);
    *this = func_00102E80(*this, rotation);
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
    const t3Vector& axis = imaginary();
    const t3Vector& p = reinterpret_cast<const t3Vector&>(v);
    t3Vector cross = axis % p;
    t3Vector cross2 = axis % cross;
    return t4Vector(p + func_00102F80(cross, W + W) + func_00102F80(cross2, 2.0f), 0.0f);
}
inline t4Vector tquat::invxform(const t4Vector& v) const
{
    const t3Vector& axis = imaginary();
    const t3Vector& p = reinterpret_cast<const t3Vector&>(v);
    t3Vector cross = axis % p;
    t3Vector cross2 = axis % cross;
    return t4Vector(p - func_00102F80(cross, W + W) + func_00102F80(cross2, 2.0f), 0.0f);
}
inline tquat tquat::invert() const
{
    tquat result = *this;
    result.X = -result.X;
    result.Y = -result.Y;
    result.Z = -result.Z;
    return result;
}
inline void tquat::getAngleAxis(float& angle, t4Vector& axis) const
{
    if (W > 0.0f) {
        angle = 2.0f * EA::Math::fACos(1.0f < W ? 1.0f : W);
        axis = t4Vector(X, Y, Z, 0.0f) / func_00250D60(angle * 0.5f);
    } else {
        angle = 2.0f * EA::Math::fACos(-(W < -1.0f ? -1.0f : W));
        axis = t4Vector(X, Y, Z, 0.0f) / func_00250D60(angle * -0.5f);
    }
}

#endif /* MATH_QUAT_H */
