#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqavol", SNDseqautovol);
#ifdef SKIP_ASM
// Fades a playing sequence to volume over fadeTime ticks (at least one). The volumes are 16.16 fixed point.
int SNDseqautovol(int handle, int fadeTime, int volume)
{
    SNDSEQINSTANCE* seq;
    int index;

    index = SNDI_midigetseqindex(handle);
    if (index < 0) {
        return index;
    }
    seq = &sndms.ssi[index];
    if (seq->status == SEQSTATUS_PLAYING) {
        if (fadeTime <= 0) {
            fadeTime = 1;
        }
        seq->fadetargetvol = volume << 16;
        seq->fadepertick = ((volume << 16) - seq->progvol) / fadeTime;
    }
    return 0;
}
#endif
