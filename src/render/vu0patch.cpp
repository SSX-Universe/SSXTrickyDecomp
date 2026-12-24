#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
// Retail's file has the course data's header: its .rodata is the type names of these classes.
#include "object/objunknown346488.h"
#include "render/vu0patch.h"
#include "eekernel.h"
#include "realmem.h"
#endif

#ifdef SKIP_ASM
// The VU0 microprogram chains.
// Descriptive name: the DMA chain with VU0's first microprograms.
extern char gVu0ProgramChainA[];
// Descriptive name: the DMA chain with VU0's second microprograms.
extern char gVu0ProgramChainB[];
#endif

INCLUDE_ASM("render/vu0patch", UploadProgramChainA__17cPatchTessellator);
#ifdef SKIP_ASM
void cPatchTessellator::UploadProgramChainA()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(gVu0ProgramChainA);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("render/vu0patch", UploadProgramChainB__17cPatchTessellator);
#ifdef SKIP_ASM
void cPatchTessellator::UploadProgramChainB()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(gVu0ProgramChainB);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("render/vu0patch", LoadBasis__17cPatchTessellatorPC8t4Matrix);
#ifdef SKIP_ASM
// EA hand-written VU0 code (SSX 3 has the same function).
void cPatchTessellator::LoadBasis(const t4Matrix* basis)
{
    asm volatile("lqc2 $vf1, 0x0(%0)\n"
                 "lqc2 $vf2, 0x10(%0)\n"
                 "lqc2 $vf3, 0x20(%0)\n"
                 "lqc2 $vf4, 0x30(%0)\n"
                 "lqc2 $vf5, 0x40(%0)\n"
                 "lqc2 $vf6, 0x50(%0)\n"
                 "lqc2 $vf7, 0x60(%0)\n"
                 "lqc2 $vf8, 0x70(%0)\n"
                 "lqc2 $vf9, 0x80(%0)\n"
                 "lqc2 $vf10, 0x90(%0)\n"
                 "lqc2 $vf11, 0xA0(%0)\n"
                 "lqc2 $vf12, 0xB0(%0)\n"
                 "lqc2 $vf13, 0xC0(%0)\n"
                 "lqc2 $vf14, 0xD0(%0)\n"
                 "lqc2 $vf15, 0xE0(%0)\n"
                 "lqc2 $vf16, 0xF0(%0)\n"
                 "lui $2, 0\n"
                 "addiu $2, $2, 0\n"
                 "srl $2, $2, 3\n"
                 "ctc2.ni $2, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27"
                 :
                 : "r"(basis)
                 : "$2", "memory");
}
#endif

INCLUDE_ASM("render/vu0patch", ReadResults__17cPatchTessellatorP8t4Vector);
#ifdef SKIP_ASM
void cPatchTessellator::ReadResults(t4Vector* dest)
{
    const t4Vector* src = reinterpret_cast<const t4Vector*>(0x11004200);
    for (int i = 9; i >= 0; i--) {
        dest[0] = src[0];
        dest[1] = src[1];
        dest[2] = src[2];
        dest[3] = src[3];
        dest[4] = src[4];
        dest[5] = src[5];
        dest[6] = src[6];
        dest[7] = src[7];
        dest[8] = src[8];
        dest[9] = src[9];
        src += 10;
        dest += 10;
    }
}
#endif

INCLUDE_ASM("render/vu0patch", GetVi1__17cPatchTessellator);
#ifdef SKIP_ASM
// EA hand-written VU0 code: cfc2.i waits for the microprogram.
int cPatchTessellator::GetVi1()
{
    int vi1;
    asm volatile("cfc2.i %0, $vi1" : "=r"(vi1));
    return vi1;
}
#endif

#ifdef SKIP_ASM
cPatchTessellator gPatchTessellator;
#endif

INCLUDE_ASM("render/vu0patch", _GLOBAL_$D$UploadProgramChainA__17cPatchTessellator);

INCLUDE_ASM("render/vu0patch", _GLOBAL_$I$UploadProgramChainA__17cPatchTessellator);

INCLUDE_ASM("render/vu0patch", _$_17cPatchTessellator);

INCLUDE_ASM("render/vu0patch", func_002577D0__FPv);

INCLUDE_RODATA("render/vu0patch", D_003A7798);
