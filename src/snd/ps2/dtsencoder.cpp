#include "common.h"

#ifdef SKIP_ASM
#include "dtsencoder.h"
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", SNDSYS_linkdtsencoder);
#ifdef SKIP_ASM
void SNDSYS_linkdtsencoder()
{
    D_00353D40 = DTSENC_getbuffersize;
    D_00353D44 = DTSENC_init;
    D_00353D48 = DTSENC_encodeframe;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_dmatospr);
#ifdef SKIP_ASM
// 78.1%, see doc/problematic_functions.md
void DTSENC_dmatospr(void* a, void* b, int count, int flags)
{
    do {
    } while (*(volatile int*)0x1000D400 & 0x100);
    *(volatile int*)0x1000D410 = (int)a;
    *(volatile int*)0x1000D480 = (int)b;
    *(volatile int*)0x1000D420 = count;
    *(volatile int*)0x1000D400 = 0x100;
    if (flags & 0x10000) {
        do {
        } while (*(volatile int*)0x1000D400 & 0x100);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_dmafromspr);
#ifdef SKIP_ASM
// 78.1%, see doc/problematic_functions.md
void DTSENC_dmafromspr(void* a, void* b, int count, int flags)
{
    do {
    } while (*(volatile int*)0x1000D000 & 0x100);
    *(volatile int*)0x1000D010 = (int)b;
    *(volatile int*)0x1000D080 = (int)a;
    *(volatile int*)0x1000D020 = count;
    *(volatile int*)0x1000D000 = 0x100;
    if (flags & 0x10000) {
        do {
        } while (*(volatile int*)0x1000D000 & 0x100);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_putbits);
#ifdef SKIP_ASM
// Appends the low n bits of a value, most significant first, to the encoder's output frame. Bytes are addressed with the index XOR 1 (the frame is stored as byte-swapped
// 16-bit words) and each one is cleared when first written.
void DTSENC_putbits(int value, int n)
{
    unsigned int fieldBits = value << (0x20 - n);
    int byte;
    int room;
    int take;
    int rem;
    fieldBits = fieldBits >> (0x20 - n);
    while (n > 0) {
        byte = D_00403B00->Unknown06 >> 3;
        if (byte & 1) {
            byte = byte - 1;
        } else {
            byte = byte + 1;
        }
        room = 8 - (D_00403B00->Unknown06 & 7);
        if (room == 8) {
            D_00403B00->Unknown08[byte] = 0;
        }
        take = (room >= n) ? n : room;
        rem = n - take;
        D_00403B00->Unknown08[byte] |= (fieldBits >> rem) << (room - take);
        n = rem;
        D_00403B00->Unknown06 += take;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_writeheader);
#ifdef SKIP_ASM
// 94.2%, see doc/problematic_functions.md
// Writes the fixed header and side information of a frame.
void DTSENC_writeheader(void)
{
    int i;
    int j;

    D_00403B00->Unknown06 = 0;
    DTSENC_putbits(0xF8724E1F, 0x20);
    DTSENC_putbits(0xB3EE8, 0x20);
    DTSENC_putbits(0x7FFE8001, 0x20);
    DTSENC_putbits(0x0FC3C7DC, 0x1C);
    if (D_00403B00->Unknown00 == 1) {
        DTSENC_putbits(8, 6);
    } else {
        DTSENC_putbits(9, 6);
    }
    DTSENC_putbits(0x6E000, 19);
    DTSENC_putbits((D_00403B00->Unknown01 - 1) | 0x021C0000, 26);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(22, 5);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(23, 5);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(0, 3);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(3, 2);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(1, 1);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(3, 2);
    }
    for (j = 6; j < 11; j++) {
        for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(7, 3);
    }
    DTSENC_putbits(8, 5);
    for (i = 0; i < D_00403B00->Unknown01; i++) DTSENC_putbits(0, 0x18);
    for (i = 0; i < D_00403B00->Unknown01; i++) {
        j = 0;
        switch (D_00403B00->Unknown00) {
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
    for (i = 0; i < D_00403B00->Unknown01; i++) {
        DTSENC_putbits(0, 0x18);
        DTSENC_putbits(0, 0x18);
    }
    if (D_00403B00->Unknown00 == 1) {
        D_00403B00->Unknown08[0xE8] = 0;
        D_00403B00->Unknown08[0x7CB] = 0xFF;
        D_00403B00->Unknown08[0x7CA] = 0xFF;
    } else {
        D_00403B00->Unknown08[0x7D5] |= 7;
        D_00403B00->Unknown08[0x7D4] = 0xFF;
        D_00403B00->Unknown08[0x7D7] = 0xF8;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_encodelfe);
#ifdef SKIP_ASM
// 82.5%, see doc/problematic_functions.md
// Encodes a frame of the LFE channel: 8 decimated samples
// as 8-bit codes plus their scale-factor index. The peak magnitude picks the scale index, through the small table below
// 4, otherwise from a log2 estimate taken from the float bits corrected against the scale-factor table.
void DTSENC_encodelfe(int lfeInput, signed char* out, signed char* out8)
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
    DTSENC_decimatelfe((short*)lfeInput, buf, D_00403B00->Unknown6C, D_00353100);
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
        idx = D_00353138[(int)max];
    } else {
        n = (int)((float)*(int*)&max * 6.524646209982166e-07f) - 696;
        idx = n + 1;
        if (max < (float)D_00351B60[n]) {
            idx = n;
        }
    }
    *out = idx;
    scale = 1.0f / (float)D_00351B60[idx] * 28.571428298950195f;
    for (i = 0; i < 8; i++) {
        out8[i] = (int)(buf[i] * scale);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_filterblock);
#ifdef SKIP_ASM
// 83.5%, see doc/problematic_functions.md
// Decodes the four
// parts of a block through the transform passes, using scratchpad DMA when both buffers are in main memory.
void DTSENC_filterblock(char* source, char* output, char* line)
{
    int useDma;
    int i;

    if (D_00403B04->UnknownA3C) {
        useDma = 0;
        if (((unsigned int)source & 0x70000000) != 0x70000000) {
            useDma = ((unsigned int)line & 0x70000000) != 0x70000000;
        }
    } else {
        useDma = 0;
    }
    if (useDma) {
        DTSENC_dmatospr(line, D_00403B04->UnknownA20, D_00403B00->Unknown04 >> 2, 0);
        DTSENC_s16tofloat(source, D_00403B04->UnknownA20 + D_00403B00->Unknown04 * 4, 0x200);
        do {
        } while (*(volatile int*)0x1000D400 & 0x100);
    } else {
        DTSENC_copyblock(line, D_00403B04->UnknownA20, D_00403B00->Unknown04);
    }

    for (i = 0; i < 4; i++) {
        if (useDma) {
            if (D_00403B00->Unknown04 == 0xE0) {
                DTSENC_window4(D_00403B04->UnknownA20 + i * 0x200, D_00403B04->UnknownA24,
                              D_00403B04->Unknown600);
            } else if (D_00403B00->Unknown04 == 0x160) {
                DTSENC_window6(D_00403B04->UnknownA20 + i * 0x200, D_00403B04->UnknownA24,
                              D_00403B04->Unknown600);
            } else {
                DTSENC_window8(D_00403B04->UnknownA20 + i * 0x200, D_00403B04->UnknownA24,
                              D_00403B04->Unknown600);
            }
        } else {
            DTSENC_s16tofloat(source, D_00403B04->UnknownA20 + D_00403B00->Unknown04 * 4, 0x80);
            if (D_00403B00->Unknown04 == 0xE0) {
                DTSENC_window4(D_00403B04->UnknownA20, D_00403B04->UnknownA24, D_00403B04->Unknown600);
            } else if (D_00403B00->Unknown04 == 0x160) {
                DTSENC_window6(D_00403B04->UnknownA20, D_00403B04->UnknownA24, D_00403B04->Unknown600);
            } else {
                DTSENC_window8(D_00403B04->UnknownA20, D_00403B04->UnknownA24, D_00403B04->Unknown600);
            }
            DTSENC_copyblock(D_00403B04->UnknownA20 + 0x200, D_00403B04->UnknownA20, D_00403B00->Unknown04);
        }
        source += 0x100;
        DTSENC_transform1(D_00403B04->Unknown600);
        DTSENC_transform2(D_00403B04->Unknown600, D_00403B04->Unknown800);
        DTSENC_transform3(D_00403B04->Unknown800, D_00403B04->Unknown600);
        DTSENC_transform4(D_00403B04->Unknown600, D_00403B04->Unknown800);
        DTSENC_transform5(D_00403B04->Unknown800, D_00403B04->Unknown600);
        DTSENC_transform6(D_00403B04->Unknown600, D_00403B04->UnknownA28);
        DTSENC_transform7(D_00403B04->Unknown600, D_00403B04->UnknownA2C, D_00403B04->Unknown800);
        DTSENC_transform8(D_00403B04->Unknown800, D_00403B04->UnknownA30, D_00403B04->Unknown600);
        DTSENC_transform9(D_00403B04->Unknown600, D_00403B04->UnknownA34, D_00403B04->Unknown800);
        DTSENC_transform10(D_00403B04->Unknown800, D_00403B04->UnknownA38, output, 0x40);
        output += 0x10;
    }

    if (useDma) {
        DTSENC_dmafromspr(D_00403B04->UnknownA20 + 0x800, line, D_00403B00->Unknown04 >> 2, 0x10000);
    } else {
        DTSENC_copyblock(D_00403B04->UnknownA20, line, D_00403B00->Unknown04);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize40);
#ifdef SKIP_ASM
// 91.0%, see doc/problematic_functions.md
// Quantizes and packs one channel's subband samples into the frame: bands 0-13 as 10-bit codes, the rest as 8-bit
//.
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

    blk = D_00403B00->Unknown84[ch];
    DTSENC_bandpeaks(D_00403B04, (float*)D_00403B04->UnknownA20);
    sf = blk->Unknown04;
    for (i = 0; i < 24; i++) {
        x = ((float*)D_00403B04->UnknownA20)[i] * D_00403B00->Unknown0C[i];
        if (x < 4.0f) {
            idx = D_00353138[(int)x];
        } else {
            n = (int)((float)*(int *)&x * 6.5246462099821656e-07f) - 696;
            idx = n + 1;
            if (x < (float)D_00351B60[n]) {
                idx = n;
            }
        }
        blk->Unknown04[i] = idx;
    }
    out = D_00403B00->Unknown08 + (ch * 220 + 234);
    quantized = D_00403B04->UnknownA00;
    for (i = 0; i < 14; i++) {
        DTSENC_quantize10bit((char*)D_00403B04 + i * 0x40, quantized, 1.0f / (float)D_00351B60[sf[i]]);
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
        DTSENC_quantize8bit((float*)((char*)D_00403B04 + i * 0x40), (unsigned char*)quantized, 1.0f / (float)D_00351B60[sf[i]]);
        codeBytes = (unsigned char *)quantized;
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
// Packs every channel's scale factor indices into the frame, two channels (42 bytes of swapped 16-bit words) at a time
//.
void DTSENC_packscales40(void)
{
    unsigned char* out;
    unsigned char* s;
    int i;

    out = D_00403B00->Unknown08 + 141;
    for (i = 0; i < D_00403B00->Unknown01; i += 2) {
        s = D_00403B00->Unknown84[i]->Unknown04;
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
        s = D_00403B00->Unknown84[i + 1]->Unknown04;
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
// 94.2%, see doc/problematic_functions.md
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

    block = D_00403B00->Unknown84[ch];
    DTSENC_bandpeaks(D_00403B04, (float*)D_00403B04->UnknownA20);
    scale = block->Unknown04;
    for (i = 0; i < 24; i++) {
        x = ((float*)D_00403B04->UnknownA20)[i] * D_00403B00->Unknown0C[i];
        if (x < 4.0f) {
            index = D_00353138[(int)x];
        } else {
            // log2 from the float's bits, then a check against the table entry
            n = (int)((float)*(int*)&x * 6.5246462099821656e-07f) - 696;
            index = n + 1;
            if (x < (float)D_00351B60[n]) {
                index = n;
            }
        }
        block->Unknown04[i] = index;
    }
    out = D_00403B00->Unknown08 + (ch * 172 + 284);
    quantized = D_00403B04->UnknownA00;
    bytes = (unsigned char*)quantized;
    for (i = 0; i < 5; i++) {
        DTSENC_quantize10bit((char*)D_00403B04 + i * 0x40, quantized, 1.0f / (float)D_00351B60[scale[i]]);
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
        DTSENC_quantize8bit((float*)((char*)D_00403B04 + i * 0x40), (unsigned char*)quantized, 1.0f / (float)D_00351B60[scale[i]]);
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
        DTSENC_quantize5bit((float*)((char*)D_00403B04 + i * 0x40), (unsigned char*)quantized, 1.0f / (float)D_00351B60[scale[i]]);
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
        DTSENC_quantize5bit((float*)((char*)D_00403B04 + (i + 1) * 0x40), (unsigned char*)quantized, 1.0f / (float)D_00351B60[scale[i + 1]]);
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
// 99.1%, see doc/problematic_functions.md
// Packs every channel's scale factor indices and then the low-frequency channel into the frame
//.
void DTSENC_packscales51(int* inputs)
{
    signed char values[8];
    signed char index;
    unsigned char *outCursor;
    unsigned char *sf;
    tChannel* blk;
    int i;

    outCursor = D_00403B00->Unknown08 + 0xAA;
    for (i = 0; i < D_00403B00->Unknown01; i++) {
        blk = D_00403B00->Unknown84[i];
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
    outCursor = D_00403B00->Unknown08 + 0x113;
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
// 79.4%, see doc/problematic_functions.md
// Sets up the encoder state in a buffer for a mode and quality; returns -1 for a bad mode and -2 for a bad quality
//.
int DTSENC_init(int mode, int rate, char* buf)
{
    int i;
    int j;

    buf = (char *)((((int)buf - 1) | 0xF) + 1);
    D_00403B00 = (tDtsState*)buf;
    buf += 0x98;
    if (rate < 0) {
        return -2;
    }
    if (rate < 34) {
        D_00403B00->Unknown04 = 0xE0;
    } else if (rate < 67) {
        D_00403B00->Unknown04 = 352;
    } else if (rate < 101) {
        D_00403B00->Unknown04 = 0x1E0;
    } else {
        return -2;
    }
    if (mode == 1) {
        D_00403B00->Unknown01 = 4;
    } else if (mode == 2) {
        D_00403B00->Unknown01 = 5;
    } else {
        return -1;
    }
    D_00403B00->Unknown08 = 0;
    D_00403B00->Unknown00 = mode;
    for (i = 0; i < D_00403B00->Unknown01; i++) {
        tChannel* blk;
        buf = (char *)((((int)buf - 1) | 0xF) + 1);
        blk = (tChannel*)buf;
        D_00403B00->Unknown84[i] = blk;
        buf = (char *)((((int)buf + 0x1C - 1) | 0xF) + 1);
        blk->Unknown00 = (float*)buf;
        buf += D_00403B00->Unknown04 * 4;
        for (j = 0; j < D_00403B00->Unknown04; j++) {
            D_00403B00->Unknown84[i]->Unknown00[j] = 0.0f;
        }
    }
    for (i = 0; i < 6; i++) {
        D_00403B00->Unknown6C[i] = 0.0f;
    }
    i = 0;
    switch (mode) {
    case 1:
        for (; i < 14; i++) {
            D_00403B00->Unknown0C[i] = 0.00195694715f;
            D_00351E40[i] = D_00351B00[i] / 0.010999918f;
        }
        for (; i < 24; i++) {
            D_00403B00->Unknown0C[i] = 0.00787401572f;
            D_00351E40[i] = D_00351B00[i] / 0.0350000858f;
        }
        break;
    case 2:
    default:
        for (; i < 5; i++) {
            D_00403B00->Unknown0C[i] = 0.00195694715f;
            D_00351E40[i] = D_00351B00[i] / 0.010999918f;
        }
        for (; i < 14; i++) {
            D_00403B00->Unknown0C[i] = 0.00787401572f;
            D_00351E40[i] = D_00351B00[i] / 0.0350000858f;
        }
        for (; i < 24; i++) {
            D_00403B00->Unknown0C[i] = 0.0666666701f;
            D_00351E40[i] = D_00351B00[i] / 0.190000057f;
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_encodeframe);
#ifdef SKIP_ASM
// 87.4%, see doc/problematic_functions.md
// Encodes one frame from the channels' input into an output buffer; returns -3 for a misaligned input or output
//.
int DTSENC_encodeframe(int* data, int output, char* buf)
{
    int i;

    if (output & 1) {
        return -3;
    }
    buf = (char *)((((int)buf - 1) | 0xF) + 1);
    D_00403B04 = (tDtsWork*)buf;
    D_00403B04->UnknownA3C = ((int)buf & 0x70000000) == 0x70000000;
    if (D_00403B04->UnknownA3C) {
        buf += 0xA40;
        D_00403B04->UnknownA24 = buf;
        if (D_00403B00->Unknown04 == 0xE0) {
            DTSENC_dmatospr(D_00351F00, buf, 0x40, 0);
            buf += 0x400;
        } else if (D_00403B00->Unknown04 == 352) {
            DTSENC_dmatospr(D_00352300, buf, 0x60, 0);
            buf += 0x600;
        } else {
            DTSENC_dmatospr(D_00352900, buf, 0x80, 0);
            buf += 0x800;
        }
        D_00403B04->UnknownA20 = buf;
        buf += (D_00403B00->Unknown04 + 0x200) * 4;
        D_00403B04->UnknownA28 = buf;
        D_00403B04->UnknownA2C = buf + 0x10;
        D_00403B04->UnknownA30 = buf + 0x30;
        D_00403B04->UnknownA34 = buf + 0x60;
        D_00403B04->UnknownA38 = buf + 0xC0;
        DTSENC_dmatospr(D_00351D80, buf, 18, 0x10000);
    } else {
        D_00403B04->UnknownA20 = buf + 0xA40;
        if (D_00403B00->Unknown04 == 0xE0) {
            D_00403B04->UnknownA24 = (char*)D_00351F00;
        } else if (D_00403B00->Unknown04 == 352) {
            D_00403B04->UnknownA24 = (char*)D_00352300;
        } else if (D_00403B00->Unknown04 == 0x1E0) {
            D_00403B04->UnknownA24 = (char*)D_00352900;
        }
        D_00403B04->UnknownA28 = (char*)D_00351D80;
        D_00403B04->UnknownA2C = (char*)D_00351D90;
        D_00403B04->UnknownA30 = (char*)D_00351DB0;
        D_00403B04->UnknownA34 = (char*)D_00351DE0;
        D_00403B04->UnknownA38 = (char*)D_00351E40;
    }
    if (D_00403B00->Unknown08 != (unsigned char*)output) {
        D_00403B00->Unknown08 = (unsigned char*)output;
        D_00403B00->Unknown06 = 0;
        DTSENC_writeheader();
    }
    for (i = 0; i < D_00403B00->Unknown01; i++) {
        if (data[i] & 0xF) {
            return -3;
        }
        DTSENC_filterblock((char*)data[i], (char*)D_00403B04, (char*)D_00403B00->Unknown84[i]->Unknown00);
        if (D_00403B00->Unknown00 == 1) {
            DTSENC_quantize40(i);
        } else {
            DTSENC_quantize51(i);
        }
    }
    if (D_00403B00->Unknown00 == 1) {
        DTSENC_packscales40();
    } else {
        DTSENC_packscales51(data);
    }
    return 0;
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_copyblock);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_s16tofloat);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window4);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window6);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window8);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform1);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform2);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform3);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform4);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform5);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform6);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform7);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform8);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform9);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform10);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_bandpeaks);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize12bit);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize10bit);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize8bit);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize5bit);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_decimatelfe);
