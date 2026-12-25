#ifndef EEREGS_H
#define EEREGS_H

// EE and GS hardware registers (names from Sony's eeregs.h). Only what decompiled code uses is here.
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define GS_REG(addr) reinterpret_cast<volatile unsigned long*>(addr)
#define D0_CHCR EE_REG(0x10008000)
#define D0_MADR EE_REG(0x10008010)
#define D0_QWC EE_REG(0x10008020)
#define D0_TADR EE_REG(0x10008030)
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
#define D9_TADR EE_REG(0x1000D430)
#define D9_SADR EE_REG(0x1000D480)
#define GIF_CTRL EE_REG(0x10003000)
#define GIF_MODE EE_REG(0x10003010)
#define VIF1_STAT EE_REG(0x10003C00)
#define VIF1_FBRST EE_REG(0x10003C10)
#define VIF1_ERR EE_REG(0x10003C20)
#define D_CTRL EE_REG(0x1000E000)
#define D_STAT EE_REG(0x1000E010)
#define D_PCR EE_REG(0x1000E020)
#define GS_PMODE GS_REG(0x12000000)
#define GS_SMODE2 GS_REG(0x12000020)
#define GS_DISPFB1 GS_REG(0x12000070)
#define GS_DISPLAY1 GS_REG(0x12000080)
#define GS_BGCOLOR GS_REG(0x120000E0)
#define GS_CSR GS_REG(0x12001000)
#define GS_BUSDIR GS_REG(0x12001040)

// Bits of them: a DMA channel is running, VIF1 has something left to do, the GS has nothing left to read, and the vertical
// blank has started (written to clear it).
#define DMA_BUSY 0x100
// What a channel is set to with its CHCR (our names).
#define DMACHCR_FROM_MEMORY 0x1 // not for the channels that only go one way
#define DMACHCR_CHAIN 0x4 // goes from tag to tag; without it one block is sent
#define DMACHCR_SEND_TAGS 0x40 // the second half of each tag, too
#define DMACHCR_TAG_INTERRUPT 0x80 // stops with an interrupt at the tags that ask for one
#define DMACHCR_START 0x100
#define VIF1_BUSY 0x1F000003
#define VIF1_FROM_GS 0x800000 // the FIFO brings data back from the GS
#define VIF1_STALLED 0x400 // by an interrupt bit in a VIF code
#define GS_CSR_FIFO 0xC000
#define GS_CSR_FIFO_EMPTY 0x4000
#define GS_CSR_FINISH 0x2 // it has drawn everything up to the FINISH register
#define GS_CSR_FIELD 0x2000 // the odd field is being shown
#define GS_CSR_VSINT 8

// An interrupt cause and a DMA channel, for their handlers.
#define INTC_VBLANK_START 2
#define INTC_VBLANK_END 3
#define INTC_VIF1 5
#define DMAC_VIF1 1

// The scratchpad, 16 KB of fast memory. The DMA controller takes its addresses in another form.
#define SCRATCHPAD 0x70000000
#define SCRATCHPAD_DMA(address) (((address) & 0x3FF0) | 0x80000000)

#endif /* EEREGS_H */
