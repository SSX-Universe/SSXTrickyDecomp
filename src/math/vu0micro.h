#ifndef MATH_VU0MICRO_H
#define MATH_VU0MICRO_H

#include "math/matrix.h"

// EA's hand-written VU0 sequences: microprogram calls and the graphics manager's projections, after SSX 3's
// vu0micro.h and ps2graphicsman. The compiler can't generate them (fixed vf registers, vcallmsr, vdiv on VU0), so they
// were inline asm in the original too; that is a reasoned guess, no source or symbol confirms it. One small helper per
// sequence, the code around it stays C++. Plain vector and matrix operators are in math/vector.h and math/matrix.h.
//
// The matrix goes in by address, as in SSX 3's helpers, so the compiler isn't told that the asm reads its contents.
// vu0ProjectToScreen also takes it as an "m" input, which says so. The other three can't: retail reuses the register
// the address came from, and with the extra input ProjectToClip and ClipBoxToGuardBand don't; in vu0CalcSortZ it's one more
// use of the graphics manager, which swaps two registers in cPS2FogVolume::unknownSlot3. All four are
// volatile, and their callers pass a member or their own reference parameter, never a local that was just written.
//
// A microprogram call loads its arguments into fixed vf registers, puts the subroutine's address / 8 in vi27, starts it
// with vcallmsr and reads the results from vi registers. The entry symbols are VU0 micro memory byte addresses, not EE
// data, and differ from SSX 3's (its box clip is at 0x570).

extern char D_320[]; // clips a box (vu0Micro320)

// Descriptive name. Micro subroutine 0x320 (at 0x0031CE18 in .vutext, in the program 0x0031CAC0 loads): clips the box
// min..max through the matrix. In: vf15 = min, vf16 = max, vf10-vf13 = the rows.
// Out: vi1 and vi2 (ClipBoundBox returns 1 when vi2 is set, else 2 when vi1 is set, else 0).
inline void vu0Micro320(const t4Vector& min, const t4Vector& max, const t4Matrix& m, int& vi1, int& vi2)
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

extern char D_570[]; // tests a point against a triangle (vu0Micro570)

// Descriptive name. Micro subroutine 0x570 (another program than the box clip at SSX 3's 0x570; SSX 3 has this one at
// 0x6E0): the point-in-triangle test behind gIsPointInsideTri. In: vf10-vf12 = the corners, vf13 = the point.
// Out: vi2 (nonzero = inside). The entry is a signed int here: retail shifts it with sra.
inline int vu0Micro570(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point)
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
