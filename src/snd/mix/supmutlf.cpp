#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/supmutlf", func_002E17D0);

INCLUDE_ASM("snd/mix/supmutlf", func_002E1968);

INCLUDE_ASM("snd/mix/supmutlf", func_002E19E0);
#ifdef SKIP_ASM
int func_002E19E0(void* state)
{
    return static_cast<UNPACKFSTATE*>(state)->curframe;
}
#endif
