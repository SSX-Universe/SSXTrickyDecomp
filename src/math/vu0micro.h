#ifndef MATH_VU0MICRO_H
#define MATH_VU0MICRO_H

#include "math/matrix.h"

// EA's hand-written VU0 sequences: calls of microprograms, and the graphics manager's projections. The plain vector and
// matrix operators are in math/vector.h and math/matrix.h.
//
// A call of a microprogram loads its arguments into fixed vf registers, puts the subroutine's address / 8 in vi27, starts
// it with vcallmsr and reads the results from vi registers. The entry symbols are addresses in VU0's own memory.
//
// Only vu0ProjectToScreen tells the compiler that it reads the matrix (doc/problematic_functions.md, "The inline
// functions of src/math"): pass a member or a reference parameter, never a local that was just written.

extern char D_320[]; // clips a box

// Descriptive name: clips the box min..max through the matrix. In: vf15 = min, vf16 = max, vf10-vf13 = the rows.
// Out: vi1 and vi2 (ClipBoundBox returns 1 when vi2 is set, else 2 when vi1 is set, else 0).
inline void vu0ClipBox(const t4Vector& min, const t4Vector& max, const t4Matrix& m, int& vi1, int& vi2)
{
    unsigned int entry = reinterpret_cast<unsigned int>(D_320) >> 3;
    int out1;
    int out2;
    asm volatile("lqc2 $vf15, %2\n"
                 "lqc2 $vf16, %3\n"
                 "lqc2 $vf10, 0x0(%4)\n"
                 "lqc2 $vf11, 0x10(%4)\n"
                 "lqc2 $vf12, 0x20(%4)\n"
                 "lqc2 $vf13, 0x30(%4)\n"
                 "ctc2.ni %5, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27\n"
                 "cfc2.i %0, $vi1\n"
                 "cfc2.ni %1, $vi2"
                 : "=&r"(out1), "=r"(out2)
                 : "m"(min), "m"(max), "r"(&m), "r"(entry));
    vi1 = out1;
    vi2 = out2;
}

extern char D_570[]; // tests a point against a triangle

// Descriptive name: whether the point is inside the triangle. In: vf10-vf12 = the corners, vf13 = the point.
// Out: vi2 (nonzero = inside). The entry is a signed int here: retail shifts it with sra.
inline int vu0IsPointInTriangle(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point)
{
    int entry = reinterpret_cast<int>(D_570) >> 3;
    int result;
    asm volatile("lqc2 $vf10, %1\n"
                 "lqc2 $vf11, %2\n"
                 "lqc2 $vf12, %3\n"
                 "lqc2 $vf13, %4\n"
                 "ctc2.ni %5, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27\n"
                 "cfc2.i %0, $vi2"
                 : "=r"(result)
                 : "m"(a), "m"(b), "m"(c), "m"(point), "r"(entry));
    return result;
}

// Descriptive name: the point through the matrix, before the divide.
inline t4Vector vu0ProjectToClip(const t4Vector& v, const t4Matrix& m)
{
    t4Vector result;
    asm volatile("lqc2 $vf10, %1\n"
                 "lqc2 $vf1, 0x0(%2)\n"
                 "lqc2 $vf2, 0x10(%2)\n"
                 "lqc2 $vf3, 0x20(%2)\n"
                 "lqc2 $vf4, 0x30(%2)\n"
                 "vmulax.xyzw ACC, $vf1, $vf10x\n"
                 "vmadday.xyzw ACC, $vf2, $vf10y\n"
                 "vmaddaz.xyzw ACC, $vf3, $vf10z\n"
                 "vmaddw.xyzw $vf11, $vf4, $vf10w\n"
                 "sqc2 $vf11, %0"
                 : "=m"(result)
                 : "m"(v), "r"(&m));
    return result;
}

// Descriptive name: the point through the matrix, divided by w, then scaled and offset to the screen.
inline t4Vector vu0ProjectToScreen(const t4Vector& v, const t4Matrix& m, const t4Vector& scale, const t4Vector& offset)
{
    t4Vector result;
    asm volatile("lqc2 $vf10, %1\n"
                 "lqc2 $vf1, 0x0(%2)\n"
                 "lqc2 $vf2, 0x10(%2)\n"
                 "lqc2 $vf3, 0x20(%2)\n"
                 "lqc2 $vf4, 0x30(%2)\n"
                 "lqc2 $vf5, %3\n"
                 "lqc2 $vf6, %4\n"
                 "vmulax.xyzw ACC, $vf1, $vf10x\n"
                 "vmadday.xyzw ACC, $vf2, $vf10y\n"
                 "vmaddaz.xyzw ACC, $vf3, $vf10z\n"
                 "vmaddw.xyzw $vf11, $vf4, $vf10w\n"
                 "vdiv Q, $vf0w, $vf11w\n"
                 "vwaitq\n"
                 "vmulq.xyzw $vf12, $vf11, Q\n"
                 "vmula.xyzw ACC, $vf5, $vf12\n"
                 "vmaddw.xyzw $vf13, $vf6, $vf0w\n"
                 "sqc2 $vf13, %0"
                 : "=m"(result)
                 : "m"(v), "r"(&m), "m"(scale), "m"(offset), "m"(m));
    return result;
}

// Descriptive name: the depth sort key of a point: its w after the matrix, times range.w, clamped to 0..range.x and
// made whole.
inline int vu0CalcSortZ(const t4Vector& point, const t4Matrix& m, const t4Vector& range)
{
    int sortZ;
    asm volatile("lqc2 $vf5, %3\n"
                 "lqc2 $vf10, %1\n"
                 "lqc2 $vf1, 0x0(%2)\n"
                 "lqc2 $vf2, 0x10(%2)\n"
                 "lqc2 $vf3, 0x20(%2)\n"
                 "lqc2 $vf4, 0x30(%2)\n"
                 "vmulax.xyzw ACC, $vf1, $vf10x\n"
                 "vmadday.xyzw ACC, $vf2, $vf10y\n"
                 "vmaddaz.xyzw ACC, $vf3, $vf10z\n"
                 "vmaddw.xyzw $vf11, $vf4, $vf10w\n"
                 "vmulw.w $vf11, $vf11, $vf5w\n"
                 "vmaxx.w $vf11, $vf11, $vf0x\n"
                 "vminix.w $vf11, $vf11, $vf5x\n"
                 "vftoi0.xyzw $vf11, $vf11\n"
                 "vmtir $vi1, $vf11w\n"
                 "cfc2.ni %0, $vi1"
                 : "=&r"(sortZ)
                 : "m"(point), "r"(&m), "m"(range));
    return sortZ;
}

#endif /* MATH_VU0MICRO_H */
