#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snddrv.h"
#endif

INCLUDE_ASM("_Unknown/tu_002D0A80", SNDmemlimits);
#ifdef SKIP_ASM
int SNDmemlimits(int low, int high)
{
    return SNDPLATFORM_memlimits(low, high);
}
#endif

INCLUDE_ASM("_Unknown/tu_002D0A80", SNDmemlargest);
#ifdef SKIP_ASM
int SNDmemlargest(int* address)
{
    return SNDDRV_memlargest(address);
}
#endif
