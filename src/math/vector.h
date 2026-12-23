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
    // The two operators below are SSX 3's.
    t3Vector operator+(const t3Vector& v) const
    {
        return t3Vector(Vector.X + v.Vector.X, Vector.Y + v.Vector.Y, Vector.Z + v.Vector.Z);
    }
    t3Vector operator-(const t3Vector& v) const
    {
        return t3Vector(Vector.X - v.Vector.X, Vector.Y - v.Vector.Y, Vector.Z - v.Vector.Z);
    }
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
        /* 0x0 */ tQuadWord Quad;
    };

    // A store through this float reference can't alias a pointer, so GCC keeps the vector's address in a register across
    // it, as retail does in cPS2GraphicsMan::SetView(float, float, float, const t4Vector&).
    float& operator[](int index) { return Array.M[index]; }

    // Retail copies a vector with one lq and one sq.
    t4vect& operator=(const t4vect& v)
    {
        Quad = v.Quad;
        return *this;
    }
};

struct __attribute__((aligned(16))) t4Vector : t4vect {
    t4Vector() {}
    // Retail also copies one with a single lq/sq when it returns one by value.
    t4Vector(const t4Vector& v)
    {
        Quad = v.Quad;
    }
    t4Vector(const t3Vector& v, float w_)
    {
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        Vector.Z = v.Vector.Z;
        Vector.W = w_;
    }
    t4Vector(float x_, float y_, float z_, float w_)
    {
        Vector.X = x_;
        Vector.Y = y_;
        Vector.Z = z_;
        Vector.W = w_;
    }
};

// EA's VU0 vector operators, inline asm in the original (the bodies are SSX 3's). Retail writes the result of the
// compound forms straight back to the left operand and the result of the others to a temporary.
inline t4Vector operator+(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vadd.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a), "o"(b)
        : "memory");
    return result;
}

// No "memory" clobber here: retail moves a load across it (cFE3DWidget's slot 8) and keeps one cached (func_00236530).
inline t4Vector operator-(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a), "o"(b));
    return result;
}

inline t4Vector& operator+=(t4Vector& a, const t4Vector& b)
{
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vadd.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(a)
        : "o"(a), "o"(b)
        : "memory");
    return a;
}

inline t4Vector& operator-=(t4Vector& a, const t4Vector& b)
{
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(a)
        : "o"(a), "o"(b)
        : "memory");
    return a;
}

inline t4Vector& operator*=(t4Vector& a, float scale)
{
    int bits;
    asm("mfc1 %1, %3\n"
        "lqc2 $vf4, %2\n"
        "qmtc2.ni %1, $vf3\n"
        "vmulx.xyzw $vf5, $vf4, $vf3x\n"
        "sqc2 $vf5, %0"
        : "=m"(a), "=&r"(bits)
        : "o"(a), "f"(scale)
        : "memory");
    return a;
}

inline t4Vector operator*(const t4Vector& a, float scale)
{
    t4Vector result;
    int bits;
    asm("mfc1 %1, %3\n"
        "lqc2 $vf4, %2\n"
        "qmtc2.ni %1, $vf3\n"
        "vmulx.xyzw $vf5, $vf4, $vf3x\n"
        "sqc2 $vf5, %0"
        : "=m"(result), "=&r"(bits)
        : "o"(a), "f"(scale)
        : "memory");
    return result;
}

inline t4Vector operator/(const t4Vector& a, float divisor)
{
    t4Vector result;
    int bits;
    asm("mfc1 %1, %3\n"
        "qmtc2.ni %1, $vf3\n"
        "vdiv Q, $vf0w, $vf3x\n"
        "lqc2 $vf4, %2\n"
        "vwaitq\n"
        "vmulq.xyzw $vf4, $vf4, Q\n"
        "sqc2 $vf4, %0"
        : "=m"(result), "=&r"(bits)
        : "o"(a), "f"(divisor)
        : "memory");
    return result;
}

// Unlike operator/, this puts the quotient in vf5.
inline t4Vector& operator/=(t4Vector& a, float divisor)
{
    int bits;
    asm("mfc1 %1, %3\n"
        "qmtc2.ni %1, $vf3\n"
        "vdiv Q, $vf0w, $vf3x\n"
        "lqc2 $vf4, %2\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf4, Q\n"
        "sqc2 $vf5, %0"
        : "=m"(a), "=&r"(bits)
        : "o"(a), "f"(divisor)
        : "memory");
    return a;
}

// Every component times scale (0x102F50, a real call in retail).
t4Vector operator*(float scale, const t4Vector& a);

#endif /* MATH_VECTOR_H */
