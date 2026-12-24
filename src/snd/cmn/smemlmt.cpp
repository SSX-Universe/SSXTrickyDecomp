#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/smemlmt", SNDmemlimits);
#ifdef SKIP_ASM
int SNDmemlimits(int low, int high)
{
    return SNDPLATFORM_memlimits(low, high);
}
#endif
