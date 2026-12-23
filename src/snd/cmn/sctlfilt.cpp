#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/sctlfilt", SNDCTRL_filteradd);
#ifdef SKIP_ASM
int SNDCTRL_filteradd(int handle, SNDFILTERDEF* filter)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            SNDPLATFORM_filteradd(key, filter);
        }
    }
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/sctlfilt", SNDCTRL_filterremove);
#ifdef SKIP_ASM
int SNDCTRL_filterremove(int handle, int order)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            SNDPLATFORM_filterremove(key, order);
        }
    }
    return voice;
}
#endif
