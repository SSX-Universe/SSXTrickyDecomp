#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqpaus", SNDseqpause);
#ifdef SKIP_ASM
int SNDseqpause(int handle)
{
    int result;
    int index;
    int i;
    SNDSEQINSTANCE* seq;
    SNDMIDIPARTIAL* partial;

    SNDSYS_entercritical();
    index = SNDI_midigetseqindex(handle);
    if (index < 0) {
        SNDSYS_leavecritical();
        return index;
    }
    seq = &D_003507F0.ssi[index];
    // 3 is playing, 5 is paused (SNDseqresume undoes this).
    if (seq->status == 3) {
        seq->status = 5;
        for (i = 0; i < 24; i++) {
            partial = &D_003507F0.smp[i];
            if (partial->seqindex == index && partial->shandle >= 0) {
                SNDstop(partial->shandle);
            }
        }
    }
    result = SNDseqstatus(handle);
    SNDSYS_leavecritical();
    return result;
}
#endif
