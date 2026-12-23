#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/shplongname", SHAPE_longname);
#ifdef SKIP_ASM
char* SHAPE_longname(const SHAPE* shape)
{
    if (shape != 0) {
        do {
            if (shape->type == 0x70) {
                return const_cast<char*>(reinterpret_cast<const char*>(shape) + 4);
            }
            int header = *reinterpret_cast<const int*>(shape); // type and next in one word
            if (header & 0xFFFFFF00) {
                shape = reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + (header >> 8));
            } else {
                shape = 0;
            }
        } while (shape != 0);
    }
    return 0;
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("shape/cmn/shplongname", func_002C2660);
#ifdef SKIP_ASM
// The number of images in a shape file. Hand-written: GCC would load the count in the delay slot of the return.
int func_002C2660(const void* file)
{
    int count;
    __asm__ volatile("lw %0, 0x8(%1)\n" : "=r"(count) : "r"(file));
    return count;
}
#endif
