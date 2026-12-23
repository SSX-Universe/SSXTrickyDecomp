#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_001EA408.h"
#include "bx/appman.h"
#include "render/dmautil.h"
#include "render/ps2graphicsman.h"
#include "eekernel.h"
#include "libgraph.h"
#include "realmem.h"

// EE and GS hardware registers (names from Sony's eeregs.h).
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define GS_REG(addr) reinterpret_cast<volatile unsigned long*>(addr)
#define VIF1_STAT EE_REG(0x10003C00)
#define D1_CHCR EE_REG(0x10009000)
#define D1_MADR EE_REG(0x10009010)
#define D1_QWC EE_REG(0x10009020)
#define D2_CHCR EE_REG(0x1000A000)
#define GS_CSR GS_REG(0x12001000)
#define GS_BUSDIR GS_REG(0x12001040)

// GS primitive data in the two packed forms the packets use.
#define GS_UV(u, v) ((u) | static_cast<unsigned long>(v) << 16)
#define GS_XYZ(x, y, z) ((x) | static_cast<unsigned long>(y) << 16 | (z))

// Descriptive name: the RGBAQ value of a colour, without its alpha: 128 is full, and Q is 1.0.
static inline unsigned long packColour(float red, float green, float blue)
{
    union {
        float Value;
        int Bits;
    } q;
    q.Value = 1.0f;
    return static_cast<int>(red * 128.0f) | static_cast<unsigned long>(static_cast<int>(green * 128.0f)) << 8 |
           static_cast<unsigned long>(static_cast<int>(blue * 128.0f)) << 16 | static_cast<unsigned long>(q.Bits) << 32;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", func_001EA408__Fii);
#ifdef SKIP_ASM
cLensFXObjNode* func_001EA408(int bucket, int flags)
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
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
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

INCLUDE_ASM("_Unknown/tu_001EA408", func_001EA990__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::func_001EA990()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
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

INCLUDE_ASM("_Unknown/tu_001EA408", func_001EAA40__17cPS2LensFXObjNode);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::func_001EAA40()
{
    Packet[PacketSize] = 0x70000000;
    Packet[PacketSize + 1] = 0;
    PacketSize += 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", func_001EAA68__17cPS2LensFXObjNodeP9tViewInfo);
#ifdef SKIP_ASM
void cPS2LensFXObjNode::func_001EAA68(tViewInfo* viewInfo)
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

INCLUDE_ASM("_Unknown/tu_001EA408", func_001EAB90__17cPS2LensFXObjNodeP9tLensHalo);
#ifdef SKIP_ASM
// 30.4%, see doc/problematic_functions.md
void cPS2LensFXObjNode::func_001EAB90(tLensHalo* halo)
{
    if (halo->Active) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        int offsetX = 0x800 - graphics->FrameWidth / 2;
        int offsetY = 0x800 - graphics->FrameHeight / 2;
        float alpha = halo->Unknown48 * halo->Visibility;
        unsigned long colour = packColour(halo->Red, halo->Green, halo->Blue);
        unsigned long z = static_cast<unsigned long>(static_cast<int>(halo->Unknown20)) << 32;
        int x0, y0, x1, y1, u0, v0, u1, v1;
        int level;
        unsigned long* packet = &Packet[PacketSize];
        x0 = (offsetX + halo->Quads[0].X) << 4;
        y0 = (offsetY + halo->Quads[0].Y) << 4;
        x1 = (offsetX + (halo->Quads[0].X + halo->Quads[0].W)) << 4;
        y1 = (offsetY + (halo->Quads[0].Y + halo->Quads[0].H)) << 4;
        u0 = halo->Quads[0].U << 4;
        v0 = halo->Quads[0].V << 4;
        u1 = (halo->Quads[0].U + halo->Quads[0].UW) << 4;
        v1 = (halo->Quads[0].V + halo->Quads[0].VH) << 4;
        level = static_cast<int>(alpha * Unknown2FC4[0] * 128.0f);
        packet[0] = 0x1000000F;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0x5000000E00000000;
        packet[4] = 0x6400000000008001;
        packet[5] = 0x535310;
        packet[6] = 0x156;
        packet[7] = colour | static_cast<unsigned long>(level) << 24;
        packet[8] = GS_UV(u0, v0);
        packet[9] = GS_XYZ(x0, y0, z);
        packet[10] = GS_UV(u1 - 16, v1 - 16);
        packet[11] = GS_XYZ(x1, y1, z);
        x0 = (offsetX + halo->Quads[1].X) << 4;
        y0 = (offsetY + halo->Quads[1].Y) << 4;
        x1 = (offsetX + (halo->Quads[1].X + halo->Quads[1].W)) << 4;
        y1 = (offsetY + (halo->Quads[1].Y + halo->Quads[1].H)) << 4;
        u0 = halo->Quads[1].U << 4;
        v0 = halo->Quads[1].V << 4;
        u1 = (halo->Quads[1].U + halo->Quads[1].UW) << 4;
        v1 = (halo->Quads[1].V + halo->Quads[1].VH) << 4;
        level = static_cast<int>(alpha * Unknown2FC4[1] * 128.0f);
        packet[12] = 0x6400000000008001;
        packet[13] = 0x535310;
        packet[14] = 0x156;
        packet[15] = colour | static_cast<unsigned long>(level) << 24;
        packet[16] = GS_UV(u0, v0);
        packet[17] = GS_XYZ(x0, y0, z);
        packet[18] = GS_UV(u1 - 16, v1 - 16);
        packet[19] = GS_XYZ(x1, y1, z);
        level = static_cast<int>(alpha * Unknown2FC4[2] * 128.0f);
        u0 = halo->U << 4;
        v0 = halo->V << 4;
        u1 = (halo->U + halo->UW) << 4;
        v1 = (halo->V + halo->VH) << 4;
        x0 = (offsetX + static_cast<int>(halo->Corners[0].X)) << 4;
        y0 = (offsetY + static_cast<int>(halo->Corners[0].Y)) << 4;
        x1 = (offsetX + static_cast<int>(halo->Corners[1].X)) << 4;
        y1 = (offsetY + static_cast<int>(halo->Corners[1].Y)) << 4;
        int x2 = (offsetX + static_cast<int>(halo->Corners[3].X)) << 4;
        int y2 = (offsetY + static_cast<int>(halo->Corners[3].Y)) << 4;
        int x3 = (offsetX + static_cast<int>(halo->Corners[2].X)) << 4;
        int y3 = (offsetY + static_cast<int>(halo->Corners[2].Y)) << 4;
        packet[20] = 0xA400000000008001;
        packet[21] = 0x5353535310;
        packet[22] = 0x154;
        packet[23] = colour | static_cast<unsigned long>(level) << 24;
        packet[24] = GS_UV(u0, v0);
        packet[25] = GS_XYZ(x0, y0, 0x100000000);
        packet[26] = GS_UV(u1 - 16, v0);
        packet[27] = GS_XYZ(x1, y1, 0x100000000);
        packet[28] = GS_UV(u0, v1 - 16);
        packet[29] = GS_XYZ(x2, y2, 0x100000000);
        packet[30] = GS_UV(u1 - 16, v1 - 16);
        packet[31] = GS_XYZ(x3, y3, 0x100000000);
        PacketSize += 32;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", func_001EB0A8__17cPS2LensFXObjNodeP8tLensSun);
#ifdef SKIP_ASM
// 42.5%, see doc/problematic_functions.md
void cPS2LensFXObjNode::func_001EB0A8(tLensSun* sun)
{
    if (sun->Active) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        int offsetX = 0x800 - graphics->FrameWidth / 2;
        int offsetY = 0x800 - graphics->FrameHeight / 2;
        unsigned long z = static_cast<unsigned long>(static_cast<int>(sun->Unknown20)) << 32;
        Packet[PacketSize] = 0x10000005;
        Packet[PacketSize + 1] = 0;
        Packet[PacketSize + 2] = 0;
        Packet[PacketSize + 3] = 0x5000000400000000;
        Packet[PacketSize + 4] = 0x6400000000008001;
        Packet[PacketSize + 5] = 0x535310;
        Packet[PacketSize + 6] = 0x156;
        Packet[PacketSize + 7] = packColour(sun->Red, sun->Green, sun->Blue) |
                    static_cast<unsigned long>(static_cast<int>(sun->Visibility * Unknown2FC4[3] * 128.0f)) << 24;
        Packet[PacketSize + 8] = GS_UV(sun->Quad.U << 4, sun->Quad.V << 4);
        Packet[PacketSize + 9] = GS_XYZ((offsetX + sun->Quad.X) << 4, (offsetY + sun->Quad.Y) << 4, z);
        Packet[PacketSize + 10] = GS_UV(((sun->Quad.U + sun->Quad.UW) << 4) - 16, ((sun->Quad.V + sun->Quad.VH) << 4) - 16);
        Packet[PacketSize + 11] = GS_XYZ((offsetX + (sun->Quad.X + sun->Quad.W)) << 4,
                            (offsetY + (sun->Quad.Y + sun->Quad.H)) << 4, z);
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
        float alpha = sun->Visibility * Unknown2FC4[4];
        int centreX = (offsetX + static_cast<int>(sun->Centre.X)) << 4;
        int centreY = (offsetY + static_cast<int>(sun->Centre.Y)) << 4;
        for (int i = 0; i < sun->NumPoints - 1; i++) {
            unsigned long colour = packColour(sun->RayRed, sun->RayGreen, sun->RayBlue);
            tLensPoint* point = &sun->Points[i];
            Packet[PacketSize] = colour | static_cast<unsigned long>(static_cast<int>(alpha * sun->Alphas[i].Centre * 128.0f)) << 24;
            Packet[PacketSize + 1] = GS_XYZ(centreX, centreY, z);
            Packet[PacketSize + 2] = colour | static_cast<unsigned long>(static_cast<int>(alpha * sun->Alphas[i].Edge * sun->Alphas[i].Centre * 128.0f)) << 24;
            Packet[PacketSize + 3] = GS_XYZ((offsetX + static_cast<int>(point[0].X)) << 4, (offsetY + static_cast<int>(point[0].Y)) << 4, z);
            Packet[PacketSize + 4] = colour | static_cast<unsigned long>(static_cast<int>(alpha * sun->Alphas[i + 1].Edge * sun->Alphas[i].Centre * 128.0f)) << 24;
            Packet[PacketSize + 5] = GS_XYZ((offsetX + static_cast<int>(point[1].X)) << 4, (offsetY + static_cast<int>(point[1].Y)) << 4, z);
            PacketSize += 6;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EA408", __tf17cPS2LensFXObjNode);
