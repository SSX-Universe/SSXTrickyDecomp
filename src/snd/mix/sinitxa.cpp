#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinitxa", MIXI_initunpackxa);
#ifdef SKIP_ASM
void MIXI_initunpackxa(void)
{
    sndmix.filterunpackinit[UNPACK_XA + UNPACK_WHOLE] = SFILTER_unpackxafinit;
    sndmix.filterunpacksize[UNPACK_XA + UNPACK_WHOLE] = sizeof(UNPACKXAFSTATE);
    sndmix.filterunpacksize[UNPACK_XA + UNPACK_LOOPED] = sizeof(UNPACKXALFSTATE);
    sndmix.filterunpackinit[UNPACK_XA + UNPACK_LOOPED] = SFILTER_unpackxalfinit;
    sndmix.filterunpackinit[UNPACK_XA + UNPACK_PACKETS] = SFILTER_unpackxapfinit;
    sndmix.filterunpacksize[UNPACK_XA + UNPACK_PACKETS] = sizeof(UNPACKXAPFSTATE);
}
#endif
