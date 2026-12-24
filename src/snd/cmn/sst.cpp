#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#include "stream.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_startstream);
#ifdef SKIP_ASM
// Starts a stream's packet player with the current format and attributes, and adds the stream's filters to the sound.
void SNDSTRMI_startstream(SNDSTREAMCHANNEL* stream)
{
    unsigned int i;

    stream->shandle = SNDPKTPLAY_start(stream->packetinstancehandle, &stream->cursf, &stream->cursa, &stream->po);
    for (i = 0; i < sizeof(stream->filter) / sizeof(stream->filter[0]); i++) {
        if (stream->filter[i].filter != 0) {
            SNDCTRL_filteradd(stream->shandle, &stream->filter[i]);
        }
    }
    stream->state = STREAMSTATE_PLAYING;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_calcdatarate);
#ifdef SKIP_ASM
// How many bytes a second a format takes, from the bytes that 256 frames of its codec take.
int SNDSTRMI_calcdatarate(SNDSAMPLEFORMAT* format)
{
    int channels = format->channels;
    int bytes = 0;
    int codec = format->samplerep;
    int rate = format->samplerate;

    rate *= channels;
    if (codec == SAMPLEREP_VAG) {
        bytes = 146;
    } else if (codec == SAMPLEREP_XA) {
        bytes = 136;
    } else if (codec == SAMPLEREP_MICROTALK) {
        bytes = 51;
    } else if (codec == SAMPLEREP_16BIT) {
        bytes = 512;
    } else if (codec == 14) {
        return channels * 12;
    } else if (codec == SAMPLEREP_MPEG) {
        return channels * 8;
    }
    return (rate * bytes) >> 8;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_destroyall);
#ifdef SKIP_ASM
int SNDSTRMI_destroyall(void)
{
    int i;

    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        SNDSTRM_destroy(i);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_getstreamptr__Fi);
