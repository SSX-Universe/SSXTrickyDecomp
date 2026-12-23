#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sautovol", SNDautovol);
#ifdef SKIP_ASM
// Fades a sound to a volume over some 100 Hz ticks (at least one).
int SNDautovol(int handle, int fadetime, int volume)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        if (fadetime <= 0) {
            fadetime = 1;
        }
        key = -1;
        volume <<= 16;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &D_00350FB8.chan[key];

            chan->fadeTargetVol = volume;
            chan->fadePer100Hz = (volume - chan->programmedVol) / fadetime;
        }
    }
    return voice;
}
#endif
