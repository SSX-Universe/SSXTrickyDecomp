#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sstrstat", SNDSTRM_requeststatus);
#ifdef SKIP_ASM
// A request's state (0 not started, 1 queued, 2 playing, 3 finished) and its times in milliseconds.
int SNDSTRM_requeststatus(int handle, SNDREQUESTSTATUS* status)
{
    SNDSTREAMCHANNEL* stream;
    SNDSTREAMREQUEST* request;
    unsigned int rate;

    status->state = 0;
    status->currenttime = 0;
    status->timetoend = 0;
    status->timebuffered = 0;
    if (handle < 0 || (stream = SNDSTRMI_getstreamptr(handle & 0xFF)) == 0) {
        return -8;
    }
    request = SNDSTRMI_getrequestptr(handle);
    if (request != 0) {
        if (request->Unknown08 < 0) {
            status->state = 0;
        } else {
            if (stream->Unknown00 == request) {
                status->state = 2;
                rate = stream->cursf.samplerate;
            } else {
                status->state = 1;
                rate = stream->newsf.samplerate;
            }
            status->currenttime = iSNDdivu64(iSNDmulu64(request->currentframe, 1000), rate);
            status->timetoend = iSNDdivu64(iSNDmulu64(request->totalframes - request->currentframe, 1000), rate);
            status->timebuffered = request->outstandingframes * 1000 / rate;
        }
    } else {
        status->state = 3;
    }
    return 0;
}
#endif
