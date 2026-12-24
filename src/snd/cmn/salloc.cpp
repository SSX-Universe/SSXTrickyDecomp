#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_isreserved__Fii);
#ifdef SKIP_ASM
// Whether the voice is among the first count that SNDVOICEI_alloc has picked.
int SNDVOICEI_isreserved(int voice, int count)
{
    for (int i = 0; i < count; i++) {
        if (sndvoicereserved[i] == voice) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_alloc__FiiPiii);
#ifdef SKIP_ASM
// Takes numchan channels out of [first, end): free ones first, longest free first, then the lowest priority
// ones. Returns the first channel, with its new handle in *handle, or SNDERR_NONEFREE.
int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end)
{
    int i;
    int found = 0;
    int result = SNDERR_NONEFREE;
    CHANPUB* chan;
    int voice;
    int best;
    unsigned int oldest;

    for (i = 0; i < numchan; i++) {
        sndvoicereserved[i] = -1;
    }
    lasthandle += 0x100; // the low byte is the channel
    if (lasthandle < 0) {
        lasthandle = 0;
    }
    for (i = 0; i < numchan; i++) {
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            chan = &sndgs.chan[voice];
            if (chan->status == CHANSTATUS_FREE && !SNDVOICEI_isreserved(voice, found)) {
                if (chan->timestamp < oldest) {
                    oldest = chan->timestamp;
                    best = voice;
                }
            }
        }
        if (best >= 0) {
            sndvoicereserved[found++] = best;
        }
    }
    for (i = found; i < numchan; i++) {
        int lowest = PRIORITY_NEVERTAKEN + 1;
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            if (!SNDVOICEI_isreserved(voice, found)) {
                chan = &sndgs.chan[voice];
                if (chan->priority < PRIORITY_NEVERTAKEN) {
                    if (chan->priority < lowest) {
                        lowest = chan->priority;
                        oldest = chan->timestamp;
                        best = voice;
                    } else if (chan->priority == lowest && chan->timestamp < oldest) {
                        oldest = chan->timestamp;
                        best = voice;
                    }
                }
            }
        }
        if (best >= 0) {
            sndvoicereserved[found++] = best;
            if (found >= numchan) {
                break;
            }
        }
    }
    if (found == numchan) {
        int sorted;
        do {
            sorted = 1;
            for (i = 0; i < found - 1; i++) {
                if (sndvoicereserved[i + 1] < sndvoicereserved[i]) {
                    short temp = sndvoicereserved[i];
                    sndvoicereserved[i] = sndvoicereserved[i + 1];
                    sndvoicereserved[i + 1] = temp;
                    sorted = 0;
                }
            }
        } while (!sorted);
        *handle = lasthandle | sndvoicereserved[0];
        result = sndvoicereserved[0];
        for (i = 0; i < found; i++) {
            chan = &sndgs.chan[sndvoicereserved[i]];
            int old = chan->handle;
            if (chan->status != CHANSTATUS_FREE) {
                if (old < 0) {
                    old = sndgs.chan[chan->masterchan].handle;
                }
                SNDstop(old);
            }
            chan->status = CHANSTATUS_PLAYING;
            chan->timestamp = sndgs.audiotick;
            chan->priority = priority;
        }
        sndgs.chan[sndvoicereserved[0]].handle = *handle;
        sndgs.chan[sndvoicereserved[0]].voices[0] = sndvoicereserved[0];
        sndgs.chan[sndvoicereserved[0]].masterchan = -1;
        for (i = 1; i < found; i++) {
            sndgs.chan[sndvoicereserved[0]].voices[i] = sndvoicereserved[i];
            sndgs.chan[sndvoicereserved[i]].handle = -1;
            sndgs.chan[sndvoicereserved[i]].masterchan = sndvoicereserved[0];
        }
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_free__Fi);
#ifdef SKIP_ASM
// SSX 3's helper: marks a channel free.
static inline void freechannel(CHANPUB* chan)
{
    chan->status = CHANSTATUS_FREE;
    chan->patchkey = 0;
    chan->ismaster = 0;
    chan->timestamp = sndgs.audiotick;
}

// Frees a channel. The channels of a multi-key patch share a patchkey: the master one is kept,
// as CHANSTATUS_ENDED, until the others have gone.
void SNDVOICEI_free(int voice)
{
    CHANPUB* chan = &sndgs.chan[voice];
    int patchkey = chan->patchkey;
    int count = 0;
    int master = -1;

    if (patchkey != 0) {
        for (int i = 0; i < sndgs.voicestotal; i++) {
            CHANPUB* other = &sndgs.chan[i];
            if (other->patchkey == patchkey && other->handle >= 0 && other->status != CHANSTATUS_FREE) {
                count++;
                if (other->ismaster) {
                    master = i;
                }
            }
        }
        chan = &sndgs.chan[voice];
        if (count == 1) {
            freechannel(chan);
        } else if (sndgs.chan[master].status == CHANSTATUS_ENDED && voice != master && count == 2) {
            freechannel(chan);
            sndgs.chan[master].status = CHANSTATUS_FREE;
            sndgs.chan[master].patchkey = 0;
            sndgs.chan[master].ismaster = 0;
            sndgs.chan[master].timestamp = sndgs.audiotick;
        } else if (sndgs.chan[master].status == CHANSTATUS_PLAYING && voice == master) {
            sndgs.chan[master].status = CHANSTATUS_ENDED;
        } else {
            freechannel(chan);
        }
    } else {
        freechannel(chan);
    }
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_get__Fi);
#ifdef SKIP_ASM
// The channel that plays a sound, the low byte of its handle; negative once the sound is over.
int SNDVOICEI_get(int handle)
{
    int voice;

    if (handle < 0 || (voice = handle & 0xFF) >= sndgs.voicestotal) {
        return SNDERR_BADPARAM;
    }
    CHANPUB* chan = &sndgs.chan[voice];
    if (chan->status == CHANSTATUS_FREE || chan->handle != handle) {
        voice = SNDERR_BADPARAM;
    }
    return voice;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
int lasthandle = 0;
short sndvoicereserved[8] = { 0 };
