#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/suplf", func_002E1AF0);

INCLUDE_ASM("snd/mix/suplf", func_002E1BA8);
#ifdef SKIP_ASM
// 33.8%, see doc/problematic_functions.md
void func_002E1BA8(void* state, UNPACKINITPARAMS* params)
{
    UNPACKLFSTATE* unpack = static_cast<UNPACKLFSTATE*>(state);
    unpack->filterfn = func_002E1AF0;
    unpack->psample = params->psample;
    unpack->curframe = 0;
    unpack->sustainstart = params->sustainstart;
    unpack->sustainend = params->sustainend;
    unpack->bits16 = params->bits16;
    params->unpackgetframe = func_002E1AE8;
}
#endif
