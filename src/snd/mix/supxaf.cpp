#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxaf);
#ifdef SKIP_ASM
// Decodes framestoup frames of an EA-XA sample, clearing what lies past its end; -1 once it has ended. Blocks are 28
// frames in 15 bytes; what a block gives beyond the frames asked for is kept for the next call.
int SFILTER_unpackxaf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXAFSTATE* pups = static_cast<UNPACKXAFSTATE*>(pstate);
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
        pups->xa.psrc = pups->psample + pups->curframe * XA_BLOCKBYTES / XA_BLOCKFRAMES;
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

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackgetframexaf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframexaf(void* pstate)
{
    return static_cast<UNPACKXAFSTATE*>(pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxafinit);
#ifdef SKIP_ASM
void SFILTER_unpackxafinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXAFSTATE* pups = static_cast<UNPACKXAFSTATE*>(pstate);

    pups->sfn.filterfn = SFILTER_unpackxaf;
    pups->psample = static_cast<unsigned char*>(pupip->psample);
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->bufframes = 0;
    pups->xa.sample1 = 0;
    pups->xa.sample2 = 0;
    pupip->unpackgetframe = SFILTER_unpackgetframexaf;
    pups->decode = SNDI_decodexa;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalfloop);
#ifdef SKIP_ASM
// SFILTER_unpackxalf once the sustain loop has been reached: goes back to the block with the sustain start at the end
// of the loop, restoring the history saved there.
int SFILTER_unpackxalfloop(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXALFSTATE* pups = static_cast<UNPACKXALFSTATE*>(pstate);
    short block[XA_BLOCKFRAMES + 2];
    short* psaved;
    short* pframe;
    int frames;
    int kept;
    int over;
    int i;

    pups->xa.pdst = pdst;
    while (framestoup > 0) {
        if (pups->bufframes != 0) {
            frames = SFILTER_takeframes(pups->bufframes, pups->buf, framestoup, &pups->xa.pdst);
            framestoup -= frames;
            pups->bufframes -= frames;
        } else if (pups->curframe + XA_BLOCKFRAMES - 1 < pups->sustainend) {
            pups->xa.frames = XA_BLOCKFRAMES;
            pups->xa.psrc = pups->psample + pups->curframe * XA_BLOCKBYTES / XA_BLOCKFRAMES;
            framestoup -= XA_BLOCKFRAMES;
            pups->decode(&pups->xa);
            pups->curframe += XA_BLOCKFRAMES;
        } else {
            psaved = pups->xa.pdst;
            pups->xa.frames = XA_BLOCKFRAMES;
            pups->xa.psrc = pups->psample + pups->curframe * XA_BLOCKBYTES / XA_BLOCKFRAMES;
            pups->xa.pdst = pups->buf;
            pups->decode(&pups->xa);
            pups->curframe += XA_BLOCKFRAMES;
            kept = XA_BLOCKFRAMES - (pups->curframe - pups->sustainend);
            pups->bufframes = kept + 1;
            pups->xa.sample1 = pups->sustainstarts1;
            pups->xa.sample2 = pups->sustainstarts2;
            pups->curframe = pups->sustainstart / XA_BLOCKFRAMES * XA_BLOCKFRAMES;
            if (pups->sustainstart % XA_BLOCKFRAMES != 0) {
                pups->xa.frames = XA_BLOCKFRAMES;
                pups->xa.psrc = pups->psample + pups->curframe * XA_BLOCKBYTES / XA_BLOCKFRAMES;
                pframe = block + 2;
                pups->xa.pdst = pframe;
                pups->decode(&pups->xa);
                pups->curframe += XA_BLOCKFRAMES;
                over = pups->curframe - pups->sustainstart;
                pframe = &block[XA_BLOCKFRAMES + 2 - over];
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

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalf);
#ifdef SKIP_ASM
// Decodes a looped EA-XA sample up to the block with the sustain start, whose history it saves; SFILTER_unpackxalfloop then
// takes over.
int SFILTER_unpackxalf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXALFSTATE* pups = static_cast<UNPACKXALFSTATE*>(pstate);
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
        left -= XA_BLOCKFRAMES - 1;
        if (framestoup < left) {
            frames = framestoup;
        } else {
            frames = left;
        }
        if (frames < 0) {
            frames = 0;
        }
        pups->xa.frames = frames;
        pups->xa.psrc = pups->psample + pups->curframe * XA_BLOCKBYTES / XA_BLOCKFRAMES;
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
        if (left < XA_BLOCKFRAMES) {
            pups->sustainstarts1 = pups->xa.sample1;
            pups->sustainstarts2 = pups->xa.sample2;
            pups->sfn.filterfn = SFILTER_unpackxalfloop;
            if (framestoup > 0) {
                pups->sfn.filterfn(pups, framestoup, psrc, pups->xa.pdst, pups->sfn.requester);
                return 1;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackgetframexalf);
#ifdef SKIP_ASM
int SFILTER_unpackgetframexalf(void* pstate)
{
    return static_cast<UNPACKXALFSTATE*>(pstate)->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalfinit);
#ifdef SKIP_ASM
void SFILTER_unpackxalfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXALFSTATE* pups = static_cast<UNPACKXALFSTATE*>(pstate);

    pups->sfn.filterfn = SFILTER_unpackxalf;
    pups->psample = static_cast<unsigned char*>(pupip->psample);
    pups->totalframes = pupip->totalframes;
    pups->curframe = 0;
    pups->sustainstart = pupip->sustainstart;
    pups->sustainend = pupip->sustainend;
    pups->bufframes = 0;
    pups->xa.sample1 = 0;
    pups->xa.sample2 = 0;
    pups->decode = SNDI_decodexa;
    pupip->unpackgetframe = SFILTER_unpackgetframexalf;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxapf);
#ifdef SKIP_ASM
// Decodes EA-XA from the packet player, fetching the next packet when the current one runs out; each packet starts with
// the decoder history. Without a packet the rest is cleared once anything played. Returns the frames produced since the
// last report.
int SFILTER_unpackxapf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKXAPFSTATE* pups = static_cast<UNPACKXAPFSTATE*>(pstate);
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
            frames = SFILTER_takeframes(pups->bufframes, pups->buf, framestoup, &pups->xa.pdst);
            framestoup -= frames;
            pups->bufframes -= frames;
            pups->prevframesunpacked += frames;
        } else if (pups->curframe + XA_BLOCKFRAMES - 1 < pups->totalframes) {
            frames = (pups->totalframes - pups->curframe) / XA_BLOCKFRAMES * XA_BLOCKFRAMES;
            if (framestoup < frames) {
                frames = (framestoup + XA_BLOCKFRAMES - 1) / XA_BLOCKFRAMES * XA_BLOCKFRAMES;
            }
            pups->xa.frames = frames;
            pups->xa.psrc = pups->psample + pups->curframe * XA_BLOCKBYTES / XA_BLOCKFRAMES;
            framestoup -= frames;
            pups->decode(&pups->xa);
            pups->curframe += frames;
            pups->prevframesunpacked += frames;
        } else {
            if (pups->curframe < pups->totalframes) {
                pups->xa.frames = XA_BLOCKFRAMES;
                pups->xa.psrc = pups->psample + pups->curframe * XA_BLOCKBYTES / XA_BLOCKFRAMES;
                pups->decode(&pups->xa);
                pups->curframe += XA_BLOCKFRAMES;
                over = pups->curframe - pups->totalframes;
                framestoup -= XA_BLOCKFRAMES - over;
                pups->xa.pdst -= over;
                pups->prevframesunpacked += XA_BLOCKFRAMES - over;
            }
            pups->psample = static_cast<unsigned char*>(
                SNDPKTPLAYI_get(pups->packetinstancehandle, pups->samplechan, &pups->totalframes, &continuation));
            if (pups->psample != 0) {
                pups->xa.sample1 = (short)(float)reinterpret_cast<short*>(pups->psample)[0];
                pups->xa.sample2 = (short)(float)reinterpret_cast<short*>(pups->psample)[1];
                pups->psample += 4;
                pups->curframe = 0;
            } else if (framestoup > 0) {
                if (pups->prevframesunpacked != 0) {
                    memset(pups->xa.pdst, 0, framestoup * sizeof(short));
                }
                pups->xa.pdst += framestoup;
                framestoup = 0;
            }
        }
    }
    pups->xa.pdst += framestoup;
    if (framestoup < 0) {
        framestoup = -framestoup;
        SNDI_memcpy(&pups->buf[pups->bufframes], pups->xa.pdst, framestoup * sizeof(short));
        pups->bufframes += framestoup;
        pups->prevframesunpacked -= framestoup;
    }
    return pups->prevframesunpacked;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxapfinit);
