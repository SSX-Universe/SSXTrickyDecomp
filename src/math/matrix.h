#ifndef MATH_MATRIX_H
#define MATH_MATRIX_H

#include "math/vector.h"

// A 4x4 matrix of four rows, 16-byte aligned. Size 0x40. Only what decompiled code uses is declared.
struct __attribute__((aligned(16))) t4Matrix {
    /* 0x00 */ t4vect Rows[4];

    t4Matrix() {}
    // The sixteen elements column by column (SSX 3's).
    t4Matrix(float m00, float m10, float m20, float m30, float m01, float m11, float m21, float m31, float m02,
             float m12, float m22, float m32, float m03, float m13, float m23, float m33)
    {
        Rows[0].Vector.X = m00;
        Rows[1].Vector.X = m10;
        Rows[2].Vector.X = m20;
        Rows[3].Vector.X = m30;
        Rows[0].Vector.Y = m01;
        Rows[1].Vector.Y = m11;
        Rows[2].Vector.Y = m21;
        Rows[3].Vector.Y = m31;
        Rows[0].Vector.Z = m02;
        Rows[1].Vector.Z = m12;
        Rows[2].Vector.Z = m22;
        Rows[3].Vector.Z = m32;
        Rows[0].Vector.W = m03;
        Rows[1].Vector.W = m13;
        Rows[2].Vector.W = m23;
        Rows[3].Vector.W = m33;
    }
    // Retail copies the four rows with lq/sq, in order, through one base register (PushView): copy a matrix with these
    // two. Where retail loads the source pointer again for every row (getBoardPoints in ai/boarderrender), the original
    // copied the rows one by one: write Rows[i] = m.Rows[i] in the caller there.
    t4Matrix(const t4Matrix& m)
    {
        Rows[0].Quad = m.Rows[0].Quad;
        Rows[1].Quad = m.Rows[1].Quad;
        Rows[2].Quad = m.Rows[2].Quad;
        Rows[3].Quad = m.Rows[3].Quad;
    }
    t4Matrix& operator=(const t4Matrix& m)
    {
        Rows[0].Quad = m.Rows[0].Quad;
        Rows[1].Quad = m.Rows[1].Quad;
        Rows[2].Quad = m.Rows[2].Quad;
        Rows[3].Quad = m.Rows[3].Quad;
        return *this;
    }

    // The operators below run on VU0 with SSX 3's bodies; Tricky has the same instructions in line in dozens of
    // functions.

    // The product: row i is other[0] * this[i].x + other[1] * this[i].y + other[2] * this[i].z + other[3] * this[i].w.
    // The noreorder keeps the last store out of a following branch's delay slot.
    t4Matrix operator*(const t4Matrix& other) const
    {
        t4Matrix result;
        asm volatile("lqc2 $vf4, 0x0(%1)\n"
                     "lqc2 $vf5, 0x10(%1)\n"
                     "lqc2 $vf6, 0x20(%1)\n"
                     "lqc2 $vf7, 0x30(%1)\n"
                     "lqc2 $vf8, 0x0(%2)\n"
                     "lqc2 $vf9, 0x10(%2)\n"
                     "lqc2 $vf10, 0x20(%2)\n"
                     "lqc2 $vf11, 0x30(%2)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "vmulax.xyzw ACC, $vf4, $vf9x\n"
                     "vmadday.xyzw ACC, $vf5, $vf9y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
                     "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
                     "vmulax.xyzw ACC, $vf4, $vf10x\n"
                     "vmadday.xyzw ACC, $vf5, $vf10y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
                     "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
                     "vmulax.xyzw ACC, $vf4, $vf11x\n"
                     "vmadday.xyzw ACC, $vf5, $vf11y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
                     "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
                     "sqc2 $vf12, 0x0(%0)\n"
                     "sqc2 $vf13, 0x10(%0)\n"
                     "sqc2 $vf14, 0x20(%0)\n"
                     ".set push\n"
                     ".set noreorder\n"
                     "sqc2 $vf15, 0x30(%0)\n"
                     ".set pop"
                     :
                     : "r"(&result), "r"(&other), "r"(this)
                     : "memory");
        return result;
    }

