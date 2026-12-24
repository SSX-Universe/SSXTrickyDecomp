// SNDSTRMI_isheld, snd/cmn/sst: MATCH, but only with goto (w16).
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream)
{
    SNDSTREAMREQUEST* request;
    unsigned int bytes;

    if (stream->Unknown17 >= stream->Unknown15) {
        return 0;
    }
    request = &stream->Unknown00[stream->Unknown17];
    if (request->avgdatarate == 0) {
        return 0;
    }
    if (request->holdtime < 0) {
        return 1;
    }
    if (request->holdtime == 0) {
        return 0;
    }
    bytes = STREAM_gettable(stream->streamhandle);
    if (bytes > 4000000) {
        bytes = 4000000;
    }
    if (bytes * 1000 / request->avgdatarate >= static_cast<unsigned int>(request->holdtime)) {
    ready:
        request->holdtime = 0;
        return 0;
    }
    if (STREAM_state(stream->streamhandle) == 2) {
        goto ready;
    }
    return 1;
}
