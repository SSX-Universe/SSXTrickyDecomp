#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

// EA's small vector types, declared as far as decompiled code needs them. The layout and the Vector.X/Y/Z
// member names follow the SSX 3 decomp's vector.h (PSP names): the components sit in a base without a
// constructor (t3vect, t4vect) and the vector class derives from it.

#include "math/eamath.h"

// The components of a t3Vector. Size 0xC.
struct t3Vector;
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

    // The components through a float reference, as t4vect has them (PSP names).
    float& x() { return Vector.X; }
    float& y() { return Vector.Y; }
    float& z() { return Vector.Z; }
    const float& x() const { return Vector.X; }
    const float& y() const { return Vector.Y; }
    const float& z() const { return Vector.Z; }

    // The dot product, the quotient, the length and the unit vector (PSP names).
    inline float operator*(const t3vect& v) const;
    inline t3Vector operator/(float scale) const;
    inline float operator~() const;
    inline t3Vector operator!() const;
};

struct t4Vector;
struct t4Matrix;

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
// The vector itself when its length is 0.
inline t3Vector t3vect::operator!() const
{
    float length = ~*this;
    if (length != 0.0f) {
        return *this / length;
    }
    return static_cast<const t3Vector&>(*this);
}
inline t4Vector& operator+=(t4Vector& a, const t4Vector& b);
// a += b. Defined before the operator, so that GCC keeps a real call there, as retail's copies have (the first is 0x1108D0).
// It stands before scaled, because its copies stand behind scaled's (0x1108A0, 0x14A008).
inline void func_001108D0(t4Vector& a, const t4Vector& b) { a += b; }

// Descriptive name: v times scale. Defined after the operator that uses it, as t4Vector's below, so GCC keeps real calls to it;
// retail has a copy at the end of the files that call it (the first at 0x102F80).
inline t3Vector scaled(const t3Vector& v, float scale);
inline t3Vector operator*(float scale, const t3Vector& v) { return scaled(v, scale); }
inline t3Vector scaled(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
// These two are defined after the operators that use them, so that GCC keeps real calls there, as retail has (the first
// copies are 0x137140 and 0x137108).
inline float t3vect::operator*(const t3vect& v) const
{
    return Vector.X * v.Vector.X + Vector.Y * v.Vector.Y + Vector.Z * v.Vector.Z;
}
inline t3Vector t3vect::operator/(float scale) const
{
    float inverse = 1.0f / scale;
    return t3Vector(Vector.X * inverse, Vector.Y * inverse, Vector.Z * inverse);
}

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
    t4Vector(); // defined after tPose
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

// A quaternion, real part first (PSP name). Its product, setter and prerotateto are real functions in retail; the
// product and the setter have more copies (0x1230F0 and 0x1231C0 in ai/boarder, 0x149F08), as inline functions get.
// The functions that make a quaternion or use a t4Matrix are in math/quat.h.
struct tquat {
    tquat();
    tquat(float w, float x, float y, float z)
    {
        W = w;
        X = x;
        Y = y;
        Z = z;
    }
    // Descriptive name: sets the four parts of the rotation.
    inline tquat& set(float w, float x, float y, float z);
    tquat& operator=(const tquat& q)
    {
        X = q.X;
        Y = q.Y;
        Z = q.Z;
        W = q.W;
        return *this;
    }
    // Its rate of change under an angular velocity (PSP name).
    inline tquat deriv(const t4Vector& angVel) const;
    inline tquat operator*(float scale) const;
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
    // Turns it by the turn from one vector to the other (PSP name).
    void prerotateto(const t4Vector& from, const t4Vector& to);
    void rotateto(const t4Vector& from, const t4Vector& to); // 0x00250728 (PSP name)
    inline void prerotate(const t4Vector& axis, float angle); // PSP name
    inline t3Vector xform(const t3Vector& v) const; // a vector rotated by it (PSP name)
    inline t4Vector xform(const t4Vector& v) const; // the same with w = 0 (SSX 3's)
    inline t4Vector invxform(const t4Vector& v) const; // PSP name; the inverse rotation
    inline tquat invert() const; // PSP name
    inline void getAngleAxis(float& angle, t4Vector& axis) const; // PSP name
    // The rotation as a matrix, moved to offset (SSX 3's tquat::matrix and tPose::matrix).
    inline void matrix(t4Matrix& m, const t4Vector& offset) const;
    inline void matrix(t4Matrix& m) const;

    // Descriptive name: the three imaginary parts as a vector. The members are plain floats, not a t3Vector: stores
    // through that one's union keep later loads below them, and retail has them above (cSpinControl::loseFocus).
    const t3Vector& imaginary() const { return reinterpret_cast<const t3Vector&>(X); }

    /* 0x0 */ float W;
    /* 0x4 */ float X;
    /* 0x8 */ float Y;
    /* 0xC */ float Z;
};

// A position and a rotation (SSX 3 name).
struct tPose {
    tPose() {}
    tPose(const t4Matrix& m); // 0x002504F0
    tPose(const t4Vector& p, const tquat& q) : Q(q) { P = p; }
    t4Matrix func_00250428() const; // as a matrix

    /* 0x00 */ t4Vector P;
    /* 0x10 */ tquat Q;
};

// The empty constructors come after tPose on purpose. GCC keeps an inline function's code as it is where it's defined,
// so tPose() has real calls to these two, while everything below has them in line. Retail shows that order in two places:
// cRigidBody's constructor (0x1537D0) calls both for Pose but has those of its other vectors in line, and setupBody
// calls both for its tPose.
inline t4Vector::t4Vector() {}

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

// Here because of the copies in tu_0010C198 (0x110860-0x1108D0): GCC writes them in the reverse order of the definitions.
inline tquat::tquat() {}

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

// Four floats without the 16-byte alignment of t4Vector (retail copies one with ldl/ldr/sdl/sdr).
struct tVec4F {
    tVec4F() {}
    tVec4F(float x, float y, float z, float w)
        : X(x),
          Y(y),
          Z(z),
          W(w)
    {
    }
    float X;
    float Y;
    float Z;
    float W;
};

#endif /* MATH_VECTOR_H */
