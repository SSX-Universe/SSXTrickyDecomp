#include "common.h"
#ifdef SKIP_ASM
#include "render/ps2graphicsman.h"
#endif
#include "render/dmautil.h"
#include "string.h"
#include "eeregs.h"
#include "render/gsregs.h"

// Entry points of VU1 programs.
extern char D_130[];
extern char D_1E0[];

INCLUDE_ASM("render/dmautil", sendGifDma__FPvii);
#ifdef SKIP_ASM
void sendGifDma(void* data, int qwc, int flags)
{
    unsigned int madr = reinterpret_cast<unsigned int>(data);
    if (flags & DMA_WAIT_IDLE) {
        while (*D2_CHCR & DMA_BUSY) {
        }
    }
    *GIF_MODE = 0;
    if (madr >= SCRATCHPAD) {
        *D2_MADR = SCRATCHPAD_DMA(madr);
    } else {
        *D2_MADR = madr;
    }
    *D2_QWC = qwc;
    *D2_CHCR = DMACHCR_START | DMACHCR_FROM_MEMORY;
    if (flags & DMA_WAIT_END) {
        while (*D2_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif0Dma__FUiii);
#ifdef SKIP_ASM
void sendVif0Dma(unsigned int madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D0_CHCR & DMA_BUSY) {
        }
    }
    if (madr >= SCRATCHPAD) {
        *D0_MADR = SCRATCHPAD_DMA(madr);
    } else {
        *D0_MADR = madr;
    }
    *D0_QWC = qwc;
    *D0_CHCR = DMACHCR_START;
    if (flags & DMA_WAIT_END) {
        while (*D0_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaSendVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
    if (madr >= SCRATCHPAD) {
        *D1_MADR = SCRATCHPAD_DMA(madr);
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = DMACHCR_START | DMACHCR_FROM_MEMORY;
    if (flags & DMA_WAIT_END) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaRecvVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
    if (madr >= SCRATCHPAD) {
        *D1_MADR = SCRATCHPAD_DMA(madr);
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = DMACHCR_START;
    if (flags & DMA_WAIT_END) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaToScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D9_CHCR & DMA_BUSY) {
        }
    }
    *D9_MADR = reinterpret_cast<unsigned int>(madr);
    *D9_SADR = reinterpret_cast<unsigned int>(sadr);
    *D9_QWC = qwc;
    *D9_CHCR = DMACHCR_START;
    if (flags & DMA_WAIT_END) {
        while (*D9_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaFromScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D8_CHCR & DMA_BUSY) {
        }
    }
    *D8_MADR = reinterpret_cast<unsigned int>(madr);
    *D8_SADR = reinterpret_cast<unsigned int>(sadr);
    *D8_QWC = qwc;
    *D8_CHCR = DMACHCR_START;
    if (flags & DMA_WAIT_END) {
        while (*D8_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif1Chain__FPvi);
#ifdef SKIP_ASM
void sendVif1Chain(void* data, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
    if (reinterpret_cast<unsigned int>(data) >= SCRATCHPAD) {
        *D1_TADR = SCRATCHPAD_DMA(reinterpret_cast<unsigned int>(data));
    } else {
        *D1_TADR = reinterpret_cast<unsigned int>(data);
    }
    *D1_QWC = 0;
    if (flags & DMA_SEND_TAGS) {
        *D1_CHCR = DMACHCR_START | DMACHCR_CHAIN | DMACHCR_SEND_TAGS | DMACHCR_FROM_MEMORY;
    } else {
        *D1_CHCR = DMACHCR_START | DMACHCR_CHAIN | DMACHCR_FROM_MEMORY;
    }
    if (flags & DMA_WAIT_END) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendGifChain__FPvi);
#ifdef SKIP_ASM
void sendGifChain(void* data, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D2_CHCR & DMA_BUSY) {
        }
    }
    *GIF_MODE = 0;
    if (reinterpret_cast<unsigned int>(data) >= SCRATCHPAD) {
        *D2_TADR = SCRATCHPAD_DMA(reinterpret_cast<unsigned int>(data));
    } else {
        *D2_TADR = reinterpret_cast<unsigned int>(data);
    }
    if (flags & DMA_SEND_TAGS) {
        *D2_CHCR = DMACHCR_START | DMACHCR_CHAIN | DMACHCR_SEND_TAGS;
    } else {
        *D2_CHCR = DMACHCR_START | DMACHCR_CHAIN;
    }
    if (flags & DMA_WAIT_END) {
        while (*D2_CHCR & DMA_BUSY) {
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
// tag's data. The other tags don't advance, so a chain with one never ends.
unsigned long* RebaseChainRefs(unsigned long* chain)
{
    unsigned long* tagPtr = chain;
    int done = 0;
    unsigned long tag;

    do {
        tag = *tagPtr;
        int id = static_cast<int>(tag >> 28) & 7;
        int addr = static_cast<long>(tag) >> 32;
        int qwc = static_cast<int>(tag) & 0xFFFF;

        switch (id) {
        case DMA_ID_REFE:
        case DMA_ID_NEXT:
        case DMA_ID_REFS:
        case DMA_ID_CALL:
        case DMA_ID_END:
            break;
        case DMA_ID_CNT:
            tagPtr += 2;
            tagPtr += qwc * 2;
            break;
        case DMA_ID_REF:
            *tagPtr = DMA_TAG(*tagPtr & 0xFFFFFFFF, reinterpret_cast<char*>(chain) + addr);
            tagPtr += 2;
            break;
        case DMA_ID_RET:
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
// Descriptive name: puts a quadword that starts a VU1 microprogram in the place of the tag at src.
#define ADD_PROGRAM_CALL(dst, src, count, program) \
    { \
        *reinterpret_cast<unsigned long*>(dst) = 0; \
        dst += 8; \
        count++; \
        src += 16; \
        *reinterpret_cast<unsigned long*>(dst) = VIF_CODES(0, VIF_MSCAL(program)); \
        dst += 8; \
    }

// Flattens a DMA chain in place into one block: copies the cnt payloads after the first
// quadword, turns the ref tags that point at addrA or addrB into calls of the two VU1 microprograms and the one at
// addrC into a fixed quadword, copies the ret tag and its data last and writes the quadword count into the first tag.
// Other tag ids do not advance the walk (such a chain never ends).
void FlattenChain(int chain, int firstProgramRef, int secondProgramRef, int uvOffsetRef)
{
    char* buf = reinterpret_cast<char*>(chain);
    unsigned int firstProgram = reinterpret_cast<unsigned int>(D_130) >> 3;
    unsigned int secondProgram = reinterpret_cast<unsigned int>(D_1E0) >> 3;
    char* dst = buf + 16;
    char* src = buf;
    int count = 0;
    int done = 0;
    unsigned long tag;

    while (done == 0) {
        tag = *reinterpret_cast<unsigned long*>(src);
        int id = static_cast<int>(tag >> 28) & 7;
        int addr = static_cast<long>(tag) >> 32;
        int qwc = static_cast<int>(tag) & 0xFFFF;

        switch (id) {
        case DMA_ID_REFE:
        case DMA_ID_NEXT:
        case DMA_ID_REFS:
        case DMA_ID_CALL:
        case DMA_ID_END:
            break;
        case DMA_ID_CNT: {
            int size = qwc * 16;
            src += 16;
            MEM_copy(dst, src, size);
            src += size;
            dst += size;
            count += qwc;
            break;
        }
        case DMA_ID_REF:
            if (addr == firstProgramRef) {
                ADD_PROGRAM_CALL(dst, src, count, firstProgram);
            } else if (addr == secondProgramRef) {
                ADD_PROGRAM_CALL(dst, src, count, secondProgram);
            } else if (addr == uvOffsetRef) {
                *reinterpret_cast<unsigned long*>(dst) = VIF_CODES(VIF_STMOD(1), VIF_STROW);
                count++;
                src += 16;
                dst += 8;
                *reinterpret_cast<unsigned long*>(dst) = 0;
                dst += 8;
            }
            break;
        case DMA_ID_RET:
            MEM_copy(dst, src, (qwc + 1) * 16);
            src += 16;
            dst += 16;
            src += qwc * 16;
            dst += qwc * 16;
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
// Rewrites a DMA chain in place as cnt blocks: copies the cnt payloads, turns the ref
// tags that point at addrA or addrB into calls of the two VU1 microprograms, and closes the block at the ref to addrC
// (rebased onto the buffer) to open a new one; at the ret tag it closes the open block and copies the tag with its data.
void PackChainCntBlocks(int chain, int firstProgramRef, int secondProgramRef, int uvOffsetRef)
{
    char* buf = reinterpret_cast<char*>(chain);
    unsigned int firstProgram = reinterpret_cast<unsigned int>(D_130) >> 3;
    unsigned int secondProgram = reinterpret_cast<unsigned int>(D_1E0) >> 3;
    char* src = buf;
    char* dst = buf;
    int count = 0;
    // Opens the first block: its header, then the payload, as the ref to addrC does below for the next one.
    unsigned long* hdr = reinterpret_cast<unsigned long*>(dst);
    dst += 16;
    int done = 0;
    unsigned long tag;

    while (done == 0) {
        tag = *reinterpret_cast<unsigned long*>(src);
        int id = static_cast<int>(tag >> 28) & 7;
        int addr = static_cast<long>(tag) >> 32;
        int qwc = static_cast<int>(tag) & 0xFFFF;

        switch (id) {
        case DMA_ID_REFE:
        case DMA_ID_NEXT:
        case DMA_ID_REFS:
        case DMA_ID_CALL:
        case DMA_ID_END:
            break;
        case DMA_ID_CNT: {
            int size = qwc * 16;
            MEM_copy(dst, src + 16, size);
            src += 16;
            src += size;
            dst += size;
            count += qwc;
            break;
        }
        case DMA_ID_REF:
            if (addr == firstProgramRef) {
                ADD_PROGRAM_CALL(dst, src, count, firstProgram);
            } else if (addr == secondProgramRef) {
                ADD_PROGRAM_CALL(dst, src, count, secondProgram);
            } else if (addr == uvOffsetRef) {
                hdr[0] = DMA_CNT(count);
                hdr[1] = 0;
                count = 0;
                *reinterpret_cast<unsigned long*>(dst) = (static_cast<unsigned long>(reinterpret_cast<int>(buf + addr)) << 32) |
                    *reinterpret_cast<unsigned int*>(src);
                src += 16;
                dst += 8;
                *reinterpret_cast<unsigned long*>(dst) = 0;
                dst += 8;
                hdr = reinterpret_cast<unsigned long*>(dst);
                dst += 16;
            }
            break;
        case DMA_ID_RET:
            if (count > 0) {
                hdr[0] = DMA_CNT(count);
                hdr[1] = 0;
                count = 0;
            }
            MEM_copy(dst, src, (qwc + 1) * 16);
            src += 16;
            dst += 16;
            src += qwc * 16;
            dst += qwc * 16;
            done = 1;
            break;
        }
    }
}
#endif

INCLUDE_RODATA("render/dmautil", D_003A4A90);