    // Puts other in front, in place: this matrix becomes other * this (not this * other). SSX 3's has no noreorder
    // block, and Tricky gives no reason to add one: of its in-place products only one is followed by a jump.
    void operator*=(const t4Matrix& other)
    {
        asm volatile("lqc2 $vf4, 0x0(%0)\n"
                     "lqc2 $vf5, 0x10(%0)\n"
                     "lqc2 $vf6, 0x20(%0)\n"
                     "lqc2 $vf7, 0x30(%0)\n"
                     "lqc2 $vf8, 0x0(%1)\n"
                     "lqc2 $vf9, 0x10(%1)\n"
                     "lqc2 $vf10, 0x20(%1)\n"
                     "lqc2 $vf11, 0x30(%1)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "vmulax.xyzw ACC, $vf4, $vf9x\n"
                     "vmadday.xyzw ACC, $vf5, $vf9y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
                     "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
                     "vmulax.xyzw ACC, $vf4, $vf10x\n"
                     "vmadday.xyzw ACC, $vf5, $vf10y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
                     "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
                     "vmulax.xyzw ACC, $vf4, $vf11x\n"
                     "vmadday.xyzw ACC, $vf5, $vf11y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
                     "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
                     "sqc2 $vf12, 0x0(%0)\n"
                     "sqc2 $vf13, 0x10(%0)\n"
                     "sqc2 $vf14, 0x20(%0)\n"
                     "sqc2 $vf15, 0x30(%0)"
                     :
                     : "r"(this), "r"(&other)
                     : "memory");
    }

    // Every element times scale (t4mat::operator*= in the PSP build).
    void operator*=(float scale)
    {
        int temp;
        asm volatile("mfc1 %0, %2\n"
                     "lqc2 $vf4, 0x0(%1)\n"
                     "qmtc2.ni %0, $vf3\n"
                     "lqc2 $vf5, 0x10(%1)\n"
                     "lqc2 $vf6, 0x20(%1)\n"
                     "lqc2 $vf7, 0x30(%1)\n"
                     "vmulx.xyzw $vf8, $vf4, $vf3x\n"
                     "vmulx.xyzw $vf9, $vf5, $vf3x\n"
                     "vmulx.xyzw $vf10, $vf6, $vf3x\n"
                     "vmulx.xyzw $vf11, $vf7, $vf3x\n"
                     "sqc2 $vf8, 0x0(%1)\n"
                     "sqc2 $vf9, 0x10(%1)\n"
                     "sqc2 $vf10, 0x20(%1)\n"
                     "sqc2 $vf11, 0x30(%1)"
                     : "=&r"(temp)
                     : "r"(this), "f"(scale)
                     : "memory");
    }

    // SSX 3's rotations. In line in func_00202B00 (setRotation, rotate) and solveTwoBoneIK (setRotation, preRotate).
    void setRotation(const t4Vector& axis, float angle);
    void rotate(const t4Vector& axis, float angle);
    void preRotate(const t4Vector& axis, float angle); // keeps the translation

    // The translation, by value (SSX 3's; in line in cPS2GraphicsMan::RenderModel).
    t4Vector getOffset() const
    {
        t4Vector offset;
        offset.Quad = Rows[3].Quad;
        return offset;
    }

    // Replaces the translation (t4mat::setOffset in the PSP build). In line in cBoarder::func_00129628.
    void setOffset(const t4Vector& offset) { Rows[3].Quad = offset.Quad; }

    // The first row, by value (SSX 3's name and form).
    t4Vector getXAxis() const
    {
        t4Vector axis;
        axis.Quad = Rows[0].Quad;
        return axis;
    }

    t4Vector getYAxis() const
    {
        t4Vector axis;
        axis.Quad = Rows[1].Quad;
        return axis;
    }

    t4Vector getZAxis() const
    {
        t4Vector axis;
        axis.Quad = Rows[2].Quad;
        return axis;
    }

    // The sum, element by element. The instructions are Tricky's own (GenerateBlendedMatrices, 0x1E7AC0, in
    // render/ps2graphicsman).
    t4Matrix operator+(const t4Matrix& other) const
    {
        t4Matrix result;
        asm volatile("lqc2 $vf1, 0x0(%1)\n"
                     "lqc2 $vf2, 0x10(%1)\n"
                     "lqc2 $vf3, 0x20(%1)\n"
                     "lqc2 $vf4, 0x30(%1)\n"
                     "lqc2 $vf5, 0x0(%2)\n"
                     "lqc2 $vf6, 0x10(%2)\n"
                     "lqc2 $vf7, 0x20(%2)\n"
                     "lqc2 $vf8, 0x30(%2)\n"
                     "vadd.xyzw $vf1, $vf1, $vf5\n"
                     "vadd.xyzw $vf2, $vf2, $vf6\n"
                     "vadd.xyzw $vf3, $vf3, $vf7\n"
                     "vadd.xyzw $vf4, $vf4, $vf8\n"
                     "sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)"
                     :
                     : "r"(&result), "r"(this), "r"(&other)
                     : "memory");
        return result;
    }

