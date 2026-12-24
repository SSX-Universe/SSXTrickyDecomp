#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sstvol", SNDSTRM_vol);
#ifdef SKIP_ASM
int SNDSTRM_vol(int handle, int volume)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);

    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    stream->po.vol = volume;
    SNDvol(stream->shandle, volume);
    return 0;
}
#endif
