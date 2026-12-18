#ifndef MATH_MATRIX_H
#define MATH_MATRIX_H

#include "math/vector.h"

// A 4x4 matrix of four rows, 16-byte aligned. Size 0x40. Only what decompiled code uses is declared.
struct __attribute__((aligned(16))) t4Matrix {
    /* 0x00 */ t4vect Rows[4];

    t4Matrix& operator=(const t4Matrix& m)
    {
        Rows[0] = m.Rows[0];
        Rows[1] = m.Rows[1];
        Rows[2] = m.Rows[2];
        Rows[3] = m.Rows[3];
        return *this;
    }

    static const t4Matrix Identity; // PSP name
};

#endif /* MATH_MATRIX_H */
