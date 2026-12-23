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
            if (*reinterpret_cast<const unsigned char*>(shape) == 0x70) {
                return const_cast<char*>(reinterpret_cast<const char*>(shape) + 4);
            }
            if (shape->Unknown00 & 0xFFFFFF00) {
                shape = reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + (shape->Unknown00 >> 8));
            } else {
                shape = 0;
            }
        } while (shape != 0);
    }
    return 0;
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("shape/cmn/shplongname", func_002C2660);
