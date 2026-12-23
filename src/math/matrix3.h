#ifndef MATH_MATRIX3_H
#define MATH_MATRIX3_H

#include "math/matrix.h"

// A 3x3 matrix (PSP name; the SSX 3 decomp has the same class). Size 0x24. Only what decompiled code uses is
// declared.
struct t3Matrix {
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
