#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqres", SNDseqresume);
#ifdef SKIP_ASM
// Goes on with a paused sequence. Returns its status.
int SNDseqresume(int handle)
{
    int result;

    SNDSYS_entercritical();
    result = SNDI_midigetseqindex(handle);
    if (result < 0) {
        SNDSYS_leavecritical();
        return result;
    }
    if (sndms.ssi[result].status == SEQSTATUS_PAUSED) {
        sndms.ssi[result].status = SEQSTATUS_PLAYING;
    }
    result = SNDseqstatus(handle);
    SNDSYS_leavecritical();
    return result;
}
#endif
