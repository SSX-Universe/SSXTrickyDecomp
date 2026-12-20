#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sinitut", func_002E15C0);
#ifdef SKIP_ASM
void func_002E15C0(void)
{
    D_00358CB8.filterunpackinit[2][0] = func_002E1760;
    D_00358CB8.filterunpacksize[2][0] = 0xD6C;
    D_00358CB8.filterunpackinit[2][2] = func_002E1968;
    D_00358CB8.filterunpacksize[2][2] = 0xD78;
}
#endif

INCLUDE_ASM("snd/mix/sinitut", func_002E15F8);
#ifdef SKIP_ASM
int func_002E15F8(void* state)
{
    return static_cast<UnpackUTState*>(state)->curframe;
}
#endif
