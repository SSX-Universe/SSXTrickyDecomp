#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

// EA's small vector types, declared as far as decompiled code needs them. The layout and the Vector.X/Y/Z
// member names follow the SSX 3 decomp's vector.h (PSP names): the components sit in a base without a
// constructor (t3vect, t4vect) and the vector class derives from it.

// The components of a t3Vector. Size 0xC.
struct t3vect {
    union {
        /* 0x0 */ struct {
            float X;
            float Y;
            float Z;
        } Vector;
        /* 0x0 */ struct {
            float M[3];
        } Array;
    };
};

struct t3Vector : t3vect {
    t3Vector() {}
    t3Vector(float ix, float iy, float iz)
    {
        Vector.X = ix;
        Vector.Y = iy;
        Vector.Z = iz;
    }
    t3Vector& operator=(const t3Vector& v)
    {
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        Vector.Z = v.Vector.Z;
        return *this;
    }
    // Dot product (defined out of line in render/lightman).
    float operator*(const t3Vector& v) const;
    // Every component divided by scale, as multiplied by its reciprocal (defined out of line in render/lightman).
    t3Vector operator/(float scale) const;
};

// A 128-bit EE quadword (lq/sq).
typedef int tQuadWord __attribute__((mode(TI)));

// The components of a t4Vector. Size 0x10, 16-byte aligned (the PS2 build copies it with lq/sq).
struct __attribute__((aligned(16))) t4vect {
    union {
        /* 0x0 */ struct {
            float X;
            float Y;
            float Z;
            float W;
        } Vector;
        /* 0x0 */ struct {
            float M[4];
        } Array;
    };

    // Retail copies a vector with one lq and one sq.
    t4vect& operator=(const t4vect& v)
    {
        *reinterpret_cast<tQuadWord*>(this) = *reinterpret_cast<const tQuadWord*>(&v);
        return *this;
    }
};

struct __attribute__((aligned(16))) t4Vector : t4vect {
    t4Vector() {}
    // Retail also copies one with a single lq/sq when it returns one by value.
    t4Vector(const t4Vector& v)
    {
        *reinterpret_cast<tQuadWord*>(this) = *reinterpret_cast<const tQuadWord*>(&v);
    }
    t4Vector(float x_, float y_, float z_, float w_)
    {
        Vector.X = x_;
        Vector.Y = y_;
        Vector.Z = z_;
        Vector.W = w_;
    }
};

#endif /* MATH_VECTOR_H */