    // Moves the last row to this * v (PSP name).
    void translate(const t4Vector& v)
    {
        asm volatile("lqc2 $vf4, 0x0(%0)\n"
                     "lqc2 $vf5, 0x10(%0)\n"
                     "lqc2 $vf6, 0x20(%0)\n"
                     "lqc2 $vf7, 0x30(%0)\n"
                     "lqc2 $vf8, %1\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "sqc2 $vf12, 0x30(%0)"
                     :
                     : "r"(this), "m"(v)
                     : "memory");
    }

    // Each row scaled by one component of s: row 0 by s.x, row 1 by s.y, row 2 by s.z, row 3 by s.w
    // (t4mat::scale(const t4vect&) const in the PSP build).
    t4Matrix scale(const t4Vector& s) const
    {
        t4Matrix result;
        asm volatile("lqc2 $vf1, %0\n"
                     "lqc2 $vf4, 0x0(%1)\n"
                     "lqc2 $vf5, 0x10(%1)\n"
                     "lqc2 $vf6, 0x20(%1)\n"
                     "lqc2 $vf7, 0x30(%1)\n"
                     "vmulx.xyzw $vf8, $vf4, $vf1x\n"
                     "vmuly.xyzw $vf9, $vf5, $vf1y\n"
                     "vmulz.xyzw $vf10, $vf6, $vf1z\n"
                     "vmulw.xyzw $vf11, $vf7, $vf1w\n"
                     "sqc2 $vf8, 0x0(%2)\n"
                     "sqc2 $vf9, 0x10(%2)\n"
                     "sqc2 $vf10, 0x20(%2)\n"
                     "sqc2 $vf11, 0x30(%2)"
                     :
                     : "o"(s), "r"(this), "r"(&result)
                     : "memory");
        return result;
    }

    // Transposes the matrix in place with the EE's 128-bit MMI word interleaves (PSP name; the body
    // is SSX 3's, from its include/vector.h).
    void transpose()
    {
        int row0, row1, row2, row3, lo01, hi01, lo23, hi23;
        asm volatile("lq %0, 0x0(%8)\n"
                     "lq %1, 0x10(%8)\n"
                     "lq %2, 0x20(%8)\n"
                     "lq %3, 0x30(%8)\n"
                     "pextlw %4, %1, %0\n"
                     "pextuw %5, %1, %0\n"
                     "pextlw %6, %3, %2\n"
                     "pextuw %7, %3, %2\n"
                     "pcpyld %0, %6, %4\n"
                     "pcpyud %1, %4, %6\n"
                     "pcpyld %2, %7, %5\n"
                     "pcpyud %3, %5, %7\n"
                     "sq %0, 0x0(%8)\n"
                     "sq %1, 0x10(%8)\n"
                     "sq %2, 0x20(%8)\n"
                     "sq %3, 0x30(%8)"
                     : "=&r"(row0), "=&r"(row1), "=&r"(row2), "=&r"(row3), "=&r"(lo01), "=&r"(hi01), "=&r"(lo23),
                       "=&r"(hi23)
                     : "r"(this)
                     : "memory");
    }

    // Inverts a matrix whose first three rows are a rotation: the rotation's transpose, and the offset through it (PSP name:
    // `void t4mat::transposeInverse()`, in the debug build's type information).
    inline void transposeInverse();

    static const t4Matrix Identity; // PSP name
};

inline t4Vector operator*(const t4Matrix& m, const t4Vector& v);
// Defined before the operator it uses, so that GCC keeps a real call to that one, as retail has in all three units that use
// this (the first copy of the operator is 0x178078).
inline void t4Matrix::transposeInverse()
{
    float swap = Rows[0].Vector.Y;
    Rows[0].Vector.Y = Rows[1].Vector.X;
    Rows[1].Vector.X = swap;
    swap = Rows[0].Vector.Z;
    Rows[0].Vector.Z = Rows[2].Vector.X;
    Rows[2].Vector.X = swap;
    swap = Rows[1].Vector.Z;
    Rows[1].Vector.Z = Rows[2].Vector.Y;
    Rows[2].Vector.Y = swap;
    t4Vector position = -1.0f * getOffset();
    position.Vector.W = 0.0f;
    position = *this * position;
    position.Vector.W = 1.0f;
    setOffset(position);
}

