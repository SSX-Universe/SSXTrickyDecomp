#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "ps2lensfx.h"
#include "visualfx/ps2lensfx.h"
#include "render/dmautil.h"
#include "render/gsregs.h"
#include "eekernel.h"
#include "eeregs.h"
#include "libgraph.h"
#include "realmem.h"

// Descriptive names: the registers that the values behind a GIF tag go to, the first in the lowest digit: 0 PRIM, 1 RGBAQ,
// 3 UV, 5 XYZ2.
#define SPRITE_REGISTERS 0x535310
#define QUAD_REGISTERS 0x5353535310
#define RAY_REGISTERS 0x515151

static inline int floatBits(float value)
{
    return *reinterpret_cast<int*>(&value);
}

// Descriptive names, for the next three: the GS registers of the packets below, packed into one doubleword each.
static inline unsigned long packUV(int u, int v)
{
    return static_cast<unsigned long>(u) | static_cast<unsigned long>(v) << 16;
}

static inline unsigned long packXYZ(int x, int y, int z)
{
    return static_cast<unsigned long>(x) | static_cast<unsigned long>(y) << 16 | static_cast<unsigned long>(z) << 32;
}

static inline unsigned long packRGBAQ(int red, int green, int blue, int alpha, float q)
{
    return static_cast<unsigned long>(red) | static_cast<unsigned long>(green) << 8 |
           static_cast<unsigned long>(blue) << 16 | static_cast<unsigned long>(alpha) << 24 |
           static_cast<unsigned long>(floatBits(q)) << 32;
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", createLensFX__Fii);
#ifdef SKIP_ASM
// Descriptive name: makes the object that draws the lens effects.
cLensFXObjNode* createLensFX(int bucket, int flags)
{
    return new ("LensFX", flags) cPS2LensFXObjNode(bucket);
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", __17cPS2LensFXObjNodei);
#ifdef SKIP_ASM
cPS2LensFXObjNode::cPS2LensFXObjNode(const int bucket) : cLensFXObjNode(bucket)
{
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", _$_17cPS2LensFXObjNode);
#ifdef SKIP_ASM
cPS2LensFXObjNode::~cPS2LensFXObjNode()
{
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", sampleZBuffer__17cPS2LensFXObjNodeR9tLensRectT1f);
#ifdef SKIP_ASM
// Reads the z buffer under sampleRect back from the GS, through the VIF1 channel, and returns how much
// of the box is visible: the share of its samples no further than z, or when part of the box is off screen, how far
// that share is above a half (0 at worst).
float cPS2LensFXObjNode::sampleZBuffer(tLensRect& sampleRect, tLensRect& box, float z)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    tDisplayMode* mode = &graphics->DisplayModes[graphics->CurrentDisplayMode];
    FinishPacket[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    FinishPacket[1] = GIF_ADDRESS_DATA;
    FinishPacket[2] = 0;
    FinishPacket[3] = SCE_GS_FINISH;
    ReadPacket[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    ReadPacket[1] = GIF_ADDRESS_DATA;
    ReadPacket[2] = SCE_GS_SET_BITBLTBUF(static_cast<unsigned int>(graphics->ZBufferPage << 5),
                                         static_cast<int>(mode->FrameWidth) >> 6,
                                         static_cast<unsigned int>(mode->ZPSM), 0, 0, static_cast<unsigned int>(mode->ZPSM));
    ReadPacket[3] = SCE_GS_BITBLTBUF;
    ReadPacket[4] = SCE_GS_SET_TRXPOS(sampleRect.X, sampleRect.Y, 0, 0);
    ReadPacket[5] = SCE_GS_TRXPOS;
    ReadPacket[6] = SCE_GS_SET_TRXREG(sampleRect.W, sampleRect.H);
    ReadPacket[7] = SCE_GS_TRXREG;
    ReadPacket[8] = 1; // from the GS
    ReadPacket[9] = SCE_GS_TRXDIR;
    FlushCache(0);
    while (*D1_CHCR & DMA_BUSY) {
    }
    while (*D2_CHCR & DMA_BUSY) {
    }
    while (*VIF1_STAT & VIF1_BUSY) {
    }
    while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) {
    }
    *GS_CSR = GS_CSR_FINISH;
    sceGsSyncPath(0, 0);
    sendGifDma(FinishPacket, 2, 6);
    while (!(*GS_CSR & GS_CSR_FINISH)) {
    }
    *GS_CSR = GS_CSR_FINISH;
    sendGifDma(ReadPacket, 5, 6);
    *VIF1_STAT = VIF1_FROM_GS;
    *GS_BUSDIR = 1;
    *D1_MADR = reinterpret_cast<unsigned int>(ZSamples);
    int columnSize = sampleRect.H * 3;
    *D1_QWC = (sampleRect.W * columnSize) >> 4;
    *D1_CHCR = 0x100; // start, towards the memory
    while (*D1_CHCR & DMA_BUSY) {
    }
    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    sceGsSyncPath(0, 0);
    unsigned int depth = static_cast<unsigned int>(z);
    int visible = 0;
    int samples = 0;
    for (int y = 0; y < sampleRect.H; y++) {
        for (int x = 0; x < sampleRect.W; x++) {
            int px = sampleRect.X + x;
            int py = sampleRect.Y + y;
            if (px < box.X || px >= box.X + box.W || py < box.Y || py >= box.Y + box.H) {
                continue;
            }
            unsigned char* sample = &ZSamples[(y * sampleRect.W + x) * 3];
            unsigned int sampleZ = sample[0] | sample[1] << 8 | sample[2] << 16;
            if (!(depth < sampleZ)) {
                visible++;
            }
            samples++;
        }
    }
    int total = sampleRect.W * sampleRect.H;
    if (samples == total) {
        return static_cast<float>(visible) / samples;
    }
    samples = total >> 1;
    float share = static_cast<float>(visible - samples) / samples;
    if (!(share > 0.0f)) {
        share = 0.0f;
    }
    return share;
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", beginPacket__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::beginPacket()
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    PacketSize = 0;
    Packet = graphics->ActiveVifHead;
    Packet[0] = DMA_CNT(5);
    Packet[1] = 0;
    Packet[2] = 0;
    Packet[3] = VIF_CODES(0, VIF_DIRECT(4));
    Packet[4] = SCE_GIF_SET_TAG(3, 1, 0, 0, SCE_GIF_PACKED, 1);
    Packet[5] = GIF_ADDRESS_DATA;
    Packet[6] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_ALWAYS);
    Packet[7] = SCE_GS_TEST_1;
    Packet[8] = SCE_GS_SET_ZBUF(static_cast<unsigned int>(graphics->ZBufferPage),
                                static_cast<unsigned int>(graphics->mZPSM - SCE_GS_PSMZ32), 1);
    Packet[9] = SCE_GS_ZBUF_1;
    Packet[10] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0); // adds the colour times its alpha
    Packet[11] = SCE_GS_ALPHA_1;
    PacketSize = 12;
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", endPacket__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::endPacket()
{
    Packet[PacketSize] = DMA_END(0);
    Packet[PacketSize + 1] = 0;
    PacketSize += 2;
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", setView__17cPS2LensFXObjNodeP9tViewInfo);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::setView(tViewInfo* viewInfo)
{
    ViewInfo = *viewInfo;
    Packet[PacketSize] = DMA_CNT(3);
    Packet[PacketSize + 1] = 0;
    Packet[PacketSize + 2] = VIF_CODES(0, VIF_FLUSHE);
    Packet[PacketSize + 3] = VIF_CODES(0, VIF_DIRECT(2));
    Packet[PacketSize + 4] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    Packet[PacketSize + 5] = GIF_ADDRESS_DATA;
    Packet[PacketSize + 6] = 
        SCE_GS_SET_SCISSOR(viewInfo->mViewRect.X, viewInfo->mViewRect.X + (viewInfo->mViewRect.W - 1), viewInfo->mViewRect.Y,
                           viewInfo->mViewRect.Y + (viewInfo->mViewRect.H - 1));
    Packet[PacketSize + 7] = SCE_GS_SCISSOR_1;
    PacketSize += 8;
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", endView__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::endView()
{
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", drawHalo__17cPS2LensFXObjNodeP9tLensHalo);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
void cPS2LensFXObjNode::drawHalo(tLensHalo* halo)
{
    if (halo->Active) {
        cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
        int offsetX = 2048 - graphics->FrameWidth / 2;
        int offsetY = 2048 - graphics->FrameHeight / 2;
        float level = halo->Fade * halo->Visibility;
        int red = static_cast<int>(halo->Red * 128.0f);
        int green = static_cast<int>(halo->Green * 128.0f);
        int blue = static_cast<int>(halo->Blue * 128.0f);
        int z = static_cast<int>(halo->Depth);
        int alpha = static_cast<int>(level * HaloAlphas[0] * 128.0f);
        int x0 = (offsetX + halo->Quads[0].X) << 4;
        int y0 = (offsetY + halo->Quads[0].Y) << 4;
        int x1 = (offsetX + (halo->Quads[0].X + halo->Quads[0].W)) << 4;
        int y1 = (offsetY + (halo->Quads[0].Y + halo->Quads[0].H)) << 4;
        int u0 = halo->Quads[0].U << 4;
        int v0 = halo->Quads[0].V << 4;
        int u1 = ((halo->Quads[0].U + halo->Quads[0].UW) << 4) - 16;
        int v1 = ((halo->Quads[0].V + halo->Quads[0].VH) << 4) - 16;
        Packet[PacketSize] = DMA_CNT(15);
        Packet[PacketSize + 1] = 0;
        Packet[PacketSize + 2] = 0;
        Packet[PacketSize + 3] = VIF_CODES(0, VIF_DIRECT(14));
        Packet[PacketSize + 4] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 6);
        Packet[PacketSize + 5] = SPRITE_REGISTERS;
        Packet[PacketSize + 6] = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 0, 0);
        Packet[PacketSize + 7] = packRGBAQ(red, green, blue, alpha, 1.0f);
        Packet[PacketSize + 8] = packUV(u0, v0);
        Packet[PacketSize + 9] = packXYZ(x0, y0, z);
        Packet[PacketSize + 10] = packUV(u1, v1);
        Packet[PacketSize + 11] = packXYZ(x1, y1, z);
        alpha = static_cast<int>(level * HaloAlphas[1] * 128.0f);
        x0 = (offsetX + halo->Quads[1].X) << 4;
        y0 = (offsetY + halo->Quads[1].Y) << 4;
        x1 = (offsetX + (halo->Quads[1].X + halo->Quads[1].W)) << 4;
        y1 = (offsetY + (halo->Quads[1].Y + halo->Quads[1].H)) << 4;
        u0 = halo->Quads[1].U << 4;
        v0 = halo->Quads[1].V << 4;
        u1 = ((halo->Quads[1].U + halo->Quads[1].UW) << 4) - 16;
        v1 = ((halo->Quads[1].V + halo->Quads[1].VH) << 4) - 16;
        Packet[PacketSize + 12] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 6);
        Packet[PacketSize + 13] = SPRITE_REGISTERS;
        Packet[PacketSize + 14] = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 0, 0);
        Packet[PacketSize + 15] = packRGBAQ(red, green, blue, alpha, 1.0f);
        Packet[PacketSize + 16] = packUV(u0, v0);
        Packet[PacketSize + 17] = packXYZ(x0, y0, z);
        Packet[PacketSize + 18] = packUV(u1, v1);
        Packet[PacketSize + 19] = packXYZ(x1, y1, z);
        alpha = static_cast<int>(level * HaloAlphas[2] * 128.0f);
        x0 = (offsetX + static_cast<int>(halo->Corners[0].Vector.X)) << 4;
        y0 = (offsetY + static_cast<int>(halo->Corners[0].Vector.Y)) << 4;
        x1 = (offsetX + static_cast<int>(halo->Corners[1].Vector.X)) << 4;
        y1 = (offsetY + static_cast<int>(halo->Corners[1].Vector.Y)) << 4;
        int x2 = (offsetX + static_cast<int>(halo->Corners[3].Vector.X)) << 4;
        int y2 = (offsetY + static_cast<int>(halo->Corners[3].Vector.Y)) << 4;
        int x3 = (offsetX + static_cast<int>(halo->Corners[2].Vector.X)) << 4;
        int y3 = (offsetY + static_cast<int>(halo->Corners[2].Vector.Y)) << 4;
        u0 = halo->U << 4;
        v0 = halo->V << 4;
        u1 = ((halo->U + halo->UW) << 4) - 16;
        v1 = ((halo->V + halo->VH) << 4) - 16;
        Packet[PacketSize + 20] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 10);
        Packet[PacketSize + 21] = QUAD_REGISTERS;
        Packet[PacketSize + 22] = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 1, 0, 1, 0, 1, 0, 0);
        Packet[PacketSize + 23] = packRGBAQ(red, green, blue, alpha, 1.0f);
        Packet[PacketSize + 24] = packUV(u0, v0);
        Packet[PacketSize + 25] = packXYZ(x0, y0, 1);
        Packet[PacketSize + 26] = packUV(u1, v0);
        Packet[PacketSize + 27] = packXYZ(x1, y1, 1);
        Packet[PacketSize + 28] = packUV(u0, v1);
        Packet[PacketSize + 29] = packXYZ(x2, y2, 1);
        Packet[PacketSize + 30] = packUV(u1, v1);
        Packet[PacketSize + 31] = packXYZ(x3, y3, 1);
        PacketSize += 32;
    }
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", drawSun__17cPS2LensFXObjNodeP8tLensSun);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
void cPS2LensFXObjNode::drawSun(tLensSun* sun)
{
    if (sun->Active) {
        cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
        int offsetX = 2048 - graphics->FrameWidth / 2;
        int offsetY = 2048 - graphics->FrameHeight / 2;
        int red = static_cast<int>(sun->Red * 128.0f);
        int green = static_cast<int>(sun->Green * 128.0f);
        int blue = static_cast<int>(sun->Blue * 128.0f);
        int alpha = static_cast<int>(sun->Visibility * SunAlpha * 128.0f);
        int z = static_cast<int>(sun->Depth);
        int x0 = (offsetX + sun->Quad.X) << 4;
        int y0 = (offsetY + sun->Quad.Y) << 4;
        int x1 = (offsetX + (sun->Quad.X + sun->Quad.W)) << 4;
        int y1 = (offsetY + (sun->Quad.Y + sun->Quad.H)) << 4;
        int u0 = sun->Quad.U << 4;
        int v0 = sun->Quad.V << 4;
        int u1 = ((sun->Quad.U + sun->Quad.UW) << 4) - 16;
        int v1 = ((sun->Quad.V + sun->Quad.VH) << 4) - 16;
        Packet[PacketSize] = DMA_CNT(5);
        Packet[PacketSize + 1] = 0;
        Packet[PacketSize + 2] = 0;
        Packet[PacketSize + 3] = VIF_CODES(0, VIF_DIRECT(4));
        Packet[PacketSize + 4] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 6);
        Packet[PacketSize + 5] = SPRITE_REGISTERS;
        Packet[PacketSize + 6] = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 0, 0);
        Packet[PacketSize + 7] = packRGBAQ(red, green, blue, alpha, 1.0f);
        Packet[PacketSize + 8] = packUV(u0, v0);
        Packet[PacketSize + 9] = packXYZ(x0, y0, z);
        Packet[PacketSize + 10] = packUV(u1, v1);
        Packet[PacketSize + 11] = packXYZ(x1, y1, z);
        PacketSize += 12;
        int numRays = sun->NumPoints - 1;
        Packet[PacketSize] = DMA_CNT(numRays * 3 + 4);
        Packet[PacketSize + 1] = 0;
        Packet[PacketSize + 2] = 0;
        Packet[PacketSize + 3] = VIF_CODES(0, VIF_DIRECT(numRays * 3 + 3));
        Packet[PacketSize + 4] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 1);
        Packet[PacketSize + 5] = 0;
        Packet[PacketSize + 6] = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIANGLE, 1, 0, 0, 1, 0, 1, 0, 0);
        Packet[PacketSize + 7] = 0;
        Packet[PacketSize + 8] = SCE_GIF_SET_TAG(numRays, 1, 0, 0, SCE_GIF_REGLIST, 6);
        Packet[PacketSize + 9] = RAY_REGISTERS;
        PacketSize += 10;
        float level = sun->Visibility * RayAlpha * 128.0f;
        int centreX = (offsetX + static_cast<int>(sun->Centre.Vector.X)) << 4;
        int centreY = (offsetY + static_cast<int>(sun->Centre.Vector.Y)) << 4;
        red = static_cast<int>(sun->RayRed * 128.0f);
        green = static_cast<int>(sun->RayGreen * 128.0f);
        blue = static_cast<int>(sun->RayBlue * 128.0f);
        for (int i = 0; i < sun->NumPoints - 1; i++) {
            alpha = static_cast<int>(level * sun->Alphas[i].Centre);
            x0 = (offsetX + static_cast<int>(sun->Points[i].x())) << 4;
            y0 = (offsetY + static_cast<int>(sun->Points[i].y())) << 4;
            x1 = (offsetX + static_cast<int>(sun->Points[i + 1].x())) << 4;
            y1 = (offsetY + static_cast<int>(sun->Points[i + 1].y())) << 4;
            Packet[PacketSize] = packRGBAQ(red, green, blue, alpha, 1.0f);
            Packet[PacketSize + 1] = packXYZ(centreX, centreY, z);
            Packet[PacketSize + 2] = packRGBAQ(red, green, blue,
                static_cast<int>(level * sun->Alphas[i].Edge * sun->Alphas[i].Centre), 1.0f);
            Packet[PacketSize + 3] = packXYZ(x0, y0, z);
            Packet[PacketSize + 4] = packRGBAQ(red, green, blue,
                static_cast<int>(level * sun->Alphas[i + 1].Edge * sun->Alphas[i].Centre), 1.0f);
            Packet[PacketSize + 5] = packXYZ(x1, y1, z);
            PacketSize += 6;
        }
    }
}
#endif

INCLUDE_RODATA("visualfx/ps2lensfx", _vt$17cPS2LensFXObjNode);

INCLUDE_ASM("visualfx/ps2lensfx", __tf17cPS2LensFXObjNode);
