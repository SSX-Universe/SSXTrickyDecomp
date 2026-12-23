#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/smidptch", SNDMIDI_pitchmult);
#ifdef SKIP_ASM
// Sets a sequence's pitch and applies it to the notes it is playing.
int SNDMIDI_pitchmult(int handle, int pitch)
{
    int result = -1;
    int index = SNDI_midigetseqindex(handle);

    if (index < 0) {
        return index;
    }
    SNDSEQINSTANCE* seq = &D_003507F0.ssi[index];
    if (pitch == seq->pitchmult) {
        result = 0;
    } else if (seq->status == 3) {
        seq->pitchmult = pitch;
        for (int i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &D_003507F0.smp[i];
            if (partial->seqindex == index && partial->shandle >= 0) {
                SNDpitchmult(partial->shandle, pitch);
            }
        }
        result = 0;
    }
    return result;
}
#endif
