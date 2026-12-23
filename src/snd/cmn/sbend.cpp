#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbend", SNDpitchbend__Fii);
#ifdef SKIP_ASM
// 84.8%, see doc/problematic_functions.md
int SNDpitchbend(int handle, int bend)
{
    int voice;
    int key;
    SoundChannel* chan;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            chan = &D_00350FB8.chan[key];
            if (chan->pitchbend == bend || chan->bendrange == 0) {
                return 0;
            }
            chan->pitchbend = bend;
            chan->detunepitch = 0;
            iSNDcalcpitch(key);
            SNDPLATFORM_setpitch(key);
        }
    }
    return voice;
}
#endif
