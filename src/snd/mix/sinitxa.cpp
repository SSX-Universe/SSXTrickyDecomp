#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinitxa", MIXI_initunpackxa);
#ifdef SKIP_ASM
void MIXI_initunpackxa(void)
{
    sndmix.filterunpackinit[6] = SFILTER_unpackxafinit;
    sndmix.filterunpacksize[6] = 0x6C;
    sndmix.filterunpacksize[7] = 0xB4;
    sndmix.filterunpackinit[7] = SFILTER_unpackxalfinit;
    sndmix.filterunpackinit[8] = SFILTER_unpackxapfinit;
    sndmix.filterunpacksize[8] = 0x74;
}
#endif
