#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinitut", MIXI_initunpackmt);
#ifdef SKIP_ASM
void MIXI_initunpackmt(void)
{
    sndmix.filterunpackinit[UNPACK_MICROTALK + UNPACK_WHOLE] = SFILTER_unpackmtfinit;
    sndmix.filterunpacksize[UNPACK_MICROTALK + UNPACK_WHOLE] = sizeof(UNPACKMTFSTATE);
    sndmix.filterunpackinit[UNPACK_MICROTALK + UNPACK_PACKETS] = SFILTER_unpackmtpfinit;
    sndmix.filterunpacksize[UNPACK_MICROTALK + UNPACK_PACKETS] = sizeof(UNPACKMTPFSTATE);
}
#endif

INCLUDE_ASM("snd/mix/sinitut", SFILTER_unpackgetframemtf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframemtf(void* pstate)
{
    return static_cast<UNPACKMTFSTATE*>(pstate)->curframe;
}
#endif
