#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqres", SNDseqresume);
#ifdef SKIP_ASM
int SNDseqresume(int handle)
{
    int result;

    SNDSYS_entercritical();
    result = SNDI_midigetseqindex(handle);
    if (result < 0) {
        SNDSYS_leavecritical();
        return result;
    }
    // 5 is paused (SNDseqpause), 3 is playing.
    if (D_003507F0.ssi[result].status == 5) {
        D_003507F0.ssi[result].status = 3;
    }
    result = SNDseqstatus(handle);
    SNDSYS_leavecritical();
    return result;
}
#endif
