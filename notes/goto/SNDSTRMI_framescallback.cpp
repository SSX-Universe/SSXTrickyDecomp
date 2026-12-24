void SNDSTRMI_framescallback(int chan, int frames, void* clientdata)
{
    SNDSTREAMCHANNEL* stream = static_cast<SNDSTREAMCHANNEL*>(clientdata);
    unsigned int played = frames;
    unsigned int extra = 0;
    int count = 0;
    SNDSTREAMREQUEST* request;

top:
    {
        count++;
        request = stream->Unknown00;
        if (count > 200) {
            SNDSTRMI_removerequest(request->sndrequesthandle);
            return;
        }
        if (request->outstandingframes < played) {
            extra = played - request->outstandingframes;
            played -= extra;
        }
        request->currentframe += played;
        request->outstandingframes -= played;
        if (request->currentframe >= request->totalframes) {
            SNDSTRMI_removerequest(request->sndrequesthandle);
        }
        if (extra == 0) {
            return;
        }
        played = extra;
        extra = 0;
        goto top;
    }
}