#ifdef SKIP_ASM
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int handle)
{
    if (handle >= sndgs.sso.set.maxstreams || handle < 0) {
        return 0;
    }
    return sndss[handle];
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_removerequest);
#ifdef SKIP_ASM
// Takes a request out of its stream's array, closing the gap it leaves.
void SNDSTRMI_removerequest(int request)
{
    SNDSTREAMCHANNEL* stream = sndss[request & 0xFF];
    int kept = 0;
    int i;

    for (i = 0; i < stream->numrequests; i++) {
        SNDSTREAMREQUEST* candidate = &stream->prequests[i];

        if (candidate->sndrequesthandle != request) {
            if (stream->parsingrequest == i) {
                stream->parsingrequest = kept;
            }
            stream->prequests[kept++] = *candidate;
        }
    }
    stream->numrequests--;
    if (stream->parsingrequest > stream->numrequests) {
        stream->parsingrequest--;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_releasecallback);
#ifdef SKIP_ASM
// The packet player's callback for a packet it has finished with. The word before the frames points at their chunk,
// whose first byte then holds the stream's handle.
void SNDSTRMI_releasecallback(void* frames, void* clientdata)
{
    unsigned char* chunk = static_cast<unsigned char**>(frames)[-1];

    STREAM_release(sndss[*chunk]->streamhandle, chunk);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_framescallback);
#ifdef SKIP_ASM
// The packet player's callback for frames it has played: counts them off the requests, and removes those that are done.
void SNDSTRMI_framescallback(int chan, int frames, void* clientdata)
{
    SNDSTREAMCHANNEL* stream = static_cast<SNDSTREAMCHANNEL*>(clientdata);
    unsigned int played = frames;
    unsigned int extra = 0;
    int count = 0;

    for (;;) {
        count++;
        SNDSTREAMREQUEST* request = stream->prequests;
        if (count > 200) { // something is wrong: gives up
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
    }
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parseheader);
#ifdef SKIP_ASM
// Reads a request's header chunk: the format, the attributes and the length, and passes its user data on. The stream
// restarts when the format or the attributes change; if it is playing, once it has run dry.
int SNDSTRMI_parseheader(int handle, void* chunk)
{
    SNDSTREAMCHANNEL* stream = sndss[handle];
    SNDSTREAMREQUEST* request = &stream->prequests[stream->parsingrequest];
    SNDSAMPLEDESC desc;
    SNDUSERDATACBINFO info;
    int i = 0;
    int j;

    SNDI_patchtohdr(0, reinterpret_cast<TAGGEDPATCH*>(static_cast<char*>(chunk) + 8), &stream->newsf, &stream->newsa,
                    &desc);
    request->totalframes = desc.totalframes;
    request->continuation = 0;
    while (stream->newsa.puserdata[i] != 0) {
        info.type = USERDATA_STREAM;
        info.pdata = stream->newsa.puserdata[i];
        info.size = stream->newsa.userdatasize[i];
        info.sndstrmrequest = request->sndrequesthandle;
        stream->newsa.puserdata[i] = 0;
        stream->newsa.userdatasize[i++] = 0;
        for (j = 0; j < sndgs.numuserdataclients; j++) {
            sndgs.userdataclient[j](&info);
        }
    }
    STREAM_release(stream->streamhandle, chunk);
    request->avgdatarate = SNDSTRMI_calcdatarate(&stream->newsf);
    if (memcmp(&stream->cursf, &stream->newsf, sizeof(SNDSAMPLEFORMAT)) != 0 ||
        memcmp(&stream->cursa, &stream->newsa, sizeof(SNDSAMPLEATTR)) != 0 || stream->newsa.ptsdata[0] != 0) {
        if (stream->cursf.samplerate != 0) {
            stream->state = STREAMSTATE_RESTART;
            return 0;
        }
        stream->cursf = stream->newsf;
        stream->cursa = stream->newsa;
        stream->newsa.ptsdata[0] = 0;
    }
    if (stream->state != STREAMSTATE_PLAYING) {
        SNDSTRMI_startstream(stream);
        stream->state = STREAMSTATE_PLAYING;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsecount);
#ifdef SKIP_ASM
// The count chunk: how many data chunks the request has.
void SNDSTRMI_parsecount(SNDSTREAMCHANNEL* stream, void* chunk)
{
    STREAM_release(stream->streamhandle, chunk);
    stream->prequests[stream->parsingrequest].totalchunks = static_cast<int*>(chunk)[2];
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsedata);
#ifdef SKIP_ASM
// Submits a data chunk to the packet player. The chunk has its length in frames, each channel's offset, then the
// samples.
void SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream, void* chunk)
{
    SNDSTREAMREQUEST* request;
    SNDPACKET packet;
    int* words = static_cast<int*>(chunk);
    int* offsets;
    char* samples;
    int channels;
    int i;

    packet.numframes = words[2];
    channels = stream->cursf.channels;
    offsets = &words[3];
    samples = reinterpret_cast<char*>(&offsets[channels]);
    for (i = 0; i < channels; i++) {
        packet.psamples[i] = samples + *offsets++;
    }
    request = &stream->prequests[stream->parsingrequest];
    if (static_cast<int>(packet.numframes) == 0) {
        request->numchunks++;
        STREAM_release(stream->streamhandle, chunk);
        return;
    }
    // For SNDSTRMI_releasecallback: the word before the samples points at the chunk, and the chunk has the handle.
    static_cast<void**>(packet.psamples[0])[-1] = chunk;
    words[0] = request->sndrequesthandle;
    if (request->continuation == 0 && stream->cursf.samplerep == SAMPLEREP_MPEG &&
        static_cast<int>(packet.numframes) % 1152 == 0) {
        packet.numframes -= 481; // whole MPEG frames at a request's start: the decoder's delay goes off
        request->totalframes -= 481;
    }
    request->outstandingframes += packet.numframes;
    request->numchunks++;
    packet.continuation = request->continuation;
    request->lastpacket = SNDPKTPLAY_submit(stream->packetinstancehandle, &packet);
    request->continuation = 1;
    if (request->firstpacket < 0) {
        request->firstpacket = request->lastpacket;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parseend);
#ifdef SKIP_ASM
// The end chunk: the next chunk is the next request's.
void SNDSTRMI_parseend(SNDSTREAMCHANNEL* stream, void* chunk)
{
    STREAM_release(stream->streamhandle, chunk);
    stream->parsingrequest++;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsechunk);
#ifdef SKIP_ASM
// Handles one chunk of a stream's file; 0 when it was a header.
int SNDSTRMI_parsechunk(int handle, void* chunk)
{
    SNDSTREAMCHANNEL* stream = sndss[handle];
    int type = *static_cast<int*>(chunk);

    if (type == CHUNK_DATA) {
        SNDSTRMI_parsedata(stream, chunk);
    } else if (type == CHUNK_HEADER) {
        SNDSTRMI_parseheader(handle, chunk);
        return 0;
    } else if (type == CHUNK_END) {
        SNDSTRMI_parseend(stream, chunk);
    } else if (type == CHUNK_COUNT) {
        SNDSTRMI_parsecount(stream, chunk);
    } else {
        STREAM_release(stream->streamhandle, chunk);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_isheld);
#ifdef SKIP_ASM
// Whether the request being parsed has to wait: until its hold time is buffered, or the file stream has nothing to add.
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream)
{
    SNDSTREAMREQUEST* request;
    unsigned int bytes;

    if (stream->parsingrequest >= stream->maxrequests) {
        return 0;
    }
    request = &stream->prequests[stream->parsingrequest];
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
    if (bytes > STREAM_MAXTIMEDBYTES) {
        bytes = STREAM_MAXTIMEDBYTES;
    }
    if (bytes * 1000 / request->avgdatarate >= static_cast<unsigned int>(request->holdtime)) {
        request->holdtime = 0;
        return 0;
    }
    if (STREAM_state(stream->streamhandle) == STREAM_FULL) {
        request->holdtime = 0;
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_service);
#ifdef SKIP_ASM
// The streams' server: restarts those that waited for a new format, and feeds the chunks that have arrived to the
// packet players that have room.
void SNDSTRMI_service(void)
{
    int i;

    SNDSYS_entercritical();
    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        SNDSTREAMCHANNEL* stream = sndss[i];
        int space;
        int more;

        if (stream == 0 || stream->numrequests == 0) {
            continue;
        }
        if (stream->state == STREAMSTATE_RESTART) {
            if (SNDPKTPLAY_framesoutstanding(stream->packetinstancehandle) > 0) {
                continue;
            }
            stream->cursf = stream->newsf;
            stream->cursa = stream->newsa;
            stream->newsa.ptsdata[0] = 0;
            SNDPKTPLAY_stop(stream->packetinstancehandle);
            SNDSTRMI_startstream(stream);
        }
        if (SNDSTRMI_isheld(stream)) {
            continue;
        }
        if (stream->state == STREAMSTATE_PLAYING) {
            space = SNDPKTPLAY_submitspace(stream->packetinstancehandle);
            if (space == 0) {
                continue;
            }
        } else {
            space = 10;
        }
        more = 0;
        do {
            void* chunk = STREAM_get(stream->streamhandle);

            space--;
            if (chunk != 0) {
                more = SNDSTRMI_parsechunk(i, chunk);
            }
        } while (more != 0 && space > 0);
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_numcreated);
#ifdef SKIP_ASM
int SNDSTRMI_numcreated(void)
{
    int count = 0;
    int i;

    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        if (sndss[i] != 0) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_create);
#ifdef SKIP_ASM
// Creates a stream in a buffer that holds the stream, its requests, the packet player and, unless it reads from a file
// stream's tap, a file stream of its own. Returns its handle; negative when that fails.
int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size, int tap, int fromtap)
{
    SNDSTREAMCHANNEL* stream;
    void* packetmem;
    int packetsize;
    int i;

    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        if (sndss[i] == 0) {
            break;
        }
    }
    if (i >= sndgs.sso.set.maxstreams) {
        return SNDERR_NONEFREE;
    }
    stream = static_cast<SNDSTREAMCHANNEL*>(buffer);
    memset(stream, 0, sizeof(SNDSTREAMCHANNEL));
    buffer = stream + 1;
    size -= sizeof(SNDSTREAMCHANNEL);
    stream->prequests = static_cast<SNDSTREAMREQUEST*>(buffer);
    buffer = static_cast<char*>(buffer) + requests * sizeof(SNDSTREAMREQUEST);
    size -= requests * sizeof(SNDSTREAMREQUEST);
    packetsize = SNDPKTPLAY_overhead(packets);
    packetmem = buffer;
    buffer = static_cast<char*>(buffer) + packetsize;
    size -= packetsize;
    stream->packetinstancehandle = SNDPKTPLAY_create(SNDSTRMI_releasecallback, SNDSTRMI_framescallback, stream,
                                                     packetmem, SNDPKTPLAY_overhead(packets));
    if (stream->packetinstancehandle < 0) {
        return stream->packetinstancehandle;
    }
    if (fromtap != 0) {
        stream->fromtap = 1;
        stream->streamhandle = tap;
    } else {
        stream->streamhandle = STREAM_create(requests + 2, 1, 1, buffer, size);
        stream->fromtap = 0;
        // EA's mistake: this takes the sound stream's handle, i, not the file stream's.
        SNDSTRM_setgreedylevel(stream->streamhandle, STREAM_buffersize(stream->streamhandle) / 3);
    }
    stream->lastsndrequesthandle = 0;
    stream->shandle = -1;
    stream->maxrequests = requests;
    stream->po = *opts;
    if (SNDSTRMI_numcreated() == 0) {
        iSNDserveraddclient(SNDSTRMI_service);
        sndgs.streamrestore = SNDSTRMI_destroyall;
    }
    sndss[i] = stream;
    stream->newsa.ptsdata[0] = 0;
    SNDSTRM_purge(i);
    return i;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_queue);
#ifdef SKIP_ASM
// Queues a file, a block of memory or a file stream's request (its id is in offset) on a stream. Returns
// the request's handle; negative when that fails.
int SNDSTRMI_queue(int handle, int holdtime, const char* name, int offset, int type)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    SNDSTREAMREQUEST* request;

    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    if (stream->numrequests >= stream->maxrequests) {
        return SNDERR_QUEUEFULL;
    }
    if (type == STREAMSOURCE_FILE) {
        offset = STREAM_queuefile(stream->streamhandle, name, offset, CHUNK_END);
    } else if (type == STREAMSOURCE_MEM) {
        offset = STREAM_queuemem(stream->streamhandle, const_cast<char*>(name), 0, CHUNK_END);
    }
    if (offset == 0) {
        return -1;
    }
    SNDSYS_entercritical();
    request = &stream->prequests[stream->numrequests];
    request->streamrequestid = offset;
    stream->lastsndrequesthandle += 0x100;
    if (stream->lastsndrequesthandle < 0) {
        stream->lastsndrequesthandle = 0;
    }
    request->sndrequesthandle = stream->lastsndrequesthandle | handle;
    request->holdtime = holdtime;
    stream->numrequests++;
    request->avgdatarate = 0;
    request->firstpacket = -1;
    request->lastpacket = -1;
    request->currentframe = 0;
    request->outstandingframes = 0;
    request->numchunks = 0;
    request->totalchunks = 0;
    SNDSYS_leavecritical();
    return request->sndrequesthandle;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_create);
#ifdef SKIP_ASM
int SNDSTRM_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size)
{
    return SNDSTRMI_create(opts, requests, packets, buffer, size, 0, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_destroy);
#ifdef SKIP_ASM
int SNDSTRM_destroy(int handle)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    int streamhandle;
    int fromtap;

    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    SNDSTRM_purge(handle);
    if (SNDSTRMI_numcreated() == 1) {
        iSNDserverremoveclient(SNDSTRMI_service);
        sndgs.streamrestore = 0;
    }
    SNDPKTPLAY_destroy(stream->packetinstancehandle);
    streamhandle = stream->streamhandle;
    fromtap = stream->fromtap;
    sndss[handle] = 0;
    if (fromtap == 0) {
        STREAM_destroy(streamhandle);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_queuefile);
#ifdef SKIP_ASM
int SNDSTRM_queuefile(int handle, int holdtime, const char* name, int offset)
{
    return SNDSTRMI_queue(handle, holdtime, name, offset, STREAMSOURCE_FILE);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_purge);
#ifdef SKIP_ASM
// Stops a stream and drops everything queued on it.
int SNDSTRM_purge(int handle)
{
    SNDSTREAMCHANNEL* stream;
    int i;

    SNDSYS_entercritical();
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        SNDSYS_leavecritical();
        return SNDERR_BADPARAM;
    }
    if (stream->shandle >= 0) {
        SNDPKTPLAY_stop(stream->packetinstancehandle);
    }
    stream->shandle = -1;
    if (stream->fromtap == 0) {
        STREAM_kill(stream->streamhandle);
    }
    if (stream->newsa.ptsdata[0] != 0) {
        for (i = 0; i < stream->newsf.channels; i++) {
            SNDMEMI_free(stream->newsa.ptsdata[i]);
        }
    }
    stream->numrequests = 0;
    stream->parsingrequest = 0;
    stream->state = STREAMSTATE_IDLE;
    *reinterpret_cast<int*>(&stream->cursf) = 0;
    *reinterpret_cast<int*>(&stream->newsf) = 0;
    memset(&stream->cursa, 0, sizeof(SNDSAMPLEATTR));
    memset(&stream->newsa, 0, sizeof(SNDSAMPLEATTR));
    SNDSYS_leavecritical();
    return 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "snd_internal.h"

SNDSTREAMCHANNEL* sndss[32] = { 0 };
