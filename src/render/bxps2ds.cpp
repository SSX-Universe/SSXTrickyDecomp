#include "common.h"
#ifdef SKIP_ASM
// Retail's type names at the end of .rodata (0x390890) show these headers, in this order.
#include "bx/appman.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"
#include "util/menu.h"
#endif
#include "render/bxps2tex.h"
#ifdef SKIP_ASM

// Descriptive name: SSX 3 (descriptive): where cGSPacket::closeList builds the tags of a list sent as a DMA subroutine.
extern unsigned long gGSPacketCall[]; // where closeList builds the tags of a list sent as a DMA subroutine

// The values of two GS registers, as the Sony SDK's libgraph macros of these names build them.
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv)                                                            \
    ((unsigned long)(wms) | ((unsigned long)(wmt) << 2) | ((unsigned long)(minu) << 4) |                              \
     ((unsigned long)(maxu) << 14) | ((unsigned long)(minv) << 24) | ((unsigned long)(maxv) << 34))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1)                                                                \
    ((unsigned long)(scax0) | ((unsigned long)(scax1) << 16) | ((unsigned long)(scay0) << 32) |                       \
     ((unsigned long)(scay1) << 48))
#endif

INCLUDE_ASM("render/bxps2ds", setScissor__9cGSPacketiiii);
#ifdef SKIP_ASM
// Limits both contexts' drawing to the w by h rectangle at (x, y).
void cGSPacket::setScissor(int x, int w, int y, int h)
{
    unsigned long scissor = SCE_GS_SET_SCISSOR(x, x + (w - 1), y, y + (h - 1));
    *Next++ = scissor;
    *Next++ = 0x40; // SCISSOR_1
    *Next++ = scissor;
    *Next++ = 0x41; // SCISSOR_2
    NumEntries += 2;
}
#endif

INCLUDE_ASM("render/bxps2ds", texFlush__9cGSPacket);
#ifdef SKIP_ASM
void cGSPacket::texFlush()
{
    *Next++ = 0;
    *Next++ = 0x3F; // TEXFLUSH
    NumEntries++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setAlpha__9cGSPacketiUci);
#ifdef SKIP_ASM
void cGSPacket::setAlpha(int mode, unsigned char fix, int context)
{
    int reg;
    switch (context) {
    case 1:
        reg = 0x42;
        break;
    case 2:
        reg = 0x43;
        break;
    default:
        reg = 0x42;
        break;
    }
    switch (mode) {
    case 0:
        *Next++ = 0x2A;
        *Next++ = reg;
        break;
    case 3:
        *Next++ = 0x44;
        *Next++ = reg;
        break;
    case 4:
        *Next++ = 0x46;
        *Next++ = reg;
        break;
    case 8:
        *Next++ = 0x49;
        *Next++ = reg;
        break;
    case 5:
        *Next++ = 0x48;
        *Next++ = reg;
        break;
    case 6:
        *Next++ = 0x81;
        *Next++ = reg;
        break;
    case 7:
        *Next++ = 0x42;
        *Next++ = reg;
        break;
    case 2:
        *Next++ = 0x89;
        *Next++ = reg;
        break;
    case 1:
        *Next++ = 0x6A;
        *Next++ = reg;
        break;
    case 9:
        *Next++ = static_cast<unsigned long>(fix) << 32 | 0x64;
        *Next++ = reg;
        break;
    case 10:
        *Next++ = static_cast<unsigned long>(fix) << 32 | 0x68;
        *Next++ = reg;
        break;
    }
    NumEntries++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setClamp__9cGSPacketii);
#ifdef SKIP_ASM
void cGSPacket::setClamp(int mode, int context)
{
    int reg;
    switch (context) {
    case 1:
    default:
        reg = 0x08; // CLAMP_1
        break;
    case 2:
        reg = 0x09; // CLAMP_2
        break;
    }
    *Next++ = SCE_GS_SET_CLAMP(mode == 1, mode == 1, 0, 0, 0, 0); // the same in both directions
    *Next++ = reg;
    NumEntries++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setZBuffer__9cGSPacketUiUiii);
