#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "tu_001EA408.h"
#include "_Unknown/tu_001EA408.h"
#include "render/dmautil.h"
#include "eekernel.h"
#include "eeregs.h"
#include "libgraph.h"
#include "realmem.h"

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

INCLUDE_ASM("_Unknown/tu_001EA408", createLensFX__Fii);
#ifdef SKIP_ASM
// Descriptive name: makes the object that draws the lens effects.
cLensFXObjNode* createLensFX(int bucket, int flags)
{
    return new ("LensFX", flags) cPS2LensFXObjNode(bucket);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", __17cPS2LensFXObjNodei);
#ifdef SKIP_ASM
cPS2LensFXObjNode::cPS2LensFXObjNode(const int bucket) : cLensFXObjNode(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", _$_17cPS2LensFXObjNode);
#ifdef SKIP_ASM
cPS2LensFXObjNode::~cPS2LensFXObjNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", sampleZBuffer__17cPS2LensFXObjNodeR9tLensRectT1f);
#ifdef SKIP_ASM
// Reads the z buffer under sampleRect back from the GS (a local-to-host transfer through VIF1) and returns how much
// of the box is visible: the share of its samples no further than z, or when part of the box is off screen, how far
// that share is above a half (0 at worst).
float cPS2LensFXObjNode::sampleZBuffer(tLensRect& sampleRect, tLensRect& box, float z)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    tDisplayMode* mode = &graphics->DisplayModes[graphics->CurrentDisplayMode];
    Unknown2FE0[0] = 0x1000000000008001;
    Unknown2FE0[1] = 0xE;
    Unknown2FE0[2] = 0;
    Unknown2FE0[3] = 0x61; // FINISH
    Unknown3000[0] = 0x1000000000008004;
    Unknown3000[1] = 0xE;
    Unknown3000[2] = static_cast<unsigned int>(graphics->ZBufferPage << 5) |
                     static_cast<unsigned long>(static_cast<int>(mode->FrameWidth) >> 6) << 16 |
                     static_cast<unsigned long>(static_cast<unsigned int>(mode->ZPSM)) << 24 |
                     static_cast<unsigned long>(static_cast<unsigned int>(mode->ZPSM)) << 56;
    Unknown3000[3] = 0x50; // BITBLTBUF
    Unknown3000[4] = sampleRect.X | static_cast<unsigned long>(sampleRect.Y) << 16;
    Unknown3000[5] = 0x51; // TRXPOS
    Unknown3000[6] = sampleRect.W | static_cast<unsigned long>(sampleRect.H) << 32;
    Unknown3000[7] = 0x52; // TRXREG
    Unknown3000[8] = 1;
    Unknown3000[9] = 0x53; // TRXDIR: local to host
    FlushCache(0);
    while (*D1_CHCR & 0x100) {
    }
    while (*D2_CHCR & 0x100) {
    }
    while (*VIF1_STAT & 0x1F000003) {
    }
    while ((*GS_CSR & 0xC000) != 0x4000) {
    }
    *GS_CSR = 2;
    sceGsSyncPath(0, 0);
    sendGifDma(Unknown2FE0, 2, 6);
    while (!(*GS_CSR & 2)) {
    }
    *GS_CSR = 2;
    sendGifDma(Unknown3000, 5, 6);
    *VIF1_STAT = 0x800000;
    *GS_BUSDIR = 1;
    *D1_MADR = reinterpret_cast<unsigned int>(Unknown3050);
    int columnSize = sampleRect.H * 3;
    *D1_QWC = (sampleRect.W * columnSize) >> 4;
    *D1_CHCR = 0x100;
    while (*D1_CHCR & 0x100) {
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
            unsigned char* sample = &Unknown3050[(y * sampleRect.W + x) * 3];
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

INCLUDE_ASM("_Unknown/tu_001EA408", beginPacket__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::beginPacket()
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    PacketSize = 0;
    Packet = graphics->ActiveVifHead;
    Packet[0] = 0x10000005;
    Packet[1] = 0;
    Packet[2] = 0;
    Packet[3] = 0x5000000400000000;
    Packet[4] = 0x1000000000008003;
    Packet[5] = 0xE;
    Packet[6] = 0x30000;
    Packet[7] = 0x47; // TEST_1
    Packet[8] = static_cast<unsigned int>(graphics->ZBufferPage) |
                static_cast<unsigned long>(static_cast<unsigned int>(graphics->mZPSM - 0x30)) << 24 | 0x100000000;
    Packet[9] = 0x4E; // ZBUF_1
    Packet[10] = 0x48; // ALPHA_1's settings
    Packet[11] = 0x42; // ALPHA_1
    PacketSize = 12;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", endPacket__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::endPacket()
{
    Packet[PacketSize] = 0x70000000;
    Packet[PacketSize + 1] = 0;
    PacketSize += 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", setView__17cPS2LensFXObjNodeP9tViewInfo);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::setView(tViewInfo* viewInfo)
{
    ViewInfo = *viewInfo;
    Packet[PacketSize] = 0x10000003;
    Packet[PacketSize + 1] = 0;
    Packet[PacketSize + 2] = 0x1000000000000000;
    Packet[PacketSize + 3] = 0x5000000200000000;
    Packet[PacketSize + 4] = 0x1000000000008001;
    Packet[PacketSize + 5] = 0xE;
    Packet[PacketSize + 6] = viewInfo->mViewRect.X |
                static_cast<unsigned long>(viewInfo->mViewRect.X + (viewInfo->mViewRect.W - 1)) << 16 |
                static_cast<unsigned long>(viewInfo->mViewRect.Y) << 32 |
                static_cast<unsigned long>(viewInfo->mViewRect.Y + (viewInfo->mViewRect.H - 1)) << 48;
    Packet[PacketSize + 7] = 0x40; // SCISSOR_1
    PacketSize += 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", func_001EAB88__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::func_001EAB88()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", drawHalo__17cPS2LensFXObjNodeP9tLensHalo);
#ifdef SKIP_ASM
// 48.38%, see doc/problematic_functions.md
void cPS2LensFXObjNode::drawHalo(tLensHalo* halo)
{
    if (halo->Active) {
        cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
        int offsetX = 0x800 - graphics->FrameWidth / 2;
        int offsetY = 0x800 - graphics->FrameHeight / 2;
        float level = halo->Unknown48 * halo->Visibility;
        int red = static_cast<int>(halo->Red * 128.0f);
        int green = static_cast<int>(halo->Green * 128.0f);
        int blue = static_cast<int>(halo->Blue * 128.0f);
        int z = static_cast<int>(halo->Unknown20);
        int alpha = static_cast<int>(level * Unknown2FC4[0] * 128.0f);
        int x0 = (offsetX + halo->Quads[0].X) << 4;
        int y0 = (offsetY + halo->Quads[0].Y) << 4;
        int x1 = (offsetX + (halo->Quads[0].X + halo->Quads[0].W)) << 4;
        int y1 = (offsetY + (halo->Quads[0].Y + halo->Quads[0].H)) << 4;
        int u0 = halo->Quads[0].U << 4;
        int v0 = halo->Quads[0].V << 4;
        int u1 = ((halo->Quads[0].U + halo->Quads[0].UW) << 4) - 16;
        int v1 = ((halo->Quads[0].V + halo->Quads[0].VH) << 4) - 16;
        Packet[PacketSize] = 0x1000000F;
        Packet[PacketSize + 1] = 0;
        Packet[PacketSize + 2] = 0;
        Packet[PacketSize + 3] = 0x5000000E00000000;
        Packet[PacketSize + 4] = 0x6400000000008001;
        Packet[PacketSize + 5] = 0x535310;
        Packet[PacketSize + 6] = 0x156;
        Packet[PacketSize + 7] = packRGBAQ(red, green, blue, alpha, 1.0f);
        Packet[PacketSize + 8] = packUV(u0, v0);
        Packet[PacketSize + 9] = packXYZ(x0, y0, z);
        Packet[PacketSize + 10] = packUV(u1, v1);
        Packet[PacketSize + 11] = packXYZ(x1, y1, z);
        alpha = static_cast<int>(level * Unknown2FC4[1] * 128.0f);
        x0 = (offsetX + halo->Quads[1].X) << 4;
        y0 = (offsetY + halo->Quads[1].Y) << 4;
        x1 = (offsetX + (halo->Quads[1].X + halo->Quads[1].W)) << 4;
        y1 = (offsetY + (halo->Quads[1].Y + halo->Quads[1].H)) << 4;
        u0 = halo->Quads[1].U << 4;
        v0 = halo->Quads[1].V << 4;
        u1 = ((halo->Quads[1].U + halo->Quads[1].UW) << 4) - 16;
        v1 = ((halo->Quads[1].V + halo->Quads[1].VH) << 4) - 16;
        Packet[PacketSize + 12] = 0x6400000000008001;
        Packet[PacketSize + 13] = 0x535310;
        Packet[PacketSize + 14] = 0x156;
        Packet[PacketSize + 15] = packRGBAQ(red, green, blue, alpha, 1.0f);
        Packet[PacketSize + 16] = packUV(u0, v0);
        Packet[PacketSize + 17] = packXYZ(x0, y0, z);
        Packet[PacketSize + 18] = packUV(u1, v1);
        Packet[PacketSize + 19] = packXYZ(x1, y1, z);
        alpha = static_cast<int>(level * Unknown2FC4[2] * 128.0f);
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
        Packet[PacketSize + 20] = 0xA400000000008001;
        Packet[PacketSize + 21] = 0x5353535310;
        Packet[PacketSize + 22] = 0x154;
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

INCLUDE_ASM("_Unknown/tu_001EA408", drawSun__17cPS2LensFXObjNodeP8tLensSun);
#ifdef SKIP_ASM
// 68.32%, see doc/problematic_functions.md
void cPS2LensFXObjNode::drawSun(tLensSun* sun)
{
    if (sun->Active) {
        cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
        int offsetX = 0x800 - graphics->FrameWidth / 2;
        int offsetY = 0x800 - graphics->FrameHeight / 2;
        int red = static_cast<int>(sun->Red * 128.0f);
        int green = static_cast<int>(sun->Green * 128.0f);
        int blue = static_cast<int>(sun->Blue * 128.0f);
        int alpha = static_cast<int>(sun->Visibility * Unknown2FC4[3] * 128.0f);
        int z = static_cast<int>(sun->Unknown20);
        int x0 = (offsetX + sun->Quad.X) << 4;
        int y0 = (offsetY + sun->Quad.Y) << 4;
        int x1 = (offsetX + (sun->Quad.X + sun->Quad.W)) << 4;
        int y1 = (offsetY + (sun->Quad.Y + sun->Quad.H)) << 4;
        int u0 = sun->Quad.U << 4;
        int v0 = sun->Quad.V << 4;
        int u1 = ((sun->Quad.U + sun->Quad.UW) << 4) - 16;
        int v1 = ((sun->Quad.V + sun->Quad.VH) << 4) - 16;
        Packet[PacketSize] = 0x10000005;
        Packet[PacketSize + 1] = 0;
        Packet[PacketSize + 2] = 0;
        Packet[PacketSize + 3] = 0x5000000400000000;
        Packet[PacketSize + 4] = 0x6400000000008001;
        Packet[PacketSize + 5] = 0x535310;
        Packet[PacketSize + 6] = 0x156;
        Packet[PacketSize + 7] = packRGBAQ(red, green, blue, alpha, 1.0f);
        Packet[PacketSize + 8] = packUV(u0, v0);
        Packet[PacketSize + 9] = packXYZ(x0, y0, z);
        Packet[PacketSize + 10] = packUV(u1, v1);
        Packet[PacketSize + 11] = packXYZ(x1, y1, z);
        PacketSize += 12;
        int numRays = sun->NumPoints - 1;
        Packet[PacketSize] = (numRays * 3 + 4) | 0x10000000;
        Packet[PacketSize + 1] = 0;
        Packet[PacketSize + 2] = 0;
        Packet[PacketSize + 3] = static_cast<unsigned long>((numRays * 3 + 3) | 0x50000000) << 32;
        Packet[PacketSize + 4] = 0x1400000000008001;
        Packet[PacketSize + 5] = 0;
        Packet[PacketSize + 6] = 0x14B;
        Packet[PacketSize + 7] = 0;
        Packet[PacketSize + 8] = (numRays | 0x8000) | 0x6400000000000000;
        Packet[PacketSize + 9] = 0x515151;
        PacketSize += 10;
        float level = sun->Visibility * Unknown2FC4[4] * 128.0f;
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

INCLUDE_RODATA("_Unknown/tu_001EA408", _vt$17cPS2LensFXObjNode);

INCLUDE_ASM("_Unknown/tu_001EA408", __tf17cPS2LensFXObjNode);
