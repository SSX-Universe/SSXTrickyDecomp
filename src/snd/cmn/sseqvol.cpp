#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqvol", SNDseqvol);
#ifdef SKIP_ASM
// Sets a playing sequence's volume at once, ending any fade, and applies it to the notes it is sounding.
int SNDseqvol(int handle, int volume)
{
    SNDSEQINSTANCE* seq;
    int result = 0;
    int index;

    index = SNDI_midigetseqindex(handle);
    if (index < 0) {
        return index;
    }
    seq = &D_003507F0.ssi[index];
    seq->fadepertick = 0;
    if (seq->progvol != volume << 16) {
        if (seq->status == 3) {
            seq->progvol = volume << 16;
            for (int i = 0; i < 24; i++) {
                SNDMIDIPARTIAL* partial = &D_003507F0.smp[i];
                if (partial->seqindex == index && partial->shandle >= 0) {
                    SNDvol(partial->shandle, static_cast<int>(seq->smc[partial->channel].vol) * volume >> 7);
                }
            }
        } else {
            result = -1;
        }
    }
    return result;
}
#endif
