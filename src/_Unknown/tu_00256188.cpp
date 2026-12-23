#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00256188.h"
#include "ai/ai.h"
#include "eekernel.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_00256188__12cAIUnknown24);

INCLUDE_ASM("_Unknown/tu_00256188", func_002575B0__12cAIUnknown24);
#ifdef SKIP_ASM
void cAIUnknown24::func_002575B0()
{
}
#endif

#ifdef SKIP_ASM
// The VU0 microprogram chains.
extern char D_0031CAC0[];
extern char D_0031D1D0[];
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_002575B8__14cUnknown346480);
#ifdef SKIP_ASM
void cUnknown346480::func_002575B8()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(D_0031CAC0);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_00257630__14cUnknown346480);
#ifdef SKIP_ASM
void cUnknown346480::func_00257630()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(D_0031D1D0);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_002576A8__14cUnknown346480PC8t4Matrix);
#ifdef SKIP_ASM
// 93.3%, see doc/problematic_functions.md
// EA hand-written VU0 code (SSX 3 has the same function).
void cUnknown346480::func_002576A8(const t4Matrix* basis)
{
    asm volatile(".set push\n"
                 ".set noreorder\n"
                 "lqc2 $vf1, 0x0(%0)\n"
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
                 "vcallmsr $vi27\n"
                 ".set pop"
                 :
                 : "r"(basis)
                 : "$2", "memory");
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_00257708__14cUnknown346480P8t4Vector);
#ifdef SKIP_ASM
void cUnknown346480::func_00257708(t4Vector* dest)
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

INCLUDE_ASM("_Unknown/tu_00256188", func_00257780__14cUnknown346480);
#ifdef SKIP_ASM
// EA hand-written VU0 code: cfc2.i waits for the microprogram.
int cUnknown346480::func_00257780()
{
    int vi1;
    asm volatile("cfc2.i %0, $vi1" : "=r"(vi1));
    return vi1;
}
#endif

#ifdef SKIP_ASM
cUnknown346480 D_00346480;
#endif

INCLUDE_ASM("_Unknown/tu_00256188", _GLOBAL_$D$func_002575B8__14cUnknown346480);

INCLUDE_ASM("_Unknown/tu_00256188", _GLOBAL_$I$func_002575B8__14cUnknown346480);

INCLUDE_ASM("_Unknown/tu_00256188", _$_14cUnknown346480);
#ifdef SKIP_ASM
cUnknown346480::~cUnknown346480()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_002577D0__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_002577D0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
