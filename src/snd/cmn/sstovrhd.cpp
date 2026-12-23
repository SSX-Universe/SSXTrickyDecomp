#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#include "stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstovrhd", SNDSTRM_overheadtap);
#ifdef SKIP_ASM
int SNDSTRM_overheadtap(int requests, int channels)
{
    int size = requests * sizeof(SNDSTREAMREQUEST) + sizeof(SNDSTREAMCHANNEL);

    return size + SNDPKTPLAY_overhead(channels);
}
#endif

INCLUDE_ASM("snd/cmn/sstovrhd", SNDSTRM_overhead);
#ifdef SKIP_ASM
// With a file stream too, which gets one request, a filter and a tap more.
int SNDSTRM_overhead(int requests, int channels)
{
    int size = SNDSTRM_overheadtap(requests, channels);

    return size + STREAM_overhead(requests + 1, 1, 1);
}
#endif
