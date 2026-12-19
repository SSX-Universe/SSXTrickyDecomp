#include "common.h"
#include "util/huff.h"

INCLUDE_ASM("util/huffwrite", func_00241E48__FPCUcPUci);
#ifdef SKIP_ASM
// Delta-encodes n bytes.
void func_00241E48(const unsigned char* src, unsigned char* dst, int n)
{
    const unsigned char* end = src + n;
    unsigned int prev = 0;
    while (src < end) {
        unsigned int c = *src++;
        *dst++ = c - prev;
        prev = c;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", func_00241E88__FP12tHuffEncoderP11tHuffBufferUiUi);
#ifdef SKIP_ASM
// 77%, see doc/problematic_functions.md
// Writes the low `bits` bits of `value` to the output buffer, most significant first.
void func_00241E88(tHuffEncoder* enc, tHuffBuffer* out, unsigned int value, unsigned int bits)
{
    while (bits > 16) {
        bits -= 16;
        func_00241E88(enc, out, value >> 16, bits);
        bits = 16;
    }
    enc->BitCount += bits;
    enc->BitBuf += (value & enc->Mask[bits]) << (24 - enc->BitCount);
    while (enc->BitCount >= 8) {
        out->Data[out->Pos] = enc->BitBuf >> 16;
        out->Pos++;
        enc->BitBuf <<= 8;
        enc->BitCount -= 8;
        enc->BytesOut++;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", func_00241F78__FP12tHuffEncoderUii);
#ifdef SKIP_ASM
// 77.8%, see doc/problematic_functions.md
// Stores the code length (depth) of every leaf below node.
void func_00241F78(tHuffEncoder* enc, unsigned int node, int depth)
{
    for (;;) {
        if (node < 0x100) {
            enc->Len[node] = depth;
            return;
        }
        func_00241F78(enc, enc->Left[node], depth + 1);
        node = enc->Right[node];
        depth++;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", func_00241FF8);

INCLUDE_ASM("util/huffwrite", func_00242210__FP12tHuffEncoderUiUi);
#ifdef SKIP_ASM
// 89.4%, see doc/problematic_functions.md
// Cost in bits of coding n with the length classes up to k.
int func_00242210(tHuffEncoder* enc, unsigned int n, unsigned int k)
{
    int best;

    if (k != 0) {
        best = func_00242210(enc, n, k - 1);
        if (enc->Freq[enc->Table + k] != 0) {
            unsigned int count = n / k;
            int cost = func_00242210(enc, n - count * k, k - 1) + enc->Len[enc->Table + k] * count;
            if (cost < best) {
                best = cost;
            }
        }
    } else {
        best = 0;
        if (n != 0) {
            best = 20;
            if (n < 0xFC) {
                best = enc->ExtraBits[n] * 2 + 3 + enc->Len[enc->Table];
            }
        }
    }
    return best;
}
#endif

INCLUDE_ASM("util/huffwrite", func_00242320__FP12tHuffEncoderP11tHuffBufferUi);
#ifdef SKIP_ASM
// Writes a match length: a marker bit, the length class and the offset inside the class.
void func_00242320(tHuffEncoder* enc, tHuffBuffer* out, unsigned int length)
{
    unsigned int base;
    unsigned int extra;

    if (length < 0xFC) {
        extra = enc->ExtraBits[length];
        base = enc->Base[length];
    } else if (length < 0x1FC) {
        extra = 6;
        base = 0xFC;
    } else if (length < 0x3FC) {
        extra = 7;
        base = 0x1FC;
    } else if (length < 0x7FC) {
        extra = 8;
        base = 0x3FC;
    } else if (length < 0xFFC) {
        extra = 9;
        base = 0x7FC;
    } else if (length < 0x1FFC) {
        extra = 10;
        base = 0xFFC;
    } else if (length < 0x3FFC) {
        extra = 11;
        base = 0x1FFC;
    } else if (length < 0x7FFC) {
        extra = 12;
        base = 0x3FFC;
    } else if (length <= 0xFFFB) {
        extra = 13;
        base = 0x7FFC;
    } else if (length <= 0x1FFFB) {
        extra = 14;
        base = 0xFFFC;
    } else if (length <= 0x3FFFB) {
        extra = 15;
        base = 0x1FFFC;
    } else if (length <= 0x7FFFF) {
        extra = 16;
        base = 0x3FFFC;
    } else if (length <= 0xFFFFF) {
        extra = 17;
        base = 0x80000;
    } else {
        extra = 18;
        base = 0x100000;
    }
    func_00241E88(enc, out, 1, extra + 1);
    func_00241E88(enc, out, length - base, extra + 2);
}
#endif

INCLUDE_ASM("util/huffwrite", func_002424D0__FP12tHuffEncoderP11tHuffBufferUi);
#ifdef SKIP_ASM
void func_002424D0(tHuffEncoder* enc, tHuffBuffer* out, unsigned int value)
{
    func_00241E88(enc, out, enc->Code[enc->Table], enc->Len[enc->Table]);
    func_00242320(enc, out, 0);
    func_00241E88(enc, out, value, 9);
}
#endif

INCLUDE_ASM("util/huffwrite", func_00242548__FP12tHuffEncoderP11tHuffBufferUi);
#ifdef SKIP_ASM
void func_00242548(tHuffEncoder* enc, tHuffBuffer* out, unsigned int symbol)
{
    if (symbol == enc->Table) {
        func_002424D0(enc, out, symbol);
        return;
    }
    func_00241E88(enc, out, enc->Code[symbol], enc->Len[symbol]);
}
#endif

INCLUDE_ASM("util/huffwrite", func_00242578__FP12tHuffEncoder);
#ifdef SKIP_ASM
// 91.2%, see doc/problematic_functions.md
// Fills the length class tables: class i has ExtraBits[i] extra bits and starts at Base[i].
void func_00242578(tHuffEncoder* enc)
{
    unsigned int i = 0;
    for (; i < 4; i++) {
        enc->ExtraBits[i] = 0;
        enc->Base[i] = 0;
    }
    for (; i < 12; i++) {
        enc->ExtraBits[i] = 1;
        enc->Base[i] = 4;
    }
    for (; i < 28; i++) {
        enc->ExtraBits[i] = 2;
        enc->Base[i] = 12;
    }
    for (; i < 60; i++) {
        enc->ExtraBits[i] = 3;
        enc->Base[i] = 28;
    }
    for (; i < 124; i++) {
        enc->ExtraBits[i] = 4;
        enc->Base[i] = 60;
    }
    for (; i < 252; i++) {
        enc->ExtraBits[i] = 5;
        enc->Base[i] = 124;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", func_002426F8);

INCLUDE_ASM("util/huffwrite", func_00243368);

INCLUDE_ASM("util/huffwrite", func_002438C0);

INCLUDE_ASM("util/huffwrite", func_00243A60);
