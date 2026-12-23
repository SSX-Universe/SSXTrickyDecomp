#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#include "stream.h"
#endif

INCLUDE_ASM("snd/cmn/sststat", SNDSTRM_status);
#ifdef SKIP_ASM
// How many requests a stream has, the one playing, and how many milliseconds are buffered.
int SNDSTRM_status(int handle, SNDSTREAMSTATUS* status)
{
    SNDSTREAMCHANNEL* stream;
    SNDSTREAMREQUEST* request;
    unsigned int bytes;

    status->timebuffered = 0;
    status->currentrequest = 0;
    status->outstandingrequests = 0;
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    status->outstandingrequests = stream->Unknown16;
    if (stream->Unknown16 != 0) {
        status->currentrequest = stream->Unknown00->sndrequesthandle;
        if (stream->cursf.samplerate == 0) {
            return 0;
        }
        status->timebuffered =
            static_cast<unsigned int>(SNDPKTPLAY_framesoutstanding(stream->packetinstancehandle) * 1000) /
            stream->cursf.samplerate;
        if (status->timebuffered == 0) {
            request = SNDSTRMI_getrequestptr(status->currentrequest);
            if (request->avgdatarate == 0) {
                return 0;
            }
            bytes = STREAM_gettable(stream->streamhandle);
            if (bytes > 4000000) {
                bytes = 4000000;
            }
            status->timebuffered = bytes * 1000 / request->avgdatarate;
        }
    }
    return 0;
}
#endif
