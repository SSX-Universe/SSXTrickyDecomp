#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sover", SNDover);
#ifdef SKIP_ASM
int SNDover(int handle)
{
    return SNDVOICEI_get(handle) < 0;
}
#endif
