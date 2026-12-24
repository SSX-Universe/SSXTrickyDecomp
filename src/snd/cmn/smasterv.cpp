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
    sndgs.mastervol = volume;
    for (i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];

        if (chan->status == CHANSTATUS_PLAYING && chan->handle >= 0) {
            iSNDcalcvol(i);
            SNDPLATFORM_setvol(i);
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
