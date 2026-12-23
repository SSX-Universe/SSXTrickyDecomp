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
    for (i = 0; i < sndgs.voicestotal; i++) {
        SNDstop(sndgs.chan[i].handle);
    }
    SNDSYS_leavecritical();
}
#endif