#ifdef SKIP_ASM
void cGSPacket::setZBuffer(unsigned int page, unsigned int format, int mask, int context)
{
    int reg;
    switch (context) {
    case 1:
    default:
        reg = 0x4E; // ZBUF_1
        break;
    case 2:
        reg = 0x4F; // ZBUF_2
        break;
    }
    unsigned long zbuf = (unsigned long)page | ((unsigned long)(format - 0x30) << 24);
    *Next++ = mask == 1 ? zbuf | (1UL << 32) : zbuf;
    *Next++ = reg;
    NumEntries++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setTest__9cGSPacketiiii);
#ifdef SKIP_ASM
void cGSPacket::setTest(int depthTest, int alphaTest, int reference, int context)
{
    int reg;
    switch (context) {
    case 1:
    default:
        reg = 0x47; // TEST_1
        break;
    case 2:
        reg = 0x48; // TEST_2
        break;
    }
    int alphaMethod;
    switch (alphaTest) {
    case 0:
    default:
        alphaMethod = 1; // always
        break;
    case 1:
        alphaMethod = 2; // less
        break;
    case 2:
        alphaMethod = 6; // greater
        break;
    }
    int depthMethod = 1; // always
    switch (depthTest) {
    case 0:
        depthMethod = 3; // greater
        break;
    case 1:
        depthMethod = 2; // greater or equal
        break;
    case 2:
        break;
    }
    *Next++ = 1 | ((unsigned long)alphaMethod << 1) | ((unsigned long)reference << 4) | (1 << 16) |
              ((unsigned long)depthMethod << 17);
    *Next++ = reg;
    NumEntries++;
}
#endif

INCLUDE_ASM("render/bxps2ds", closeList__9cGSPacketRPUli);
#ifdef SKIP_ASM
void cGSPacket::closeList(unsigned long*& chain, int type)
{
    if (NumEntries == 0) {
        return;
    }
    switch (type) {
    case 0:
        Next = gGSPacketCall;
        *Next++ = (NumEntries + 2) | 0x60000000; // DMA ret
        *Next++ = 0;
        *Next++ = 0;
        *Next++ = (unsigned long)(unsigned int)((NumEntries + 1) | 0x50000000) << 32; // VIF DIRECT
        *Next++ = (unsigned long)NumEntries | (1UL << 15) | (1UL << 60); // GIF tag: last packet, one register
        *Next++ = 0xE; // that register is A+D: a value and the register's number
        *chain++ = static_cast<unsigned long>(reinterpret_cast<unsigned int>(gGSPacketCall)) << 32 | 0x50000000; // DMA call
        *chain++ = 0;
        break;
    case 1:
        chain = Next;
        Next = Start;
        *Next++ = (NumEntries + 2) | 0x10000000; // DMA cnt
        *Next++ = 0;
        *Next++ = 0;
        *Next++ = (unsigned long)(unsigned int)((NumEntries + 1) | 0x50000000) << 32; // VIF DIRECT
        *Next++ = (unsigned long)NumEntries | (1UL << 15) | (1UL << 60); // GIF tag: last packet, one register
        *Next++ = 0xE; // that register is A+D: a value and the register's number
        break;
    case 2:
        chain = Next;
        Next = Start;
        *Next++ = (NumEntries + 2) | 0x10000000; // DMA cnt
        *Next++ = 0;
        *Next++ = 0;
        *Next++ = (unsigned long)(unsigned int)(((NumEntries + 1) << 16) | 0x6C0003F2) << 32; // VIF UNPACK
        *Next++ = (unsigned long)NumEntries | (1UL << 15) | (1UL << 60); // GIF tag: last packet, one register
        *Next++ = 0xE; // that register is A+D: a value and the register's number
        break;
    }
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
unsigned long gGSPacketCall[30] = { 0 };
