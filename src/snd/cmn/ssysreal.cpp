#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/ssysreal", func_002D0510);
#ifdef SKIP_ASM
int func_002D0510(void)
{
    return D_00350FB8.installed;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDREAL_systemtask__Fii);

void func_002D0540()
{
}

INCLUDE_ASM("snd/cmn/ssysreal", func_002D0548);
