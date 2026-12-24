#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd2.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbnkuse", SNDbankinuse);
#ifdef SKIP_ASM
// 1 while any sound from the bank is still playing, 0 when none is, SNDERR_BADPARAM when bank isn't a usable bank.
int SNDbankinuse(int bank)
{
    int inuse = 0;
    int i;

    if (SNDBANKI_valid(bank) != 0) {
        return SNDERR_BADPARAM;
    }
    SNDSYS_entercritical();
    for (i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];
        if (chan->bhandle == bank && SNDover(chan->handle) == 0) {
            inuse = 1;
            break;
        }
    }
    SNDSYS_leavecritical();
    return inuse;
}
#endif
