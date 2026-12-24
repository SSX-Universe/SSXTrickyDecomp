#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqstat", SNDseqstatus);
#ifdef SKIP_ASM
// A sequence's SEQSTATUS_...
int SNDseqstatus(int handle)
{
    SNDSEQINSTANCE* seq;
    int status;

    status = SNDI_midigetseqindex(handle);
    if (status >= 0) {
        seq = &sndms.ssi[status];
        status = seq->status;
        if (seq->status == SEQSTATUS_PLAYING && seq->fadepertick) {
            status = SEQSTATUS_FADING;
        }
    }
    return status;
}
#endif
