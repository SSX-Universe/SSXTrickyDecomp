#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sstop", SNDstop);
#ifdef SKIP_ASM
int SNDstop(int handle)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            SNDPLATFORM_stop(key);
        }
    }
    return voice;
}
#endif
