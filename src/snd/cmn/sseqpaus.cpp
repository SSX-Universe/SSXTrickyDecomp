#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqpaus", SNDseqpause);
#ifdef SKIP_ASM
// Pauses a playing sequence and stops its notes. Returns its status.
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
    seq = &sndms.ssi[index];
    if (seq->status == SEQSTATUS_PLAYING) {
        seq->status = SEQSTATUS_PAUSED;
        for (i = 0; i < MIDI_NUMPARTIALS; i++) {
            partial = &sndms.smp[i];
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
