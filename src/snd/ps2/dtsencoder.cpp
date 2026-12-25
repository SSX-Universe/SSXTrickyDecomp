#include "common.h"
#include "eeasm.h"
#include "dtsencoder.h"
#include "eeregs.h"

#ifdef SKIP_ASM
// Descriptive names, as in SSX 3.
static tDtsState* snddtsbitpos;
static tDtsWork* snddtsstate;

#define DMACHCR_START 0x100
#define SPRDMA_WAIT 0x10000 // for DTSENC_dmatospr and DTSENC_dmafromspr: returns when the transfer is done
#define SCRATCHPAD 0x70000000

// A frame has 16 samples of each band in two halves of 8. The second half is one such block for every channel further on.
#define CHANBYTES_4_0 220
#define CHANBYTES_5_1 172
#define NEXT8_4_0 (4 * CHANBYTES_4_0)
#define NEXT8_5_1 (5 * CHANBYTES_5_1)
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", SNDSYS_linkdtsencoder);
#ifdef SKIP_ASM
void SNDSYS_linkdtsencoder()
{
    snddtsgetsizes = DTSENC_getbuffersize;
    snddtsinit = DTSENC_init;
    snddtsencode = DTSENC_encodeframe;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_dmatospr);
#ifdef SKIP_ASM
// Copies count quadwords to the scratchpad.
void DTSENC_dmatospr(void* source, void* dest, int count, int flags)
{
    do {
    } while (*D9_CHCR & DMACHCR_START);
    *D9_MADR = reinterpret_cast<int>(source);
    *D9_SADR = reinterpret_cast<int>(dest);
    *D9_QWC = count;
    *D9_CHCR = DMACHCR_START;
    if (flags & SPRDMA_WAIT) {
        do {
        } while (*D9_CHCR & DMACHCR_START);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_dmafromspr);
#ifdef SKIP_ASM
// Copies count quadwords from the scratchpad.
void DTSENC_dmafromspr(void* source, void* dest, int count, int flags)
{
    do {
    } while (*D8_CHCR & DMACHCR_START);
    *D8_MADR = reinterpret_cast<int>(dest);
    *D8_SADR = reinterpret_cast<int>(source);
    *D8_QWC = count;
    *D8_CHCR = DMACHCR_START;
    if (flags & SPRDMA_WAIT) {
        do {
        } while (*D8_CHCR & DMACHCR_START);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_putbits);
#ifdef SKIP_ASM
// Appends the low n bits of a value, most significant first, to the encoder's output frame. Bytes are addressed with
// the index XOR 1 (the frame is stored as byte-swapped 16-bit words) and each one is cleared when first written.
void DTSENC_putbits(int value, int n)
{
    unsigned int bits = value << (32 - n);
    int byte;
    int room;
    int take;
    int rem;
    bits = bits >> (32 - n);
    while (n > 0) {
        byte = snddtsbitpos->bitpos >> 3;
        if (byte & 1) {
            byte = byte - 1;
        } else {
            byte = byte + 1;
        }
        room = 8 - (snddtsbitpos->bitpos & 7);
        if (room == 8) {
            snddtsbitpos->frame[byte] = 0;
        }
        take = (room >= n) ? n : room;
        rem = n - take;
        snddtsbitpos->frame[byte] |= (bits >> rem) << (room - take);
        n = rem;
        snddtsbitpos->bitpos += take;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_writeheader);
#ifdef SKIP_ASM
// Writes what is the same in every frame: the S/PDIF preamble, the DTS frame header and the side information. The scale
// factors, the subwoofer and the samples go in between later.
void DTSENC_writeheader(void)
{
    int i;
    int j;

    snddtsbitpos->bitpos = 0;
    DTSENC_putbits(0xF8724E1F, 32); // the preamble's sync words
    DTSENC_putbits(0x000B3EE8, 32); // DTS with 512 samples a frame; the frame's size in bits, 2013 * 8
    DTSENC_putbits(0x7FFE8001, 32); // the frame's sync word
    DTSENC_putbits(0x0FC3C7DC, 28); // a normal frame, 16 blocks of 32 samples, 2013 bytes
    // the speakers
    if (snddtsbitpos->mode == DTS_4_0) {
        DTSENC_putbits(8, 6);
    } else {
        DTSENC_putbits(9, 6);
    }
    DTSENC_putbits(0x6E000, 19); // 48 kHz, 1536 kbit/s
    DTSENC_putbits((snddtsbitpos->numchan - 1) | 0x021C0000, 26); // with a subwoofer channel; the number of channels

    // For each channel: 24 bands, none of them vector coded or joined, and the code books of the values below
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(22, 5);
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(23, 5);
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(0, 3);
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(3, 2);
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(1, 1);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(3, 2);
    }
    for (j = 6; j < 11; j++) {
        for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(7, 3);
    }
    DTSENC_putbits(8, 5); // two halves of 8 samples
    for (i = 0; i < snddtsbitpos->numchan; i++) DTSENC_putbits(0, 24);
    // The quantizer of each band: 13 has 10-bit codes, 11 has 8-bit and 8 has 5-bit ones
    for (i = 0; i < snddtsbitpos->numchan; i++) {
        j = 0;
        switch (snddtsbitpos->mode) {
        case DTS_4_0:
            for (; j < 14; j++) DTSENC_putbits(13, 5);
            for (; j < 24; j++) DTSENC_putbits(11, 5);
            break;
        case DTS_5_1:
        default:
            for (; j < 5; j++) DTSENC_putbits(13, 5);
            for (; j < 14; j++) DTSENC_putbits(11, 5);
            for (; j < 24; j++) DTSENC_putbits(8, 5);
            break;
        }
    }
    for (i = 0; i < snddtsbitpos->numchan; i++) {
        DTSENC_putbits(0, 24);
        DTSENC_putbits(0, 24);
    }
    // The sync word after the last sample
    if (snddtsbitpos->mode == DTS_4_0) {
        snddtsbitpos->frame[232] = 0;
        snddtsbitpos->frame[1995] = 0xFF;
        snddtsbitpos->frame[1994] = 0xFF;
    } else {
        snddtsbitpos->frame[2005] |= 7;
        snddtsbitpos->frame[2004] = 0xFF;
        snddtsbitpos->frame[2007] = 0xF8;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_encodelfe);
#ifdef SKIP_ASM
// Encodes a frame of the subwoofer: 8 samples as 8-bit codes, and the index of their scale factor. The largest sample picks
// that index, through the small table below 4, otherwise from its logarithm: the float's bits as an integer are nearly
// proportional to it, and a look at the table corrects the estimate.
void DTSENC_encodelfe(char* input, signed char* scaleindex, signed char* codes)
{
    float buf[8];
    float max;
    float min;
    float scale;
    int i;
    int estimate;
    int index;

    max = 0.0f;
    min = 0.0f;
    DTSENC_decimatelfe(reinterpret_cast<short*>(input), buf, snddtsbitpos->lfehistory, snddtslfefilter);
    for (i = 0; i < 8; i++) {
        if (max < buf[i]) {
            max = buf[i];
        } else if (buf[i] < min) {
            min = buf[i];
        }
    }
    min = -min;
    if (max < min) {
        max = min;
    }
    if (max < 4.0f) {
        index = snddtslfescale[(int)max];
    } else {
        estimate = (int)((float)*reinterpret_cast<int*>(&max) * 6.524646209982166e-07f) - 696;
        index = estimate + 1;
        if (max < (float)snddtsscalefactors[estimate]) {
            index = estimate;
        }
    }
    *scaleindex = index;
    scale = 1.0f / (float)snddtsscalefactors[index] * 28.571428298950195f; // the format's step is 0.035
    for (i = 0; i < 8; i++) {
        codes[i] = (int)(buf[i] * scale);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_filterblock);
#ifdef SKIP_ASM
// Splits a channel's 512 samples into bands: 16 times 32 samples, four of these a pass. history is the end of the channel's
// last frame. Uses DMA when the work area is in the scratchpad and both buffers are in main memory.
void DTSENC_filterblock(char* source, char* output, char* history)
{
    int useDma;
    int i;

    if (snddtsstate->inspr) {
        useDma = (reinterpret_cast<unsigned int>(source) & SCRATCHPAD) != SCRATCHPAD &&
                 (reinterpret_cast<unsigned int>(history) & SCRATCHPAD) != SCRATCHPAD;
    } else {
        useDma = 0;
    }
    if (useDma) {
        DTSENC_dmatospr(history, snddtsstate->pinput, snddtsbitpos->historysize >> 2, 0);
        DTSENC_s16tofloat(source, snddtsstate->pinput + snddtsbitpos->historysize, 512);
        do {
        } while (*D9_CHCR & DMACHCR_START);
    } else {
        DTSENC_copyblock(history, snddtsstate->pinput, snddtsbitpos->historysize);
    }

    for (i = 0; i < 4; i++) {
        if (useDma) {
            if (snddtsbitpos->historysize == DTS_HISTORY_4TAP) {
                DTSENC_window4(snddtsstate->pinput + i * 128, snddtsstate->pwindow,
                              snddtsstate->work0);
            } else if (snddtsbitpos->historysize == DTS_HISTORY_6TAP) {
                DTSENC_window6(snddtsstate->pinput + i * 128, snddtsstate->pwindow,
                              snddtsstate->work0);
            } else {
                DTSENC_window8(snddtsstate->pinput + i * 128, snddtsstate->pwindow,
                              snddtsstate->work0);
            }
        } else {
            DTSENC_s16tofloat(source, snddtsstate->pinput + snddtsbitpos->historysize, 128);
            if (snddtsbitpos->historysize == DTS_HISTORY_4TAP) {
                DTSENC_window4(snddtsstate->pinput, snddtsstate->pwindow, snddtsstate->work0);
            } else if (snddtsbitpos->historysize == DTS_HISTORY_6TAP) {
                DTSENC_window6(snddtsstate->pinput, snddtsstate->pwindow, snddtsstate->work0);
            } else {
                DTSENC_window8(snddtsstate->pinput, snddtsstate->pwindow, snddtsstate->work0);
            }
            DTSENC_copyblock(snddtsstate->pinput + 128, snddtsstate->pinput, snddtsbitpos->historysize);
        }
        source += 128 * sizeof(short);
        DTSENC_transform1(snddtsstate->work0);
        DTSENC_transform2(snddtsstate->work0, snddtsstate->work1);
        DTSENC_transform3(snddtsstate->work1, snddtsstate->work0);
        DTSENC_transform4(snddtsstate->work0, snddtsstate->work1);
        DTSENC_transform5(snddtsstate->work1, snddtsstate->work0);
        DTSENC_transform6(snddtsstate->work0, snddtsstate->pcos4);
        DTSENC_transform7(snddtsstate->work0, snddtsstate->pcos8, snddtsstate->work1);
        DTSENC_transform8(snddtsstate->work1, snddtsstate->pcos16, snddtsstate->work0);
        DTSENC_transform9(snddtsstate->work0, snddtsstate->pcos32, snddtsstate->work1);
        DTSENC_transform10(snddtsstate->work1, snddtsstate->pbandlevels, output, 64);
        output += 0x10;
    }

    if (useDma) {
        DTSENC_dmafromspr(snddtsstate->pinput + 512, history, snddtsbitpos->historysize >> 2, SPRDMA_WAIT);
    } else {
        DTSENC_copyblock(snddtsstate->pinput, history, snddtsbitpos->historysize);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize40);
#ifdef SKIP_ASM
// Quantizes one channel's 24 bands and packs them into the frame: a scale factor per band from its peak (as in
// DTSENC_encodelfe), then 10-bit codes for bands 0-13 and 8-bit codes for the rest. The bytes of each 16-bit word are
// swapped, so out[1] comes before out[0].
void DTSENC_quantize40(int ch)
{
    tChannel* block;
    unsigned char *scale;
    unsigned char *out;
    unsigned short *quantized;
    unsigned char *codeBytes;
    float x;
    int i;
    int estimate;
    int index;

    block = snddtsbitpos->chan[ch];
    DTSENC_bandpeaks(snddtsstate, snddtsstate->pinput);
    scale = block->scaleindex;
    for (i = 0; i < 24; i++) {
        x = snddtsstate->pinput[i] * snddtsbitpos->peakscale[i];
        if (x < 4.0f) {
            index = snddtslfescale[(int)x];
        } else {
            estimate = (int)((float)*reinterpret_cast<int*>(&x) * 6.5246462099821656e-07f) - 696;
            index = estimate + 1;
            if (x < (float)snddtsscalefactors[estimate]) {
                index = estimate;
            }
        }
        block->scaleindex[i] = index;
    }
    out = snddtsbitpos->frame + (ch * CHANBYTES_4_0 + 234);
    quantized = snddtsstate->codes;
    for (i = 0; i < 14; i++) {
        DTSENC_quantize10bit(snddtsstate->samples[i], quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = quantized[0] >> 2;
        out[0] = (quantized[0] << 6) | (quantized[1] >> 4);
        out[3] = (quantized[1] << 4) | (quantized[2] >> 6);
        out[2] = (quantized[2] << 2) | (quantized[3] >> 8);
        out[5] = quantized[3];
        out[4] = quantized[4] >> 2;
        out[7] = (quantized[4] << 6) | (quantized[5] >> 4);
        out[6] = (quantized[5] << 4) | (quantized[6] >> 6);
        out[9] = (quantized[6] << 2) | (quantized[7] >> 8);
        out[8] = quantized[7];
        out[NEXT8_4_0 + 1] = quantized[8] >> 2;
        out[NEXT8_4_0 + 0] = (quantized[8] << 6) | (quantized[9] >> 4);
        out[NEXT8_4_0 + 3] = (quantized[9] << 4) | (quantized[10] >> 6);
        out[NEXT8_4_0 + 2] = (quantized[10] << 2) | (quantized[11] >> 8);
        out[NEXT8_4_0 + 5] = quantized[11];
        out[NEXT8_4_0 + 4] = quantized[12] >> 2;
        out[NEXT8_4_0 + 7] = (quantized[12] << 6) | (quantized[13] >> 4);
        out[NEXT8_4_0 + 6] = (quantized[13] << 4) | (quantized[14] >> 6);
        out[NEXT8_4_0 + 9] = (quantized[14] << 2) | (quantized[15] >> 8);
        out[NEXT8_4_0 + 8] = quantized[15];
        out += 10;
    }
    for (; i < 24; i++) {
        DTSENC_quantize8bit(snddtsstate->samples[i], reinterpret_cast<unsigned char*>(quantized),
                            1.0f / (float)snddtsscalefactors[scale[i]]);
        codeBytes = reinterpret_cast<unsigned char*>(quantized);
        out[1] = codeBytes[0];
        out[0] = codeBytes[1];
        out[3] = codeBytes[2];
        out[2] = codeBytes[3];
        out[5] = codeBytes[4];
        out[4] = codeBytes[5];
        out[7] = codeBytes[6];
        out[6] = codeBytes[7];
        out[NEXT8_4_0 + 1] = codeBytes[8];
        out[NEXT8_4_0 + 0] = codeBytes[9];
        out[NEXT8_4_0 + 3] = codeBytes[10];
        out[NEXT8_4_0 + 2] = codeBytes[11];
        out[NEXT8_4_0 + 5] = codeBytes[12];
        out[NEXT8_4_0 + 4] = codeBytes[13];
        out[NEXT8_4_0 + 7] = codeBytes[14];
        out[NEXT8_4_0 + 6] = codeBytes[15];
        out += 8;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_packscales40);
#ifdef SKIP_ASM
// Packs every channel's 24 scale factor indices of 7 bits into the frame, two channels (42 bytes) at a time. The frame is
// made of halfwords, so the two bytes of each pair change places.
void DTSENC_packscales40(void)
{
    unsigned char* out;
    unsigned char* sf;
    int i;

    out = snddtsbitpos->frame + 141;
    for (i = 0; i < snddtsbitpos->numchan; i += 2) {
        sf = snddtsbitpos->chan[i]->scaleindex;
        out[-1] = (sf[0] << 1) | (sf[1] >> 6);
        out[2] = (sf[1] << 2) | (sf[2] >> 5);
        out[1] = (sf[2] << 3) | (sf[3] >> 4);
        out[4] = (sf[3] << 4) | (sf[4] >> 3);
        out[3] = (sf[4] << 5) | (sf[5] >> 2);
        out[6] = (sf[5] << 6) | (sf[6] >> 1);
        out[5] = (sf[6] << 7) | sf[7];
        out[8] = (sf[8] << 1) | (sf[9] >> 6);
        out[7] = (sf[9] << 2) | (sf[10] >> 5);
        out[10] = (sf[10] << 3) | (sf[11] >> 4);
        out[9] = (sf[11] << 4) | (sf[12] >> 3);
        out[12] = (sf[12] << 5) | (sf[13] >> 2);
        out[11] = (sf[13] << 6) | (sf[14] >> 1);
        out[14] = (sf[14] << 7) | sf[15];
        out[13] = (sf[16] << 1) | (sf[17] >> 6);
        out[16] = (sf[17] << 2) | (sf[18] >> 5);
        out[15] = (sf[18] << 3) | (sf[19] >> 4);
        out[18] = (sf[19] << 4) | (sf[20] >> 3);
        out[17] = (sf[20] << 5) | (sf[21] >> 2);
        out[20] = (sf[21] << 6) | (sf[22] >> 1);
        out[19] = (sf[22] << 7) | sf[23];
        sf = snddtsbitpos->chan[i + 1]->scaleindex;
        out[22] = (sf[0] << 1) | (sf[1] >> 6);
        out[21] = (sf[1] << 2) | (sf[2] >> 5);
        out[24] = (sf[2] << 3) | (sf[3] >> 4);
        out[23] = (sf[3] << 4) | (sf[4] >> 3);
        out[26] = (sf[4] << 5) | (sf[5] >> 2);
        out[25] = (sf[5] << 6) | (sf[6] >> 1);
        out[28] = (sf[6] << 7) | sf[7];
        out[27] = (sf[8] << 1) | (sf[9] >> 6);
        out[30] = (sf[9] << 2) | (sf[10] >> 5);
        out[29] = (sf[10] << 3) | (sf[11] >> 4);
        out[32] = (sf[11] << 4) | (sf[12] >> 3);
        out[31] = (sf[12] << 5) | (sf[13] >> 2);
        out[34] = (sf[13] << 6) | (sf[14] >> 1);
        out[33] = (sf[14] << 7) | sf[15];
        out[36] = (sf[16] << 1) | (sf[17] >> 6);
        out[35] = (sf[17] << 2) | (sf[18] >> 5);
        out[38] = (sf[18] << 3) | (sf[19] >> 4);
        out[37] = (sf[19] << 4) | (sf[20] >> 3);
        out[40] = (sf[20] << 5) | (sf[21] >> 2);
        out[39] = (sf[21] << 6) | (sf[22] >> 1);
        out[42] = (sf[22] << 7) | sf[23];
        out += 42;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize51);
#ifdef SKIP_ASM
// DTSENC_quantize40 for five channels: 10-bit codes for bands 0-4, 8-bit codes for bands 5-13 and 5-bit codes for bands
// 14-23, two bands per pass. The channels don't start on a byte, so the first and last ones keep their neighbour's bits.
void DTSENC_quantize51(int ch)
{
    tChannel* block;
    unsigned char* scale;
    unsigned char* out;
    unsigned short* quantized;
    unsigned char* bytes;
    float x;
    int i;
    int estimate;
    int index;

    block = snddtsbitpos->chan[ch];
    DTSENC_bandpeaks(snddtsstate, snddtsstate->pinput);
    scale = block->scaleindex;
    for (i = 0; i < 24; i++) {
        x = snddtsstate->pinput[i] * snddtsbitpos->peakscale[i];
        if (x < 4.0f) {
            index = snddtslfescale[(int)x];
        } else {
            // log2 from the float's bits, then a check against the table entry
            estimate = (int)((float)*reinterpret_cast<int*>(&x) * 6.5246462099821656e-07f) - 696;
            index = estimate + 1;
            if (x < (float)snddtsscalefactors[estimate]) {
                index = estimate;
            }
        }
        block->scaleindex[i] = index;
    }
    out = snddtsbitpos->frame + (ch * CHANBYTES_5_1 + 284);
    quantized = snddtsstate->codes;
    bytes = reinterpret_cast<unsigned char*>(quantized);
    for (i = 0; i < 5; i++) {
        DTSENC_quantize10bit(snddtsstate->samples[i], quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (quantized[0] >> 7);
        out[0] = (quantized[0] << 1) | (quantized[1] >> 9);
        out[3] = quantized[1] >> 1;
        out[2] = (quantized[1] << 7) | (quantized[2] >> 3);
        out[5] = (quantized[2] << 5) | (quantized[3] >> 5);
        out[4] = (quantized[3] << 3) | (quantized[4] >> 7);
        out[7] = (quantized[4] << 1) | (quantized[5] >> 9);
        out[6] = quantized[5] >> 1;
        out[9] = (quantized[5] << 7) | (quantized[6] >> 3);
        out[8] = (quantized[6] << 5) | (quantized[7] >> 5);
        out[11] = (out[11] & 7) | (quantized[7] << 3);
        out[NEXT8_5_1 + 1] = (out[NEXT8_5_1 + 1] & 0xF8) | (quantized[8] >> 7);
        out[NEXT8_5_1 + 0] = (quantized[8] << 1) | (quantized[9] >> 9);
        out[NEXT8_5_1 + 3] = quantized[9] >> 1;
        out[NEXT8_5_1 + 2] = (quantized[9] << 7) | (quantized[10] >> 3);
        out[NEXT8_5_1 + 5] = (quantized[10] << 5) | (quantized[11] >> 5);
        out[NEXT8_5_1 + 4] = (quantized[11] << 3) | (quantized[12] >> 7);
        out[NEXT8_5_1 + 7] = (quantized[12] << 1) | (quantized[13] >> 9);
        out[NEXT8_5_1 + 6] = quantized[13] >> 1;
        out[NEXT8_5_1 + 9] = (quantized[13] << 7) | (quantized[14] >> 3);
        out[NEXT8_5_1 + 8] = (quantized[14] << 5) | (quantized[15] >> 5);
        out[NEXT8_5_1 + 11] = (out[NEXT8_5_1 + 11] & 7) | (quantized[15] << 3);
        out += 10;
    }
    for (; i < 14; i++) {
        DTSENC_quantize8bit(snddtsstate->samples[i], reinterpret_cast<unsigned char*>(quantized),
                            1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (bytes[0] >> 5);
        out[0] = (bytes[0] << 3) | (bytes[1] >> 5);
        out[3] = (bytes[1] << 3) | (bytes[2] >> 5);
        out[2] = (bytes[2] << 3) | (bytes[3] >> 5);
        out[5] = (bytes[3] << 3) | (bytes[4] >> 5);
        out[4] = (bytes[4] << 3) | (bytes[5] >> 5);
        out[7] = (bytes[5] << 3) | (bytes[6] >> 5);
        out[6] = (bytes[6] << 3) | (bytes[7] >> 5);
        out[9] = (out[9] & 7) | (bytes[7] << 3);
        out[NEXT8_5_1 + 1] = (out[NEXT8_5_1 + 1] & 0xF8) | (bytes[8] >> 5);
        out[NEXT8_5_1 + 0] = (bytes[8] << 3) | (bytes[9] >> 5);
        out[NEXT8_5_1 + 3] = (bytes[9] << 3) | (bytes[10] >> 5);
        out[NEXT8_5_1 + 2] = (bytes[10] << 3) | (bytes[11] >> 5);
        out[NEXT8_5_1 + 5] = (bytes[11] << 3) | (bytes[12] >> 5);
        out[NEXT8_5_1 + 4] = (bytes[12] << 3) | (bytes[13] >> 5);
        out[NEXT8_5_1 + 7] = (bytes[13] << 3) | (bytes[14] >> 5);
        out[NEXT8_5_1 + 6] = (bytes[14] << 3) | (bytes[15] >> 5);
        out[NEXT8_5_1 + 9] = (out[NEXT8_5_1 + 9] & 7) | (bytes[15] << 3);
        out += 8;
    }
    for (; i < 24; i += 2) {
        DTSENC_quantize5bit(snddtsstate->samples[i], reinterpret_cast<unsigned char*>(quantized),
                            1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (bytes[0] >> 2);
        out[0] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[3] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[2] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[5] = bytes[6] | (bytes[5] << 5);
        out[4] = (out[4] & 7) | (bytes[7] << 3);
        out[NEXT8_5_1 + 1] = (out[NEXT8_5_1 + 1] & 0xF8) | (bytes[8] >> 2);
        out[NEXT8_5_1 + 0] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[NEXT8_5_1 + 3] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[NEXT8_5_1 + 2] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[NEXT8_5_1 + 5] = bytes[14] | (bytes[13] << 5);
        out[NEXT8_5_1 + 4] = (out[NEXT8_5_1 + 4] & 7) | (bytes[15] << 3);
        DTSENC_quantize5bit(snddtsstate->samples[i + 1], reinterpret_cast<unsigned char*>(quantized),
                            1.0f / (float)snddtsscalefactors[scale[i + 1]]);
        out[4] = (out[4] & 0xF8) | (bytes[0] >> 2);
        out[7] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[6] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[9] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[8] = bytes[6] | (bytes[5] << 5);
        out[11] = (out[11] & 7) | (bytes[7] << 3);
        out[NEXT8_5_1 + 4] = (out[NEXT8_5_1 + 4] & 0xF8) | (bytes[8] >> 2);
        out[NEXT8_5_1 + 7] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[NEXT8_5_1 + 6] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[NEXT8_5_1 + 9] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[NEXT8_5_1 + 8] = bytes[14] | (bytes[13] << 5);
        out[NEXT8_5_1 + 11] = (out[NEXT8_5_1 + 11] & 7) | (bytes[15] << 3);
        out += 10;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_packscales51);
#ifdef SKIP_ASM
// Packs every channel's scale factor indices and then the subwoofer into the frame. A channel takes 21 bytes, so every
// other one starts in the second byte of a halfword.
void DTSENC_packscales51(char** inputs)
{
    signed char values[8];
    signed char index;
    unsigned char *out;
    unsigned char *sf;
    tChannel* blk;
    int i;

    out = snddtsbitpos->frame + 170;
    for (i = 0; i < snddtsbitpos->numchan; i++) {
        blk = snddtsbitpos->chan[i];
        sf = blk->scaleindex;
        if (i & 1) {
            out[-1] = (out[-1] & 0xF8) | (sf[0] >> 4);
            out[2] = (sf[0] << 4) | (sf[1] >> 3);
            out[1] = (sf[1] << 5) | (sf[2] >> 2);
            out[4] = (sf[2] << 6) | (sf[3] >> 1);
            out[3] = (sf[3] << 7) | sf[4];
            out[6] = (sf[5] << 1) | (sf[6] >> 6);
            out[5] = (sf[6] << 2) | (sf[7] >> 5);
            out[8] = (sf[7] << 3) | (sf[8] >> 4);
            out[7] = (sf[8] << 4) | (sf[9] >> 3);
            out[10] = (sf[9] << 5) | (sf[10] >> 2);
            out[9] = (sf[10] << 6) | (sf[11] >> 1);
            out[12] = (sf[11] << 7) | sf[12];
            out[11] = (sf[13] << 1) | (sf[14] >> 6);
            out[14] = (sf[14] << 2) | (sf[15] >> 5);
            out[13] = (sf[15] << 3) | (sf[16] >> 4);
            out[16] = (sf[16] << 4) | (sf[17] >> 3);
            out[15] = (sf[17] << 5) | (sf[18] >> 2);
            out[18] = (sf[18] << 6) | (sf[19] >> 1);
            out[17] = (sf[19] << 7) | sf[20];
            out[20] = (sf[21] << 1) | (sf[22] >> 6);
            out[19] = (sf[22] << 2) | (sf[23] >> 5);
            out[21] = (out[21] & 7) | (sf[23] << 3);
        } else {
            out[1] = (out[1] & 0xF8) | (sf[0] >> 4);
            out[0] = (sf[0] << 4) | (sf[1] >> 3);
            out[3] = (sf[1] << 5) | (sf[2] >> 2);
            out[2] = (sf[2] << 6) | (sf[3] >> 1);
            out[5] = (sf[3] << 7) | sf[4];
            out[4] = (sf[5] << 1) | (sf[6] >> 6);
            out[7] = (sf[6] << 2) | (sf[7] >> 5);
            out[6] = (sf[7] << 3) | (sf[8] >> 4);
            out[9] = (sf[8] << 4) | (sf[9] >> 3);
            out[8] = (sf[9] << 5) | (sf[10] >> 2);
            out[11] = (sf[10] << 6) | (sf[11] >> 1);
            out[10] = (sf[11] << 7) | sf[12];
            out[13] = (sf[13] << 1) | (sf[14] >> 6);
            out[12] = (sf[14] << 2) | (sf[15] >> 5);
            out[15] = (sf[15] << 3) | (sf[16] >> 4);
            out[14] = (sf[16] << 4) | (sf[17] >> 3);
            out[17] = (sf[17] << 5) | (sf[18] >> 2);
            out[16] = (sf[18] << 6) | (sf[19] >> 1);
            out[19] = (sf[19] << 7) | sf[20];
            out[18] = (sf[21] << 1) | (sf[22] >> 6);
            out[21] = (sf[22] << 2) | (sf[23] >> 5);
            out[20] = (out[20] & 7) | (sf[23] << 3);
        }
        out += 21;
    }
    out = snddtsbitpos->frame + 275;
    DTSENC_encodelfe(inputs[5], &index, values);
    out[-1] = (out[-1] & 0xF8) | (values[0] >> 5);
    out[2] = (values[0] << 5) | (values[1] >> 5);
    out[1] = (values[1] << 5) | (values[2] >> 5);
    out[4] = (values[2] << 5) | (values[3] >> 5);
    out[3] = (values[3] << 5) | (values[4] >> 5);
    out[6] = (values[4] << 5) | (values[5] >> 5);
    out[5] = (values[5] << 5) | (values[6] >> 5);
    out[8] = (values[6] << 5) | (values[7] >> 5);
    out[7] = (values[7] << 5) | ((unsigned char)index >> 5);
    out[10] = (out[10] & 7) | (index << 5);
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_getbuffersize);
#ifdef SKIP_ASM
// The sizes of the two buffers for a mode and a quality from 0 to 100: the encoder's state and its work area. Returns
// -1 for a bad mode and -2 for a bad quality.
int DTSENC_getbuffersize(int mode, int quality, int* statesize, int* worksize)
{
    int history;
    int numchan;
    if (quality < 0) {
        return -2;
    }
    if (quality < 34) {
        history = DTS_HISTORY_4TAP;
    } else if (quality < 67) {
        history = DTS_HISTORY_6TAP;
    } else if (quality < 101) {
        history = DTS_HISTORY_8TAP;
    } else {
        return -2;
    }
    if (mode == DTS_4_0) {
        numchan = 4;
    } else if (mode == DTS_5_1) {
        numchan = 5;
    } else {
        return -1;
    }
    // Each block may need up to 16 bytes more to be aligned.
    *statesize = (history * 4 + sizeof(tChannel) + 32) * numchan + sizeof(tDtsState) + 16;
    // Floats for a channel's history and for its 512 samples behind theirs, then 0xC00 bytes for tDtsWork and the tables.
    *worksize = (history + (history + 512)) * 4 + 0xC00;
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_init);
#ifdef SKIP_ASM
// Sets up the encoder state in a buffer for a mode and quality; returns -1 for a bad mode and -2 for a bad quality.
int DTSENC_init(int mode, int quality, char* buf)
{
    int i;
    int j;

    buf = reinterpret_cast<char*>(((reinterpret_cast<int>(buf) - 1) | 0xF) + 1);
    snddtsbitpos = reinterpret_cast<tDtsState*>(buf);
    buf += sizeof(tDtsState);
    if (quality < 0) {
        return -2;
    }
    if (quality < 34) {
        snddtsbitpos->historysize = DTS_HISTORY_4TAP;
    } else if (quality < 67) {
        snddtsbitpos->historysize = DTS_HISTORY_6TAP;
    } else if (quality < 101) {
        snddtsbitpos->historysize = DTS_HISTORY_8TAP;
    } else {
        return -2;
    }
    if (mode == DTS_4_0) {
        snddtsbitpos->numchan = 4;
    } else if (mode == DTS_5_1) {
        snddtsbitpos->numchan = 5;
    } else {
        return -1;
    }
    snddtsbitpos->frame = 0;
    snddtsbitpos->mode = mode;
    for (i = 0; i < snddtsbitpos->numchan; i++) {
        tChannel* blk;
        buf = reinterpret_cast<char*>(((reinterpret_cast<int>(buf) - 1) | 0xF) + 1);
        blk = reinterpret_cast<tChannel*>(buf);
        snddtsbitpos->chan[i] = blk;
        buf = reinterpret_cast<char*>(((reinterpret_cast<int>(buf) + sizeof(tChannel) - 1) | 0xF) + 1);
        blk->history = reinterpret_cast<tDtsHistory*>(buf);
        buf += snddtsbitpos->historysize * sizeof(tDtsHistory);
        for (j = 0; j < snddtsbitpos->historysize; j++) {
            snddtsbitpos->chan[i]->history[j].value = 0.0f;
        }
    }
    for (i = 0; i < 6; i++) {
        snddtsbitpos->lfehistory[i] = 0.0f;
    }
    i = 0;
    switch (mode) {
    case DTS_4_0:
        for (; i < 14; i++) {
            snddtsbitpos->peakscale[i] = 1.0f / 511.0f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->peakscale[i] = 1.0f / 127.0f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        break;
    case DTS_5_1:
    default:
        for (; i < 5; i++) {
            snddtsbitpos->peakscale[i] = 1.0f / 511.0f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 14; i++) {
            snddtsbitpos->peakscale[i] = 1.0f / 127.0f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->peakscale[i] = 1.0f / 15.0f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.190000057f;
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_encodeframe);
#ifdef SKIP_ASM
// Encodes one frame from the channels' input into an output buffer; returns -3 for a misaligned input or output.
int DTSENC_encodeframe(char** data, int output, char* buf)
{
    int i;

    if (output & 1) {
        return -3;
    }
    buf = reinterpret_cast<char*>(((reinterpret_cast<int>(buf) - 1) | 0xF) + 1);
    snddtsstate = reinterpret_cast<tDtsWork*>(buf);
    snddtsstate->inspr = (reinterpret_cast<int>(buf) & SCRATCHPAD) == SCRATCHPAD;
    if (snddtsstate->inspr) {
        buf += sizeof(tDtsWork);
        snddtsstate->pwindow = reinterpret_cast<float*>(buf);
        if (snddtsbitpos->historysize == DTS_HISTORY_4TAP) {
            DTSENC_dmatospr(snddtsqmfwindow0, buf, sizeof(snddtsqmfwindow0) / 16, 0);
            buf += sizeof(snddtsqmfwindow0);
        } else if (snddtsbitpos->historysize == DTS_HISTORY_6TAP) {
            DTSENC_dmatospr(snddtsqmfwindow1, buf, sizeof(snddtsqmfwindow1) / 16, 0);
            buf += sizeof(snddtsqmfwindow1);
        } else {
            DTSENC_dmatospr(snddtsqmfwindow2, buf, sizeof(snddtsqmfwindow2) / 16, 0);
            buf += sizeof(snddtsqmfwindow2);
        }
        snddtsstate->pinput = reinterpret_cast<float*>(buf);
        buf += (snddtsbitpos->historysize + 512) * 4;
        snddtsstate->pcos4 = reinterpret_cast<float*>(buf);
        snddtsstate->pcos8 = reinterpret_cast<float*>(buf + 0x10);
        snddtsstate->pcos16 = reinterpret_cast<float*>(buf + 0x30);
        snddtsstate->pcos32 = reinterpret_cast<float*>(buf + 0x60);
        snddtsstate->pbandlevels = reinterpret_cast<float*>(buf + 0xC0);
        DTSENC_dmatospr(snddtscos4, buf, 18, SPRDMA_WAIT); // the five tables follow each other in memory
    } else {
        snddtsstate->pinput = reinterpret_cast<float*>(buf + sizeof(tDtsWork));
        if (snddtsbitpos->historysize == DTS_HISTORY_4TAP) {
            snddtsstate->pwindow = snddtsqmfwindow0;
        } else if (snddtsbitpos->historysize == DTS_HISTORY_6TAP) {
            snddtsstate->pwindow = snddtsqmfwindow1;
        } else if (snddtsbitpos->historysize == DTS_HISTORY_8TAP) {
            snddtsstate->pwindow = snddtsqmfwindow2;
        }
        snddtsstate->pcos4 = snddtscos4;
        snddtsstate->pcos8 = snddtscos8;
        snddtsstate->pcos16 = snddtscos16;
        snddtsstate->pcos32 = snddtscos32;
        snddtsstate->pbandlevels = snddtsbandlevels;
    }
    if (snddtsbitpos->frame != reinterpret_cast<unsigned char*>(output)) {
        snddtsbitpos->frame = reinterpret_cast<unsigned char*>(output);
        snddtsbitpos->bitpos = 0;
        DTSENC_writeheader();
    }
    for (i = 0; i < snddtsbitpos->numchan; i++) {
        if (reinterpret_cast<int>(data[i]) & 0xF) {
            return -3;
        }
        DTSENC_filterblock(data[i], reinterpret_cast<char*>(snddtsstate),
                           reinterpret_cast<char*>(snddtsbitpos->chan[i]->history));
        if (snddtsbitpos->mode == DTS_4_0) {
            DTSENC_quantize40(i);
        } else {
            DTSENC_quantize51(i);
        }
    }
    if (snddtsbitpos->mode == DTS_4_0) {
        DTSENC_packscales40();
    } else {
        DTSENC_packscales51(data);
    }
    return 0;
}
#endif

// EA's hand-written functions from here to the end of the file start at multiples of 16, in SSX 3 too; only
// DTSENC_quantize10bit doesn't. ALIGN_TO_16 is the alignment of the function that follows, and what fills the space behind the
// one before. It stands only where that space is more than one nop.

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_copyblock);
#ifdef SKIP_ASM
// Copies count words, 32 a pass and at least one pass, through vf1 to vf8. Both sides are 16-byte aligned.
void DTSENC_copyblock(void* source, void* dest, int count)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "srl $2, %2, 5\n"
                     "1:\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "lqc2 $vf5, 0x40(%0)\n"
                     "lqc2 $vf6, 0x50(%0)\n"
                     "lqc2 $vf7, 0x60(%0)\n"
                     "lqc2 $vf8, 0x70(%0)\n"
                     "sqc2 $vf1, 0x0(%1)\n"
                     "sqc2 $vf2, 0x10(%1)\n"
                     "sqc2 $vf3, 0x20(%1)\n"
                     "sqc2 $vf4, 0x30(%1)\n"
                     "sqc2 $vf5, 0x40(%1)\n"
                     "sqc2 $vf6, 0x50(%1)\n"
                     "addiu $2, $2, -1\n"
                     "sqc2 $vf7, 0x60(%1)\n"
                     "addiu %0, %0, 0x80\n"
                     "sqc2 $vf8, 0x70(%1)\n"
                     "bnez $2, 1b\n"
                     "addiu %1, %1, 0x80\n"
                     ".set pop\n"
                     : "+r"(source), "+r"(dest)
                     : "r"(count)
                     : "$2", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_s16tofloat);
#ifdef SKIP_ASM
// Converts count 16-bit samples to floats scaled by 256, 16 a pass: MMI widens them to sample << 8, VU0 converts.
void DTSENC_s16tofloat(void* source, void* dest, int count)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "srl $2, %2, 4\n"
                     "1:\n"
                     "ld $7, 0x0(%0)\n"
                     "ld $8, 0x8(%0)\n"
                     "ld $9, 0x10(%0)\n"
                     "ld $10, 0x18(%0)\n"
                     "pextlh $7, $7, $0\n"
                     "pextlh $8, $8, $0\n"
                     "pextlh $9, $9, $0\n"
                     "pextlh $10, $10, $0\n"
                     "psraw $7, $7, 8\n"
                     "psraw $8, $8, 8\n"
                     "psraw $9, $9, 8\n"
                     "psraw $10, $10, 8\n"
                     "qmtc2.ni $7, $vf1\n"
                     "qmtc2.ni $8, $vf2\n"
                     "qmtc2.ni $9, $vf3\n"
                     "qmtc2.ni $10, $vf4\n"
                     "vitof0.xyzw $vf1, $vf1\n"
                     "vitof0.xyzw $vf2, $vf2\n"
                     "vitof0.xyzw $vf3, $vf3\n"
                     "vitof0.xyzw $vf4, $vf4\n"
                     "sqc2 $vf1, 0x0(%1)\n"
                     "sqc2 $vf2, 0x10(%1)\n"
                     "addiu $2, $2, -1\n"
                     "sqc2 $vf3, 0x20(%1)\n"
                     "addiu %0, %0, 0x20\n"
                     "sqc2 $vf4, 0x30(%1)\n"
                     "bnez $2, 1b\n"
                     "addiu %1, %1, 0x40\n"
                     ".set pop\n"
                     : "+r"(source), "+r"(dest)
                     : "r"(count)
                     : "$2", "$7", "$8", "$9", "$10", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window4);
#ifdef SKIP_ASM
// Windows one block with the 4-tap prototype filter: 16 passes of 4 outputs, each the sum over t < 4 of
// weights[t] * input[j + 2t]. VU0 does the sums and MMI transposes them.
void DTSENC_window4(void* input, void* weights, void* out)
{
    int i = 16;
    __asm__ volatile(".set noreorder\n"
                     "1:\n"
                     "lqc2       $vf1, 0x0(%2)\n"
                     "lqc2       $vf2, 0x100(%2)\n"
                     "lqc2       $vf3, 0x200(%2)\n"
                     "lqc2       $vf4, 0x300(%2)\n"
                     "lqc2       $vf5, 0x0(%1)\n"
                     "lqc2       $vf6, 0x80(%1)\n"
                     "lqc2       $vf7, 0x100(%1)\n"
                     "lqc2       $vf8, 0x180(%1)\n"
                     "lqc2       $vf9, 0x200(%1)\n"
                     "lqc2       $vf10, 0x280(%1)\n"
                     "lqc2       $vf11, 0x300(%1)\n"
                     "lqc2       $vf12, 0x380(%1)\n"
                     "lqc2       $vf13, 0x400(%1)\n"
                     "lqc2       $vf14, 0x480(%1)\n"
                     "vmula.xyzw ACC, $vf1, $vf5\n"
                     "vmadda.xyzw ACC, $vf2, $vf7\n"
                     "vmadda.xyzw ACC, $vf3, $vf9\n"
                     "vmadd.xyzw $vf5, $vf4, $vf11\n"
                     "vmula.xyzw ACC, $vf1, $vf6\n"
                     "vmadda.xyzw ACC, $vf2, $vf8\n"
                     "vmadda.xyzw ACC, $vf3, $vf10\n"
                     "vmadd.xyzw $vf6, $vf4, $vf12\n"
                     "vmula.xyzw ACC, $vf1, $vf7\n"
                     "vmadda.xyzw ACC, $vf2, $vf9\n"
                     "vmadda.xyzw ACC, $vf3, $vf11\n"
                     "vmadd.xyzw $vf7, $vf4, $vf13\n"
                     "vmula.xyzw ACC, $vf1, $vf8\n"
                     "vmadda.xyzw ACC, $vf2, $vf10\n"
                     "vmadda.xyzw ACC, $vf3, $vf12\n"
                     "vmadd.xyzw $vf8, $vf4, $vf14\n"
                     "qmfc2.ni   $7, $vf5\n"
                     "qmfc2.ni   $8, $vf6\n"
                     "qmfc2.ni   $9, $vf7\n"
                     "qmfc2.ni   $10, $vf8\n"
                     "pextlw     $11, $8, $7\n"
                     "pextuw     $8, $8, $7\n"
                     "pextlw     $12, $10, $9\n"
                     "pextuw     $10, $10, $9\n"
                     "pcpyld     $7, $12, $11\n"
                     "pcpyud     $9, $11, $12\n"
                     "pcpyld     $11, $10, $8\n"
                     "pcpyud     $12, $8, $10\n"
                     "sq         $7, 0x0(%3)\n"
                     "addiu      %0, %0, -0x1\n"
                     "sq         $9, 0x10(%3)\n"
                     "addiu      %1, %1, 0x10\n"
                     "sq         $11, 0x20(%3)\n"
                     "addiu      %2, %2, 0x10\n"
                     "sq         $12, 0x30(%3)\n"
                     "bnez       %0, 1b\n"
                     "addiu      %3, %3, 0x40\n"
                     ".set reorder\n"
                     : "+r"(i), "+r"(input), "+r"(weights), "+r"(out)
                     :
                     : "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window6);
#ifdef SKIP_ASM
ALIGN_TO_16;
// DTSENC_window4 with 6 taps.
void DTSENC_window6(void* input, void* weights, void* out)
{
    int i = 16;
    __asm__ volatile(
        ".set noreorder\n"
        "1:\n"
        "lqc2       $vf1, 0x0(%2)\n"
        "lqc2       $vf2, 0x100(%2)\n"
        "lqc2       $vf3, 0x200(%2)\n"
        "lqc2       $vf4, 0x300(%2)\n"
        "lqc2       $vf5, 0x400(%2)\n"
        "lqc2       $vf6, 0x500(%2)\n"
        "lqc2       $vf7, 0x0(%1)\n"
        "lqc2       $vf8, 0x80(%1)\n"
        "lqc2       $vf9, 0x100(%1)\n"
        "lqc2       $vf10, 0x180(%1)\n"
        "lqc2       $vf11, 0x200(%1)\n"
        "lqc2       $vf12, 0x280(%1)\n"
        "lqc2       $vf13, 0x300(%1)\n"
        "lqc2       $vf14, 0x380(%1)\n"
        "lqc2       $vf15, 0x400(%1)\n"
        "lqc2       $vf16, 0x480(%1)\n"
        "lqc2       $vf17, 0x500(%1)\n"
        "lqc2       $vf18, 0x580(%1)\n"
        "lqc2       $vf19, 0x600(%1)\n"
        "lqc2       $vf20, 0x680(%1)\n"
        "vmula.xyzw ACC, $vf1, $vf7\n"
        "vmadda.xyzw ACC, $vf2, $vf9\n"
        "vmadda.xyzw ACC, $vf3, $vf11\n"
        "vmadda.xyzw ACC, $vf4, $vf13\n"
        "vmadda.xyzw ACC, $vf5, $vf15\n"
        "vmadd.xyzw $vf7, $vf6, $vf17\n"
        "vmula.xyzw ACC, $vf1, $vf8\n"
        "vmadda.xyzw ACC, $vf2, $vf10\n"
        "vmadda.xyzw ACC, $vf3, $vf12\n"
        "vmadda.xyzw ACC, $vf4, $vf14\n"
        "vmadda.xyzw ACC, $vf5, $vf16\n"
        "vmadd.xyzw $vf8, $vf6, $vf18\n"
        "vmula.xyzw ACC, $vf1, $vf9\n"
        "vmadda.xyzw ACC, $vf2, $vf11\n"
        "vmadda.xyzw ACC, $vf3, $vf13\n"
        "vmadda.xyzw ACC, $vf4, $vf15\n"
        "vmadda.xyzw ACC, $vf5, $vf17\n"
        "vmadd.xyzw $vf9, $vf6, $vf19\n"
        "vmula.xyzw ACC, $vf1, $vf10\n"
        "vmadda.xyzw ACC, $vf2, $vf12\n"
        "vmadda.xyzw ACC, $vf3, $vf14\n"
        "vmadda.xyzw ACC, $vf4, $vf16\n"
        "vmadda.xyzw ACC, $vf5, $vf18\n"
        "vmadd.xyzw $vf10, $vf6, $vf20\n"
        "qmfc2.ni   $7, $vf7\n"
        "qmfc2.ni   $8, $vf8\n"
        "qmfc2.ni   $9, $vf9\n"
        "qmfc2.ni   $10, $vf10\n"
        "pextlw     $11, $8, $7\n"
        "pextuw     $8, $8, $7\n"
        "pextlw     $12, $10, $9\n"
        "pextuw     $10, $10, $9\n"
        "pcpyld     $7, $12, $11\n"
        "pcpyud     $9, $11, $12\n"
        "pcpyld     $11, $10, $8\n"
        "pcpyud     $12, $8, $10\n"
        "sq         $7, 0x0(%3)\n"
        "addiu      %0, %0, -0x1\n"
        "sq         $9, 0x10(%3)\n"
        "addiu      %1, %1, 0x10\n"
        "sq         $11, 0x20(%3)\n"
        "addiu      %2, %2, 0x10\n"
        "sq         $12, 0x30(%3)\n"
        "bnez       %0, 1b\n"
        "addiu      %3, %3, 0x40\n"
        ".set reorder\n"
        : "+r"(i), "+r"(input), "+r"(weights), "+r"(out)
        :
        : "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window8);
#ifdef SKIP_ASM
// DTSENC_window4 with 8 taps.
void DTSENC_window8(void* input, void* weights, void* out)
{
    int i = 16;
    __asm__ volatile(
        ".set noreorder\n"
        "1:\n"
        "lqc2       $vf1, 0x0(%2)\n"
        "lqc2       $vf2, 0x100(%2)\n"
        "lqc2       $vf3, 0x200(%2)\n"
        "lqc2       $vf4, 0x300(%2)\n"
        "lqc2       $vf5, 0x400(%2)\n"
        "lqc2       $vf6, 0x500(%2)\n"
        "lqc2       $vf7, 0x600(%2)\n"
        "lqc2       $vf8, 0x700(%2)\n"
        "lqc2       $vf9, 0x0(%1)\n"
        "lqc2       $vf10, 0x80(%1)\n"
        "lqc2       $vf11, 0x100(%1)\n"
        "lqc2       $vf12, 0x180(%1)\n"
        "lqc2       $vf13, 0x200(%1)\n"
        "lqc2       $vf14, 0x280(%1)\n"
        "lqc2       $vf15, 0x300(%1)\n"
        "lqc2       $vf16, 0x380(%1)\n"
        "lqc2       $vf17, 0x400(%1)\n"
        "lqc2       $vf18, 0x480(%1)\n"
        "lqc2       $vf19, 0x500(%1)\n"
        "lqc2       $vf20, 0x580(%1)\n"
        "lqc2       $vf21, 0x600(%1)\n"
        "lqc2       $vf22, 0x680(%1)\n"
        "lqc2       $vf23, 0x700(%1)\n"
        "lqc2       $vf24, 0x780(%1)\n"
        "lqc2       $vf25, 0x800(%1)\n"
        "lqc2       $vf26, 0x880(%1)\n"
        "vmula.xyzw ACC, $vf1, $vf9\n"
        "vmadda.xyzw ACC, $vf2, $vf11\n"
        "vmadda.xyzw ACC, $vf3, $vf13\n"
        "vmadda.xyzw ACC, $vf4, $vf15\n"
        "vmadda.xyzw ACC, $vf5, $vf17\n"
        "vmadda.xyzw ACC, $vf6, $vf19\n"
        "vmadda.xyzw ACC, $vf7, $vf21\n"
        "vmadd.xyzw $vf9, $vf8, $vf23\n"
        "vmula.xyzw ACC, $vf1, $vf10\n"
        "vmadda.xyzw ACC, $vf2, $vf12\n"
        "vmadda.xyzw ACC, $vf3, $vf14\n"
        "vmadda.xyzw ACC, $vf4, $vf16\n"
        "vmadda.xyzw ACC, $vf5, $vf18\n"
        "vmadda.xyzw ACC, $vf6, $vf20\n"
        "vmadda.xyzw ACC, $vf7, $vf22\n"
        "vmadd.xyzw $vf10, $vf8, $vf24\n"
        "vmula.xyzw ACC, $vf1, $vf11\n"
        "vmadda.xyzw ACC, $vf2, $vf13\n"
        "vmadda.xyzw ACC, $vf3, $vf15\n"
        "vmadda.xyzw ACC, $vf4, $vf17\n"
        "vmadda.xyzw ACC, $vf5, $vf19\n"
        "vmadda.xyzw ACC, $vf6, $vf21\n"
        "vmadda.xyzw ACC, $vf7, $vf23\n"
        "vmadd.xyzw $vf11, $vf8, $vf25\n"
        "vmula.xyzw ACC, $vf1, $vf12\n"
        "vmadda.xyzw ACC, $vf2, $vf14\n"
        "vmadda.xyzw ACC, $vf3, $vf16\n"
        "vmadda.xyzw ACC, $vf4, $vf18\n"
        "vmadda.xyzw ACC, $vf5, $vf20\n"
        "vmadda.xyzw ACC, $vf6, $vf22\n"
        "vmadda.xyzw ACC, $vf7, $vf24\n"
        "vmadd.xyzw $vf12, $vf8, $vf26\n"
        "qmfc2.ni   $7, $vf9\n"
        "qmfc2.ni   $8, $vf10\n"
        "qmfc2.ni   $9, $vf11\n"
        "qmfc2.ni   $10, $vf12\n"
        "pextlw     $11, $8, $7\n"
        "pextuw     $8, $8, $7\n"
        "pextlw     $12, $10, $9\n"
        "pextuw     $10, $10, $9\n"
        "pcpyld     $7, $12, $11\n"
        "pcpyud     $9, $11, $12\n"
        "pcpyld     $11, $10, $8\n"
        "pcpyud     $12, $8, $10\n"
        "sq         $7, 0x0(%3)\n"
        "addiu      %0, %0, -0x1\n"
        "sq         $9, 0x10(%3)\n"
        "addiu      %1, %1, 0x10\n"
        "sq         $11, 0x20(%3)\n"
        "addiu      %2, %2, 0x10\n"
        "sq         $12, 0x30(%3)\n"
        "bnez       %0, 1b\n"
        "addiu      %3, %3, 0x40\n"
        ".set reorder\n"
        : "+r"(i), "+r"(input), "+r"(weights), "+r"(out)
        :
        : "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform1);
#ifdef SKIP_ASM
ALIGN_TO_16;
// First pass of the filterbank's transform: four butterflies over mirrored rows of the 64-row block, in place. The back
// pointer and the counter are the asm's own.
void DTSENC_transform1(void* src)
{
    __asm__ volatile(".set noreorder\n"
                     "addiu      $2, $0, 4\n"
                     "addiu      $5, %0, 0x1F0\n"
                     "1:\n"
                     "lqc2       $vf9, 0x200(%0)\n"
                     "lqc2       $vf10, 0x210(%0)\n"
                     "lqc2       $vf11, 0x220(%0)\n"
                     "lqc2       $vf12, 0x230(%0)\n"
                     "lqc2       $vf13, 0x1d0($5)\n"
                     "lqc2       $vf14, 0x1e0($5)\n"
                     "lqc2       $vf15, 0x1f0($5)\n"
                     "lqc2       $vf16, 0x200($5)\n"
                     "lqc2       $vf1, 0x0(%0)\n"
                     "lqc2       $vf2, 0x10(%0)\n"
                     "lqc2       $vf3, 0x20(%0)\n"
                     "lqc2       $vf4, 0x30(%0)\n"
                     "lqc2       $vf5, -0x30($5)\n"
                     "lqc2       $vf6, -0x20($5)\n"
                     "lqc2       $vf7, -0x10($5)\n"
                     "lqc2       $vf8, 0x0($5)\n"
                     "vadd.xyzw  $vf16, $vf9, $vf16\n"
                     "vadd.xyzw  $vf15, $vf10, $vf15\n"
                     "vadd.xyzw  $vf14, $vf11, $vf14\n"
                     "vadd.xyzw  $vf13, $vf12, $vf13\n"
                     "vsub.xyzw  $vf9, $vf1, $vf8\n"
                     "vsub.xyzw  $vf10, $vf2, $vf7\n"
                     "vsub.xyzw  $vf11, $vf3, $vf6\n"
                     "vsub.xyzw  $vf12, $vf4, $vf5\n"
                     "vsub.xyzw  $vf8, $vf8, $vf1\n"
                     "vsub.xyzw  $vf7, $vf7, $vf2\n"
                     "vsub.xyzw  $vf6, $vf6, $vf3\n"
                     "vsub.xyzw  $vf5, $vf5, $vf4\n"
                     "vsub.xyzw  $vf1, $vf9, $vf16\n"
                     "vsub.xyzw  $vf2, $vf10, $vf15\n"
                     "vsub.xyzw  $vf3, $vf11, $vf14\n"
                     "vsub.xyzw  $vf4, $vf12, $vf13\n"
                     "vsub.xyzw  $vf8, $vf8, $vf16\n"
                     "vsub.xyzw  $vf7, $vf7, $vf15\n"
                     "vsub.xyzw  $vf6, $vf6, $vf14\n"
                     "vsub.xyzw  $vf5, $vf5, $vf13\n"
                     "sqc2       $vf1, 0x0(%0)\n"
                     "sqc2       $vf2, 0x10(%0)\n"
                     "sqc2       $vf3, 0x20(%0)\n"
                     "sqc2       $vf4, 0x30(%0)\n"
                     "sqc2       $vf5, -0x30($5)\n"
                     "sqc2       $vf6, -0x20($5)\n"
                     "addiu      $2, $2, -1\n"
                     "sqc2       $vf7, -0x10($5)\n"
                     "addiu      %0, %0, 0x40\n"
                     "sqc2       $vf8, 0x0($5)\n"
                     "bnez       $2, 1b\n"
                     "addiu      $5, $5, -0x40\n"
                     ".set reorder\n"
                     : "+r"(src)
                     :
                     : "$2", "$5", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform2);
#ifdef SKIP_ASM
// Four passes of eight rows: each row is added to the next one, and the last row is carried into the next pass.
void DTSENC_transform2(void* src, void* dst)
{
    int i = 4;
    __asm__ volatile(".set noreorder\n"
                     "vsub.xyzw  $vf1, $vf0, $vf0\n"
                     "1:\n"
                     "lqc2       $vf2, 0x0(%1)\n"
                     "lqc2       $vf3, 0x10(%1)\n"
                     "lqc2       $vf4, 0x20(%1)\n"
                     "lqc2       $vf5, 0x30(%1)\n"
                     "lqc2       $vf6, 0x40(%1)\n"
                     "lqc2       $vf7, 0x50(%1)\n"
                     "lqc2       $vf8, 0x60(%1)\n"
                     "lqc2       $vf9, 0x70(%1)\n"
                     "vadd.xyzw  $vf1, $vf1, $vf2\n"
                     "vadd.xyzw  $vf2, $vf2, $vf3\n"
                     "vadd.xyzw  $vf3, $vf3, $vf4\n"
                     "vadd.xyzw  $vf4, $vf4, $vf5\n"
                     "vadd.xyzw  $vf5, $vf5, $vf6\n"
                     "vadd.xyzw  $vf6, $vf6, $vf7\n"
                     "vadd.xyzw  $vf7, $vf7, $vf8\n"
                     "vadd.xyzw  $vf8, $vf8, $vf9\n"
                     "sqc2       $vf2, 0x0(%2)\n"
                     "sqc2       $vf4, 0x10(%2)\n"
                     "sqc2       $vf6, 0x20(%2)\n"
                     "sqc2       $vf8, 0x30(%2)\n"
                     "sqc2       $vf1, 0x100(%2)\n"
                     "sqc2       $vf3, 0x110(%2)\n"
                     "addiu      %0, %0, -1\n"
                     "sqc2       $vf5, 0x120(%2)\n"
                     "addiu      %1, %1, 0x80\n"
                     "sqc2       $vf7, 0x130(%2)\n"
                     "vmove.xyzw $vf1, $vf9\n"
                     "bnez       %0, 1b\n"
                     "addiu      %2, %2, 0x40\n"
                     ".set reorder\n"
                     : "+r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform3);
#ifdef SKIP_ASM
ALIGN_TO_16;
// Descriptive names for the vu0 steps below, from SSX 3's dtsencoder.
static inline void vu0LoadRows16(const void* p)
{
    __asm__ volatile(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x10(%0)\n"
        "lqc2       $vf3, 0x20(%0)\n"
        "lqc2       $vf4, 0x30(%0)\n"
        "lqc2       $vf5, 0x40(%0)\n"
        "lqc2       $vf6, 0x50(%0)\n"
        "lqc2       $vf7, 0x60(%0)\n"
        "lqc2       $vf8, 0x70(%0)\n"
        "lqc2       $vf9, 0x80(%0)\n"
        "lqc2       $vf10, 0x90(%0)\n"
        "lqc2       $vf11, 0xA0(%0)\n"
        "lqc2       $vf12, 0xB0(%0)\n"
        "lqc2       $vf13, 0xC0(%0)\n"
        "lqc2       $vf14, 0xD0(%0)\n"
        "lqc2       $vf15, 0xE0(%0)\n"
        "lqc2       $vf16, 0xF0(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreFirstRow(void* d)
{
    __asm__ volatile("sqc2       $vf1, 0x80(%0)\n" : : "r"(d) : "memory");
}

static inline void vu0AddNext1to15(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf1, $vf1, $vf2\n"
        "vadd.xyzw  $vf2, $vf2, $vf3\n"
        "vadd.xyzw  $vf3, $vf3, $vf4\n"
        "vadd.xyzw  $vf4, $vf4, $vf5\n"
        "vadd.xyzw  $vf5, $vf5, $vf6\n"
        "vadd.xyzw  $vf6, $vf6, $vf7\n"
        "vadd.xyzw  $vf7, $vf7, $vf8\n"
        "vadd.xyzw  $vf8, $vf8, $vf9\n"
        "vadd.xyzw  $vf9, $vf9, $vf10\n"
        "vadd.xyzw  $vf10, $vf10, $vf11\n"
        "vadd.xyzw  $vf11, $vf11, $vf12\n"
        "vadd.xyzw  $vf12, $vf12, $vf13\n"
        "vadd.xyzw  $vf13, $vf13, $vf14\n"
        "vadd.xyzw  $vf14, $vf14, $vf15\n"
        "vadd.xyzw  $vf15, $vf15, $vf16\n");
}

static inline void vu0StoreOddSums(void* d)
{
    __asm__ volatile(
        "sqc2       $vf1, 0x0(%0)\n"
        "sqc2       $vf3, 0x10(%0)\n"
        "sqc2       $vf5, 0x20(%0)\n"
        "sqc2       $vf7, 0x30(%0)\n"
        "sqc2       $vf9, 0x40(%0)\n"
        "sqc2       $vf11, 0x50(%0)\n"
        "sqc2       $vf13, 0x60(%0)\n"
        "sqc2       $vf15, 0x70(%0)\n"
        : : "r"(d) : "memory");
}

static inline void vu0StoreEvenSums(void* d)
{
    __asm__ volatile(
        "sqc2       $vf2, 0x90(%0)\n"
        "sqc2       $vf4, 0xA0(%0)\n"
        "sqc2       $vf6, 0xB0(%0)\n"
        "sqc2       $vf8, 0xC0(%0)\n"
        "sqc2       $vf10, 0xD0(%0)\n"
        "sqc2       $vf12, 0xE0(%0)\n"
        "sqc2       $vf14, 0xF0(%0)\n"
        : : "r"(d) : "memory");
}

static inline void vu0LoadEvenRows(const void* p)
{
    __asm__ volatile(
        "lqc2       $vf1, 0x100(%0)\n"
        "lqc2       $vf2, 0x120(%0)\n"
        "lqc2       $vf3, 0x140(%0)\n"
        "lqc2       $vf4, 0x160(%0)\n"
        "lqc2       $vf5, 0x180(%0)\n"
        "lqc2       $vf6, 0x1A0(%0)\n"
        "lqc2       $vf7, 0x1C0(%0)\n"
        "lqc2       $vf8, 0x1E0(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreCopy8(void* d)
{
    __asm__ volatile(
        "sqc2       $vf1, 0x100(%0)\n"
        "sqc2       $vf2, 0x110(%0)\n"
        "sqc2       $vf3, 0x120(%0)\n"
        "sqc2       $vf4, 0x130(%0)\n"
        "sqc2       $vf5, 0x140(%0)\n"
        "sqc2       $vf6, 0x150(%0)\n"
        "sqc2       $vf7, 0x160(%0)\n"
        "sqc2       $vf8, 0x170(%0)\n"
        : : "r"(d) : "memory");
}

static inline void vu0LoadOddRows(const void* p)
{
    __asm__ volatile(
        "lqc2       $vf1, 0x110(%0)\n"
        "lqc2       $vf2, 0x130(%0)\n"
        "lqc2       $vf3, 0x150(%0)\n"
        "lqc2       $vf4, 0x170(%0)\n"
        "lqc2       $vf5, 0x190(%0)\n"
        "lqc2       $vf6, 0x1B0(%0)\n"
        "lqc2       $vf7, 0x1D0(%0)\n"
        "lqc2       $vf8, 0x1F0(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreFirstRow2(void* d)
{
    __asm__ volatile("sqc2       $vf1, 0x180(%0)\n" : : "r"(d) : "memory");
}

static inline void vu0AddNext1to7(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf1, $vf1, $vf2\n"
        "vadd.xyzw  $vf2, $vf2, $vf3\n"
        "vadd.xyzw  $vf3, $vf3, $vf4\n"
        "vadd.xyzw  $vf4, $vf4, $vf5\n"
        "vadd.xyzw  $vf5, $vf5, $vf6\n"
        "vadd.xyzw  $vf6, $vf6, $vf7\n"
        "vadd.xyzw  $vf7, $vf7, $vf8\n");
}

static inline void vu0StoreSums7(void* d)
{
    __asm__ volatile(
        ".set noreorder\n"
        "sqc2       $vf1, 0x190(%0)\n"
        "sqc2       $vf2, 0x1A0(%0)\n"
        "sqc2       $vf3, 0x1B0(%0)\n"
        "sqc2       $vf4, 0x1C0(%0)\n"
        "sqc2       $vf5, 0x1D0(%0)\n"
        "sqc2       $vf6, 0x1E0(%0)\n"
        "sqc2       $vf7, 0x1F0(%0)\n"
        ".set reorder\n"
        : : "r"(d) : "memory");
}

// Adds each row to the next one, over 16 rows and then over the odd ones of the next 16; the even ones are copied.
void DTSENC_transform3(void* src, void* dst)
{
    vu0LoadRows16(src);
    vu0StoreFirstRow(dst);
    vu0AddNext1to15();
    vu0StoreOddSums(dst);
    vu0StoreEvenSums(dst);
    vu0LoadEvenRows(src);
    vu0StoreCopy8(dst);
    vu0LoadOddRows(src);
    vu0StoreFirstRow2(dst);
    vu0AddNext1to7();
    vu0StoreSums7(dst);
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform4);
#ifdef SKIP_ASM
// The first eight rows are each added to the next one; the next three blocks add their even rows in pairs.
void DTSENC_transform4(void* src, void* dst)
{
    int i;
    __asm__ volatile(".set noreorder\n"
                     "lqc2       $vf1, 0x0(%1)\n"
                     "lqc2       $vf2, 0x10(%1)\n"
                     "lqc2       $vf3, 0x20(%1)\n"
                     "lqc2       $vf4, 0x30(%1)\n"
                     "lqc2       $vf5, 0x40(%1)\n"
                     "lqc2       $vf6, 0x50(%1)\n"
                     "lqc2       $vf7, 0x60(%1)\n"
                     "lqc2       $vf8, 0x70(%1)\n"
                     "sqc2       $vf1, 0x40(%2)\n"
                     "vadd.xyzw  $vf1, $vf1, $vf2\n"
                     "vadd.xyzw  $vf2, $vf2, $vf3\n"
                     "vadd.xyzw  $vf3, $vf3, $vf4\n"
                     "vadd.xyzw  $vf4, $vf4, $vf5\n"
                     "vadd.xyzw  $vf5, $vf5, $vf6\n"
                     "vadd.xyzw  $vf6, $vf6, $vf7\n"
                     "vadd.xyzw  $vf7, $vf7, $vf8\n"
                     "sqc2       $vf1, 0x0(%2)\n"
                     "sqc2       $vf3, 0x10(%2)\n"
                     "sqc2       $vf5, 0x20(%2)\n"
                     "sqc2       $vf7, 0x30(%2)\n"
                     "sqc2       $vf2, 0x50(%2)\n"
                     "addiu      %0, $0, 3\n"
                     "sqc2       $vf4, 0x60(%2)\n"
                     "addiu      %1, %1, 0x80\n"
                     "sqc2       $vf6, 0x70(%2)\n"
                     "addiu      %2, %2, 0x80\n"
                     "1:\n"
                     "lqc2       $vf1, 0x0(%1)\n"
                     "lqc2       $vf2, 0x10(%1)\n"
                     "lqc2       $vf3, 0x20(%1)\n"
                     "lqc2       $vf4, 0x30(%1)\n"
                     "lqc2       $vf5, 0x40(%1)\n"
                     "lqc2       $vf6, 0x50(%1)\n"
                     "lqc2       $vf7, 0x60(%1)\n"
                     "lqc2       $vf8, 0x70(%1)\n"
                     "sqc2       $vf1, 0x0(%2)\n"
                     "sqc2       $vf3, 0x10(%2)\n"
                     "sqc2       $vf5, 0x20(%2)\n"
                     "sqc2       $vf7, 0x30(%2)\n"
                     "vadd.xyzw  $vf3, $vf2, $vf4\n"
                     "vadd.xyzw  $vf4, $vf4, $vf6\n"
                     "vadd.xyzw  $vf5, $vf6, $vf8\n"
                     "sqc2       $vf2, 0x40(%2)\n"
                     "sqc2       $vf3, 0x50(%2)\n"
                     "addiu      %0, %0, -1\n"
                     "sqc2       $vf4, 0x60(%2)\n"
                     "addiu      %1, %1, 0x80\n"
                     "sqc2       $vf5, 0x70(%2)\n"
                     "bnez       %0, 1b\n"
                     "addiu      %2, %2, 0x80\n"
                     ".set reorder\n"
                     : "=&r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform5);
#ifdef SKIP_ASM
// Pairwise sums of rows over four blocks of eight.
void DTSENC_transform5(void* src, void* dst)
{
    int i;
    __asm__ volatile(".set noreorder\n"
                     "lqc2       $vf1, 0x0(%1)\n"
                     "lqc2       $vf2, 0x10(%1)\n"
                     "lqc2       $vf3, 0x20(%1)\n"
                     "lqc2       $vf4, 0x30(%1)\n"
                     "lqc2       $vf5, 0x40(%1)\n"
                     "lqc2       $vf6, 0x50(%1)\n"
                     "lqc2       $vf7, 0x60(%1)\n"
                     "lqc2       $vf8, 0x70(%1)\n"
                     "vadd.xyzw  $vf9, $vf1, $vf2\n"
                     "vadd.xyzw  $vf10, $vf3, $vf4\n"
                     "vadd.xyzw  $vf11, $vf2, $vf3\n"
                     "vadd.xyzw  $vf12, $vf6, $vf8\n"
                     "sqc2       $vf9, 0x0(%2)\n"
                     "sqc2       $vf10, 0x10(%2)\n"
                     "sqc2       $vf1, 0x20(%2)\n"
                     "sqc2       $vf11, 0x30(%2)\n"
                     "sqc2       $vf5, 0x40(%2)\n"
                     "sqc2       $vf7, 0x50(%2)\n"
                     "addiu      %0, $0, 3\n"
                     "sqc2       $vf6, 0x60(%2)\n"
                     "addiu      %1, %1, 0x80\n"
                     "sqc2       $vf12, 0x70(%2)\n"
                     "addiu      %2, %2, 0x80\n"
                     "1:\n"
                     "lqc2       $vf1, 0x0(%1)\n"
                     "lqc2       $vf2, 0x10(%1)\n"
                     "lqc2       $vf3, 0x20(%1)\n"
                     "lqc2       $vf4, 0x30(%1)\n"
                     "lqc2       $vf5, 0x40(%1)\n"
                     "lqc2       $vf6, 0x50(%1)\n"
                     "lqc2       $vf7, 0x60(%1)\n"
                     "lqc2       $vf8, 0x70(%1)\n"
                     "vadd.xyzw  $vf9, $vf2, $vf4\n"
                     "vadd.xyzw  $vf10, $vf6, $vf8\n"
                     "sqc2       $vf1, 0x0(%2)\n"
                     "sqc2       $vf3, 0x10(%2)\n"
                     "sqc2       $vf2, 0x20(%2)\n"
                     "sqc2       $vf9, 0x30(%2)\n"
                     "sqc2       $vf5, 0x40(%2)\n"
                     "sqc2       $vf7, 0x50(%2)\n"
                     "addiu      %0, %0, -1\n"
                     "sqc2       $vf6, 0x60(%2)\n"
                     "addiu      %1, %1, 0x80\n"
                     "sqc2       $vf10, 0x70(%2)\n"
                     "bnez       %0, 1b\n"
                     "addiu      %2, %2, 0x80\n"
                     ".set reorder\n"
                     : "=&r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform6);
#ifdef SKIP_ASM
// Descriptive names for the vu0 steps below, from SSX 3's dtsencoder.
static inline void vu0LoadTwiddle(const void* p)
{
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0LoadRows1to8(const void* p)
{
    __asm__ volatile("lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "lqc2 $vf5, 0x40(%0)\n"
                     "lqc2 $vf6, 0x50(%0)\n"
                     "lqc2 $vf7, 0x60(%0)\n"
                     "lqc2 $vf8, 0x70(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0ScaleHead()
{
    __asm__ volatile("vadd.xyzw $vf9, $vf1, $vf2\n"
                     "vmulx.xyzw $vf10, $vf4, $vf16x\n"
                     "vmulx.xyzw $vf11, $vf6, $vf16x\n"
                     "vmulx.xyzw $vf12, $vf8, $vf16x\n"
                     "vmulx.xyzw $vf9, $vf9, $vf16x\n");
}

static inline void vu0ButterflyHead()
{
    __asm__ volatile("vsub.xyzw $vf4, $vf3, $vf10\n"
                     "vadd.xyzw $vf3, $vf3, $vf10\n"
                     "vsub.xyzw $vf6, $vf5, $vf11\n"
                     "vadd.xyzw $vf5, $vf5, $vf11\n"
                     "vsub.xyzw $vf2, $vf1, $vf9\n"
                     "vadd.xyzw $vf1, $vf1, $vf9\n"
                     "vsub.xyzw $vf8, $vf7, $vf12\n"
                     "vadd.xyzw $vf7, $vf7, $vf12\n");
}

static inline void vu0ScaleY2Z1()
{
    __asm__ volatile("vmuly.xyzw $vf2, $vf2, $vf16y\n"
                     "vmulz.xyzw $vf1, $vf1, $vf16z\n");
}

static inline void vu0StoreHeadInPlace(void* p)
{
    __asm__ volatile("sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     "sqc2 $vf5, 0x40(%0)\n"
                     "sqc2 $vf6, 0x50(%0)\n"
                     "sqc2 $vf7, 0x60(%0)\n"
                     "sqc2 $vf8, 0x70(%0)\n"
                     "sqc2 $vf1, 0x0(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0StoreV2At10(void* p)
{
    __asm__ volatile("sqc2 $vf2, 0x10(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleEvenRows()
{
    __asm__ volatile("vmulx.xyzw $vf9, $vf2, $vf16x\n"
                     "vmulx.xyzw $vf10, $vf4, $vf16x\n"
                     "vmulx.xyzw $vf11, $vf6, $vf16x\n"
                     "vmulx.xyzw $vf12, $vf8, $vf16x\n");
}

static inline void vu0ButterflyPairs()
{
    __asm__ volatile("vsub.xyzw $vf2, $vf1, $vf9\n"
                     "vadd.xyzw $vf1, $vf1, $vf9\n"
                     "vsub.xyzw $vf4, $vf3, $vf10\n"
                     "vadd.xyzw $vf3, $vf3, $vf10\n"
                     "vsub.xyzw $vf6, $vf5, $vf11\n"
                     "vadd.xyzw $vf5, $vf5, $vf11\n"
                     "vsub.xyzw $vf8, $vf7, $vf12\n"
                     "vadd.xyzw $vf7, $vf7, $vf12\n");
}

static inline void vu0StoreRows1to7(void* p)
{
    __asm__ volatile("sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     "sqc2 $vf5, 0x40(%0)\n"
                     "sqc2 $vf6, 0x50(%0)\n"
                     "sqc2 $vf7, 0x60(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0StoreV8At70(void* p)
{
    __asm__ volatile("sqc2 $vf8, 0x70(%0)\n" : : "r"(p) : "memory");
}

// Butterflies scaled by the table's first row, in place, over four blocks of eight rows.
void DTSENC_transform6(char* src, void* table)
{
    int i;

    vu0LoadTwiddle(table);
    vu0LoadRows1to8(src);
    vu0ScaleHead();
    vu0ButterflyHead();
    vu0ScaleY2Z1();
    vu0StoreHeadInPlace(src);
    i = 3; // set and counted down between the vector steps, as in the original
    vu0StoreV2At10(src);
    src += 0x80;
    do {
        vu0LoadRows1to8(src);
        vu0ScaleEvenRows();
        vu0ButterflyPairs();
        vu0StoreRows1to7(src);
        i--;
        vu0StoreV8At70(src);
        src += 0x80;
    } while (i != 0);
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform7);
#ifdef SKIP_ASM
// Descriptive names for the vu0 steps below, from SSX 3's dtsencoder.
static inline void vu0LoadTwiddles15and16(const void* p)
{
    __asm__ volatile(
        "lqc2       $vf15, 0x0(%0)\n"
        "lqc2       $vf16, 0x10(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0AddSubRows1to4Head(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf3\n"
        "vadd.xyzw  $vf10, $vf2, $vf4\n"
        "vsub.xyzw  $vf11, $vf4, $vf2\n"
        "vsub.xyzw  $vf12, $vf3, $vf1\n");
}

static inline void vu0ScaleHeadLanes(void)
{
    __asm__ volatile(
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n"
        "vmulx.xyzw $vf7, $vf7, $vf16x\n"
        "vmuly.xyzw $vf8, $vf8, $vf16y\n");
}

static inline void vu0StoreResults4(void* p)
{
    __asm__ volatile(
        "sqc2       $vf9, 0x0(%0)\n"
        "sqc2       $vf10, 0x10(%0)\n"
        "sqc2       $vf11, 0x20(%0)\n"
        "sqc2       $vf12, 0x30(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0AddSubRows5to8(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf5, $vf7\n"
        "vadd.xyzw  $vf10, $vf6, $vf8\n"
        "vsub.xyzw  $vf11, $vf6, $vf8\n"
        "vsub.xyzw  $vf12, $vf5, $vf7\n");
}

static inline void vu0StoreResults5and6(void* p)
{
    __asm__ volatile(
        "sqc2       $vf9, 0x40(%0)\n"
        "sqc2       $vf10, 0x50(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreV11At60(void* p)
{
    __asm__ volatile("sqc2       $vf11, 0x60(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0StoreV12At70(void* p)
{
    __asm__ volatile("sqc2       $vf12, 0x70(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleLoopRows(void)
{
    __asm__ volatile(
        "vmulx.xyzw $vf3, $vf3, $vf16x\n"
        "vmuly.xyzw $vf4, $vf4, $vf16y\n"
        "vmulx.xyzw $vf7, $vf7, $vf16x\n"
        "vmuly.xyzw $vf8, $vf8, $vf16y\n");
}

static inline void vu0AddSubRows1to4Loop(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf3\n"
        "vadd.xyzw  $vf10, $vf2, $vf4\n"
        "vsub.xyzw  $vf11, $vf2, $vf4\n"
        "vsub.xyzw  $vf12, $vf1, $vf3\n");
}

// Sums and differences of rows, scaled by two rows of the table, over four blocks of eight.
void DTSENC_transform7(char* src, void* table, char* dst)
{
    int i;

    vu0LoadTwiddles15and16(table);
    vu0LoadRows1to8(src);
    vu0AddSubRows1to4Head();
    vu0ScaleHeadLanes();
    vu0StoreResults4(dst);
    vu0AddSubRows5to8();
    vu0StoreResults5and6(dst);
    i = 3;
    vu0StoreV11At60(dst);
    src += 0x80;
    vu0StoreV12At70(dst);
    dst += 0x80;
    do {
        vu0LoadRows1to8(src);
        vu0ScaleLoopRows();
        vu0AddSubRows1to4Loop();
        vu0StoreResults4(dst);
        vu0AddSubRows5to8();
        vu0StoreResults5and6(dst);
        i--;
        vu0StoreV11At60(dst);
        src += 0x80;
        vu0StoreV12At70(dst);
        dst += 0x80;
    } while (i != 0);
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform8);
#ifdef SKIP_ASM
ALIGN_TO_16;
// Descriptive names for the vu0 steps below, from SSX 3's dtsencoder.
static inline void vu0AddRowHalves(void)
{
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n");
}

static inline void vu0ScaleResultsBy15(void)
{
    __asm__ volatile(
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n");
}

static inline void vu0SubRowHalvesRev(void)
{
    __asm__ volatile(
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n");
}

static inline void vu0ScaleResultsBy16(void)
{
    __asm__ volatile(
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n");
}

static inline void vu0LoadTwiddle16At20(const void* p)
{
    __asm__ volatile("lqc2       $vf16, 0x20(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleRows5to8By16(void)
{
    __asm__ volatile(
        "vmulx.xyzw $vf5, $vf5, $vf16x\n"
        "vmuly.xyzw $vf6, $vf6, $vf16y\n"
        "vmulz.xyzw $vf7, $vf7, $vf16z\n"
        "vmulw.xyzw $vf8, $vf8, $vf16w\n");
}

static inline void vu0SubRowHalves(void)
{
    __asm__ volatile(
        "vsub.xyzw  $vf9, $vf4, $vf8\n"
        "vsub.xyzw  $vf10, $vf3, $vf7\n"
        "vsub.xyzw  $vf11, $vf2, $vf6\n"
        "vsub.xyzw  $vf12, $vf1, $vf5\n");
}

// Sums and differences of the two halves of a block, scaled by three rows of the table, over four blocks of eight.
void DTSENC_transform8(char* src, void* table, char* dst)
{
    int i;

    vu0LoadTwiddles15and16(table);
    vu0LoadRows1to8(src);
    vu0AddRowHalves();
    vu0ScaleResultsBy15();
    vu0StoreResults4(dst);
    vu0SubRowHalvesRev();
    vu0ScaleResultsBy16();
    vu0StoreResults5and6(dst);
    i = 3;
    vu0StoreV11At60(dst);
    src += 0x80;
    vu0StoreV12At70(dst);
    dst += 0x80;
    vu0LoadTwiddle16At20(table);
    do {
        vu0LoadRows1to8(src);
        vu0ScaleRows5to8By16();
        vu0AddRowHalves();
        vu0StoreResults4(dst);
        vu0SubRowHalves();
        vu0StoreResults5and6(dst);
        i--;
        vu0StoreV11At60(dst);
        src += 0x80;
        vu0StoreV12At70(dst);
        dst += 0x80;
    } while (i != 0);
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform9);
#ifdef SKIP_ASM
// Sums and differences of rows, scaled per lane.
void DTSENC_transform9(void* src, void* table, void* dst)
{
    __asm__ volatile(
        ".set push\n"
        ".set noreorder\n"
        "lqc2       $vf15, 0x0(%1)\n"
        "lqc2       $vf16, 0x30(%1)\n"
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x10(%0)\n"
        "lqc2       $vf3, 0x20(%0)\n"
        "lqc2       $vf4, 0x30(%0)\n"
        "lqc2       $vf5, 0x80(%0)\n"
        "lqc2       $vf6, 0x90(%0)\n"
        "lqc2       $vf7, 0xA0(%0)\n"
        "lqc2       $vf8, 0xB0(%0)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n"
        "sqc2       $vf9, 0x0(%2)\n"
        "sqc2       $vf10, 0x10(%2)\n"
        "sqc2       $vf11, 0x20(%2)\n"
        "sqc2       $vf12, 0x30(%2)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0xC0(%2)\n"
        "sqc2       $vf10, 0xD0(%2)\n"
        "sqc2       $vf11, 0xE0(%2)\n"
        "sqc2       $vf12, 0xF0(%2)\n"
        "lqc2       $vf15, 0x10(%1)\n"
        "lqc2       $vf16, 0x20(%1)\n"
        "lqc2       $vf1, 0x40(%0)\n"
        "lqc2       $vf2, 0x50(%0)\n"
        "lqc2       $vf3, 0x60(%0)\n"
        "lqc2       $vf4, 0x70(%0)\n"
        "lqc2       $vf5, 0xC0(%0)\n"
        "lqc2       $vf6, 0xD0(%0)\n"
        "lqc2       $vf7, 0xE0(%0)\n"
        "lqc2       $vf8, 0xF0(%0)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n"
        "sqc2       $vf9, 0x40(%2)\n"
        "sqc2       $vf10, 0x50(%2)\n"
        "sqc2       $vf11, 0x60(%2)\n"
        "sqc2       $vf12, 0x70(%2)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x80(%2)\n"
        "sqc2       $vf10, 0x90(%2)\n"
        "sqc2       $vf11, 0xA0(%2)\n"
        "sqc2       $vf12, 0xB0(%2)\n"
        "lqc2       $vf1, 0x40(%1)\n"
        "lqc2       $vf2, 0x50(%1)\n"
        "lqc2       $vf9, 0x180(%0)\n"
        "lqc2       $vf10, 0x190(%0)\n"
        "lqc2       $vf11, 0x1A0(%0)\n"
        "lqc2       $vf12, 0x1B0(%0)\n"
        "lqc2       $vf13, 0x1C0(%0)\n"
        "lqc2       $vf14, 0x1D0(%0)\n"
        "lqc2       $vf15, 0x1E0(%0)\n"
        "lqc2       $vf16, 0x1F0(%0)\n"
        "vmulx.xyzw $vf9, $vf9, $vf1x\n"
        "vmuly.xyzw $vf10, $vf10, $vf1y\n"
        "vmulz.xyzw $vf11, $vf11, $vf1z\n"
        "vmulw.xyzw $vf12, $vf12, $vf1w\n"
        "vmulx.xyzw $vf13, $vf13, $vf2x\n"
        "vmuly.xyzw $vf14, $vf14, $vf2y\n"
        "vmulz.xyzw $vf15, $vf15, $vf2z\n"
        "vmulw.xyzw $vf16, $vf16, $vf2w\n"
        "lqc2       $vf4, 0x130(%0)\n"
        "lqc2       $vf3, 0x120(%0)\n"
        "lqc2       $vf2, 0x110(%0)\n"
        "lqc2       $vf1, 0x100(%0)\n"
        "vsub.xyzw  $vf5, $vf4, $vf12\n"
        "vsub.xyzw  $vf6, $vf3, $vf11\n"
        "vsub.xyzw  $vf7, $vf2, $vf10\n"
        "vsub.xyzw  $vf8, $vf1, $vf9\n"
        "vadd.xyzw  $vf1, $vf1, $vf9\n"
        "vadd.xyzw  $vf2, $vf2, $vf10\n"
        "vadd.xyzw  $vf3, $vf3, $vf11\n"
        "vadd.xyzw  $vf4, $vf4, $vf12\n"
        "sqc2       $vf1, 0x100(%2)\n"
        "sqc2       $vf2, 0x110(%2)\n"
        "sqc2       $vf3, 0x120(%2)\n"
        "sqc2       $vf4, 0x130(%2)\n"
        "sqc2       $vf5, 0x1C0(%2)\n"
        "sqc2       $vf6, 0x1D0(%2)\n"
        "sqc2       $vf7, 0x1E0(%2)\n"
        "sqc2       $vf8, 0x1F0(%2)\n"
        "lqc2       $vf4, 0x170(%0)\n"
        "lqc2       $vf3, 0x160(%0)\n"
        "lqc2       $vf2, 0x150(%0)\n"
        "lqc2       $vf1, 0x140(%0)\n"
        "vsub.xyzw  $vf5, $vf4, $vf16\n"
        "vsub.xyzw  $vf6, $vf3, $vf15\n"
        "vsub.xyzw  $vf7, $vf2, $vf14\n"
        "vsub.xyzw  $vf8, $vf1, $vf13\n"
        "vadd.xyzw  $vf1, $vf1, $vf13\n"
        "vadd.xyzw  $vf2, $vf2, $vf14\n"
        "vadd.xyzw  $vf3, $vf3, $vf15\n"
        "vadd.xyzw  $vf4, $vf4, $vf16\n"
        "sqc2       $vf1, 0x140(%2)\n"
        "sqc2       $vf2, 0x150(%2)\n"
        "sqc2       $vf3, 0x160(%2)\n"
        "sqc2       $vf4, 0x170(%2)\n"
        "sqc2       $vf5, 0x180(%2)\n"
        "sqc2       $vf6, 0x190(%2)\n"
        "sqc2       $vf7, 0x1A0(%2)\n"
        "sqc2       $vf8, 0x1B0(%2)\n"
        ".set pop\n"
        :
        : "r"(src), "r"(table), "r"(dst)
        : "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform10);
#ifdef SKIP_ASM
// Last pass of the filterbank's transform: scaled sums and differences of eight pairs of rows, stored with a stride.
void DTSENC_transform10(void* src, void* table, void* dst, int stride)
{
    __asm__ volatile(
        "lqc2       $vf16, 0x0(%2)\n"
        "lqc2       $vf1, 0x0(%1)\n"
        "lqc2       $vf2, 0x10(%1)\n"
        "lqc2       $vf3, 0x20(%1)\n"
        "lqc2       $vf4, 0x30(%1)\n"
        "lqc2       $vf5, 0x100(%1)\n"
        "lqc2       $vf6, 0x110(%1)\n"
        "lqc2       $vf7, 0x120(%1)\n"
        "lqc2       $vf8, 0x130(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x10(%2)\n"
        "lqc2       $vf1, 0x40(%1)\n"
        "lqc2       $vf2, 0x50(%1)\n"
        "lqc2       $vf3, 0x60(%1)\n"
        "lqc2       $vf4, 0x70(%1)\n"
        "lqc2       $vf5, 0x140(%1)\n"
        "lqc2       $vf6, 0x150(%1)\n"
        "lqc2       $vf7, 0x160(%1)\n"
        "lqc2       $vf8, 0x170(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x20(%2)\n"
        "lqc2       $vf1, 0x80(%1)\n"
        "lqc2       $vf2, 0x90(%1)\n"
        "lqc2       $vf3, 0xA0(%1)\n"
        "lqc2       $vf4, 0xB0(%1)\n"
        "lqc2       $vf5, 0x180(%1)\n"
        "lqc2       $vf6, 0x190(%1)\n"
        "lqc2       $vf7, 0x1A0(%1)\n"
        "lqc2       $vf8, 0x1B0(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x30(%2)\n"
        "lqc2       $vf1, 0xC0(%1)\n"
        "lqc2       $vf2, 0xD0(%1)\n"
        "lqc2       $vf3, 0xE0(%1)\n"
        "lqc2       $vf4, 0xF0(%1)\n"
        "lqc2       $vf5, 0x1C0(%1)\n"
        "lqc2       $vf6, 0x1D0(%1)\n"
        "lqc2       $vf7, 0x1E0(%1)\n"
        "lqc2       $vf8, 0x1F0(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x40(%2)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x50(%2)\n"
        "lqc2       $vf8, 0x1B0(%1)\n"
        "lqc2       $vf7, 0x1A0(%1)\n"
        "lqc2       $vf6, 0x190(%1)\n"
        "lqc2       $vf5, 0x180(%1)\n"
        "lqc2       $vf4, 0xB0(%1)\n"
        "lqc2       $vf3, 0xA0(%1)\n"
        "lqc2       $vf2, 0x90(%1)\n"
        "lqc2       $vf1, 0x80(%1)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        ".set noreorder\n"
        ".set reorder\n"
        : "+r"(dst)
        : "r"(src), "r"(table), "r"(stride)
        : "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_bandpeaks);
#ifdef SKIP_ASM
// The largest magnitude among the 16 samples of each of the 24 bands, compared as integers without the sign bit.
void DTSENC_bandpeaks(void* src, float* dst)
{
    __asm__ volatile(
        ".set noreorder\n"
        "pnor $14, $0, $0\n"
        "psrlw $14, $14, 1\n"
        "addiu $2, $0, 0x6\n"
        "1:\n"
        "lq $6, 0x0(%0)\n"
        "lq $7, 0x40(%0)\n"
        "lq $8, 0x80(%0)\n"
        "lq $9, 0xC0(%0)\n"
        "pand $6, $6, $14\n"
        "pand $7, $7, $14\n"
        "pand $8, $8, $14\n"
        "pand $9, $9, $14\n"
        "lq $10, 0x10(%0)\n"
        "lq $11, 0x50(%0)\n"
        "lq $12, 0x90(%0)\n"
        "lq $13, 0xD0(%0)\n"
        "pand $10, $10, $14\n"
        "pand $11, $11, $14\n"
        "pand $12, $12, $14\n"
        "pand $13, $13, $14\n"
        "pmaxw $6, $6, $10\n"
        "pmaxw $7, $7, $11\n"
        "pmaxw $8, $8, $12\n"
        "pmaxw $9, $9, $13\n"
        "lq $10, 0x20(%0)\n"
        "lq $11, 0x60(%0)\n"
        "lq $12, 0xA0(%0)\n"
        "lq $13, 0xE0(%0)\n"
        "pand $10, $10, $14\n"
        "pand $11, $11, $14\n"
        "pand $12, $12, $14\n"
        "pand $13, $13, $14\n"
        "pmaxw $6, $6, $10\n"
        "pmaxw $7, $7, $11\n"
        "pmaxw $8, $8, $12\n"
        "pmaxw $9, $9, $13\n"
        "lq $10, 0x30(%0)\n"
        "lq $11, 0x70(%0)\n"
        "lq $12, 0xB0(%0)\n"
        "lq $13, 0xF0(%0)\n"
        "pand $10, $10, $14\n"
        "pand $11, $11, $14\n"
        "pand $12, $12, $14\n"
        "pand $13, $13, $14\n"
        "pmaxw $6, $6, $10\n"
        "pmaxw $7, $7, $11\n"
        "pmaxw $8, $8, $12\n"
        "pmaxw $9, $9, $13\n"
        "pextlw $10, $7, $6\n"
        "pextuw $7, $7, $6\n"
        "pextlw $11, $9, $8\n"
        "pextuw $9, $9, $8\n"
        "pcpyld $6, $11, $10\n"
        "pcpyud $8, $10, $11\n"
        "pcpyld $10, $9, $7\n"
        "pcpyud $11, $7, $9\n"
        "pmaxw $6, $6, $8\n"
        "pmaxw $10, $10, $11\n"
        "addiu $2, $2, -0x1\n"
        "pmaxw $6, $6, $10\n"
        "addiu %0, %0, 0x100\n"
        "sq $6, 0x0(%1)\n"
        "bnez $2, 1b\n"
        "addiu %1, %1, 0x10\n"
        ".set reorder"
        : "+r"(src), "+r"(dst)
        :
        : "$2", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize12bit);
#ifdef SKIP_ASM
ALIGN_TO_16;
// Scales 16 floats, truncates them and packs them as halfwords masked with 0xFFF.
void DTSENC_quantize12bit(void* in, void* out, float scale)
{
    __asm__ volatile("mfc1      $6, %2\n"
                     "qmtc2.ni  $6, $vf5\n"
                     "lqc2      $vf1, 0x0(%0)\n"
                     "addiu     $10, $0, 0xFFF\n"
                     "lqc2      $vf2, 0x10(%0)\n"
                     "pcpyh     $10, $10\n"
                     "lqc2      $vf3, 0x20(%0)\n"
                     "pcpyld    $10, $10, $10\n"
                     "lqc2      $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni  $6, $vf1\n"
                     "qmfc2.ni  $7, $vf2\n"
                     "qmfc2.ni  $8, $vf3\n"
                     "qmfc2.ni  $9, $vf4\n"
                     "ppach     $6, $7, $6\n"
                     "ppach     $8, $9, $8\n"
                     "pand      $6, $6, $10\n"
                     "pand      $8, $8, $10\n"
                     "sq        $6, 0x0(%1)\n"
                     "sq        $8, 0x10(%1)\n"
                     :
                     : "r"(in), "r"(out), "f"(scale)
                     : "$6", "$7", "$8", "$9", "$10", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize10bit);
#ifdef SKIP_ASM
// DTSENC_quantize12bit with the mask 0x3FF.
void DTSENC_quantize10bit(void* in, void* out, float scale)
{
    __asm__ volatile("mfc1      $6, %2\n"
                     "qmtc2.ni  $6, $vf5\n"
                     "lqc2      $vf1, 0x0(%0)\n"
                     "addiu     $10, $0, 0x3FF\n"
                     "lqc2      $vf2, 0x10(%0)\n"
                     "pcpyh     $10, $10\n"
                     "lqc2      $vf3, 0x20(%0)\n"
                     "pcpyld    $10, $10, $10\n"
                     "lqc2      $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni  $6, $vf1\n"
                     "qmfc2.ni  $7, $vf2\n"
                     "qmfc2.ni  $8, $vf3\n"
                     "qmfc2.ni  $9, $vf4\n"
                     "ppach     $6, $7, $6\n"
                     "ppach     $8, $9, $8\n"
                     "pand      $6, $6, $10\n"
                     "pand      $8, $8, $10\n"
                     "sq        $6, 0x0(%1)\n"
                     "sq        $8, 0x10(%1)\n"
                     :
                     : "r"(in), "r"(out), "f"(scale)
                     : "$6", "$7", "$8", "$9", "$10", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize8bit);
#ifdef SKIP_ASM
// Scales 16 floats, truncates them and packs them to bytes.
void DTSENC_quantize8bit(const float* samples, unsigned char* codes, float scale)
{
    __asm__ volatile("mfc1 $6, %2\n"
                     "qmtc2.ni $6, $vf5\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni $6, $vf1\n"
                     "qmfc2.ni $7, $vf2\n"
                     "qmfc2.ni $8, $vf3\n"
                     "qmfc2.ni $9, $vf4\n"
                     "ppach $6, $7, $6\n"
                     "ppach $8, $9, $8\n"
                     "ppacb $6, $8, $6\n"
                     "sq $6, 0x0(%1)\n"
                     :
                     : "r"(samples), "r"(codes), "f"(scale)
                     : "$6", "$7", "$8", "$9", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize5bit);
#ifdef SKIP_ASM
// DTSENC_quantize8bit with each byte masked with 0x1F.
void DTSENC_quantize5bit(const float* samples, unsigned char* codes, float scale)
{
    __asm__ volatile("mfc1 $6, %2\n"
                     "qmtc2.ni $6, $vf5\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "addiu $10, $0, 0x1F1F\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "pcpyh $10, $10\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "pcpyld $10, $10, $10\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni $6, $vf1\n"
                     "qmfc2.ni $7, $vf2\n"
                     "qmfc2.ni $8, $vf3\n"
                     "qmfc2.ni $9, $vf4\n"
                     "ppach $6, $7, $6\n"
                     "ppach $8, $9, $8\n"
                     "ppacb $6, $8, $6\n"
                     "pand $6, $6, $10\n"
                     "sq $6, 0x0(%1)\n"
                     :
                     : "r"(samples), "r"(codes), "f"(scale)
                     : "$6", "$7", "$8", "$9", "$10", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_decimatelfe);
#ifdef SKIP_ASM
// Low-pass filters the LFE input and keeps 8 samples: 64 inputs for each output, through three stages of filter whose
// state is kept across calls. Retail uses f20 to f25 and f31 without saving them, so they are left out of the clobbers.
void DTSENC_decimatelfe(short* in, float* out, float* state, const float* coef)
{
    __asm__ volatile(".set noreorder\n"
                     "addi       $8, %1, 0x20\n"
                     "mtc1       $0, $f0\n"
                     "lwc1       $f1, 0x0(%3)\n"
                     "lwc1       $f2, 0x4(%3)\n"
                     "lwc1       $f3, 0x8(%3)\n"
                     "lwc1       $f4, 0xC(%3)\n"
                     "lwc1       $f5, 0x10(%3)\n"
                     "lwc1       $f6, 0x14(%3)\n"
                     "lwc1       $f7, 0x18(%3)\n"
                     "lwc1       $f8, 0x1C(%3)\n"
                     "lwc1       $f9, 0x20(%3)\n"
                     "lwc1       $f10, 0x24(%3)\n"
                     "lwc1       $f11, 0x28(%3)\n"
                     "lwc1       $f12, 0x2C(%3)\n"
                     "lwc1       $f13, 0x30(%3)\n"
                     "lwc1       $f20, 0x0(%2)\n"
                     "lwc1       $f21, 0x4(%2)\n"
                     "lwc1       $f22, 0x8(%2)\n"
                     "lwc1       $f23, 0xC(%2)\n"
                     "lwc1       $f24, 0x10(%2)\n"
                     "lwc1       $f25, 0x14(%2)\n"
                     "1:\n"
                     "addi       $9, %0, 0x80\n"
                     "2:\n"
                     "lh         $12, 0x0(%0)\n"
                     "mtc1       $12, $f31\n"
                     "cvt.s.w    $f31, $f31\n"
                     "mula.s     $f1, $f31\n"
                     "madda.s    $f20, $f2\n"
                     "madda.s    $f21, $f3\n"
                     "addi       %0, %0, 0x2\n"
                     "madd.s     $f31, $f0, $f0\n"
                     "madda.s    $f20, $f4\n"
                     "madda.s    $f21, $f5\n"
                     "mov.s      $f20, $f21\n"
                     "mov.s      $f21, $f31\n"
                     "madda.s    $f22, $f6\n"
                     "madda.s    $f23, $f7\n"
                     "madd.s     $f31, $f0, $f0\n"
                     "madda.s    $f22, $f8\n"
                     "madda.s    $f23, $f9\n"
                     "mov.s      $f22, $f23\n"
                     "mov.s      $f23, $f31\n"
                     "madda.s    $f24, $f10\n"
                     "madda.s    $f25, $f11\n"
                     "madd.s     $f31, $f0, $f0\n"
                     "madda.s    $f24, $f12\n"
                     "madda.s    $f25, $f13\n"
                     "mov.s      $f24, $f25\n"
                     "bne        $9, %0, 2b\n"
                     "mov.s      $f25, $f31\n"
                     "addi       %1, %1, 0x4\n"
                     "madd.s     $f31, $f0, $f0\n"
                     "bne        $8, %1, 1b\n"
                     "swc1       $f31, -0x4(%1)\n"
                     "swc1       $f20, 0x0(%2)\n"
                     "swc1       $f21, 0x4(%2)\n"
                     "swc1       $f22, 0x8(%2)\n"
                     "swc1       $f23, 0xC(%2)\n"
                     "swc1       $f24, 0x10(%2)\n"
                     "swc1       $f25, 0x14(%2)\n"
                     ".set reorder\n"
                     : "+r"(in), "+r"(out)
                     : "r"(state), "r"(coef)
                     : "$8", "$9", "$12", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7", "$f8", "$f9",
                       "$f10", "$f11", "$f12", "$f13", "memory");
}
#endif

// Order matters for the match.
#include "snd/ps2/dtsencoder_data.inc"
