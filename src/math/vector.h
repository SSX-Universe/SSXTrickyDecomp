#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

// EA's small vector types, declared as far as decompiled code needs them. The layout and the Vector.X/Y/Z
// member names follow the SSX 3 decomp's vector.h (PSP names): the components sit in a base without a
// constructor (t3vect, t4vect) and the vector class derives from it.

#include "math/eamath.h"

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

    float operator*(const t3vect& v) const; // the dot product, a real call in retail (0x00137140)
    t3vect operator/(float scale) const;    // also a real call (0x00137108)
    inline float operator~() const;         // the length (t3vect::operator~ in the PSP build)
};

struct t4Vector;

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
    t3Vector& operator=(const t3vect& v) // in the PSP build too
    {
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        Vector.Z = v.Vector.Z;
        return *this;
    }
    // Takes x, y and z from a four-component vector (as in SSX 3).
    inline t3Vector& operator=(const t4Vector& v);
    // Dot product (defined out of line in render/lightman).
    float operator*(const t3Vector& v) const;
    // Every component divided by scale, as multiplied by its reciprocal (defined out of line in render/lightman).
    t3Vector operator/(float scale) const;
    // The operators below are SSX 3's.
    t3Vector operator+(const t3Vector& v) const
    {
        return t3Vector(Vector.X + v.Vector.X, Vector.Y + v.Vector.Y, Vector.Z + v.Vector.Z);
    }
    t3Vector operator-(const t3Vector& v) const
    {
        return t3Vector(Vector.X - v.Vector.X, Vector.Y - v.Vector.Y, Vector.Z - v.Vector.Z);
    }
    t3Vector operator-() const { return t3Vector(-Vector.X, -Vector.Y, -Vector.Z); }
    t3Vector operator*(float scale) const { return t3Vector(Vector.X * scale, Vector.Y * scale, Vector.Z * scale); }
    t3Vector& operator*=(float scale)
    {
        Vector.X *= scale;
        Vector.Y *= scale;
        Vector.Z *= scale;
        return *this;
    }
    t3Vector& operator+=(const t3Vector& v)
    {
        Vector.X += v.Vector.X;
        Vector.Y += v.Vector.Y;
        Vector.Z += v.Vector.Z;
        return *this;
    }
    t3Vector& operator-=(const t3Vector& v)
    {
        Vector.X -= v.Vector.X;
        Vector.Y -= v.Vector.Y;
        Vector.Z -= v.Vector.Z;
        return *this;
    }
    // The cross product (t3vect::operator% in the PSP build).
    t3Vector operator%(const t3Vector& v) const
    {
        return t3Vector(Vector.Y * v.Vector.Z - Vector.Z * v.Vector.Y, Vector.Z * v.Vector.X - Vector.X * v.Vector.Z,
                        Vector.X * v.Vector.Y - Vector.Y * v.Vector.X);
    }
};

inline float t3vect::operator~() const { return EA::Math::fSqrt(*this * *this); }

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

    // A store through this float reference can't alias a pointer, so GCC keeps the vector's address in a register
    // across it, as retail does in cPS2GraphicsMan::SetView(float, float, float, const t4Vector&).
    float& operator[](int index) { return Array.M[index]; }

    // The components, with the same effect (named x(), y(), z() and w() in the PSP build).
    float& x() { return Vector.X; }
    float& y() { return Vector.Y; }
    float& z() { return Vector.Z; }
    float& w() { return Vector.W; }
    const float& x() const { return Vector.X; }
    const float& y() const { return Vector.Y; }
    const float& z() const { return Vector.Z; }
    const float& w() const { return Vector.W; }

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
    // A row of a t4Matrix as a vector.
    t4Vector(const t4vect& v)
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

// The x, y and z of a vector, in place (descriptive name). Retail reads them one by one through a kept address; our
// compiler does that when an inline function returns the reference, but not with a cast in place.
inline const t3Vector& asVector3(const t4Vector& v) { return reinterpret_cast<const t3Vector&>(v); }

