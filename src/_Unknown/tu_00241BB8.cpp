#include "common.h"
#include "_Unknown/tu_00241BB8.h"
#include "sound/bxaudio.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "string.h"

// The Huffman encoder of EA's compression code that starts this unit (the "HUFF" header is built by the first
// function). Only the members the decompiled functions use are declared; the member names are descriptive.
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241BB8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241CF0__FPCUci);
#ifdef SKIP_ASM
// Reads an n-byte big-endian number.
unsigned int func_00241CF0(const unsigned char* p, int n)
{
    unsigned int value = 0;
    while (n--) {
        value = (value << 8) + *p++;
    }
    return value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241D28__FPCUc);
#ifdef SKIP_ASM
// Tests the two-byte signature: 0x30FB..0x35FB gives 100.
int func_00241D28(const unsigned char* p)
{
    int result = 0;
    if (func_00241CF0(p, 2) == 0x30FB || func_00241CF0(p, 2) == 0x31FB || func_00241CF0(p, 2) == 0x32FB
        || func_00241CF0(p, 2) == 0x33FB || func_00241CF0(p, 2) == 0x34FB || func_00241CF0(p, 2) == 0x35FB) {
        result = 100;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241DD8__FPCUc);
#ifdef SKIP_ASM
// Reads the size field of a packed header: three bytes after the flags, or after the extra size when bit 8 is set.
unsigned int func_00241DD8(const unsigned char* p)
{
    unsigned int size;
    if (func_00241CF0(p, 2) & 0x100) {
        size = func_00241CF0(p + 5, 3);
    } else {
        size = func_00241CF0(p + 2, 3);
    }
    return size;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241E28__FPCUciPUc);
#ifdef SKIP_ASM
int func_00241E28(const unsigned char* src, int unused, unsigned char* dst)
{
    return func_00240EF8(src, dst);
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241E48__FPCUcPUci);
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241E88__FP12tHuffEncoderP11tHuffBufferUiUi);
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241F78__FP12tHuffEncoderUii);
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00241FF8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00242210__FP12tHuffEncoderUiUi);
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00242320__FP12tHuffEncoderP11tHuffBufferUi);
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002424D0__FP12tHuffEncoderP11tHuffBufferUi);
#ifdef SKIP_ASM
void func_002424D0(tHuffEncoder* enc, tHuffBuffer* out, unsigned int value)
{
    func_00241E88(enc, out, enc->Code[enc->Table], enc->Len[enc->Table]);
    func_00242320(enc, out, 0);
    func_00241E88(enc, out, value, 9);
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00242548__FP12tHuffEncoderP11tHuffBufferUi);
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00242578__FP12tHuffEncoder);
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

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002426F8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00243368);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002438C0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00243A60);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00243B88);

