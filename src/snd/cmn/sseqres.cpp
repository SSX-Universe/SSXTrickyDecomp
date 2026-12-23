#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sseqres", SNDseqresume);
#ifdef SKIP_ASM
int SNDseqresume(int handle)
{
    int result;

    func_002D0908();
    result = SNDI_midigetseqindex(handle);
    if (result < 0) {
        func_002D0938();
        return result;
    }
    // 5 is paused (SNDseqpause), 3 is playing.
    if (D_003507F0.ssi[result].status == 5) {
        D_003507F0.ssi[result].status = 3;
    }
    result = SNDseqstatus(handle);
    func_002D0938();
    return result;
}
#endif
