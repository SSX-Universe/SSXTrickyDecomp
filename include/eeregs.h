#ifndef EEREGS_H
#define EEREGS_H

// EE and GS hardware registers (names from Sony's eeregs.h). Only what decompiled code uses is here.
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define GS_REG(addr) reinterpret_cast<volatile unsigned long*>(addr)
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
#define D9_TADR EE_REG(0x1000D430)
#define D9_SADR EE_REG(0x1000D480)
#define GIF_MODE EE_REG(0x10003010)
#define VIF1_STAT EE_REG(0x10003C00)
#define D_CTRL EE_REG(0x1000E000)
#define D_PCR EE_REG(0x1000E020)
#define GS_CSR GS_REG(0x12001000)
#define GS_BUSDIR GS_REG(0x12001040)

#endif /* EEREGS_H */
