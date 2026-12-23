#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackxaf);
#ifdef SKIP_ASM
// 53.7%, see doc/problematic_functions.md
// Decodes framestoup frames of an EA-XA sample, clearing what lies past its end; -1 once it has ended. Blocks are 28
// frames in 15 bytes; what a block gives beyond the frames asked for is kept for the next call.
int SFILTER_unpackxaf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXAFSTATE* pups = (UNPACKXAFSTATE*)pstate;
    int i;
    int left;
    int frames;

    if (pups->curframe >= pups->totalframes) {
        return -1;
    }
    pups->xa.pdst = pdst;
    if (framestoup <= pups->bufframes) {
        for (i = 0; i < framestoup; i++) {
            *pups->xa.pdst = pups->buf[i];
            pups->xa.pdst++;
        }
        for (frames = 0; i < pups->bufframes; frames++, i++) {
            pups->buf[frames] = pups->buf[i];
        }
        pups->bufframes = frames;
    } else {
        for (i = 0; i < pups->bufframes; i++) {
            *pups->xa.pdst = pups->buf[i];
            pups->xa.pdst++;
        }
        framestoup -= pups->bufframes;
        left = pups->totalframes - pups->curframe;
        if (left < 0) {
            left = 0;
        }
        if (framestoup < left) {
            frames = framestoup;
        } else {
            frames = left;
        }
        pups->xa.frames = frames;
        pups->xa.psrc = pups->psample + pups->curframe * 15 / 28;
        pups->decode(&pups->xa);
        pups->curframe += frames;
        pups->curframe -= pups->xa.frames;
        if (left == frames) {
            framestoup -= frames;
            framestoup -= pups->curframe - pups->totalframes;
            while (framestoup > 0) {
                *pups->xa.pdst = 0;
                pups->xa.pdst++;
                framestoup--;
            }
        } else {
            framestoup = pups->xa.frames;
            for (i = 0; framestoup < 0; framestoup++, i++) {
                pups->buf[i] = pups->xa.pdst[framestoup];
            }
            pups->bufframes = i;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackgetframexaf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframexaf(void* pstate)
{
    return ((UNPACKXAFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackxafinit);
#ifdef SKIP_ASM
// 26.6%, see doc/problematic_functions.md
void SFILTER_unpackxafinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXAFSTATE* pups = (UNPACKXAFSTATE*)pstate;

    pups->sfn.filterfn = SFILTER_unpackxaf;
    pups->psample = (unsigned char*)pupip->psample;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->bufframes = 0;
    pups->xa.sample1 = 0;
    pups->xa.sample2 = 0;
    pupip->unpackgetframe = SFILTER_unpackgetframexaf;
    pups->decode = func_002E28C8;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", func_002E1FF0);
#ifdef SKIP_ASM
// 76.3%, see doc/problematic_functions.md
// SFILTER_unpackxalf once the sustain loop has been reached: goes back to the block with the sustain start at the end of
// the loop, restoring the history saved there.
int func_002E1FF0(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXALFSTATE* pups = (UNPACKXALFSTATE*)pstate;
    short block[30];
    short* psaved;
    short* pframe;
    int frames;
    int kept;
    int over;
    int i;

    pups->xa.pdst = pdst;
    while (framestoup > 0) {
        if (pups->bufframes != 0) {
            frames = func_002E2848(pups->bufframes, pups->buf, framestoup, &pups->xa.pdst);
            framestoup -= frames;
            pups->bufframes -= frames;
        } else if (pups->curframe + 27 < pups->sustainend) {
            pups->xa.frames = 28;
            pups->xa.psrc = pups->psample + pups->curframe * 15 / 28;
            framestoup -= 28;
            pups->decode(&pups->xa);
            pups->curframe += 28;
        } else {
            psaved = pups->xa.pdst;
            pups->xa.frames = 28;
            pups->xa.psrc = pups->psample + pups->curframe * 15 / 28;
            pups->xa.pdst = pups->buf;
            pups->decode(&pups->xa);
            pups->curframe += 28;
            kept = 28 - (pups->curframe - pups->sustainend);
            pups->bufframes = kept + 1;
            pups->xa.sample1 = pups->sustainstarts1;
            pups->xa.sample2 = pups->sustainstarts2;
            pups->curframe = pups->sustainstart / 28 * 28;
            if (pups->sustainstart % 28 != 0) {
                pups->xa.frames = 28;
                pups->xa.psrc = pups->psample + pups->curframe * 15 / 28;
                pups->xa.pdst = block + 2;
                pups->decode(&pups->xa);
                pups->curframe += 28;
                over = pups->curframe - pups->sustainstart;
                pframe = &block[30 - over];
                for (i = 0; i < over; i++) {
                    pups->buf[pups->bufframes] = *pframe++;
                    pups->bufframes++;
                }
            }
            pups->xa.pdst = psaved;
        }
    }
    pups->xa.pdst += framestoup;
    while (framestoup < 0) {
        pups->buf[pups->bufframes] = *pups->xa.pdst;
        pups->xa.pdst++;
        pups->bufframes++;
        framestoup++;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackxalf);
#ifdef SKIP_ASM
// 65.8%, see doc/problematic_functions.md
// Decodes a looped EA-XA sample up to the block with the sustain start, whose history it saves; func_002E1FF0 then takes
// over.
int SFILTER_unpackxalf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXALFSTATE* pups = (UNPACKXALFSTATE*)pstate;
    int i;
    int left;
    int over;
    int frames;

    pups->xa.pdst = pdst;
    if (framestoup <= pups->bufframes) {
        for (i = 0; i < framestoup; i++) {
            *pups->xa.pdst = pups->buf[i];
            pups->xa.pdst++;
        }
        for (frames = 0; i < pups->bufframes; frames++, i++) {
            pups->buf[frames] = pups->buf[i];
        }
        pups->bufframes = frames;
    } else {
        for (i = 0; i < pups->bufframes; i++) {
            *pups->xa.pdst = pups->buf[i];
            pups->xa.pdst++;
        }
        framestoup -= pups->bufframes;
        left = pups->sustainstart - pups->curframe;
        left -= 27;
        if (framestoup < left) {
            frames = framestoup;
        } else {
            frames = left;
        }
        if (frames < 0) {
            frames = 0;
        }
        pups->xa.frames = frames;
        pups->xa.psrc = pups->psample + pups->curframe * 15 / 28;
        pups->decode(&pups->xa);
        pups->curframe += frames;
        pups->curframe -= pups->xa.frames;
        over = pups->xa.frames;
        for (i = 0; over < 0; over++, i++) {
            pups->buf[i] = pups->xa.pdst[over];
        }
        framestoup -= frames;
        pups->bufframes = i;
        pups->xa.pdst -= i;
        left = pups->sustainstart - pups->curframe;
        if (left < 28) {
            pups->sustainstarts1 = pups->xa.sample1;
            pups->sustainstarts2 = pups->xa.sample2;
            pups->sfn.filterfn = func_002E1FF0;
            if (framestoup > 0) {
                pups->sfn.filterfn(pups, framestoup, psrc, pups->xa.pdst, pups->sfn.requester);
                return 1;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackgetframexalf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframexalf(void* pstate)
{
    return ((UNPACKXALFSTATE*)pstate)->curframe;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackxalfinit);
#ifdef SKIP_ASM
// 39.7%, see doc/problematic_functions.md
void SFILTER_unpackxalfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXALFSTATE* pups = (UNPACKXALFSTATE*)pstate;

    pups->sfn.filterfn = SFILTER_unpackxalf;
    pups->psample = (unsigned char*)pupip->psample;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->sustainstart = pupip->sustainstart;
    pups->sustainend = pupip->sustainend;
    pups->bufframes = 0;
    pups->xa.sample1 = 0;
    pups->xa.sample2 = 0;
    pups->decode = func_002E28C8;
    pupip->unpackgetframe = SFILTER_unpackgetframexalf;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackxapf);
#ifdef SKIP_ASM
// 91.4%, see doc/problematic_functions.md
// Decodes EA-XA from the packet player, fetching the next packet when the current one runs out; each packet starts with
// the decoder history. Without a packet the rest is cleared once anything played. Returns the frames produced since the
// last report.
int SFILTER_unpackxapf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXAPFSTATE* pups = (UNPACKXAPFSTATE*)pstate;
    int continuation;
    int frames;
    int over;

    pups->xa.pdst = pdst;
    if (pups->prevframesunpacked != 0) {
        SNDPKTPLAYI_freeframes(pups->packetinstancehandle, pups->samplechan, pups->prevframesunpacked);
        pups->prevframesunpacked = 0;
    }
    while (framestoup > 0) {
        if (pups->bufframes != 0) {
            frames = func_002E2848(pups->bufframes, pups->buf, framestoup, &pups->xa.pdst);
            framestoup -= frames;
            pups->bufframes -= frames;
            pups->prevframesunpacked += frames;
        } else if (pups->curframe + 27 < pups->totalframes) {
            frames = (pups->totalframes - pups->curframe) / 28 * 28;
            if (framestoup < frames) {
                frames = (framestoup + 27) / 28 * 28;
            }
            pups->xa.frames = frames;
            pups->xa.psrc = pups->psample + pups->curframe * 15 / 28;
            framestoup -= frames;
            pups->decode(&pups->xa);
            pups->curframe += frames;
            pups->prevframesunpacked += frames;
        } else {
            if (pups->curframe < pups->totalframes) {
                pups->xa.frames = 28;
                pups->xa.psrc = pups->psample + pups->curframe * 15 / 28;
                pups->decode(&pups->xa);
                pups->curframe += 28;
                over = pups->curframe - pups->totalframes;
                framestoup -= 28 - over;
                pups->xa.pdst -= over;
                pups->prevframesunpacked += 28 - over;
            }
            pups->psample = (unsigned char*)SNDPKTPLAYI_get(pups->packetinstancehandle, pups->samplechan,
                                                            &pups->totalframes, &continuation);
            if (pups->psample != 0) {
                pups->xa.sample1 = (short)(float)((short*)pups->psample)[0];
                pups->xa.sample2 = (short)(float)((short*)pups->psample)[1];
                pups->psample += 4;
                pups->curframe = 0;
            } else if (framestoup > 0) {
                if (pups->prevframesunpacked != 0) {
                    libc__unoptimized_memset(pups->xa.pdst, 0, framestoup * 2);
                }
                pups->xa.pdst += framestoup;
                framestoup = 0;
            }
        }
    }
    pups->xa.pdst += framestoup;
    if (framestoup < 0) {
        framestoup = -framestoup;
        func_002DECAC(&pups->buf[pups->bufframes], pups->xa.pdst, framestoup * 2);
        pups->bufframes += framestoup;
        pups->prevframesunpacked -= framestoup;
    }
    return pups->prevframesunpacked;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", SFILTER_unpackxapfinit);
#ifdef SKIP_ASM
// 56.5%, see doc/problematic_functions.md
void SFILTER_unpackxapfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXAPFSTATE* pups = (UNPACKXAPFSTATE*)pstate;

    pups->sfn.filterfn = SFILTER_unpackxapf;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->psample = 0;
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->bufframes = 0;
    pups->prevframesunpacked = 0;
    pups->xa.sample1 = 0;
    pups->xa.sample2 = 0;
    pups->decode = func_002E28C8;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E1D80", func_002E2848);
#ifdef SKIP_ASM
// 83.8%, see doc/problematic_functions.md
// Moves up to want frames from the start of a buffer to *ppdst, advancing it, and the rest of the buffer down to its
// start. Returns the number moved out.
int func_002E2848(int have, short* pbuf, int want, short** ppdst)
{
    short* pdst = *ppdst;
    int i;
    int frames;
    int kept;

    frames = want;
    if (have < frames) {
        frames = have;
    }
    for (i = 0; i < frames; i++) {
        *pdst++ = pbuf[i];
    }
    for (kept = 0; i < have; kept++, i++) {
        pbuf[kept] = pbuf[i];
    }
    *ppdst = pdst;
    return frames;
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("_Unknown/tu_002E1D80", func_002E28C8);
