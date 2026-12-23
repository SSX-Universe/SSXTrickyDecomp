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

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("shape/cmn/shplongname", func_002C2660);
