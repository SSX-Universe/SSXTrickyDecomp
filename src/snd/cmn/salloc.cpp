#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

extern short D_00351278[];
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_isreserved__Fii);
#ifdef SKIP_ASM
int SNDVOICEI_isreserved(int voice, int count)
{
    for (int i = 0; i < count; i++) {
        if (D_00351278[i] == voice) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", func_002D4AE8);

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_free__Fi);

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_get__Fi);
#ifdef SKIP_ASM
int SNDVOICEI_get(int handle)
{
    int voice;

    if (handle < 0 || (voice = handle & 0xFF) >= D_00350FB8.voicestotal) {
        return -8;
    }
    SoundChannel* chan = &D_00350FB8.chan[voice];
    if (chan->status == 0 || chan->handle != handle) {
        voice = -8;
    }
    return voice;
}
#endif
