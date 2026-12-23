#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/supf", func_002E19E8);

INCLUDE_ASM("snd/mix/supf", func_002E1AB0);
#ifdef SKIP_ASM
// 47.5%, see doc/problematic_functions.md
void func_002E1AB0(void* state, UNPACKINITPARAMS* params)
{
    UNPACKFSTATE* unpack = static_cast<UNPACKFSTATE*>(state);
    unpack->filterfn = func_002E19E8;
    unpack->psample = params->psample;
    unpack->curframe = 0;
    unpack->totalframes = params->totalframes;
    unpack->bits16 = params->bits16;
    params->unpackgetframe = func_002E19E0;
}
#endif

INCLUDE_ASM("snd/mix/supf", func_002E1AE8);
#ifdef SKIP_ASM
int func_002E1AE8(void* state)
{
    return static_cast<UNPACKLFSTATE*>(state)->curframe;
}
#endif
