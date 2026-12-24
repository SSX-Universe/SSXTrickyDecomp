// SNDSTRMI_create, snd/cmn/sst: MATCH, but only with goto (w16).
int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int channels, void* buffer, int size, int tap, int fromtap)
{
    SNDSTREAMCHANNEL* stream;
    void* packetmem;
    int packetsize;
    int i;

    for (i = 0; i < D_00350FB8.sso.set.maxstreams; i++) {
        if (D_00350768[i] == 0) {
            goto found;
        }
    }
    return -9;
found:
    stream = static_cast<SNDSTREAMCHANNEL*>(buffer);
    memset(stream, 0, sizeof(SNDSTREAMCHANNEL));
    buffer = stream + 1;
    size -= sizeof(SNDSTREAMCHANNEL);
    stream->Unknown00 = static_cast<SNDSTREAMREQUEST*>(buffer);
    buffer = static_cast<char*>(buffer) + requests * sizeof(SNDSTREAMREQUEST);
    size -= requests * sizeof(SNDSTREAMREQUEST);
    packetsize = SNDPKTPLAY_overhead(channels);
    packetmem = buffer;
    buffer = static_cast<char*>(buffer) + packetsize;
    size -= packetsize;
    stream->packetinstancehandle = SNDPKTPLAY_create(SNDSTRMI_releasecallback, SNDSTRMI_framescallback, stream,
                                                     packetmem, SNDPKTPLAY_overhead(channels));
    if (stream->packetinstancehandle < 0) {
        return stream->packetinstancehandle;
    }
    if (fromtap != 0) {
        stream->fromtap = 1;
        stream->streamhandle = tap;
    } else {
        stream->streamhandle = STREAM_create(requests + 2, 1, 1, buffer, size);
        stream->fromtap = 0;
        SNDSTRM_setgreedylevel(stream->streamhandle, STREAM_buffersize(stream->streamhandle) / 3);
    }
    stream->lastsndrequesthandle = 0;
    stream->shandle = -1;
    stream->Unknown15 = requests;
    stream->po = *opts;
    if (SNDSTRMI_numcreated() == 0) {
        iSNDserveraddclient(SNDSTRMI_service);
        D_00350FB8.streamrestore = SNDSTRMI_destroyall;
    }
    D_00350768[i] = stream;
    stream->newsa.ptsdata[0] = 0;
    SNDSTRM_purge(i);
    return i;
}
