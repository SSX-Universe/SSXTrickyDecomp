#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sstpmult", SNDSTRM_pitchmult);
#ifdef SKIP_ASM
int SNDSTRM_pitchmult(int handle, int pitch)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);

    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    stream->po.pitchmult = pitch;
    SNDpitchmult(stream->shandle, pitch);
    return 0;
}
#endif
