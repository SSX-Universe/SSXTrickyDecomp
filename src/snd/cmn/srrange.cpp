#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/srrange", randrange__Fi);
#ifdef SKIP_ASM
// 89.1%, see doc/problematic_functions.md
// A random number from -range to range; range is clamped to 0..0x10000.
int randrange(int range)
{
    if (range > 0x10000) {
        range = 0x10000;
    } else if (range < 0) {
        range = 0;
    }
    return ((int)((iSNDrandom() & 0x7FFF) - 0x4000) * range) >> 14;
}
#endif
