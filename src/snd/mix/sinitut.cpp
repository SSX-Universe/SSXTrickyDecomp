#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinitut", MIXI_initunpackmt);
#ifdef SKIP_ASM
void MIXI_initunpackmt(void)
{
    sndmix.filterunpackinit[9] = SFILTER_unpackmtfinit;
    sndmix.filterunpacksize[9] = 0xD6C;
    sndmix.filterunpackinit[11] = SFILTER_unpackmtpfinit;
    sndmix.filterunpacksize[11] = 0xD78;
}
#endif

INCLUDE_ASM("snd/mix/sinitut", SFILTER_unpackgetframemtf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframemtf(void* pstate)
{
    return static_cast<UNPACKMTFSTATE*>(pstate)->curframe;
}
#endif
