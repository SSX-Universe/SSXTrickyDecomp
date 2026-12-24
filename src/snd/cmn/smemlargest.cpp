#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/smemlargest", SNDmemlargest);
#ifdef SKIP_ASM
int SNDmemlargest(int* address)
{
    return SNDDRV_memlargest(address);
}
#endif
