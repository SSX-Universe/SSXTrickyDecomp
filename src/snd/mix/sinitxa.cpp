#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinitxa", MIXI_initunpackxa);
#ifdef SKIP_ASM
void MIXI_initunpackxa(void)
{
    D_00358CB8.filterunpackinit[1][0] = func_002E1FA8;
    D_00358CB8.filterunpacksize[1][0] = 0x6C;
    D_00358CB8.filterunpacksize[1][1] = 0xB4;
    D_00358CB8.filterunpackinit[1][1] = func_002E24B8;
    D_00358CB8.filterunpackinit[1][2] = func_002E27C0;
    D_00358CB8.filterunpacksize[1][2] = 0x74;
}
#endif
