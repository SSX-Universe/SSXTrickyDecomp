#include "common.h"
#include "util/huff.h"

INCLUDE_ASM("util/huffread", func_00240EF8__FPCUcPUc);

INCLUDE_ASM("util/huffread", func_00241BB8);

INCLUDE_ASM("util/huffread", func_00241CF0__FPCUci);
#ifdef SKIP_ASM
// Reads an n-byte big-endian number.
unsigned int func_00241CF0(const unsigned char* p, int n)
{
    unsigned int value = 0;
    while (n--) {
        value = (value << 8) + *p++;
    }
    return value;
}
#endif

INCLUDE_ASM("util/huffread", func_00241D28__FPCUc);
#ifdef SKIP_ASM
// Tests the two-byte signature: 0x30FB..0x35FB gives 100.
int func_00241D28(const unsigned char* p)
{
    int result = 0;
    if (func_00241CF0(p, 2) == 0x30FB || func_00241CF0(p, 2) == 0x31FB || func_00241CF0(p, 2) == 0x32FB
        || func_00241CF0(p, 2) == 0x33FB || func_00241CF0(p, 2) == 0x34FB || func_00241CF0(p, 2) == 0x35FB) {
        result = 100;
    }
    return result;
}
#endif

INCLUDE_ASM("util/huffread", func_00241DD8__FPCUc);
#ifdef SKIP_ASM
// Reads the size field of a packed header: three bytes after the flags, or after the extra size when bit 8 is set.
unsigned int func_00241DD8(const unsigned char* p)
{
    unsigned int size;
    if (func_00241CF0(p, 2) & 0x100) {
        size = func_00241CF0(p + 5, 3);
    } else {
        size = func_00241CF0(p + 2, 3);
    }
    return size;
}
#endif

INCLUDE_ASM("util/huffread", func_00241E28__FPCUciPUc);
#ifdef SKIP_ASM
int func_00241E28(const unsigned char* src, int unused, unsigned char* dst)
{
    return func_00240EF8(src, dst);
}
#endif
