#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"
#include "util/menu.h"
#endif
#include "render/bxps2tex.h"
#ifdef SKIP_ASM
#include "render/gsregs.h"

// Descriptive name: where cGSPacket::closeList builds the tags of a list sent as a DMA subroutine.
extern unsigned long gGSPacketCall[];
#endif

INCLUDE_ASM("render/bxps2ds", setScissor__9cGSPacketiiii);
#ifdef SKIP_ASM
// Limits both contexts' drawing to the w by h rectangle at (x, y).
void cGSPacket::setScissor(int x, int w, int y, int h)
{
    unsigned long scissor = SCE_GS_SET_SCISSOR(x, x + (w - 1), y, y + (h - 1));
    *Next++ = scissor;
    *Next++ = SCE_GS_SCISSOR_1;
    *Next++ = scissor;
    *Next++ = SCE_GS_SCISSOR_2;
    NumEntries += 2;
}
#endif

INCLUDE_ASM("render/bxps2ds", texFlush__9cGSPacket);
#ifdef SKIP_ASM
void cGSPacket::texFlush()
{
    *Next++ = 0;
    *Next++ = SCE_GS_TEXFLUSH;
    NumEntries++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setAlpha__9cGSPacketiUci);
#ifdef SKIP_ASM
// The colour drawn is (A - B) * C + D. A, B and D are 0 for the new colour, 1 for the one on the screen and 2 for none; C is 0
// for the new alpha, 1 for the screen's and 2 for fix.
void cGSPacket::setAlpha(int mode, unsigned char fix, int context)
{
    int reg;
    switch (context) {
    case 1:
        reg = SCE_GS_ALPHA_1;
        break;
    case 2:
        reg = SCE_GS_ALPHA_2;
        break;
    default:
        reg = SCE_GS_ALPHA_1;
        break;
    }
    switch (mode) {
    case GM_BLEND_OPAQUE:
        *Next++ = SCE_GS_SET_ALPHA(2, 2, 2, 0, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_ALPHA:
        *Next++ = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_DARKEN:
        *Next++ = SCE_GS_SET_ALPHA(2, 1, 0, 1, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_BRIGHTEN:
        *Next++ = SCE_GS_SET_ALPHA(1, 2, 0, 1, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_ADD:
        *Next++ = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_INVERT:
        *Next++ = SCE_GS_SET_ALPHA(1, 0, 0, 2, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_SUBTRACT:
        *Next++ = SCE_GS_SET_ALPHA(2, 0, 0, 1, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_SCALE:
        *Next++ = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_KEEP:
        *Next++ = SCE_GS_SET_ALPHA(2, 2, 2, 1, 0);
        *Next++ = reg;
        break;
    case GM_BLEND_ALPHA_FIXED:
        *Next++ = SCE_GS_SET_ALPHA(0, 1, 2, 1, fix);
        *Next++ = reg;
        break;
    case GM_BLEND_ADD_FIXED:
        *Next++ = SCE_GS_SET_ALPHA(0, 2, 2, 1, fix);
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
        reg = SCE_GS_CLAMP_1;
        break;
    case 2:
        reg = SCE_GS_CLAMP_2;
        break;
    }
    *Next++ = SCE_GS_SET_CLAMP(mode == GM_CLAMP_EDGE, mode == GM_CLAMP_EDGE, 0, 0, 0, 0); // the same in both directions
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
        reg = SCE_GS_ZBUF_1;
        break;
    case 2:
        reg = SCE_GS_ZBUF_2;
        break;
    }
    unsigned long zbuf = SCE_GS_SET_ZBUF(page, format - SCE_GS_PSMZ32, 0);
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
        reg = SCE_GS_TEST_1;
        break;
    case 2:
        reg = SCE_GS_TEST_2;
        break;
    }
    int alphaMethod;
    switch (alphaTest) {
    case GM_ALPHATEST_NONE:
    default:
        alphaMethod = SCE_GS_ALPHA_ALWAYS;
        break;
    case GM_ALPHATEST_LESS:
        alphaMethod = SCE_GS_ALPHA_LESS;
        break;
    case GM_ALPHATEST_GREATER:
        alphaMethod = SCE_GS_ALPHA_GREATER;
        break;
    }
    int depthMethod = SCE_GS_DEPTH_ALWAYS;
    switch (depthTest) {
    case GM_DEPTHTEST_GREATER:
        depthMethod = SCE_GS_DEPTH_GREATER;
        break;
    case GM_DEPTHTEST_GEQUAL:
        depthMethod = SCE_GS_DEPTH_GEQUAL;
        break;
    case GM_DEPTHTEST_ALWAYS:
        break;
    }
    *Next++ = SCE_GS_SET_TEST(1, alphaMethod, reference, 0, 0, 0, 1, depthMethod);
    *Next++ = reg;
    NumEntries++;
}
#endif

// Descriptive name: the tags in front of the list.
#define ADD_LIST_TAGS(dmaTag, vifCode) \
    { \
        *Next++ = dmaTag; \
        *Next++ = 0; \
        *Next++ = 0; \
        *Next++ = VIF_CODES(0, vifCode); \
        *Next++ = SCE_GIF_SET_TAG(NumEntries, 1, 0, 0, SCE_GIF_PACKED, 1); \
        *Next++ = GIF_ADDRESS_DATA; \
    }

INCLUDE_ASM("render/bxps2ds", closeList__9cGSPacketRPUli);
#ifdef SKIP_ASM
void cGSPacket::closeList(unsigned long*& chain, int type)
{
    if (NumEntries == 0) {
        return;
    }
    switch (type) {
    case kGSList_Call:
        Next = gGSPacketCall;
        ADD_LIST_TAGS(DMA_RET(NumEntries + 2), VIF_DIRECT(NumEntries + 1));
        *chain++ = DMA_TAG(DMA_CALL(0), gGSPacketCall);
        *chain++ = 0;
        break;
    case kGSList_Direct:
        chain = Next;
        Next = Start;
        ADD_LIST_TAGS(DMA_CNT(NumEntries + 2), VIF_DIRECT(NumEntries + 1));
        break;
    case kGSList_Unpack: // into the last quadwords of VU1's memory
        chain = Next;
        Next = Start;
        ADD_LIST_TAGS(DMA_CNT(NumEntries + 2), VIF_UNPACK(NumEntries + 1, 0x3F2));
        break;
    }
}
#endif

unsigned long gGSPacketCall[30] = { 0 };
