#include "common.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "main/memcard.h"
#include "render/dmautil.h"
#include "string.h"

// EE hardware registers (names from Sony's eeregs.h).
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define D0_CHCR EE_REG(0x10008000)
#define D0_MADR EE_REG(0x10008010)
#define D0_QWC EE_REG(0x10008020)
#define D1_CHCR EE_REG(0x10009000)
#define D1_MADR EE_REG(0x10009010)
#define D1_QWC EE_REG(0x10009020)
#define D1_TADR EE_REG(0x10009030)
#define D2_CHCR EE_REG(0x1000A000)
#define D2_MADR EE_REG(0x1000A010)
#define D2_QWC EE_REG(0x1000A020)
#define D2_TADR EE_REG(0x1000A030)
#define D8_CHCR EE_REG(0x1000D000)
#define D8_MADR EE_REG(0x1000D010)
#define D8_QWC EE_REG(0x1000D020)
#define D8_SADR EE_REG(0x1000D080)
#define D9_CHCR EE_REG(0x1000D400)
#define D9_MADR EE_REG(0x1000D410)
#define D9_QWC EE_REG(0x1000D420)
#define D9_SADR EE_REG(0x1000D480)
#define GIF_MODE EE_REG(0x10003010)
#define D_CTRL EE_REG(0x1000E000)
#define D_PCR EE_REG(0x1000E020)

extern const unsigned int D_003A4A00[6]; // SSX 3's InitSeed

// VU1 microprogram entry points.
extern char D_130[];
extern char D_1E0[];

INCLUDE_ASM("_Unknown/tu_002400F8", _$_8cMemCard);
#ifdef SKIP_ASM
cMemCard::~cMemCard()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", __tf8cMemCard);

INCLUDE_ASM("_Unknown/tu_002400F8", func_00240160);