inline t3Vector& t3Vector::operator=(const t4Vector& v)
{
    Vector.X = v.Vector.X;
    Vector.Y = v.Vector.Y;
    Vector.Z = v.Vector.Z;
    return *this;
}

inline t4Vector operator*(const t4Vector& a, float scale);
// Every component times scale. Defined before the operator it uses, so GCC keeps a real call to that one: retail has an
// out-of-line copy of operator*(const t4Vector&, float) in 34 units (the first at 0x102F50), while `vector * float` itself
// is inline everywhere.
inline t4Vector operator*(float scale, const t4Vector& a) { return a * scale; }

// EA's VU0 vector operators, inline asm in the original (the bodies are SSX 3's). Retail writes the result of the
// compound forms straight back to the left operand and the result of the others to a temporary. SSX 3's have a
// "memory" clobber; in Tricky GCC moves loads and stores across +, -, *, / and +=, -=, *= (cFE3DWidget's slot 8,
// func_00236530, cPS2GraphicsMan::DrawSprite, func_00257988, cMeshAnimNode::update), so those have none.
inline t4Vector operator+(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vadd.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a), "o"(b));
    return result;
}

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
        : "o"(a), "o"(b));
    return a;
}

inline t4Vector& operator-=(t4Vector& a, const t4Vector& b)
{
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(a)
        : "o"(a), "o"(b));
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
        : "o"(a), "f"(scale));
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
        : "o"(a), "f"(scale));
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
        : "o"(a), "f"(divisor));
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

// The dot product of all four components (t4vect::operator* in the PSP build).
inline float operator*(const t4Vector& a, const t4Vector& b)
{
    float result;
    int bits;
    asm("lqc2 $vf3, %2\n"
        "lqc2 $vf5, %3\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf5\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "qmfc2.ni %1, $vf4\n"
        "mtc1 %1, %0"
        : "=f"(result), "=r"(bits)
        : "o"(a), "o"(b));
    return result;
}

// The cross product of x, y and z, with w set to 0 (SSX 3's; t4vect::operator% in the PSP build). All 69 of Tricky's copies
// have these six instructions.
inline t4Vector operator%(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf4, %1\n"
        "lqc2 $vf5, %2\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        "vsub.w $vf6, $vf6, $vf6\n"
        "sqc2 $vf6, %0"
        : "=m"(result)
        : "o"(a), "o"(b));
    return result;
}

// The length, not a bitwise complement (t4vect::operator~ in the PSP build). The nop after cfc2 is in all of Tricky's
// copies; SSX 3's have none.
inline float operator~(const t4Vector& a)
{
    float result;
    int bits;
    asm("lqc2 $vf3, %2\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf3\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "vsqrt Q, $vf4x\n"
        "vwaitq\n"
        "cfc2.ni %1, $vi22\n"
        "nop\n"
        "mtc1 %1, %0"
        : "=f"(result), "=r"(bits)
        : "m"(a));
    return result;
}

// The vector scaled to unit length (t4vect::operator! in the PSP build).
inline t4Vector operator!(const t4Vector& a)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf3\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "vrsqrt Q, $vf0w, $vf4x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf3, Q\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a));
    return result;
}

// A box from its lowest to its highest corner (SSX 3's, in its vector.h too). Size 0x20.
struct tBoundBox {
    // Grows the box to take in the point.
    void add(const t4Vector& point)
    {
        if (point.x() < MinPoint.x()) {
            MinPoint.x() = point.x();
        }
        if (point.y() < MinPoint.y()) {
            MinPoint.y() = point.y();
        }
        if (point.z() < MinPoint.z()) {
            MinPoint.z() = point.z();
        }
        if (point.x() > MaxPoint.x()) {
            MaxPoint.x() = point.x();
        }
        if (point.y() > MaxPoint.y()) {
            MaxPoint.y() = point.y();
        }
        if (point.z() > MaxPoint.z()) {
            MaxPoint.z() = point.z();
        }
    }

    /* 0x00 */ t4Vector MinPoint;
    /* 0x10 */ t4Vector MaxPoint;
};

#endif /* MATH_VECTOR_H */
