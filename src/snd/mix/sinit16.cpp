#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinit16", MIXI_initunpack16);
#ifdef SKIP_ASM
void MIXI_initunpack16(void)
{
    sndmix.filterunpackinit[UNPACK_16BIT + UNPACK_WHOLE] = SFILTER_unpackfinit;
    sndmix.filterunpacksize[UNPACK_16BIT + UNPACK_WHOLE] = sizeof(UNPACKFSTATE);
    sndmix.filterunpackinit[UNPACK_16BIT + UNPACK_LOOPED] = SFILTER_unpacklfinit;
    sndmix.filterunpacksize[UNPACK_16BIT + UNPACK_LOOPED] = sizeof(UNPACKLFSTATE);
    sndmix.filterunpackinit[UNPACK_16BIT + UNPACK_PACKETS] = SFILTER_unpackpfinit;
    sndmix.filterunpacksize[UNPACK_16BIT + UNPACK_PACKETS] = sizeof(UNPACKPFSTATE);
}
#endif
