#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinit16", MIXI_initunpack16);
#ifdef SKIP_ASM
void MIXI_initunpack16(void)
{
    D_00358CB8.filterunpackinit[0][0] = func_002E1AB0;
    D_00358CB8.filterunpacksize[0][0] = 0x20;
    D_00358CB8.filterunpackinit[0][1] = func_002E1BA8;
    D_00358CB8.filterunpacksize[0][1] = 0x24;
    D_00358CB8.filterunpackinit[0][2] = func_002E1D08;
    D_00358CB8.filterunpacksize[0][2] = 0x28;
}
#endif
