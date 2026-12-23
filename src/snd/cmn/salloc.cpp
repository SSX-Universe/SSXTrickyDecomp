#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_isreserved__Fii);
#ifdef SKIP_ASM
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
// ones. Returns the first channel and its new handle, or -9.
int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end)
{
    int i;
    int found = 0;
    int result = -9;
    CHANPUB* chan;
    int voice;
    int best;
    unsigned int oldest;

    for (i = 0; i < numchan; i++) {
        sndvoicereserved[i] = -1;
    }
    lasthandle += 0x100;
    if (lasthandle < 0) {
        lasthandle = 0;
    }
    for (i = 0; i < numchan; i++) {
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            chan = &sndgs.chan[voice];
            if (chan->status == 0 && !SNDVOICEI_isreserved(voice, found)) {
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
        int lowest = 0x66;
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            if (!SNDVOICEI_isreserved(voice, found)) {
                chan = &sndgs.chan[voice];
                if (chan->priority <= 100) {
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
            if (chan->status != 0) {
                if (old < 0) {
                    old = sndgs.chan[chan->masterchan].handle;
                }
                SNDstop(old);
            }
            chan->status = 1;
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
// SSX 3's helper.
static inline void freechannel(CHANPUB* chan)
{
    chan->status = 0;
    chan->patchkey = 0;
    chan->ismaster = 0;
    chan->timestamp = sndgs.audiotick;
}

// Frees a channel. The channels of a multi-key patch share a patchkey: the master one is kept (status 2)
// until the others have gone.
void SNDVOICEI_free(int voice)
{
    CHANPUB* chan = &sndgs.chan[voice];
    int patchkey = chan->patchkey;
    int count = 0;
    int master = -1;

    if (patchkey != 0) {
        for (int i = 0; i < sndgs.voicestotal; i++) {
            CHANPUB* other = &sndgs.chan[i];
            if (other->patchkey == patchkey && other->handle >= 0 && other->status != 0) {
                count++;
                if (other->ismaster) {
                    master = i;
                }
            }
        }
        chan = &sndgs.chan[voice]; // retail works the pointer out again here (0x2D4FE0)
        if (count == 1) {
            freechannel(chan);
        } else if (sndgs.chan[master].status == 2 && voice != master && count == 2) {
            freechannel(chan);
            sndgs.chan[master].status = 0;
            sndgs.chan[master].patchkey = 0;
            sndgs.chan[master].ismaster = 0;
            sndgs.chan[master].timestamp = sndgs.audiotick;
        } else if (sndgs.chan[master].status == 1 && voice == master) {
            sndgs.chan[master].status = 2;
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
int SNDVOICEI_get(int handle)
{
    int voice;

    if (handle < 0 || (voice = handle & 0xFF) >= sndgs.voicestotal) {
        return -8;
    }
    CHANPUB* chan = &sndgs.chan[voice];
    if (chan->status == 0 || chan->handle != handle) {
        voice = -8;
    }
    return voice;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
int lasthandle = 0;
short sndvoicereserved[8] = { 0 };
