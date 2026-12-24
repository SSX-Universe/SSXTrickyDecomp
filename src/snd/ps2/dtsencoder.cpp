#include "common.h"
#include "dtsencoder.h"
#include "eeregs.h"

#ifdef SKIP_ASM
// Descriptive name: SSX 3 (descriptive): snddtsbitpos at 0x0050AC68.
static tDtsState* snddtsbitpos;
// Descriptive name: SSX 3 (descriptive): snddtsstate at 0x0050AC6C.
static tDtsWork* snddtsstate;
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
void DTSENC_dmatospr(void* a, void* b, int count, int flags)
{
    do {
    } while (*D9_CHCR & 0x100);
    *D9_MADR = reinterpret_cast<int>(a);
    *D9_SADR = reinterpret_cast<int>(b);
    *D9_QWC = count;
    *D9_CHCR = 0x100;
    if (flags & 0x10000) {
        do {
        } while (*D9_CHCR & 0x100);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_dmafromspr);
#ifdef SKIP_ASM
void DTSENC_dmafromspr(void* a, void* b, int count, int flags)
{
    do {
    } while (*D8_CHCR & 0x100);
    *D8_MADR = reinterpret_cast<int>(b);
    *D8_SADR = reinterpret_cast<int>(a);
    *D8_QWC = count;
    *D8_CHCR = 0x100;
    if (flags & 0x10000) {
        do {
        } while (*D8_CHCR & 0x100);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_putbits);
#ifdef SKIP_ASM
// Appends the low n bits of a value, most significant first, to the encoder's output frame. Bytes are addressed with
// the index XOR 1 (the frame is stored as byte-swapped 16-bit words) and each one is cleared when first written.
void DTSENC_putbits(int value, int n)
{
    unsigned int fieldBits = value << (0x20 - n);
    int byte;
    int room;
    int take;
    int rem;
    fieldBits = fieldBits >> (0x20 - n);
    while (n > 0) {
        byte = snddtsbitpos->Unknown06 >> 3;
        if (byte & 1) {
            byte = byte - 1;
        } else {
            byte = byte + 1;
        }
        room = 8 - (snddtsbitpos->Unknown06 & 7);
        if (room == 8) {
            snddtsbitpos->Unknown08[byte] = 0;
        }
        take = (room >= n) ? n : room;
        rem = n - take;
        snddtsbitpos->Unknown08[byte] |= (fieldBits >> rem) << (room - take);
        n = rem;
        snddtsbitpos->Unknown06 += take;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_writeheader);
#ifdef SKIP_ASM
// Writes the fixed header and side information of a frame.
void DTSENC_writeheader(void)
{
    int i;
    int j;

    snddtsbitpos->Unknown06 = 0;
    DTSENC_putbits(0xF8724E1F, 0x20);
    DTSENC_putbits(0xB3EE8, 0x20);
    DTSENC_putbits(0x7FFE8001, 0x20);
    DTSENC_putbits(0x0FC3C7DC, 0x1C);
    if (snddtsbitpos->Unknown00 == 1) {
        DTSENC_putbits(8, 6);
    } else {
        DTSENC_putbits(9, 6);
    }
    DTSENC_putbits(0x6E000, 19);
    DTSENC_putbits((snddtsbitpos->Unknown01 - 1) | 0x021C0000, 26);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(22, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(23, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(0, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(3, 2);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(1, 1);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(3, 2);
    }
    for (j = 6; j < 11; j++) {
        for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(7, 3);
    }
    DTSENC_putbits(8, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(0, 0x18);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        j = 0;
        switch (snddtsbitpos->Unknown00) {
        case 1:
            for (; j < 14; j++) DTSENC_putbits(13, 5);
            for (; j < 24; j++) DTSENC_putbits(11, 5);
            break;
        case 2:
        default:
            for (; j < 5; j++) DTSENC_putbits(13, 5);
            for (; j < 14; j++) DTSENC_putbits(11, 5);
            for (; j < 24; j++) DTSENC_putbits(8, 5);
            break;
        }
    }
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        DTSENC_putbits(0, 0x18);
        DTSENC_putbits(0, 0x18);
    }
    if (snddtsbitpos->Unknown00 == 1) {
        snddtsbitpos->Unknown08[0xE8] = 0;
        snddtsbitpos->Unknown08[0x7CB] = 0xFF;
        snddtsbitpos->Unknown08[0x7CA] = 0xFF;
    } else {
        snddtsbitpos->Unknown08[0x7D5] |= 7;
        snddtsbitpos->Unknown08[0x7D4] = 0xFF;
        snddtsbitpos->Unknown08[0x7D7] = 0xF8;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_encodelfe);
#ifdef SKIP_ASM
// Encodes a frame of the LFE channel: 8 decimated samples
// as 8-bit codes plus their scale-factor index. The peak magnitude picks the scale index, through the small table below
// 4, otherwise from a log2 estimate taken from the float bits corrected against the scale-factor table.
void DTSENC_encodelfe(char* lfeInput, signed char* out, signed char* out8)
{
    float buf[8];
    float max;
    float min;
    float scale;
    int i;
    int n;
    int idx;

    max = 0.0f;
    min = 0.0f;
    DTSENC_decimatelfe(reinterpret_cast<short*>(lfeInput), buf, snddtsbitpos->Unknown6C, snddtslfefilter);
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
        idx = snddtslfescale[(int)max];
    } else {
        n = (int)((float)*reinterpret_cast<int*>(&max) * 6.524646209982166e-07f) - 696;
        idx = n + 1;
        if (max < (float)snddtsscalefactors[n]) {
            idx = n;
        }
    }
    *out = idx;
    scale = 1.0f / (float)snddtsscalefactors[idx] * 28.571428298950195f;
    for (i = 0; i < 8; i++) {
        out8[i] = (int)(buf[i] * scale);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_filterblock);
#ifdef SKIP_ASM
// Runs the four parts of a block through the transform passes, using scratchpad DMA when both buffers are in main
// memory.
void DTSENC_filterblock(char* source, char* output, char* line)
{
    int useDma;
    int i;

    if (snddtsstate->UnknownA3C) {
        useDma = (reinterpret_cast<unsigned int>(source) & 0x70000000) != 0x70000000 &&
                 (reinterpret_cast<unsigned int>(line) & 0x70000000) != 0x70000000;
    } else {
        useDma = 0;
    }
    if (useDma) {
        DTSENC_dmatospr(line, snddtsstate->UnknownA20, snddtsbitpos->Unknown04 >> 2, 0);
        DTSENC_s16tofloat(source, snddtsstate->UnknownA20 + snddtsbitpos->Unknown04, 0x200);
        do {
        } while (*D9_CHCR & 0x100);
    } else {
        DTSENC_copyblock(line, snddtsstate->UnknownA20, snddtsbitpos->Unknown04);
    }

    for (i = 0; i < 4; i++) {
        if (useDma) {
            if (snddtsbitpos->Unknown04 == 0xE0) {
                DTSENC_window4(snddtsstate->UnknownA20 + i * 0x80, snddtsstate->UnknownA24,
                              snddtsstate->Unknown600);
            } else if (snddtsbitpos->Unknown04 == 0x160) {
                DTSENC_window6(snddtsstate->UnknownA20 + i * 0x80, snddtsstate->UnknownA24,
                              snddtsstate->Unknown600);
            } else {
                DTSENC_window8(snddtsstate->UnknownA20 + i * 0x80, snddtsstate->UnknownA24,
                              snddtsstate->Unknown600);
            }
        } else {
            DTSENC_s16tofloat(source, snddtsstate->UnknownA20 + snddtsbitpos->Unknown04, 0x80);
            if (snddtsbitpos->Unknown04 == 0xE0) {
                DTSENC_window4(snddtsstate->UnknownA20, snddtsstate->UnknownA24, snddtsstate->Unknown600);
            } else if (snddtsbitpos->Unknown04 == 0x160) {
                DTSENC_window6(snddtsstate->UnknownA20, snddtsstate->UnknownA24, snddtsstate->Unknown600);
            } else {
                DTSENC_window8(snddtsstate->UnknownA20, snddtsstate->UnknownA24, snddtsstate->Unknown600);
            }
            DTSENC_copyblock(snddtsstate->UnknownA20 + 0x80, snddtsstate->UnknownA20, snddtsbitpos->Unknown04);
        }
        source += 0x100;
        DTSENC_transform1(snddtsstate->Unknown600);
        DTSENC_transform2(snddtsstate->Unknown600, snddtsstate->Unknown800);
        DTSENC_transform3(snddtsstate->Unknown800, snddtsstate->Unknown600);
        DTSENC_transform4(snddtsstate->Unknown600, snddtsstate->Unknown800);
        DTSENC_transform5(snddtsstate->Unknown800, snddtsstate->Unknown600);
        DTSENC_transform6(snddtsstate->Unknown600, snddtsstate->UnknownA28);
        DTSENC_transform7(snddtsstate->Unknown600, snddtsstate->UnknownA2C, snddtsstate->Unknown800);
        DTSENC_transform8(snddtsstate->Unknown800, snddtsstate->UnknownA30, snddtsstate->Unknown600);
        DTSENC_transform9(snddtsstate->Unknown600, snddtsstate->UnknownA34, snddtsstate->Unknown800);
        DTSENC_transform10(snddtsstate->Unknown800, snddtsstate->UnknownA38, output, 0x40);
        output += 0x10;
    }

    if (useDma) {
        DTSENC_dmafromspr(snddtsstate->UnknownA20 + 0x200, line, snddtsbitpos->Unknown04 >> 2, 0x10000);
    } else {
        DTSENC_copyblock(snddtsstate->UnknownA20, line, snddtsbitpos->Unknown04);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize40);
#ifdef SKIP_ASM
// Quantizes and packs one channel's subband samples into the frame: bands 0-13 as 10-bit codes, the rest as 8-bit.
void DTSENC_quantize40(int ch)
{
    tChannel* blk;
    unsigned char *sf;
    unsigned char *out;
    unsigned short *quantized;
    unsigned char *codeBytes;
    float x;
    int i;
    int n;
    int idx;

    blk = snddtsbitpos->Unknown84[ch];
    DTSENC_bandpeaks(snddtsstate, snddtsstate->UnknownA20);
    sf = blk->Unknown04;
    for (i = 0; i < 24; i++) {
        x = snddtsstate->UnknownA20[i] * snddtsbitpos->Unknown0C[i];
        if (x < 4.0f) {
            idx = snddtslfescale[(int)x];
        } else {
            n = (int)((float)*reinterpret_cast<int*>(&x) * 6.5246462099821656e-07f) - 696;
            idx = n + 1;
            if (x < (float)snddtsscalefactors[n]) {
                idx = n;
            }
        }
        blk->Unknown04[i] = idx;
    }
    out = snddtsbitpos->Unknown08 + (ch * 220 + 234);
    quantized = snddtsstate->UnknownA00;
    for (i = 0; i < 14; i++) {
        DTSENC_quantize10bit(snddtsstate->Unknown000[i], quantized, 1.0f / (float)snddtsscalefactors[sf[i]]);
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
        out[0x371] = quantized[8] >> 2;
        out[0x370] = (quantized[8] << 6) | (quantized[9] >> 4);
        out[0x373] = (quantized[9] << 4) | (quantized[10] >> 6);
        out[0x372] = (quantized[10] << 2) | (quantized[11] >> 8);
        out[0x375] = quantized[11];
        out[0x374] = quantized[12] >> 2;
        out[0x377] = (quantized[12] << 6) | (quantized[13] >> 4);
        out[0x376] = (quantized[13] << 4) | (quantized[14] >> 6);
        out[0x379] = (quantized[14] << 2) | (quantized[15] >> 8);
        out[0x378] = quantized[15];
        out += 10;
    }
    for (; i < 24; i++) {
        DTSENC_quantize8bit(snddtsstate->Unknown000[i], reinterpret_cast<unsigned char*>(quantized),
                            1.0f / (float)snddtsscalefactors[sf[i]]);
        codeBytes = reinterpret_cast<unsigned char*>(quantized);
        out[1] = codeBytes[0];
        out[0] = codeBytes[1];
        out[3] = codeBytes[2];
        out[2] = codeBytes[3];
        out[5] = codeBytes[4];
        out[4] = codeBytes[5];
        out[7] = codeBytes[6];
        out[6] = codeBytes[7];
        out[0x371] = codeBytes[8];
        out[0x370] = codeBytes[9];
        out[0x373] = codeBytes[10];
        out[0x372] = codeBytes[11];
        out[0x375] = codeBytes[12];
        out[0x374] = codeBytes[13];
        out[0x377] = codeBytes[14];
        out[0x376] = codeBytes[15];
        out += 8;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_packscales40);
#ifdef SKIP_ASM
// Packs every channel's scale factor indices into the frame, two channels (42 bytes of swapped 16-bit words) at a time.
void DTSENC_packscales40(void)
{
    unsigned char* out;
    unsigned char* s;
    int i;

    out = snddtsbitpos->Unknown08 + 141;
    for (i = 0; i < snddtsbitpos->Unknown01; i += 2) {
        s = snddtsbitpos->Unknown84[i]->Unknown04;
        out[-1] = (s[0] * 2) | (s[1] >> 6);
        out[2] = (s[1] * 4) | (s[2] >> 5);
        out[1] = (s[2] * 8) | (s[3] >> 4);
        out[4] = (s[3] * 16) | (s[4] >> 3);
        out[3] = (s[4] << 5) | (s[5] >> 2);
        out[6] = (s[5] << 6) | (s[6] >> 1);
        out[5] = s[7] | (s[6] << 7);
        out[8] = (s[8] * 2) | (s[9] >> 6);
        out[7] = (s[9] * 4) | (s[10] >> 5);
        out[10] = (s[10] * 8) | (s[11] >> 4);
        out[9] = (s[11] * 16) | (s[12] >> 3);
        out[12] = (s[12] << 5) | (s[13] >> 2);
        out[11] = (s[13] << 6) | (s[14] >> 1);
        out[14] = s[15] | (s[14] << 7);
        out[13] = (s[16] * 2) | (s[17] >> 6);
        out[16] = (s[17] * 4) | (s[18] >> 5);
        out[15] = (s[18] * 8) | (s[19] >> 4);
        out[18] = (s[19] * 16) | (s[20] >> 3);
        out[17] = (s[20] << 5) | (s[21] >> 2);
        out[20] = (s[21] << 6) | (s[22] >> 1);
        out[19] = s[23] | (s[22] << 7);
        s = snddtsbitpos->Unknown84[i + 1]->Unknown04;
        out[22] = (s[0] * 2) | (s[1] >> 6);
        out[21] = (s[1] * 4) | (s[2] >> 5);
        out[24] = (s[2] * 8) | (s[3] >> 4);
        out[23] = (s[3] * 16) | (s[4] >> 3);
        out[26] = (s[4] << 5) | (s[5] >> 2);
        out[25] = (s[5] << 6) | (s[6] >> 1);
        out[28] = s[7] | (s[6] << 7);
        out[27] = (s[8] * 2) | (s[9] >> 6);
        out[30] = (s[9] * 4) | (s[10] >> 5);
        out[29] = (s[10] * 8) | (s[11] >> 4);
        out[32] = (s[11] * 16) | (s[12] >> 3);
        out[31] = (s[12] << 5) | (s[13] >> 2);
        out[34] = (s[13] << 6) | (s[14] >> 1);
        out[33] = s[15] | (s[14] << 7);
        out[36] = (s[16] * 2) | (s[17] >> 6);
        out[35] = (s[17] * 4) | (s[18] >> 5);
        out[38] = (s[18] * 8) | (s[19] >> 4);
        out[37] = (s[19] * 16) | (s[20] >> 3);
        out[40] = (s[20] << 5) | (s[21] >> 2);
        out[39] = (s[21] << 6) | (s[22] >> 1);
        out[42] = s[23] | (s[22] << 7);
        out += 42;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize51);
#ifdef SKIP_ASM
// Quantizes one channel's 24 bands and packs them into the output frame at ch * 172 + 284: a scale factor per band
// from its peak and weight, then 10-bit codes for bands 0-4, 8-bit codes for bands 5-13 and 5-bit codes for bands
// 14-23 (two bands per pass). The second 8 samples of each band go 0x35C bytes further on.
void DTSENC_quantize51(int ch)
{
    tChannel* block;
    unsigned char* scale;
    unsigned char* out;
    unsigned short* quantized;
    unsigned char* bytes;
    float x;
    int i;
    int n;
    int index;

    block = snddtsbitpos->Unknown84[ch];
    DTSENC_bandpeaks(snddtsstate, snddtsstate->UnknownA20);
    scale = block->Unknown04;
    for (i = 0; i < 24; i++) {
        x = snddtsstate->UnknownA20[i] * snddtsbitpos->Unknown0C[i];
        if (x < 4.0f) {
            index = snddtslfescale[(int)x];
        } else {
            // log2 from the float's bits, then a check against the table entry
            n = (int)((float)*reinterpret_cast<int*>(&x) * 6.5246462099821656e-07f) - 696;
            index = n + 1;
            if (x < (float)snddtsscalefactors[n]) {
                index = n;
            }
        }
        block->Unknown04[i] = index;
    }
    out = snddtsbitpos->Unknown08 + (ch * 172 + 284);
    quantized = snddtsstate->UnknownA00;
    bytes = reinterpret_cast<unsigned char*>(quantized);
    for (i = 0; i < 5; i++) {
        DTSENC_quantize10bit(snddtsstate->Unknown000[i], quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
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
        out[0xB] = (out[0xB] & 7) | (quantized[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (quantized[8] >> 7);
        out[0x35C] = (quantized[8] << 1) | (quantized[9] >> 9);
        out[0x35F] = quantized[9] >> 1;
        out[0x35E] = (quantized[9] << 7) | (quantized[10] >> 3);
        out[0x361] = (quantized[10] << 5) | (quantized[11] >> 5);
        out[0x360] = (quantized[11] << 3) | (quantized[12] >> 7);
        out[0x363] = (quantized[12] << 1) | (quantized[13] >> 9);
        out[0x362] = quantized[13] >> 1;
        out[0x365] = (quantized[13] << 7) | (quantized[14] >> 3);
        out[0x364] = (quantized[14] << 5) | (quantized[15] >> 5);
        out[0x367] = (out[0x367] & 7) | (quantized[15] << 3);
        out += 10;
    }
    for (; i < 14; i++) {
        DTSENC_quantize8bit(snddtsstate->Unknown000[i], reinterpret_cast<unsigned char*>(quantized),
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
        out[0x35D] = (out[0x35D] & 0xF8) | (bytes[8] >> 5);
        out[0x35C] = (bytes[8] << 3) | (bytes[9] >> 5);
        out[0x35F] = (bytes[9] << 3) | (bytes[10] >> 5);
        out[0x35E] = (bytes[10] << 3) | (bytes[11] >> 5);
        out[0x361] = (bytes[11] << 3) | (bytes[12] >> 5);
        out[0x360] = (bytes[12] << 3) | (bytes[13] >> 5);
        out[0x363] = (bytes[13] << 3) | (bytes[14] >> 5);
        out[0x362] = (bytes[14] << 3) | (bytes[15] >> 5);
        out[0x365] = (out[0x365] & 7) | (bytes[15] << 3);
        out += 8;
    }
    for (; i < 24; i += 2) {
        DTSENC_quantize5bit(snddtsstate->Unknown000[i], reinterpret_cast<unsigned char*>(quantized),
                            1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (bytes[0] >> 2);
        out[0] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[3] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[2] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[5] = bytes[6] | (bytes[5] << 5);
        out[4] = (out[4] & 7) | (bytes[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (bytes[8] >> 2);
        out[0x35C] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[0x35F] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[0x35E] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[0x361] = bytes[14] | (bytes[13] << 5);
        out[0x360] = (out[0x360] & 7) | (bytes[15] << 3);
        DTSENC_quantize5bit(snddtsstate->Unknown000[i + 1], reinterpret_cast<unsigned char*>(quantized),
                            1.0f / (float)snddtsscalefactors[scale[i + 1]]);
        out[4] = (out[4] & 0xF8) | (bytes[0] >> 2);
        out[7] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[6] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[9] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[8] = bytes[6] | (bytes[5] << 5);
        out[0xB] = (out[0xB] & 7) | (bytes[7] << 3);
        out[0x360] = (out[0x360] & 0xF8) | (bytes[8] >> 2);
        out[0x363] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[0x362] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[0x365] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[0x364] = bytes[14] | (bytes[13] << 5);
        out[0x367] = (out[0x367] & 7) | (bytes[15] << 3);
        out += 10;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_packscales51);
#ifdef SKIP_ASM
// Packs every channel's scale factor indices and then the low-frequency channel into the frame.
void DTSENC_packscales51(char** inputs)
{
    signed char values[8];
    signed char index;
    unsigned char *outCursor;
    unsigned char *sf;
    tChannel* blk;
    int i;

    outCursor = snddtsbitpos->Unknown08 + 0xAA;
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        blk = snddtsbitpos->Unknown84[i];
        sf = blk->Unknown04;
        if (i & 1) {
            outCursor[-1] = (outCursor[-1] & 0xF8) | (sf[0] >> 4);
            outCursor[2] = (sf[0] << 4) | (sf[1] >> 3);
            outCursor[1] = (sf[1] << 5) | (sf[2] >> 2);
            outCursor[4] = (sf[2] << 6) | (sf[3] >> 1);
            outCursor[3] = (sf[3] << 7) | sf[4];
            outCursor[6] = (sf[5] << 1) | (sf[6] >> 6);
            outCursor[5] = (sf[6] << 2) | (sf[7] >> 5);
            outCursor[8] = (sf[7] << 3) | (sf[8] >> 4);
            outCursor[7] = (sf[8] << 4) | (sf[9] >> 3);
            outCursor[10] = (sf[9] << 5) | (sf[10] >> 2);
            outCursor[9] = (sf[10] << 6) | (sf[11] >> 1);
            outCursor[12] = (sf[11] << 7) | sf[12];
            outCursor[11] = (sf[13] << 1) | (sf[14] >> 6);
            outCursor[14] = (sf[14] << 2) | (sf[15] >> 5);
            outCursor[13] = (sf[15] << 3) | (sf[16] >> 4);
            outCursor[16] = (sf[16] << 4) | (sf[17] >> 3);
            outCursor[15] = (sf[17] << 5) | (sf[18] >> 2);
            outCursor[18] = (sf[18] << 6) | (sf[19] >> 1);
            outCursor[17] = (sf[19] << 7) | sf[20];
            outCursor[20] = (sf[21] << 1) | (sf[22] >> 6);
            outCursor[19] = (sf[22] << 2) | (sf[23] >> 5);
            outCursor[21] = (outCursor[21] & 7) | (sf[23] << 3);
        } else {
            outCursor[1] = (outCursor[1] & 0xF8) | (sf[0] >> 4);
            outCursor[0] = (sf[0] << 4) | (sf[1] >> 3);
            outCursor[3] = (sf[1] << 5) | (sf[2] >> 2);
            outCursor[2] = (sf[2] << 6) | (sf[3] >> 1);
            outCursor[5] = (sf[3] << 7) | sf[4];
            outCursor[4] = (sf[5] << 1) | (sf[6] >> 6);
            outCursor[7] = (sf[6] << 2) | (sf[7] >> 5);
            outCursor[6] = (sf[7] << 3) | (sf[8] >> 4);
            outCursor[9] = (sf[8] << 4) | (sf[9] >> 3);
            outCursor[8] = (sf[9] << 5) | (sf[10] >> 2);
            outCursor[11] = (sf[10] << 6) | (sf[11] >> 1);
            outCursor[10] = (sf[11] << 7) | sf[12];
            outCursor[13] = (sf[13] << 1) | (sf[14] >> 6);
            outCursor[12] = (sf[14] << 2) | (sf[15] >> 5);
            outCursor[15] = (sf[15] << 3) | (sf[16] >> 4);
            outCursor[14] = (sf[16] << 4) | (sf[17] >> 3);
            outCursor[17] = (sf[17] << 5) | (sf[18] >> 2);
            outCursor[16] = (sf[18] << 6) | (sf[19] >> 1);
            outCursor[19] = (sf[19] << 7) | sf[20];
            outCursor[18] = (sf[21] << 1) | (sf[22] >> 6);
            outCursor[21] = (sf[22] << 2) | (sf[23] >> 5);
            outCursor[20] = (outCursor[20] & 7) | (sf[23] << 3);
        }
        outCursor += 21;
    }
    outCursor = snddtsbitpos->Unknown08 + 0x113;
    DTSENC_encodelfe(inputs[5], &index, values);
    outCursor[-1] = (outCursor[-1] & 0xF8) | (values[0] >> 5);
    outCursor[2] = (values[0] << 5) | (values[1] >> 5);
    outCursor[1] = (values[1] << 5) | (values[2] >> 5);
    outCursor[4] = (values[2] << 5) | (values[3] >> 5);
    outCursor[3] = (values[3] << 5) | (values[4] >> 5);
    outCursor[6] = (values[4] << 5) | (values[5] >> 5);
    outCursor[5] = (values[5] << 5) | (values[6] >> 5);
    outCursor[8] = (values[6] << 5) | (values[7] >> 5);
    outCursor[7] = (values[7] << 5) | ((unsigned char)index >> 5);
    outCursor[10] = (outCursor[10] & 7) | (index << 5);
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_getbuffersize);
#ifdef SKIP_ASM
int DTSENC_getbuffersize(int type, int rate, int* size0, int* size1)
{
    int samples;
    int count;
    if (rate < 0) {
        return -2;
    }
    if (rate < 0x22) {
        samples = 0xE0;
    } else if (rate < 0x43) {
        samples = 0x160;
    } else if (rate < 0x65) {
        samples = 0x1E0;
    } else {
        return -2;
    }
    if (type == 1) {
        count = 4;
    } else if (type == 2) {
        count = 5;
    } else {
        return -1;
    }
    *size0 = (samples * 4 + 0x3C) * count + 0xA8;
    *size1 = (samples + (samples + 0x200)) * 4 + 0xC00;
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_init);
#ifdef SKIP_ASM
// Sets up the encoder state in a buffer for a mode and quality; returns -1 for a bad mode and -2 for a bad quality.
int DTSENC_init(int mode, int rate, char* buf)
{
    int i;
    int j;

    buf = reinterpret_cast<char*>(((reinterpret_cast<int>(buf) - 1) | 0xF) + 1);
    snddtsbitpos = reinterpret_cast<tDtsState*>(buf);
    buf += 0x98;
    if (rate < 0) {
        return -2;
    }
    if (rate < 34) {
        snddtsbitpos->Unknown04 = 0xE0;
    } else if (rate < 67) {
        snddtsbitpos->Unknown04 = 352;
    } else if (rate < 101) {
        snddtsbitpos->Unknown04 = 0x1E0;
    } else {
        return -2;
    }
    if (mode == 1) {
        snddtsbitpos->Unknown01 = 4;
    } else if (mode == 2) {
        snddtsbitpos->Unknown01 = 5;
    } else {
        return -1;
    }
    snddtsbitpos->Unknown08 = 0;
    snddtsbitpos->Unknown00 = mode;
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        tChannel* blk;
        buf = reinterpret_cast<char*>(((reinterpret_cast<int>(buf) - 1) | 0xF) + 1);
        blk = reinterpret_cast<tChannel*>(buf);
        snddtsbitpos->Unknown84[i] = blk;
        buf = reinterpret_cast<char*>(((reinterpret_cast<int>(buf) + 0x1C - 1) | 0xF) + 1);
        blk->Unknown00 = reinterpret_cast<tDtsHistory*>(buf);
        buf += snddtsbitpos->Unknown04 * 4;
        for (j = 0; j < snddtsbitpos->Unknown04; j++) {
            snddtsbitpos->Unknown84[i]->Unknown00[j].Unknown0 = 0.0f;
        }
    }
    for (i = 0; i < 6; i++) {
        snddtsbitpos->Unknown6C[i] = 0.0f;
    }
    i = 0;
    switch (mode) {
    case 1:
        for (; i < 14; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00195694715f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00787401572f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        break;
    case 2:
    default:
        for (; i < 5; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00195694715f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 14; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00787401572f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->Unknown0C[i] = 0.0666666701f;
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
    snddtsstate->UnknownA3C = (reinterpret_cast<int>(buf) & 0x70000000) == 0x70000000;
    if (snddtsstate->UnknownA3C) {
        buf += 0xA40;
        snddtsstate->UnknownA24 = reinterpret_cast<float*>(buf);
        if (snddtsbitpos->Unknown04 == 0xE0) {
            DTSENC_dmatospr(snddtsqmfwindow0, buf, 0x40, 0);
            buf += 0x400;
        } else if (snddtsbitpos->Unknown04 == 352) {
            DTSENC_dmatospr(snddtsqmfwindow1, buf, 0x60, 0);
            buf += 0x600;
        } else {
            DTSENC_dmatospr(snddtsqmfwindow2, buf, 0x80, 0);
            buf += 0x800;
        }
        snddtsstate->UnknownA20 = reinterpret_cast<float*>(buf);
        buf += (snddtsbitpos->Unknown04 + 0x200) * 4;
        snddtsstate->UnknownA28 = reinterpret_cast<float*>(buf);
        snddtsstate->UnknownA2C = reinterpret_cast<float*>(buf + 0x10);
        snddtsstate->UnknownA30 = reinterpret_cast<float*>(buf + 0x30);
        snddtsstate->UnknownA34 = reinterpret_cast<float*>(buf + 0x60);
        snddtsstate->UnknownA38 = reinterpret_cast<float*>(buf + 0xC0);
        DTSENC_dmatospr(snddtscos4, buf, 18, 0x10000);
    } else {
        snddtsstate->UnknownA20 = reinterpret_cast<float*>(buf + sizeof(tDtsWork));
        if (snddtsbitpos->Unknown04 == 0xE0) {
            snddtsstate->UnknownA24 = snddtsqmfwindow0;
        } else if (snddtsbitpos->Unknown04 == 352) {
            snddtsstate->UnknownA24 = snddtsqmfwindow1;
        } else if (snddtsbitpos->Unknown04 == 0x1E0) {
            snddtsstate->UnknownA24 = snddtsqmfwindow2;
        }
        snddtsstate->UnknownA28 = snddtscos4;
        snddtsstate->UnknownA2C = snddtscos8;
        snddtsstate->UnknownA30 = snddtscos16;
        snddtsstate->UnknownA34 = snddtscos32;
        snddtsstate->UnknownA38 = snddtsbandlevels;
    }
    if (snddtsbitpos->Unknown08 != reinterpret_cast<unsigned char*>(output)) {
        snddtsbitpos->Unknown08 = reinterpret_cast<unsigned char*>(output);
        snddtsbitpos->Unknown06 = 0;
        DTSENC_writeheader();
    }
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        if (reinterpret_cast<int>(data[i]) & 0xF) {
            return -3;
        }
        DTSENC_filterblock(data[i], reinterpret_cast<char*>(snddtsstate),
                           reinterpret_cast<char*>(snddtsbitpos->Unknown84[i]->Unknown00));
        if (snddtsbitpos->Unknown00 == 1) {
            DTSENC_quantize40(i);
        } else {
            DTSENC_quantize51(i);
        }
    }
    if (snddtsbitpos->Unknown00 == 1) {
        DTSENC_packscales40();
    } else {
        DTSENC_packscales51(data);
    }
    return 0;
}
#endif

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
    i = 3;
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

// 94.4%, see doc/problematic_functions.md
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

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
#include "snd/ps2/dtsencoder_data.inc"