// A vector through a matrix: m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3] * v.w. SSX 3's loads the vector before the
// matrix; all of Tricky's load it after.
// As in SSX 3, the compiler only gets the matrix's address, so it isn't told that the asm reads the matrix: check a
// caller that fills a local matrix just before. An "m"(m) input would tell it, but costs cPS2GraphicsMan's
// DrawString3D functions their match.
inline t4Vector operator*(const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    asm("lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, %2\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
        "sqc2 $vf12, %0"
        : "=m"(result)
        : "r"(&m), "o"(v));
    return result;
}

// SSX 3's (from its bxshadow.cpp): v times the matrix's columns.
inline t4Vector transform(const t4Matrix& m, const t4Vector& v)
{
    return t4Vector(v.Vector.X * m.Rows[0].Vector.X + v.Vector.Y * m.Rows[0].Vector.Y +
                        v.Vector.Z * m.Rows[0].Vector.Z + v.Vector.W * m.Rows[0].Vector.W,
                    v.Vector.X * m.Rows[1].Vector.X + v.Vector.Y * m.Rows[1].Vector.Y +
                        v.Vector.Z * m.Rows[1].Vector.Z + v.Vector.W * m.Rows[1].Vector.W,
                    v.Vector.X * m.Rows[2].Vector.X + v.Vector.Y * m.Rows[2].Vector.Y +
                        v.Vector.Z * m.Rows[2].Vector.Z + v.Vector.W * m.Rows[2].Vector.W,
                    v.Vector.X * m.Rows[3].Vector.X + v.Vector.Y * m.Rows[3].Vector.Y +
                        v.Vector.Z * m.Rows[3].Vector.Z + v.Vector.W * m.Rows[3].Vector.W);
}

void fSinCos(float angle, float* sine, float* cosine);

inline void t4Matrix::setRotation(const t4Vector& axis, float angle)
{
    float s;
    float c;
    fSinCos(angle, &s, &c);
    float t = 1.0f - c;
    float tx = t * axis.Vector.X;
    float ty = t * axis.Vector.Y;
    float tz = t * axis.Vector.Z;
    float sx = s * axis.Vector.X;
    float sy = s * axis.Vector.Y;
    float sz = s * axis.Vector.Z;
    Rows[0].Vector.X = tx * axis.Vector.X + c;
    Rows[1].Vector.X = tx * axis.Vector.Y + sz;
    Rows[2].Vector.X = tx * axis.Vector.Z - sy;
    Rows[3].Vector.X = 0.0f;
    Rows[0].Vector.Y = ty * axis.Vector.X - sz;
    Rows[1].Vector.Y = ty * axis.Vector.Y + c;
    Rows[2].Vector.Y = ty * axis.Vector.Z + sx;
    Rows[3].Vector.Y = 0.0f;
    Rows[0].Vector.Z = tz * axis.Vector.X + sy;
    Rows[1].Vector.Z = tz * axis.Vector.Y - sx;
    Rows[2].Vector.Z = tz * axis.Vector.Z + c;
    Rows[3].Vector.Z = 0.0f;
    Rows[0].Vector.W = 0.0f;
    Rows[1].Vector.W = 0.0f;
    Rows[2].Vector.W = 0.0f;
    Rows[3].Vector.W = 1.0f;
}

inline void t4Matrix::rotate(const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    rotation.setRotation(axis, angle);
    *this *= rotation;
}

inline void t4Matrix::preRotate(const t4Vector& axis, float angle)
{
    t4Matrix old(*this);
    t4Vector offset = old.getOffset();
    t4Vector origin(0.0f, 0.0f, 0.0f, 1.0f);
    old.Rows[3].Quad = origin.Quad;
    setRotation(axis, angle);
    Rows[3].Quad = offset.Quad;
    *this *= old;
}

// Descriptive name: a transform's position. An inline of the original, inferred: by value through a local, which is why
// func_00199320 and cBoarderSphereTree::Update store the copy twice (Update is at 91% with the row copied directly).
inline t4Vector getMatrixPosition(const t4Matrix& m)
{
    t4Vector position = m.Rows[3];
    return position;
}

#endif /* MATH_MATRIX_H */
