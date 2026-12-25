#include "common.h"
#include "bx/core/hashname.h"

INCLUDE_ASM("bx/core/hashname", bxPjwHash__FPUiPc);
#ifdef SKIP_ASM
u32 bxPjwHash(u32* out, char* str)
{
    u32 hash = 0;
    u32 topBits;

    while (*str) {
        hash = (hash << 4) + *str++;
        if ((topBits = hash & 0xF0000000) != 0) {
            hash = hash ^ (topBits >> 23) ^ topBits;
        }
    }
    *out = hash;
    return hash;
}
#endif

INCLUDE_ASM("bx/core/hashname", bxStringHash__FPc);
#ifdef SKIP_ASM
u32 bxStringHash(char* name)
{
    u32 hash;
    return bxPjwHash(&hash, name);
}
#endif