#ifdef SKIP_ASM
void SFILTER_unpackxapfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKXAPFSTATE* pups = static_cast<UNPACKXAPFSTATE*>(pstate);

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
    pups->decode = SNDI_decodexa;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_takeframes);
#ifdef SKIP_ASM
// Moves up to want frames from the start of a buffer to *ppdst, advancing it, and the rest of the buffer down to its
// start. Returns the number moved out.
int SFILTER_takeframes(int have, short* pbuf, int want, short** ppdst)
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

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/mix/supxaf", SNDI_decodexa);
#ifdef SKIP_ASM
extern int kXaPredictors[]; // descriptive name

// Decodes EA-XA blocks, 28 samples in 15 bytes, until the frames asked for are done. The high nibble of a block's first
// byte is the predictor and the low one, plus 8, the shift; each other byte is two samples, the high nibble first. The last
// two samples and the pointers are kept in pxa.
void SNDI_decodexa(XADECODE* pxa)
{
    int left;

    // $4 is in the clobbers although the asm never writes it: retail copies the argument out of it first.
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "daddu      $23, %2, $0\n"
                     "lw         $5, 0x4(%1)\n"
                     "lw         $6, 0x8(%1)\n"
                     "lw         $7, 0xC(%1)\n"
                     "lw         $22, 0x0(%1)\n"
                     "addi       $14, $0, -0x8000\n"
                     "addi       $15, $0, 0x7FFF\n"
                     "1:\n"
                     "blez       $22, 3f\n"
                     "nop\n"
                     "addi       $22, $22, -0x1C\n"
                     "lbu        $8, 0x0($6)\n"
                     "srl        $9, $8, 4\n"
                     "addi       $6, $6, 0x1\n"
                     "sll        $9, $9, 2\n"
                     "addiu      $13, $0, 0x2\n"
                     "add        $9, $9, $23\n"
                     "andi       $8, $8, 0xF\n"
                     "lw         $10, 0x0($9)\n"
                     "addi       $11, $8, 0x8\n"
                     "2:\n"
                     "lbu        $8, 0x0($6)\n"
                     "addi       $13, $13, -0x1\n"
                     "phmadh     $12, $5, $10\n"
                     "sra        $9, $8, 4\n"
                     "sll        $8, $8, 28\n"
                     "sll        $9, $9, 28\n"
                     "srav       $8, $8, $11\n"
                     "srav       $9, $9, $11\n"
                     "addi       $6, $6, 0x7\n"
                     "add        $9, $9, $12\n"
                     "sra        $9, $9, 8\n"
                     "pminw      $9, $9, $15\n"
                     "pmaxw      $9, $9, $14\n"
                     "pextlh     $5, $5, $9\n"
                     "phmadh     $12, $5, $10\n"
                     "sh         $9, 0x0($7)\n"
                     "add        $8, $8, $12\n"
                     "sra        $8, $8, 8\n"
                     "pminw      $8, $8, $15\n"
                     "pmaxw      $8, $8, $14\n"
                     "sh         $8, 0x2($7)\n"
                     "pextlh     $5, $5, $8\n"
                     "lbu        $8, -0x6($6)\n"
                     "phmadh     $12, $5, $10\n"
                     "sra        $9, $8, 4\n"
                     "sll        $8, $8, 28\n"
                     "sll        $9, $9, 28\n"
                     "srav       $8, $8, $11\n"
                     "srav       $9, $9, $11\n"
                     "add        $9, $9, $12\n"
                     "sra        $9, $9, 8\n"
                     "pminw      $9, $9, $15\n"
                     "pmaxw      $9, $9, $14\n"
                     "pextlh     $5, $5, $9\n"
                     "phmadh     $12, $5, $10\n"
                     "sh         $9, 0x4($7)\n"
                     "add        $8, $8, $12\n"
                     "sra        $8, $8, 8\n"
                     "pminw      $8, $8, $15\n"
                     "pmaxw      $8, $8, $14\n"
                     "sh         $8, 0x6($7)\n"
                     "pextlh     $5, $5, $8\n"
                     "lbu        $8, -0x5($6)\n"
                     "phmadh     $12, $5, $10\n"
                     "sra        $9, $8, 4\n"
                     "sll        $8, $8, 28\n"
                     "sll        $9, $9, 28\n"
                     "srav       $8, $8, $11\n"
                     "srav       $9, $9, $11\n"
                     "add        $9, $9, $12\n"
                     "sra        $9, $9, 8\n"
                     "pminw      $9, $9, $15\n"
                     "pmaxw      $9, $9, $14\n"
                     "pextlh     $5, $5, $9\n"
                     "phmadh     $12, $5, $10\n"
                     "sh         $9, 0x8($7)\n"
                     "add        $8, $8, $12\n"
                     "sra        $8, $8, 8\n"
                     "pminw      $8, $8, $15\n"
                     "pmaxw      $8, $8, $14\n"
                     "sh         $8, 0xA($7)\n"
                     "pextlh     $5, $5, $8\n"
                     "lbu        $8, -0x4($6)\n"
                     "phmadh     $12, $5, $10\n"
                     "sra        $9, $8, 4\n"
                     "sll        $8, $8, 28\n"
                     "sll        $9, $9, 28\n"
                     "srav       $8, $8, $11\n"
                     "srav       $9, $9, $11\n"
                     "add        $9, $9, $12\n"
                     "sra        $9, $9, 8\n"
                     "pminw      $9, $9, $15\n"
                     "pmaxw      $9, $9, $14\n"
                     "pextlh     $5, $5, $9\n"
                     "phmadh     $12, $5, $10\n"
                     "sh         $9, 0xC($7)\n"
                     "add        $8, $8, $12\n"
                     "sra        $8, $8, 8\n"
                     "pminw      $8, $8, $15\n"
                     "pmaxw      $8, $8, $14\n"
                     "sh         $8, 0xE($7)\n"
                     "pextlh     $5, $5, $8\n"
                     "lbu        $8, -0x3($6)\n"
                     "phmadh     $12, $5, $10\n"
                     "sra        $9, $8, 4\n"
                     "sll        $8, $8, 28\n"
                     "sll        $9, $9, 28\n"
                     "srav       $8, $8, $11\n"
                     "srav       $9, $9, $11\n"
                     "add        $9, $9, $12\n"
                     "sra        $9, $9, 8\n"
                     "pminw      $9, $9, $15\n"
                     "pmaxw      $9, $9, $14\n"
                     "pextlh     $5, $5, $9\n"
                     "phmadh     $12, $5, $10\n"
                     "sh         $9, 0x10($7)\n"
                     "add        $8, $8, $12\n"
                     "sra        $8, $8, 8\n"
                     "pminw      $8, $8, $15\n"
                     "pmaxw      $8, $8, $14\n"
                     "sh         $8, 0x12($7)\n"
                     "pextlh     $5, $5, $8\n"
                     "lbu        $8, -0x2($6)\n"
                     "phmadh     $12, $5, $10\n"
                     "sra        $9, $8, 4\n"
                     "sll        $8, $8, 28\n"
                     "sll        $9, $9, 28\n"
                     "srav       $8, $8, $11\n"
                     "srav       $9, $9, $11\n"
                     "add        $9, $9, $12\n"
                     "sra        $9, $9, 8\n"
                     "pminw      $9, $9, $15\n"
                     "pmaxw      $9, $9, $14\n"
                     "pextlh     $5, $5, $9\n"
                     "phmadh     $12, $5, $10\n"
                     "sh         $9, 0x14($7)\n"
                     "add        $8, $8, $12\n"
                     "sra        $8, $8, 8\n"
                     "pminw      $8, $8, $15\n"
                     "pmaxw      $8, $8, $14\n"
                     "sh         $8, 0x16($7)\n"
                     "pextlh     $5, $5, $8\n"
                     "lbu        $8, -0x1($6)\n"
                     "phmadh     $12, $5, $10\n"
                     "sra        $9, $8, 4\n"
                     "sll        $8, $8, 28\n"
                     "sll        $9, $9, 28\n"
                     "srav       $8, $8, $11\n"
                     "srav       $9, $9, $11\n"
                     "add        $9, $9, $12\n"
                     "sra        $9, $9, 8\n"
                     "pminw      $9, $9, $15\n"
                     "pmaxw      $9, $9, $14\n"
                     "pextlh     $5, $5, $9\n"
                     "phmadh     $12, $5, $10\n"
                     "sh         $9, 0x18($7)\n"
                     "add        $8, $8, $12\n"
                     "sra        $8, $8, 8\n"
                     "pminw      $8, $8, $15\n"
                     "pmaxw      $8, $8, $14\n"
                     "sh         $8, 0x1A($7)\n"
                     "addi       $7, $7, 0x1C\n"
                     "pextlh     $5, $5, $8\n"
                     "bgtzl      $13, 2b\n"
                     "nop\n"
                     "j          1b\n"
                     "nop\n"
                     "3:\n"
                     "sw         $5, 0x4(%1)\n"
                     "sw         $7, 0xC(%1)\n"
                     "daddu      %0, $22, $0\n"
                     ".set pop\n"
                     : "=r"(left)
                     : "r"(pxa), "r"(kXaPredictors)
                     : "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$22", "$23",
                       "hi", "lo", "memory");
    pxa->frames = left;
}
#endif

// The match needs this after the functions: the static initialiser is named after the first global that a file defines.
// The predictors: two 16-bit coefficients for each of the types.
int kXaPredictors[4] = { 0x00000000, 0x000000F0, 0xFF3001CC, 0xFF240188 };
