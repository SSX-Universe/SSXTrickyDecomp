#ifndef UTIL_HUFF_H
#define UTIL_HUFF_H

#include "common.h"

// The Huffman encoder of EA's compression code (SSX 3's util/huffread and util/huffwrite; HUFF_about builds the "HUFF" header). Only the members the decompiled functions use are declared; the member names are descriptive.
struct tHuffBuffer {
    /* 0x0 */ unsigned char* Data;
    /* 0x4 */ int Pos;
};

struct tHuffEncoder {
    /* 0x0000 */ unsigned char Unknown0000[0x100];
    /* 0x0100 */ unsigned int Freq[0x311]; // 0x0100..0x0D44, indexed by Table + n
    /* 0x0D44 */ unsigned int ExtraBits[0xFC]; // 0x0D44..0x1134, by length
    /* 0x1134 */ unsigned int Base[0xFC]; // 0x1134..0x1524
    /* 0x1524 */ unsigned int Left[0x208];
    /* 0x1D44 */ unsigned int Right[0x208];
    /* 0x2564 */ unsigned int Len[0x100];
    /* 0x2964 */ unsigned int Code[0x100];
    /* 0x2D64 */ unsigned int Mask[17];
    /* 0x2DA8 */ unsigned int BitCount;
    /* 0x2DAC */ unsigned int BitBuf;
    /* 0x2DB0 */ unsigned char Unknown2DB0[0x14];
    /* 0x2DC4 */ int Unknown2DC4;
    /* 0x2DC8 */ int Unknown2DC8;
    /* 0x2DCC */ int Table;
    /* 0x2DD0 */ unsigned char Unknown2DD0[0x14];
    /* 0x2DE4 */ int BytesOut;
};

int func_00240EF8(const unsigned char* src, unsigned char* dst);
void func_00241E88(tHuffEncoder* enc, tHuffBuffer* out, unsigned int value, unsigned int bits);
int func_00242210(tHuffEncoder* enc, unsigned int n, unsigned int k);
void func_00242320(tHuffEncoder* enc, tHuffBuffer* out, unsigned int length);
void func_002424D0(tHuffEncoder* enc, tHuffBuffer* out, unsigned int value);

#ifdef __cplusplus
extern "C" {
#endif

// Decompresses src into dst and returns the size; the second argument is not read (SSX 3's name).
int HUFF_decode(const unsigned char* src, int unused, unsigned char* dst);

#ifdef __cplusplus
}
#endif

#endif /* UTIL_HUFF_H */
