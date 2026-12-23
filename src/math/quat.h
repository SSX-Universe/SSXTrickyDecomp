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
        V.Vector.X = x;
        V.Vector.Y = y;
        V.Vector.Z = z;
    }
    tquat& func_0010C120(float w, float x, float y, float z); // sets the four, out of line
    tquat& func_001231C0(float w, float x, float y, float z); // the same (ai/boarder)
    tquat& operator=(const tquat& q)
    {
        V.Vector.X = q.V.Vector.X;
        V.Vector.Y = q.V.Vector.Y;
        V.Vector.Z = q.V.Vector.Z;
        W = q.W;
        return *this;
    }
    // Scales it to unit length, or makes it no rotation when it is all zero (PSP name).
    inline void normalize();
    inline void rotate(const t4Vector& axis, float angle); // turns it by an angle about a unit axis (PSP name)
    void prerotateto(const t4Vector& from, const t4Vector& to); // turns it by the turn from one vector to the other (PSP name)
    inline void prerotate(const t4Vector& axis, float angle); // PSP name
    inline t4Vector xform(const t4Vector& v) const; // PSP name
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
        float x2 = V.Vector.X + V.Vector.X;
        float y2 = V.Vector.Y + V.Vector.Y;
        float z2 = V.Vector.Z + V.Vector.Z;
        float xx = V.Vector.X * x2;
        float xy = V.Vector.X * y2;
        float xz = V.Vector.X * z2;
        float yy = V.Vector.Y * y2;
        float yz = V.Vector.Y * z2;
        float zz = V.Vector.Z * z2;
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
        float x2 = V.Vector.X + V.Vector.X;
        float y2 = V.Vector.Y + V.Vector.Y;
        float z2 = V.Vector.Z + V.Vector.Z;
        float xx = V.Vector.X * x2;
        float xy = V.Vector.X * y2;
        float xz = V.Vector.X * z2;
        float yy = V.Vector.Y * y2;
        float yz = V.Vector.Y * z2;
        float zz = V.Vector.Z * z2;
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

// The six below are tquat's, with SSX 3's names.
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
