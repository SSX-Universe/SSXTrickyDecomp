#ifndef MATH_VECTOR2_H
#define MATH_VECTOR2_H

// EA's two-float vector (SSX 3's t2Vector; the PSP names). Only what decompiled code uses is declared.
struct t2Vector {
    t2Vector() {}
    t2Vector(float ix, float iy)
    {
        Vector.X = ix;
        Vector.Y = iy;
    }

    union {
        /* 0x0 */ struct {
            float X;
            float Y;
        } Vector;
        /* 0x0 */ struct {
            float M[2];
        } Array;
    };
};

#endif /* MATH_VECTOR2_H */
