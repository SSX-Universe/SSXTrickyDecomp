// DTSENC_transform7 (0x2D9E90, w16), matching version, for src/snd/ps2/dtsencoder.cpp: with a goto the loop's top isn't
// aligned to 8 bytes, as in retail. GCC aligns every real loop.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform7);
#ifdef SKIP_ASM
// Descriptive names, for the vu0 steps below.
static inline void vu0LoadTwiddles15and16(const void* p)
{
    __asm__ volatile(
        "lqc2       $vf15, 0x0(%0)\n"
        "lqc2       $vf16, 0x10(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0AddSubRows1to4Head(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf3\n"
        "vadd.xyzw  $vf10, $vf2, $vf4\n"
        "vsub.xyzw  $vf11, $vf4, $vf2\n"
        "vsub.xyzw  $vf12, $vf3, $vf1\n");
}

static inline void vu0ScaleHeadLanes(void)
{
    __asm__ volatile(
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n"
        "vmulx.xyzw $vf7, $vf7, $vf16x\n"
        "vmuly.xyzw $vf8, $vf8, $vf16y\n");
}

static inline void vu0StoreResults4(void* p)
{
    __asm__ volatile(
        "sqc2       $vf9, 0x0(%0)\n"
        "sqc2       $vf10, 0x10(%0)\n"
        "sqc2       $vf11, 0x20(%0)\n"
        "sqc2       $vf12, 0x30(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0AddSubRows5to8(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf5, $vf7\n"
        "vadd.xyzw  $vf10, $vf6, $vf8\n"
        "vsub.xyzw  $vf11, $vf6, $vf8\n"
        "vsub.xyzw  $vf12, $vf5, $vf7\n");
}

static inline void vu0StoreResults5and6(void* p)
{
    __asm__ volatile(
        "sqc2       $vf9, 0x40(%0)\n"
        "sqc2       $vf10, 0x50(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreV11At60(void* p)
{
    __asm__ volatile("sqc2       $vf11, 0x60(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0StoreV12At70(void* p)
{
    __asm__ volatile("sqc2       $vf12, 0x70(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleLoopRows(void)
{
    __asm__ volatile(
        "vmulx.xyzw $vf3, $vf3, $vf16x\n"
        "vmuly.xyzw $vf4, $vf4, $vf16y\n"
        "vmulx.xyzw $vf7, $vf7, $vf16x\n"
        "vmuly.xyzw $vf8, $vf8, $vf16y\n");
}

static inline void vu0AddSubRows1to4Loop(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf3\n"
        "vadd.xyzw  $vf10, $vf2, $vf4\n"
        "vsub.xyzw  $vf11, $vf2, $vf4\n"
        "vsub.xyzw  $vf12, $vf1, $vf3\n");
}

// Sums and differences of rows, scaled by two rows of the table, over four blocks of eight.
void DTSENC_transform7(char* src, void* table, char* dst)
{
    int i;

    vu0LoadTwiddles15and16(table);
    vu0LoadRows1to8(src);
    vu0AddSubRows1to4Head();
    vu0ScaleHeadLanes();
    vu0StoreResults4(dst);
    vu0AddSubRows5to8();
    vu0StoreResults5and6(dst);
    i = 3;
    vu0StoreV11At60(dst);
    src += 0x80;
    vu0StoreV12At70(dst);
    dst += 0x80;
top:
    {
        vu0LoadRows1to8(src);
        vu0ScaleLoopRows();
        vu0AddSubRows1to4Loop();
        vu0StoreResults4(dst);
        vu0AddSubRows5to8();
        vu0StoreResults5and6(dst);
        i--;
        vu0StoreV11At60(dst);
        src += 0x80;
        vu0StoreV12At70(dst);
        dst += 0x80;
    }
    if (i != 0) {
        goto top;
    }
}
#endif
