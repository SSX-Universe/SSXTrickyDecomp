#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinit16", MIXI_initunpack16);
#ifdef SKIP_ASM
void MIXI_initunpack16(void)
{
    sndmix.filterunpackinit[3] = SFILTER_unpackfinit;
    sndmix.filterunpacksize[3] = 0x20;
    sndmix.filterunpackinit[4] = SFILTER_unpacklfinit;
    sndmix.filterunpacksize[4] = 0x24;
    sndmix.filterunpackinit[5] = SFILTER_unpackpfinit;
    sndmix.filterunpacksize[5] = 0x28;
}
#endif