INCLUDE_ASM("_Unknown/tu_00241BB8", __17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 93.2%, see doc/problematic_functions.md
cFlakeSpinnerLoad::cFlakeSpinnerLoad()
    : Picture0(0x10), Picture1(0x10), Unknown164(0), Unknown168(0), Unknown16C(0), Unknown170(0), Unknown174(0),
      Unknown160(1)
{
    Unknown90 = 0;
    Unknown04 = D_00337C58->Unknown728;
    Slot.Id = -1;
    Unknown8C = 1.0f;
    Slot.X = 365.0f / 512.0f;
    Slot.H = 419.0f / 512.0f;
    Slot.Y = 359.0f / 512.0f;
    Slot.W = 407.0f / 512.0f;
    Unknown88 = 0.0f;
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
cFlakeSpinnerLoad::~cFlakeSpinnerLoad()
{
    Picture0.func_0019C8D0();
    Picture1.func_0019C8D0();
    D_00337C58->Unknown724->func_001E10B0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot1__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::unknownSlot1()
{
    Unknown08 = func_002C5E20("data/textures/hud.ssh", 0);
    UnknownB4 = 0;
    D_00337C58->Unknown724->func_001E1088(0x10);
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot2__17cFlakeSpinnerLoad);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00244290__17cFlakeSpinnerLoadii);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00244290(int a, int b)
{
    Unknown0D4.func_0023BC28(D_003463D8, 0x10);
    Unknown170 = a;
    Unknown174 = b;
    if (b) {
        char* buffer = static_cast<char*>(REAL__MEM_alloc("LoadPicDataBuffer", 0x11800, 0));
        if (buffer) {
            libc__memset(buffer, 0xDEADC0ED, 0x11800);
        }
        Unknown16C = buffer;
        Unknown160 = 0;
    }
    Unknown164 = 0;
    Unknown168 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00244330__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 96.6%, see doc/problematic_functions.md
void cFlakeSpinnerLoad::func_00244330()
{
    if (Unknown164) {
        void* data = 0;
        func_002C6278(Unknown164);
        func_002C6160(Unknown164, &data, 0);
        REAL__MEM_free(data);
        Unknown160 = 1;
    }
    if (Unknown16C) {
        delete[] Unknown16C;
        Unknown16C = 0;
    }
    Unknown170 = 0;
    Unknown174 = 0;
    Unknown0D4.func_0023BCC0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00182060()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E1090();
    graphics->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    Unknown178.func_001F11C0(1, 1, 100, 2, 5000, 70000);
    Unknown178.func_001F11C0(2, 1, 250, 2, 5000, 70000);
    Unknown178.func_001F11C0(3, 1, 400, 2, 5000, 70000);
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot3__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 60%, see doc/problematic_functions.md
int cFlakeSpinnerLoad::unknownSlot3()
{
    Unknown90 = 1;
    return Unknown8C == 1.0f ? 1 : 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 66.7%, see doc/problematic_functions.md
void cFlakeSpinnerLoad::unknownSlot5()
{
    Unknown88 += 1.0f / 60.0f;
    if (Unknown90) {
        Unknown8C += 1.0f / 30.0f;
        if (Unknown8C > 1.0f) {
            Unknown8C = 1.0f;
        }
    } else {
        Unknown8C -= 1.0f / 60.0f;
        if (Unknown8C < 0.0f) {
            Unknown8C = 0.0f;
        }
    }
    Unknown178.func_001F12D0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00244540);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002447A8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002449F8);

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot6__17cFlakeSpinnerLoad);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00244EE8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00244FC8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00245598);

INCLUDE_ASM("_Unknown/tu_00241BB8", __10cFirstLoad);
#ifdef SKIP_ASM
cFirstLoad::cFirstLoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown40C = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_10cFirstLoad);
#ifdef SKIP_ASM
cFirstLoad::~cFirstLoad() {}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot9__10cFirstLoad);
#ifdef SKIP_ASM
void cFirstLoad::unknownSlot9()
{
    Unknown08 = func_002C5E20("data/textures/splash.ssh", 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot10__10cFirstLoad);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
int cFirstLoad::unknownSlot10()
{
    if (func_002C6108(Unknown08) == 1) {
        void* data;
        func_002C6160(Unknown08, &data, 0);
        Unknown40C = D_00337C58->Unknown724->AddTexture(reinterpret_cast<const SHAPE*>(func_002C266C(data, 0)), "spla", GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(data);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00245760);

void func_00245838()
{
}

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00245840);

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_12c1PTrackLoad);
#ifdef SKIP_ASM
c1PTrackLoad::~c1PTrackLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002459B0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00245A48);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00245B68);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00245CB8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00245EC0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00246700);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00246EE8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::func_00182060()
{
    D_00343050->func_00214910(1);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot3__12c1PTrackLoad);
#ifdef SKIP_ASM
int c1PTrackLoad::unknownSlot3()
{
    if (cFlakeSpinnerLoad::unknownSlot3()) {
        return 1;
    }
    func_00244330();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00246FE0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002473D8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00247A60);

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_12c2PTrackLoad);
#ifdef SKIP_ASM
c2PTrackLoad::~c2PTrackLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00247BD0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00247D58);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002485F8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::func_00182060()
{
    D_00343050->func_00214910(1);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot3__12c2PTrackLoad);
#ifdef SKIP_ASM
int c2PTrackLoad::unknownSlot3()
{
    if (cFlakeSpinnerLoad::unknownSlot3()) {
        return 1;
    }
    func_00244330();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00248B18);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00249250);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_002493E0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00249758);

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_9c1PFELoad);
#ifdef SKIP_ASM
c1PFELoad::~c1PFELoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00249900);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00249948);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024A188);

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024A988);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024AA70);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024B028);

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_9c2PFELoad);
#ifdef SKIP_ASM
c2PFELoad::~c2PFELoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024B198);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024B320);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot3__9c2PFELoad);
#ifdef SKIP_ASM
int c2PFELoad::unknownSlot3()
{
    if (cFlakeSpinnerLoad::unknownSlot3()) {
        return 1;
    }
    func_00244330();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024BBD0);

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024C2D0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024C428);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024C748);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024C878);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024C8E0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024C928);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024D1A0);

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024D3E8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024D4D0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024D7F8);

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_18cTrickTutorialLoad);
#ifdef SKIP_ASM
cTrickTutorialLoad::~cTrickTutorialLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024D968);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024D9B0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::func_00182060()
{
    D_00343050->func_00214910(1);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024E228);

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024E2C0);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024E3A8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024EA20);

INCLUDE_ASM("_Unknown/tu_00241BB8", _$_17cRiderRankingLoad);
#ifdef SKIP_ASM
cRiderRankingLoad::~cRiderRankingLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024EB90);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024ECA8);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_00182060__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024F520);

INCLUDE_ASM("_Unknown/tu_00241BB8", unknownSlot5__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 == 9) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024F918);

INCLUDE_ASM("_Unknown/tu_00241BB8", func_0024FA48);
