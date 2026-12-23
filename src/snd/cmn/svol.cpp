#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/svol", SNDvol);
#ifdef SKIP_ASM
int SNDvol(int handle, int volume)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &D_00350FB8.chan[key];

            chan->fadePer100Hz = 0;
            if (chan->programmedVol == volume << 16) {
                return 0;
            }
            chan->programmedVol = volume << 16;
            iSNDcalcvol(key);
            SNDPLATFORM_setvol(key);
        }
    }
    return voice;
}
#endif
