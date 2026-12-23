#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sfxlevel", SNDfxlevel);
#ifdef SKIP_ASM
// 81.4%, see doc/problematic_functions.md
// Sets the level a playing sound sends to an fx bus, on each of its channels.
int SNDfxlevel(int handle, int bus, int value)
{
    int voice = SNDVOICEI_get(handle);

    if (voice >= 0) {
        int key = -1;
        while (iSNDpatchkey(voice, &key)) {
            D_00350FB8.chan[key].progfxlevel[bus] = value;
            SNDI_calcfxlevel(bus, key);
            SNDPLATFORM_setfxlevel(key, bus);
        }
    }
    return voice;
}
#endif
