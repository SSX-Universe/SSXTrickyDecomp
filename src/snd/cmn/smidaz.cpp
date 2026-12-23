#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/smidaz", SNDMIDI_azimuth);
#ifdef SKIP_ASM
// Sets a sequence's azimuth and moves the notes it is playing, each offset by its MIDI channel's azimuth.
int SNDMIDI_azimuth(int handle, int azimuth)
{
    int result = -1;
    int index = SNDI_midigetseqindex(handle);

    if (index < 0) {
        return index;
    }
    SNDSEQINSTANCE* seq = &D_003507F0.ssi[index];
    if (azimuth == seq->azimuth) {
        result = 0;
    } else if (seq->status == 3) {
        seq->azimuth = azimuth;
        for (int i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &D_003507F0.smp[i];
            if (partial->seqindex == index && partial->shandle >= 0) {
                azimuth = seq->azimuth + (seq->smc[partial->channel].azimuth10 << 6);
                SND3dpos(partial->shandle, static_cast<unsigned short>(azimuth), 0);
            }
        }
        result = 0;
    }
    return result;
}
#endif
