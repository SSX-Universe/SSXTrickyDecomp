#ifndef MATH_MATRIX3_H
#define MATH_MATRIX3_H

#include "math/matrix.h"

void func_00250C10(float angle, float* sine, float* cosine); // the sine and cosine of an angle

// A 3x3 matrix (PSP name; the SSX 3 decomp has the same class). Size 0x24. Only what decompiled code uses is
// declared.
struct t3Matrix {
    static const t3Matrix Identity; // PSP name

    // The product in the order (a * b) * v = b * (a * v).
    t3Matrix operator*(const t3Matrix& o) const
    {
        t3Matrix r;
        r.M[0][0] = M[0][0] * o.M[0][0] + M[1][0] * o.M[0][1] + M[2][0] * o.M[0][2];
        r.M[1][0] = M[0][0] * o.M[1][0] + M[1][0] * o.M[1][1] + M[2][0] * o.M[1][2];
        r.M[2][0] = M[0][0] * o.M[2][0] + M[1][0] * o.M[2][1] + M[2][0] * o.M[2][2];
        r.M[0][1] = M[0][1] * o.M[0][0] + M[1][1] * o.M[0][1] + M[2][1] * o.M[0][2];
        r.M[1][1] = M[0][1] * o.M[1][0] + M[1][1] * o.M[1][1] + M[2][1] * o.M[1][2];
        r.M[2][1] = M[0][1] * o.M[2][0] + M[1][1] * o.M[2][1] + M[2][1] * o.M[2][2];
        r.M[0][2] = M[0][2] * o.M[0][0] + M[1][2] * o.M[0][1] + M[2][2] * o.M[0][2];
        r.M[1][2] = M[0][2] * o.M[1][0] + M[1][2] * o.M[1][1] + M[2][2] * o.M[1][2];
        r.M[2][2] = M[0][2] * o.M[2][0] + M[1][2] * o.M[2][1] + M[2][2] * o.M[2][2];
        return r;
    }
    // Multiplies in place: *this = *this * o (SSX 3's name and body, like the four below).
    t3Matrix& operator*=(const t3Matrix& o)
    {
        t3Matrix t = *this;
        M[0][0] = t.M[0][0] * o.M[0][0] + t.M[1][0] * o.M[0][1] + t.M[2][0] * o.M[0][2];
        M[1][0] = t.M[0][0] * o.M[1][0] + t.M[1][0] * o.M[1][1] + t.M[2][0] * o.M[1][2];
        M[2][0] = t.M[0][0] * o.M[2][0] + t.M[1][0] * o.M[2][1] + t.M[2][0] * o.M[2][2];
        M[0][1] = t.M[0][1] * o.M[0][0] + t.M[1][1] * o.M[0][1] + t.M[2][1] * o.M[0][2];
        M[1][1] = t.M[0][1] * o.M[1][0] + t.M[1][1] * o.M[1][1] + t.M[2][1] * o.M[1][2];
        M[2][1] = t.M[0][1] * o.M[2][0] + t.M[1][1] * o.M[2][1] + t.M[2][1] * o.M[2][2];
        M[0][2] = t.M[0][2] * o.M[0][0] + t.M[1][2] * o.M[0][1] + t.M[2][2] * o.M[0][2];
        M[1][2] = t.M[0][2] * o.M[1][0] + t.M[1][2] * o.M[1][1] + t.M[2][2] * o.M[1][2];
        M[2][2] = t.M[0][2] * o.M[2][0] + t.M[1][2] * o.M[2][1] + t.M[2][2] * o.M[2][2];
        return *this;
    }
    // The matrix times v.
    t3Vector operator*(const t3Vector& v) const
    {
        t3Vector r;
        r.Vector.X = M[0][0] * v.Vector.X + M[1][0] * v.Vector.Y + M[2][0] * v.Vector.Z;
        r.Vector.Y = M[0][1] * v.Vector.X + M[1][1] * v.Vector.Y + M[2][1] * v.Vector.Z;
        r.Vector.Z = M[0][2] * v.Vector.X + M[1][2] * v.Vector.Y + M[2][2] * v.Vector.Z;
        return r;
    }
    // Rotation by angle radians about axis.
    void setRotation(const t3Vector& axis, float angle)
    {
        float s;
        float c;
        func_00250C10(angle, &s, &c);
        float t = 1.0f - c;
        float tx = t * axis.Vector.X;
        float ty = t * axis.Vector.Y;
        float tz = t * axis.Vector.Z;
        float sx = s * axis.Vector.X;
        float sy = s * axis.Vector.Y;
        float sz = s * axis.Vector.Z;
        M[0][0] = tx * axis.Vector.X + c;
        M[1][0] = tx * axis.Vector.Y + sz;
        M[2][0] = tx * axis.Vector.Z - sy;
        M[0][1] = ty * axis.Vector.X - sz;
        M[1][1] = ty * axis.Vector.Y + c;
        M[2][1] = ty * axis.Vector.Z + sx;
        M[0][2] = tz * axis.Vector.X + sy;
        M[1][2] = tz * axis.Vector.Y - sx;
        M[2][2] = tz * axis.Vector.Z + c;
    }
    void rotate(const t3Vector& axis, float angle)
    {
        t3Matrix rotation;
        rotation.setRotation(axis, angle);
        *this *= rotation;
    }
    // Swaps rows and columns (PSP name).
    void transpose()
    {
        float t = M[0][1];
        M[0][1] = M[1][0];
        M[1][0] = t;
        t = M[0][2];
        M[0][2] = M[2][0];
        M[2][0] = t;
        t = M[1][2];
        M[1][2] = M[2][1];
        M[2][1] = t;
    }

    /* 0x00 */ float M[3][3];
};

// The rotation part of a 4x4 matrix (t4Matrix::as3Matrix in the SSX 3 decomp).
static inline t3Matrix as3Matrix(const t4Matrix& m)
{
    t3Matrix r;
    r.M[0][0] = m.Rows[0].Vector.X;
    r.M[0][1] = m.Rows[0].Vector.Y;
    r.M[0][2] = m.Rows[0].Vector.Z;
    r.M[1][0] = m.Rows[1].Vector.X;
    r.M[1][1] = m.Rows[1].Vector.Y;
    r.M[1][2] = m.Rows[1].Vector.Z;
    r.M[2][0] = m.Rows[2].Vector.X;
    r.M[2][1] = m.Rows[2].Vector.Y;
    r.M[2][2] = m.Rows[2].Vector.Z;
    return r;
}

#endif /* MATH_MATRIX3_H */
