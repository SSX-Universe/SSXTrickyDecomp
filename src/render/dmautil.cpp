#include "common.h"
#ifdef SKIP_ASM
#include "render/ps2graphicsman.h"
#endif
#include "render/dmautil.h"
#include "string.h"
#include "eeregs.h"

// VU1 microprogram entry points.
extern char D_130[];
extern char D_1E0[];

INCLUDE_ASM("render/dmautil", sendGifDma__FPvii);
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

INCLUDE_ASM("render/dmautil", sendVif0Dma__FUiii);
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

INCLUDE_ASM("render/dmautil", dmaSendVif1Normal__FUiii);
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

INCLUDE_ASM("render/dmautil", dmaRecvVif1Normal__FUiii);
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

INCLUDE_ASM("render/dmautil", dmaToScratchpad__FPvT0ii);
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

INCLUDE_ASM("render/dmautil", dmaFromScratchpad__FPvT0ii);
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

INCLUDE_ASM("render/dmautil", sendVif1Chain__FPvi);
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

INCLUDE_ASM("render/dmautil", sendGifChain__FPvi);
#ifdef SKIP_ASM
void sendGifChain(void* data, int flags)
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

INCLUDE_ASM("render/dmautil", setDmaEnable__Fi);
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

INCLUDE_ASM("render/dmautil", RebaseChainRefs__FPUl);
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
            *tagPtr = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(reinterpret_cast<char*>(chain) + addr)) << 32) |
                      (*tagPtr & 0xFFFFFFFF);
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

INCLUDE_ASM("render/dmautil", FlattenChain__Fiiii);
#ifdef SKIP_ASM
// Flattens a DMA chain in place into one block (SSX 3's FlattenChain): copies the cnt payloads after the first
// quadword, turns the ref tags that point at addrA or addrB into calls of the two VU1 microprograms and the one at
// addrC into a fixed quadword, copies the ret tag and its data last and writes the quadword count into the first tag.
// Other tag ids do not advance the walk (such a chain never ends).
void FlattenChain(int data, int addrA, int addrB, int addrC)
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
        tag = *reinterpret_cast<unsigned long*>(src);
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
                *reinterpret_cast<unsigned long*>(dst) = 0;
                dst += 8;
                count++;
                src += 0x10;
                *reinterpret_cast<unsigned long*>(dst) = (unsigned long)(programA | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrB) {
                *reinterpret_cast<unsigned long*>(dst) = 0;
                dst += 8;
                count++;
                src += 0x10;
                *reinterpret_cast<unsigned long*>(dst) = (unsigned long)(programB | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrC) {
                *reinterpret_cast<unsigned long*>(dst) = 0x3000000005000001;
                count++;
                src += 0x10;
                dst += 8;
                *reinterpret_cast<unsigned long*>(dst) = 0;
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

    tag = *reinterpret_cast<unsigned long*>(buf);
    *reinterpret_cast<unsigned long*>(buf) = (tag & 0xFFFF0000) | (count & 0xFFFF);
}
#endif

INCLUDE_ASM("render/dmautil", PackChainCntBlocks__Fiiii);
#ifdef SKIP_ASM
// Rewrites a DMA chain in place as cnt blocks (SSX 3's PackChainCntBlocks): copies the cnt payloads, turns the ref
// tags that point at addrA or addrB into calls of the two VU1 microprograms, and closes the block at the ref to addrC
// (rebased onto the buffer) to open a new one; at the ret tag it closes the open block and copies the tag with its data.
void PackChainCntBlocks(int chain, int addrA, int addrB, int addrC)
{
    char* buf = reinterpret_cast<char*>(chain);
    unsigned int programA = reinterpret_cast<unsigned int>(D_130) >> 3;
    unsigned int programB = reinterpret_cast<unsigned int>(D_1E0) >> 3;
    char* src = buf;
    char* dst = buf;
    int count = 0;
    // Opens the first block: its header, then the payload, as the ref to addrC does below for the next one.
    unsigned long* hdr = reinterpret_cast<unsigned long*>(dst);
    dst += 0x10;
    int done = 0;
    unsigned long tag;

    while (done == 0) {
        tag = *reinterpret_cast<unsigned long*>(src);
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
                *reinterpret_cast<unsigned long*>(dst) = 0;
                dst += 8;
                count++;
                src += 0x10;
                *reinterpret_cast<unsigned long*>(dst) = (unsigned long)(programA | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrB) {
                *reinterpret_cast<unsigned long*>(dst) = 0;
                dst += 8;
                count++;
                src += 0x10;
                *reinterpret_cast<unsigned long*>(dst) = (unsigned long)(programB | 0x14000000) << 32;
                dst += 8;
            } else if (addr == addrC) {
                hdr[0] = count | 0x10000000;
                hdr[1] = 0;
                count = 0;
                *reinterpret_cast<unsigned long*>(dst) = (static_cast<unsigned long>(reinterpret_cast<int>(buf + addr)) << 32) |
                                        *reinterpret_cast<unsigned int*>(src);
                src += 0x10;
                dst += 8;
                *reinterpret_cast<unsigned long*>(dst) = 0;
                dst += 8;
                hdr = reinterpret_cast<unsigned long*>(dst);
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

INCLUDE_RODATA("render/dmautil", D_003A4A90);

