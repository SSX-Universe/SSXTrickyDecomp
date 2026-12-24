#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sstrstat", SNDSTRM_requeststatus);
#ifdef SKIP_ASM
// A request's state and its times in milliseconds.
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
        return SNDERR_BADPARAM;
    }
    request = SNDSTRMI_getrequestptr(handle);
    if (request != 0) {
        if (request->firstpacket < 0) {
            status->state = REQUESTSTATE_WAITING;
        } else {
            if (stream->prequests == request) {
                status->state = REQUESTSTATE_PLAYING;
                rate = stream->cursf.samplerate;
            } else {
                status->state = REQUESTSTATE_QUEUED;
                rate = stream->newsf.samplerate;
            }
            status->currenttime = iSNDdivu64(iSNDmulu64(request->currentframe, 1000), rate);
            status->timetoend = iSNDdivu64(iSNDmulu64(request->totalframes - request->currentframe, 1000), rate);
            status->timebuffered = request->outstandingframes * 1000 / rate;
        }
    } else {
        status->state = REQUESTSTATE_FINISHED;
    }
    return 0;
}
#endif
