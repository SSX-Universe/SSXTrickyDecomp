#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqstat", SNDseqstatus);
#ifdef SKIP_ASM
int SNDseqstatus(int handle)
{
    SNDSEQINSTANCE* seq;
    int status;

    status = SNDI_midigetseqindex(handle);
    if (status >= 0) {
        seq = &D_003507F0.ssi[status];
        status = seq->status;
        if (seq->status == 3 && seq->fadepertick) {
            status = 6;
        }
    }
    return status;
}
#endif
