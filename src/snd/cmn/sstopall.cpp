#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sstopall", SNDstopall);
#ifdef SKIP_ASM
void SNDstopall(void)
{
    int i;

    SNDSYS_entercritical();
    for (i = 0; i < D_00350FB8.voicestotal; i++) {
        SNDstop(D_00350FB8.chan[i].handle);
    }
    SNDSYS_leavecritical();
}
#endif
