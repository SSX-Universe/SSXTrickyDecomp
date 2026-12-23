#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/smasterv", SNDmastervol);
#ifdef SKIP_ASM
int SNDmastervol(int volume)
{
    int i;

    SNDSYS_entercritical();
    D_00350FB8.mastervol = volume;
    for (i = 0; i < D_00350FB8.voicestotal; i++) {
        CHANPUB* chan = &D_00350FB8.chan[i];

        if (chan->status == 1 && chan->handle >= 0) {
            iSNDcalcvol(i);
            SNDPLATFORM_setvol(i);
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
