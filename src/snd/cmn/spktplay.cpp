#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_gethighchannel__Fii);
#ifdef SKIP_ASM
int SNDPKTPLAYI_gethighchannel(int key, int numchan)
{
    int high = -1;
    int index = -1;

    for (int i = 0; i < numchan; i++) {
        if (D_00350FB8.chan[key].voices[i] > high) {
            high = D_00350FB8.chan[key].voices[i];
            index = i;
        }
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_overhead__Fi);
#ifdef SKIP_ASM
int SNDPKTPLAYI_overhead(int channels)
{
    return channels * 0x20 + 0x7C;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_overhead);
#ifdef SKIP_ASM
// 63.3%, see doc/problematic_functions.md
int SNDPKTPLAY_overhead(int channels)
{
    return SNDPKTPLAYI_overhead(channels) + SNDPLATFORM_packetoverhead();
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_create);
#ifdef SKIP_ASM
// 44.4%, see doc/problematic_functions.md
int SNDPKTPLAY_create(void (*preleasefunc)(void* data, void* clientdata),
                      void (*pframesfunc)(int chan, int frames, void* clientdata), void* pclientdata, void* mem,
                      int memsize)
{
    int handle;

    func_002D0908();
    for (handle = 0; handle < D_00350FB8.sso.set.maxstreams; handle++) {
        if (D_00358C38[handle] == 0) {
            break;
        }
    }
    if (handle == D_00350FB8.sso.set.maxstreams) {
        func_002D0938();
        return -9;
    }
    if (SNDPLATFORM_packetplaycreate(handle, mem) < 0) {
        func_002D0938();
        return -6;
    }
    void* platformmem = mem;
    mem = static_cast<char*>(mem) + SNDPLATFORM_packetoverhead();
    memsize -= SNDPLATFORM_packetoverhead();
    SNDPACKETCHAN* pc = static_cast<SNDPACKETCHAN*>(mem);
    pc->maxpackets = static_cast<unsigned int>(memsize - 0x7C) >> 5;
    pc->pplatformmem = platformmem;
    pc->preleasefunc = preleasefunc;
    pc->pframesfunc = pframesfunc;
    pc->pclientdata = pclientdata;
    pc->shandle = -1;
    D_00358C38[handle] = pc;
    func_002D0938();
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_start);
#ifdef SKIP_ASM
// 84.8%, see doc/problematic_functions.md
// Sets a voice up for the channel's packets and starts it, trying each render mode until one plays.
// Returns the sound's handle, or a negative error.
int SNDPKTPLAY_start(int channel, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDPLAYOPTS* options)
{
    SNDIPATCHHEADER patch;
    int first;
    int end;
    int handle;
    int index;
    int rendermode;
    int i;
    int numchan;
    SNDPACKETCHAN* pc = D_00358C38[channel];

    patch.numchan = format->channels;
    patch.rendermode = attr->rendermode;
    numchan = format->channels;
    index = 0;
    pc->sampleformat = *format;
    pc->lastpackethandle = 0;
    pc->totalframes = 0;
    pc->outstandingframes = 0;
    pc->submitpacket = 0;
    pc->releasepacket = 0;
    pc->Unknown23 = 1;
    for (i = 0; i < pc->sampleformat.channels; i++) {
        pc->outstandingpackets[i] = 0;
        pc->playpacket[i] = 0;
        pc->ptsdata[i] = attr->ptsdata[i];
    }
    int done = 0; // nothing sets it; the PSP debug build has the same flag and loop

    while (!done) {
        rendermode = SNDI_validrendermode(&index, &patch);
        if (rendermode == 0) {
            break;
        }
        SNDPLATFORM_getvoicerange(rendermode, &first, &end);
        int voice = SNDVOICEI_alloc(numchan, 0x65, &handle, first, end);
        if (voice < 0) {
            pc->shandle = -9;
        } else {
            pc->shandle = handle;
            pc->masterpacketchan = SNDPKTPLAYI_gethighchannel(voice, format->channels);
            CHANPUB* chan = &D_00350FB8.chan[voice];
            chan->builtinazimuth = 0;
            chan->azimuth = options->azimuth;
            chan->bhandle = -1;
            chan->initialdetune = attr->detune;
            chan->progpitch = options->pitchmult;
            chan->fadePer100Hz = 0;
            chan->programmedVol = options->vol << 16;
            chan->envduration = 0x7FFFFFFF;
            chan->envvol = 0x7F0000;
            chan->envpertick = 0;
            chan->builtinvol = attr->vol;
            chan->pitchbend = options->bend;
            chan->numenvelopes = 1;
            chan->curenvelope = 0;
            chan->releaseenvelope = 0;
            chan->Unknown5C[0] = attr->fxlevel0;
            chan->progfxlevel[0] = options->keynum;
            chan->bendrange = attr->bendrange * 100;
            chan->patchkey = 0;
            chan->ismaster = 0;
            chan->paenvelope = 0;
            chan->pvoltable = 0;
            chan->pbendtable = 0;
            chan->pvollfo = 0;
            chan->ppitchlfo = 0;
            for (i = 0; i < format->channels; i++) {
                chan->azimuthOffsets[i] = attr->azimuth[i];
            }
            chan->detunepitch = 0;
            iSNDcalcpitch(voice);
            iSNDcalcvol(voice);
            SNDI_calcfxlevel(0, voice);
            chan->frames = 0;
            chan->sustainend = -1;
            chan->samplerate = format->samplerate;
            chan->samplerep = format->samplerep;
            chan->numchan = format->channels;
            chan->rendermode = rendermode;
            int error = SNDPLATFORM_packetplay(channel, voice, options->timemult, options->pad2, options->lowpasscutoff,
                                               options->highpasscutoff, format, attr->ptsdata);
            if (error >= 0) {
                break;
            }
            for (i = 0; i < numchan; i++) {
                SNDVOICEI_free(D_00350FB8.chan[voice].voices[i]);
            }
            pc->shandle = error;
        }
    }
    return pc->shandle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submit);
#ifdef SKIP_ASM
// 61.9%, see doc/problematic_functions.md
// Queues a packet. Returns its handle, or -13 when the queue is full.
int SNDPKTPLAY_submit(int chan, SNDPACKET* packet)
{
    SNDPACKETCHAN* pc = D_00358C38[chan];
    int handle;

    if (pc->outstandingpackets[0] >= pc->maxpackets - 1) {
        handle = -13;
    } else {
        SNDPACKETENTRY* pe = &pc->pe[pc->submitpacket];
        pe->numframes = packet->numframes;
        pe->continuation = packet->continuation;
        pe->handle = pc->lastpackethandle;
        for (int i = 0; i < pc->sampleformat.channels; i++) {
            pe->psamples[i] = packet->psamples[i];
            pc->outstandingpackets[i]++;
        }
        pc->totalframes += packet->numframes;
        handle = pc->lastpackethandle;
        pc->lastpackethandle++;
        pc->submitpacket++;
        pc->Unknown23 = 1;
        if (pc->submitpacket >= pc->maxpackets) {
            pc->submitpacket = 0;
        }
    }
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submitspace);
#ifdef SKIP_ASM
// How many more packets can be submitted.
int SNDPKTPLAY_submitspace(int chan)
{
    SNDPACKETCHAN* pc = D_00358C38[chan];
    return pc->maxpackets - pc->outstandingpackets[0] - 1;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_framesoutstanding);
#ifdef SKIP_ASM
int SNDPKTPLAY_framesoutstanding(int index)
{
    return D_00358C38[index]->totalframes + D_00358C38[index]->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_hardwareframesoutstanding);
#ifdef SKIP_ASM
int SNDPKTPLAY_hardwareframesoutstanding(int index)
{
    return D_00358C38[index]->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_purge);
#ifdef SKIP_ASM
int SNDPKTPLAY_purge(int chan, int first, int last)
{
    return -15;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_stop);
#ifdef SKIP_ASM
// 86.8%, see doc/problematic_functions.md
int SNDPKTPLAY_stop(int chan)
{
    SNDPACKETCHAN* pc = D_00358C38[chan];

    func_002D3260(pc->shandle);
    SNDPKTPLAY_purge(chan, 0, 0x7FFFFFFF);
    pc->shandle = -1;
    for (int i = 0; i < pc->sampleformat.channels; i++) {
        if (pc->ptsdata[i] != 0) {
            SNDMEMI_free(pc->ptsdata[i]);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_destroy);
#ifdef SKIP_ASM
// 78.8%, see doc/problematic_functions.md
int SNDPKTPLAY_destroy(int chan)
{
    SNDPLATFORM_packetplaydestroy(chan);
    D_00358C38[chan] = 0;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_get__FiiPiT2);
#ifdef SKIP_ASM
// 95.2%, see doc/problematic_functions.md
// Gives the platform channel its next packet: the samples (or -1 when the packet has none), their length and whether
// they continue the last ones. Returns 0 when nothing is queued. The master channel also releases the packet it
// has finished with.
void* SNDPKTPLAYI_get(int chan, int platchan, int* numframes, int* continuation)
{
    SNDPACKETCHAN* pc = D_00358C38[chan];

    if (pc->outstandingpackets[platchan] == 0) {
        if (platchan == pc->masterpacketchan && pc->Unknown23 == 0 && pc->playpacket[platchan] != pc->releasepacket) {
            SNDPACKETENTRY* old = &pc->pe[pc->releasepacket];
            if (pc->preleasefunc != 0) {
                pc->preleasefunc(old->psamples[0], pc->pclientdata);
            }
            pc->releasepacket++;
            if (pc->releasepacket >= pc->maxpackets) {
                pc->releasepacket = 0;
            }
        }
        return 0;
    }
    SNDPACKETENTRY* pe = &pc->pe[pc->playpacket[platchan]];
    *numframes = pe->numframes;
    *continuation = pe->continuation;
    if (platchan == pc->masterpacketchan) {
        if (pc->playpacket[platchan] != pc->releasepacket) {
            SNDPACKETENTRY* old = &pc->pe[pc->releasepacket];
            if (pc->preleasefunc != 0) {
                pc->preleasefunc(old->psamples[0], pc->pclientdata);
            }
            pc->releasepacket++;
            if (pc->releasepacket >= pc->maxpackets) {
                pc->releasepacket = 0;
            }
        }
        pc->totalframes -= pe->numframes;
        pc->outstandingframes += pe->numframes;
    }
    pc->playpacket[platchan]++;
    if (pc->playpacket[platchan] >= pc->maxpackets) {
        pc->playpacket[platchan] = 0;
    }
    pc->outstandingpackets[platchan]--;
    if (pc->outstandingpackets[platchan] == 0 && platchan == pc->masterpacketchan) {
        pc->Unknown23 = 0;
    }
    void* samples = pe->psamples[platchan];
    return samples != 0 ? samples : reinterpret_cast<void*>(0xFFFFFFFF);
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_freeframes__Fiii);
#ifdef SKIP_ASM
// 82.9%, see doc/problematic_functions.md
// The platform played frames: counted (and passed to pframesfunc) for the master channel only.
void SNDPKTPLAYI_freeframes(int chan, int platchan, int frames)
{
    SNDPACKETCHAN* pc = D_00358C38[chan];

    if (platchan == pc->masterpacketchan) {
        pc->outstandingframes -= frames;
        if (pc->pframesfunc != 0) {
            pc->pframesfunc(chan, frames, pc->pclientdata);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDSTRMI_getrequestptr__Fi);
#ifdef SKIP_ASM
// 44.5%, see doc/problematic_functions.md
// The request with this handle, or 0 when there is none; the stream is the handle's low byte.
SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int handle)
{
    SNDSTREAMCHANNEL* stream;
    SNDSTREAMREQUEST* request;
    int i;

    if (handle < 0) {
        return 0;
    }
    stream = SNDSTRMI_getstreamptr(handle & 0xFF);
    if (stream == 0) {
        return 0;
    }
    request = stream->Unknown00;
    for (i = 0; i < stream->Unknown16; i++, request++) {
        if (request->sndrequesthandle == handle) {
            return request;
        }
    }
    return 0;
}
#endif