INCLUDE_ASM("_Unknown/tu_002400F8", init__7cRandom);
#ifdef SKIP_ASM
void cRandom::init()
{
    MEM_copy(Seed, D_003A4A00, sizeof(Seed));
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", func_002401B0__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::func_002401B0(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", func_002401C8__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::func_002401C8(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", random__7cRandom);
#ifdef SKIP_ASM
// Adds the state to itself shifted by one word (carrying from word to word), then increments the
// state as a 192-bit counter.
unsigned int cRandom::random()
{
    unsigned int ax;
    unsigned int c = 0;

    ax = Seed[5] + Seed[4] + c;
    c = (ax < Seed[5] || ax < Seed[4]) ? 1 : 0;
    Seed[4] = ax;
    ax = ax + Seed[3] + c;
    c = ax < Seed[3];
    Seed[3] = ax;
    ax = ax + Seed[2] + c;
    c = ax < Seed[2];
    Seed[2] = ax;
    ax = ax + Seed[1] + c;
    c = ax < Seed[1];
    Seed[1] = ax;
    ax = ax + Seed[0] + c;
    c = ax < Seed[0];
    Seed[0] = ax;

    if (++Seed[5] == 0 && ++Seed[4] == 0 && ++Seed[3] == 0 && ++Seed[2] == 0 && ++Seed[1] == 0) {
        ++Seed[0];
        ++ax;
    }
    return ax;
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", seed__7cRandomUi);
#ifdef SKIP_ASM
void cRandom::seed(unsigned int seed)
{
    unsigned long ax = seed;

    ax += 0xF22D0E56;
    Seed[0] = ax;
    ax += 0x96041893;
    Seed[1] = ax;
    ax += 0x3DF3B646;
    Seed[2] = ax;
    ax += 0x40DDE76D;
    Seed[3] = ax;
    ax += 0x97327AE1;
    Seed[4] = ax;
    ax += 0xD1A9FBE7;
    Seed[5] = ax;
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", func_00240370__Fv);
#ifdef SKIP_ASM
void func_00240370()
{
    while (*D2_CHCR & 0x100) {
    }
    *GIF_MODE = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", sendGifDma__FPvii);
#ifdef SKIP_ASM
void sendGifDma(void* data, int qwc, int flags)
{
    unsigned int madr = reinterpret_cast<unsigned int>(data);
    if (flags & 4) {
        while (*D2_CHCR & 0x100) {
        }
    }
    *GIF_MODE = 0;
    if (madr > 0x6FFFFFFF) {
        *D2_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D2_MADR = madr;
    }
    *D2_QWC = qwc;
    *D2_CHCR = 0x101;
    if (flags & 2) {
        while (*D2_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", sendVif0Dma__FUiii);
#ifdef SKIP_ASM
void sendVif0Dma(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D0_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D0_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D0_MADR = madr;
    }
    *D0_QWC = qwc;
    *D0_CHCR = 0x100;
    if (flags & 2) {
        while (*D0_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", dmaSendVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = 0x101;
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", dmaRecvVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = 0x100;
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", dmaToScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D9_CHCR & 0x100) {
        }
    }
    *D9_MADR = reinterpret_cast<unsigned int>(madr);
    *D9_SADR = reinterpret_cast<unsigned int>(sadr);
    *D9_QWC = qwc;
    *D9_CHCR = 0x100;
    if (flags & 2) {
        while (*D9_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", dmaFromScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D8_CHCR & 0x100) {
        }
    }
    *D8_MADR = reinterpret_cast<unsigned int>(madr);
    *D8_SADR = reinterpret_cast<unsigned int>(sadr);
    *D8_QWC = qwc;
    *D8_CHCR = 0x100;
    if (flags & 2) {
        while (*D8_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", sendVif1Chain__FPvi);
#ifdef SKIP_ASM
void sendVif1Chain(void* data, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D1_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D1_TADR = reinterpret_cast<unsigned int>(data);
    }
    *D1_QWC = 0;
    if (flags & 1) {
        *D1_CHCR = 0x145;
    } else {
        *D1_CHCR = 0x105;
    }
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", func_002408C8__FPvi);
#ifdef SKIP_ASM
void func_002408C8(void* data, int flags)
{
    if (flags & 4) {
        while (*D2_CHCR & 0x100) {
        }
    }
    *GIF_MODE = 0;
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D2_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D2_TADR = reinterpret_cast<unsigned int>(data);
    }
    if (flags & 1) {
        *D2_CHCR = 0x144;
    } else {
        *D2_CHCR = 0x104;
    }
    if (flags & 2) {
        while (*D2_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", setDmaEnable__Fi);
#ifdef SKIP_ASM
void setDmaEnable(int enable)
{
    if (enable) {
        *D_CTRL |= 1;
        *D_PCR;
        *D_PCR = 1;
    } else {
        *D_CTRL &= ~1u;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", RebaseChainRefs__FPUl);
#ifdef SKIP_ASM
// Walks a DMA chain and rebases every REF tag's address onto the chain start, returning the address after the RET
// tag's data . Tag ids 0, 2, 4, 5 and 7 don't advance, so a chain with one never ends.
unsigned long* RebaseChainRefs(unsigned long* chain)
{
    unsigned long* tagPtr = chain;
    int done = 0;
    unsigned long tag;

    do {
        tag = *tagPtr;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: // CNT
            tagPtr += 2;
            tagPtr += qwc * 2;
            break;
        case 3: // REF
            *tagPtr = ((unsigned long)(unsigned int)((char*)chain + addr) << 32) | (*tagPtr & 0xFFFFFFFF);
            tagPtr += 2;
            break;
        case 6: // RET
            tagPtr += 2;
            tagPtr += qwc * 2;
            done = 1;
            break;
        }
    } while (done == 0);
    return tagPtr;
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", func_00240A98__Fiiii);
#ifdef SKIP_ASM
// Flattens a DMA chain in place into one block (SSX 3's FlattenChain): copies the cnt payloads after the first
// quadword, turns the ref tags that point at addrA or addrB into calls of the two VU1 microprograms and the one at
// addrC into a fixed quadword, copies the ret tag and its data last and writes the quadword count into the first tag.
// Other tag ids do not advance the walk (such a chain never ends).
void func_00240A98(int data, int addrA, int addrB, int addrC)
{
    char* buf = reinterpret_cast<char*>(data);
    unsigned int programA = reinterpret_cast<unsigned int>(D_130) >> 3;
    unsigned int programB = reinterpret_cast<unsigned int>(D_1E0) >> 3;
    char* dst = buf + 0x10;
    char* src = buf;
    int count = 0;
    int done = 0;
    unsigned long tag;

    while (done == 0) {
        tag = *(unsigned long*)src;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: {
            int size = qwc << 4;
            src += 0x10;
            MEM_copy(dst, src, size);
            src += size;
            dst += size;
            count += qwc;
            break;
        }
        case 3:
            if (addr == addrA) {
                *(unsigned long*)dst = 0;
                dst += 8;
                count++;
                src += 0x10;
                *(unsigned long*)dst = (unsigned long)(programA | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrB) {
                *(unsigned long*)dst = 0;
                dst += 8;
                count++;
                src += 0x10;
                *(unsigned long*)dst = (unsigned long)(programB | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrC) {
                *(unsigned long*)dst = 0x3000000005000001;
                count++;
                src += 0x10;
                dst += 8;
                *(unsigned long*)dst = 0;
                dst += 8;
            }
            break;
        case 6:
            MEM_copy(dst, src, (qwc + 1) * 0x10);
            src += 0x10;
            dst += 0x10;
            src += qwc * 0x10;
            dst += qwc * 0x10;
            done = 1;
            break;
        }
    }

    tag = *(unsigned long*)buf;
    *(unsigned long*)buf = (tag & 0xFFFF0000) | (count & 0xFFFF);
}
#endif

INCLUDE_ASM("_Unknown/tu_002400F8", func_00240C78__Fiiii);
#ifdef SKIP_ASM
// Rewrites a DMA chain in place as cnt blocks (SSX 3's PackChainCntBlocks): copies the cnt payloads, turns the ref
// tags that point at addrA or addrB into calls of the two VU1 microprograms, and closes the block at the ref to addrC
// (rebased onto the buffer) to open a new one; at the ret tag it closes the open block and copies the tag with its data.
// 99.1%, see doc/problematic_functions.md
void func_00240C78(int chain, int addrA, int addrB, int addrC)
{
    char* buf = reinterpret_cast<char*>(chain);
    unsigned int programA = reinterpret_cast<unsigned int>(D_130) >> 3;
    unsigned int programB = reinterpret_cast<unsigned int>(D_1E0) >> 3;
    char* dst = buf + 0x10;
    char* src = buf;
    int count = 0;
    unsigned long* hdr = (unsigned long*)buf;
    int done = 0;
    unsigned long tag;

    while (done == 0) {
        tag = *(unsigned long*)src;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: {
            int size = qwc << 4;
            MEM_copy(dst, src + 0x10, size);
            src += 0x10;
            src += size;
            dst += size;
            count += qwc;
            break;
        }
        case 3:
            if (addr == addrA) {
                *(unsigned long*)dst = 0;
                dst += 8;
                count++;
                src += 0x10;
                *(unsigned long*)dst = (unsigned long)(programA | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrB) {
                *(unsigned long*)dst = 0;
                dst += 8;
                count++;
                src += 0x10;
                *(unsigned long*)dst = (unsigned long)(programB | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrC) {
                hdr[0] = count | 0x10000000;
                hdr[1] = 0;
                count = 0;
                *(unsigned long*)dst = ((unsigned long)(int)(buf + addr) << 32) | *(unsigned int*)src;
                src += 0x10;
                dst += 8;
                *(unsigned long*)dst = 0;
                dst += 8;
                hdr = (unsigned long*)dst;
                dst += 0x10;
            }
            break;
        case 6:
            if (count > 0) {
                hdr[0] = count | 0x10000000;
                hdr[1] = 0;
                count = 0;
            }
            MEM_copy(dst, src, (qwc + 1) * 0x10);
            src += 0x10;
            dst += 0x10;
            src += qwc * 0x10;
            dst += qwc * 0x10;
            done = 1;
            break;
        }
    }
}
#endif

