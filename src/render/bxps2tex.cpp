#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "util/menu.h"
#include "main/game.h"
#endif
#include "math/eamath.h"
#include "math.h"
#include "render/bxps2tex.h"
#include "render/ps2drawstateman.h"
#include "render/gsregs.h"
#include "render/dmautil.h"
#include "string.h"
#include "sort.h"
#include "eekernel.h"
#include "memmove.h"
#include "bx/bxutil.h"
#include "realmem.h"

int libc__strncmp(const char* a, const char* b, int length);

#define LN_2 0.6931472f

// Descriptive name: starts a packet that writes count GS registers. Their values and numbers follow from p[5]. vifCode is
// what the VIF does first.
#define BEGIN_REGISTER_PACKET(p, count, vifCode) \
    *(p)++ = DMA_CNT((count) + 2); \
    (p)[0] = 0; \
    (p)[1] = VIF_CODES(0, vifCode); \
    (p)[2] = VIF_CODES(0, VIF_DIRECT((count) + 1)); \
    (p)[3] = SCE_GIF_SET_TAG(count, 1, 0, 0, SCE_GIF_PACKED, 1); \
    (p)[4] = GIF_ADDRESS_DATA

// Descriptive name: a packet that writes one GS register.
#define ADD_REGISTER_PACKET(packet, value, reg) \
    { \
        unsigned long* p = packet; \
        BEGIN_REGISTER_PACKET(p, 1, 0); \
        p[5] = value; \
        p[6] = reg; \
        packet = p + 7; \
    }

// Descriptive name: a DMA tag with an address, alone in its quadword.
#define ADD_DMA_TAG(packet, tag) \
    { \
        unsigned long* p = packet; \
        *p++ = tag; \
        p[0] = 0; \
        packet = p + 1; \
    }

INCLUDE_ASM("render/bxps2tex", Init__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Init()
{
    NumTextures = 0;
    NumPalettes = 0;
    Textures = new ("mTexNodes", 0) tPS2TexEntry[0x200];
    BoundTexture1 = -1;
    BoundTexture2 = -1;
    LoadMemFlags = 0;
    NumLoadTextures = 0;
    NumLoadPalettes = 0;
    LoadTextures = 0;
    NumBlockSizes = 0;
    BlockMemory = 0;
    BlockSizes = 0;
    NumSlots = 0;
    Slots = 0;
    debug_printf("Init Tex Man\n");
    MipTextureHigh8 = -1;
    MipTexture8Bit = -1;
    MipTexture32Bit = -1;
    MipAddresses[0] = 0;
    MipAddresses[1] = 0;
    MipAddresses[2] = 0;
    NumViews = 1;
    UpdateLodSettings();
}
#endif

INCLUDE_ASM("render/bxps2tex", UpdateLodSettings__10cPS2TexMan);
#ifdef SKIP_ASM
// The course has a pair of settings for one player and another for more: a distance, and the shift L. TEX1's K is -log2 of the
// distance, shifted by L, with four fraction bits. The match needs the bias in a variable.
void cPS2TexMan::UpdateLodSettings()
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game && game->CourseConf && game->CourseConf->HasMipSettings) {
        float bias;
        if (game->NumViews == 1) {
            LodLCM = 0;
            LodL = game->CourseConf->MipShift;
            bias = -(logf(game->CourseConf->MipDistance) / LN_2 * (1 << LodL));
            LodK = EA::Math::floatToInt(bias * 16.0f);
        } else {
            LodLCM = 0;
            LodL = game->CourseConf->SplitMipShift;
            bias = -(logf(game->CourseConf->SplitMipDistance) / LN_2 * (1 << LodL));
            LodK = EA::Math::floatToInt(bias * 16.0f);
        }
    } else {
        LodLCM = 1;
        LodL = 0;
        LodK = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", Purge__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Purge()
{
    if (NumBlockSizes) {
        BlockMemory = 0;
        BlockSizes = 0;
        Blocks = 0;
        NumBlockSizes = 0;
        NumBlocks = 0;
    }
    MipTextureHigh8 = -1;
    MipTexture8Bit = -1;
    MipTexture32Bit = -1;
    MipAddresses[0] = 0;
    MipAddresses[1] = 0;
    MipAddresses[2] = 0;
    if (Slots) {
        Slots = 0;
    }
    if (Textures) {
        delete[] Textures;
        Textures = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", AddTexture__10cPS2TexManPCcUiUiUiiT1T1i14eGMTexLockType);
#ifdef SKIP_ASM
// Descriptive name: the power of two a texture size is, or -1 (only sizes up to 512 are valid).
static inline int sizeLog2(int size)
{
    for (int i = 0, bit = 1; i < 10; i++, bit <<= 1) {
        if (size == bit) {
            return i;
        }
    }
    return -1;
}

int cPS2TexMan::AddTexture(const char* data, unsigned int width, unsigned int height, unsigned int mipLevels,
                           int texelFormat, const char* name, const char* clut, int clutFormat, eGMTexLockType lockType)
{
    int lcm = 1;
    int l = 0;
    eGMTexLockType kind = GM_TEXTYPE_LOCKED8H;
    int k = 0;
    if (libc__strncmp(name, "wrld", 4) == 0) {
        kind = GM_TEXTYPE_DYNAMIC;
        lcm = LodLCM;
        l = LodL;
        k = LodK;
    } else if (libc__strncmp(name, "plr", 3) == 0) {
        kind = GM_TEXTYPE_LOCKED;
        lcm = LodLCM;
        l = LodL;
        k = LodK;
    }
    if (lockType) {
        NumLockedTextures++;
    }
    switch (texelFormat) {
    case GM_TEXEL_ARGB8888: {
        strncpy(LoadTextures[NumLoadTextures].Name, name, 8);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 4;
        int units = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = SCE_GS_PSMCT32;
        LoadTextures[NumLoadTextures].Kind = kind;
        LoadTextures[NumLoadTextures].LodLCM = lcm;
        LoadTextures[NumLoadTextures].LodL = l;
        LoadTextures[NumLoadTextures].LodK = k;
        LoadTextures[NumLoadTextures].LockType = lockType;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = MIP_NONE;
        LoadTextures[NumLoadTextures].Swizzled = false;
        LoadTextures[NumLoadTextures].Size = units;
        LoadTextures[NumLoadTextures].DataMemory = new (name, LoadMemFlags) char[size + 0x7F];
        LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
            (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].DataMemory) + 0x7F) & ~0x7F);
        MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case GM_TEXEL_ARGB1555: {
        strncpy(LoadTextures[NumLoadTextures].Name, name, 8);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 2;
        int units = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = SCE_GS_PSMCT16;
        LoadTextures[NumLoadTextures].Kind = kind;
        LoadTextures[NumLoadTextures].LodLCM = lcm;
        LoadTextures[NumLoadTextures].LodL = l;
        LoadTextures[NumLoadTextures].LodK = k;
        LoadTextures[NumLoadTextures].LockType = lockType;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = MIP_NONE;
        LoadTextures[NumLoadTextures].Swizzled = false;
        LoadTextures[NumLoadTextures].Size = units;
        LoadTextures[NumLoadTextures].DataMemory = new (name, LoadMemFlags) char[size + 0x7F];
        LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
            (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].DataMemory) + 0x7F) & ~0x7F);
        MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case GM_TEXEL_INDEX8:
        if (clutFormat == GM_CLUT_ARGB8888) {
            strncpy(LoadTextures[NumLoadTextures].Name, name, 8);
            LoadTextures[NumLoadTextures].Width = width;
            LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
            LoadTextures[NumLoadTextures].Height = height;
            LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
            int size = width * height;
            int units = (size + 0xFF) / 256;
            LoadTextures[NumLoadTextures].TexelFormat = SCE_GS_PSMT8;
            LoadTextures[NumLoadTextures].Kind = kind;
            LoadTextures[NumLoadTextures].LodLCM = lcm;
            LoadTextures[NumLoadTextures].LodL = l;
            LoadTextures[NumLoadTextures].LodK = k;
            LoadTextures[NumLoadTextures].LockType = lockType;
            LoadTextures[NumLoadTextures].NumMipLevels = 0;
            LoadTextures[NumLoadTextures].MipKind = MIP_NONE;
            LoadTextures[NumLoadTextures].Swizzled = false;
            LoadTextures[NumLoadTextures].Size = units;
            LoadTextures[NumLoadTextures].DataMemory = new (name, LoadMemFlags) char[size + 0x7F];
            LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
                (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].DataMemory) + 0x7F) & ~0x7F);
            MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
            LoadTextures[NumLoadTextures].PaletteMemory = new (name, LoadMemFlags) char[0x47F];
            LoadTextures[NumLoadTextures].Palette = reinterpret_cast<char*>(
                (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].PaletteMemory) + 0x7F) & ~0x7F);
            char* to = LoadTextures[NumLoadTextures].Palette;
            const char* from = clut;
            for (int i = 0; i < 8; i++) {
                MEM_copy(to, from, 0x20);
                MEM_copy(to + 0x20, from + 0x40, 0x20);
                MEM_copy(to + 0x40, from + 0x20, 0x20);
                MEM_copy(to + 0x60, from + 0x60, 0x20);
                from += 0x80;
                to += 0x80;
            }
            NumLoadPalettes++;
        }
        break;
    }
    int id = NumLoadTextures;
    NumLoadTextures = id + 1;
    return id;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddLockedFrameTexture__10cPS2TexManiii);
#ifdef SKIP_ASM
int cPS2TexMan::AddLockedFrameTexture(int width, int height, int texelFormat)
{
    switch (texelFormat) {
    case GM_TEXEL_ARGB1555: {
        strncpy(LoadTextures[NumLoadTextures].Name, "LOCK", 5);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 2;
        int units = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = SCE_GS_PSMCT16;
        LoadTextures[NumLoadTextures].Kind = GM_TEXTYPE_LOCKED8H;
        LoadTextures[NumLoadTextures].LodLCM = 1;
        LoadTextures[NumLoadTextures].LodL = 0;
        LoadTextures[NumLoadTextures].LodK = 0;
        LoadTextures[NumLoadTextures].Size = 0;
        LoadTextures[NumLoadTextures].LockType = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = MIP_NONE;
        LoadTextures[NumLoadTextures].Swizzled = false;
        LoadTextures[NumLoadTextures].Size += units;
        LoadTextures[NumLoadTextures].DataMemory = 0;
        LoadTextures[NumLoadTextures].Data = 0;
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case GM_TEXEL_ARGB8888: {
        strncpy(LoadTextures[NumLoadTextures].Name, "LOCK", 5);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 4;
        int units = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = SCE_GS_PSMCT32;
        LoadTextures[NumLoadTextures].Kind = GM_TEXTYPE_LOCKED8H;
        LoadTextures[NumLoadTextures].LodLCM = 1;
        LoadTextures[NumLoadTextures].LodL = 0;
        LoadTextures[NumLoadTextures].LodK = 0;
        LoadTextures[NumLoadTextures].Size = 0;
        LoadTextures[NumLoadTextures].LockType = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = MIP_NONE;
        LoadTextures[NumLoadTextures].Swizzled = false;
        LoadTextures[NumLoadTextures].Size += units;
        LoadTextures[NumLoadTextures].DataMemory = 0;
        LoadTextures[NumLoadTextures].Data = 0;
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    }
    int id = NumLoadTextures;
    NumLoadTextures = id + 1;
    NumLockedTextures++;
    return id;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddFrameTargetPacket__10cPS2TexManiRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::AddFrameTargetPacket(int textureId, unsigned long*& packet)
{
    unsigned long* p = packet;
    tPS2TexEntry* texture = &Textures[textureId];
    tPS2TexBlock* block = &Blocks[texture->Block];
    BEGIN_REGISTER_PACKET(p, 3, VIF_FLUSHA);
    p[5] = SCE_GS_SET_FRAME(block->Address >> 5, texture->Width >> 6, texture->TexelFormat, 0);
    p[6] = SCE_GS_FRAME_1;
    p[7] = SCE_GS_SET_SCISSOR(0, texture->Width - 1, 0, texture->Height - 1);
    p[8] = SCE_GS_SCISSOR_1;
    p[9] = SCE_GS_SET_XYOFFSET((0x800 - (texture->Width >> 1)) << 4, (0x800 - (texture->Height >> 1)) << 4);
    p[10] = SCE_GS_XYOFFSET_1;
    packet = p + 11;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddClearPacket__10cPS2TexManiRC5tARGBRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::AddClearPacket(int textureId, const tARGB& colour, unsigned long*& packet)
{
    unsigned long* p = packet;
    tPS2TexEntry* texture = &Textures[textureId];
    union {
        float f;
        int i;
    } q;
    *p++ = DMA_CNT(6);
    p[0] = 0;
    p[1] = 0;
    p[2] = VIF_CODES(0, VIF_DIRECT(5));
    p[3] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 4); // a sprite: PRIM, RGBAQ and two corners
    p[4] = 0x5510;
    p[5] = 0x10E;
    int r = EA::Math::floatToInt(colour.R * 128.0f);
    q.f = 1.0f;
    int b = EA::Math::floatToInt(colour.B * 128.0f);
    int g = EA::Math::floatToInt(colour.G * 128.0f);
    int a = EA::Math::floatToInt(colour.A * 128.0f);
    p[6] = SCE_GS_SET_RGBAQ(r, g, b, a, q.i);
    p[7] = SCE_GS_SET_XYZ((0x800 - (texture->Width >> 1)) << 4, (0x800 - (texture->Height >> 1)) << 4, 1);
    p[8] = SCE_GS_SET_XYZ(((texture->Width >> 1) + 0x801) << 4, ((texture->Height >> 1) + 0x801) << 4, 1);
    p[9] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[10] = GIF_ADDRESS_DATA;
    p[11] = SCE_GS_SET_SCISSOR(1, texture->Width - 2, 1, texture->Height - 2);
    p[12] = SCE_GS_SCISSOR_1;
    packet = p + 13;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetNewTextureData__10cPS2TexManPCcT1i);
#ifdef SKIP_ASM
void cPS2TexMan::SetNewTextureData(const char* data, const char* clut, int textureId)
{
    switch (Textures[textureId].TexelFormat) {
    case SCE_GS_PSMCT32:
        MEM_copy(Textures[textureId].Data, data, Textures[textureId].Width * Textures[textureId].Height * 4);
        break;
    case SCE_GS_PSMCT16:
        MEM_copy(Textures[textureId].Data, data, Textures[textureId].Width * Textures[textureId].Height * 2);
        break;
    case SCE_GS_PSMT8:
        if (Textures[textureId].Swizzled) {
            Swizzle8(Textures[textureId].Width, Textures[textureId].Height, const_cast<char*>(data),
                    Textures[textureId].Data);
        } else {
            MEM_copy(Textures[textureId].Data, data, Textures[textureId].Width * Textures[textureId].Height);
        }
        break;
    }
    if (BoundTexture1 == textureId) {
        BoundTexture1 = -1;
    }
    if (Blocks) {
        int block = Textures[textureId].Block;
        if (block > 0) {
            Blocks[block].Texture = -1;
            Textures[textureId].Block = -1;
        }
    }
    if (Textures[textureId].TexelFormat == SCE_GS_PSMT8) {
        const char* src = clut;
        char* dst = Textures[textureId].Palette;
        for (int n = 7; n >= 0; n--) {
            MEM_copy(dst, src, 0x20);
            MEM_copy(dst + 0x20, src + 0x40, 0x20);
            MEM_copy(dst + 0x40, src + 0x20, 0x20);
            MEM_copy(dst + 0x60, src + 0x60, 0x20);
            src += 0x80;
            dst += 0x80;
        }
        if (Slots) {
            if (Textures[textureId].Slot >= 0) {
                Slots[Textures[textureId].Slot].Texture = -1;
                Textures[textureId].Slot = -1;
            }
        }
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", layOutMemory__10cPS2TexManiiii);
#ifdef SKIP_ASM
// Descriptive name: room for the block sizes and the blocks.
static char gTexPoolMemory[0x2000];
// Descriptive name: room for the palette slots.
static tPS2TexSlot gTexSlotList[MAX_TEXTURE_SLOTS];

// Divides the GS memory up among the textures and uploads the locked ones. The memory is size units of 256 bytes from start
// on. The 24 bit buffers from high8Start on don't use their high 8 bits, so 8 bit textures go there.
void cPS2TexMan::layOutMemory(int start, int size, int high8Start, int high8Size)
{
    if (LoadTextures) {
        NumTextures = NumLoadTextures;
        NumPalettes = NumLoadPalettes;
        MEM_copy(Textures, LoadTextures, NumLoadTextures * sizeof(tPS2TexEntry));
        if (LoadTextures) {
            delete[] LoadTextures;
        }
        LoadTextures = 0;
        NumLoadTextures = 0;
        NumLoadPalettes = 0;
    }
    if (NumTextures == 0) {
        return;
    }
    if (cAppMan::TheAppMan->Game == 0) {
        MipTextureHigh8 = -1;
        MipTexture8Bit = -1;
        MipTexture32Bit = -1;
        MipAddresses[0] = 0;
        MipAddresses[1] = 0;
        MipAddresses[2] = 0;
    }
    if (NumBlockSizes) {
        BlockMemory = 0;
        BlockSizes = 0;
        Blocks = 0;
        NumBlockSizes = 0;
        NumBlocks = 0;
    }
    if (Slots) {
        Slots = 0;
    }
    int available;
    int slotAddress;
    tPS2TexBucket* buckets = new ("Buckets", MEMF_FROMTOP) tPS2TexBucket[NumTextures];
    int numBuckets = 0;
    int used = 0;
    int slotSize = NumPalettes * 4;
    if (NumPalettes < MAX_TEXTURE_SLOTS) {
        NumSlots = NumPalettes;
    } else {
        NumSlots = MAX_TEXTURE_SLOTS;
        slotSize = NumSlots * 4;
    }
    available = size - slotSize;
    slotAddress = start + available;
    debug_printf("uploading textures\n");

    // One bucket per texture size and set of flags, smallest size first.
    for (int i = 0; i < NumTextures; i++) {
        Textures[i].Block = -1;
        Textures[i].Slot = -1;
        Textures[i].Priority = 0.0f;
        used += Textures[i].Size;
        int j = 0;
        while (1) {
            if (Textures[i].Size < buckets[j].Size || j == numBuckets) {
                MEM_move(&buckets[j + 1], &buckets[j], (numBuckets - j) * sizeof(tPS2TexBucket));
                buckets[j].Size = Textures[i].Size;
                buckets[j].Flags = 0;
                if (Textures[i].LockType == GM_TEXTYPE_LOCKED) {
                    buckets[j].Flags = BUCKET_LOCKED | BUCKET_RIDER;
                } else if (Textures[i].LockType == GM_TEXTYPE_WINDOW) {
                    buckets[j].Flags = BUCKET_TARGET;
                } else if (Textures[i].LockType == GM_TEXTYPE_LOCKED8H) {
                    buckets[j].Flags = BUCKET_LOCKED_HIGH8;
                }
                if (Textures[i].TexelFormat == SCE_GS_PSMT8) {
                    buckets[j].Flags |= BUCKET_8BIT;
                }
                if (Textures[i].TexelFormat == SCE_GS_PSMT8H) {
                    Textures[i].TexelFormat = SCE_GS_PSMT8;
                    buckets[j].Flags |= BUCKET_8BIT;
                }
                if (Textures[i].Kind == GM_TEXTYPE_LOCKED) {
                    buckets[j].Flags |= BUCKET_RIDER;
                }
                buckets[j].NumBlocks = buckets[j].NumTextures = 1;
                numBuckets++;
                break;
            } else {
                int flags = 0;
                if (Textures[i].LockType == GM_TEXTYPE_LOCKED) {
                    flags = BUCKET_LOCKED | BUCKET_RIDER;
                } else if (Textures[i].LockType == GM_TEXTYPE_WINDOW) {
                    flags = BUCKET_TARGET;
                } else if (Textures[i].LockType == GM_TEXTYPE_LOCKED8H) {
                    flags = BUCKET_LOCKED_HIGH8;
                }
                if (Textures[i].TexelFormat == SCE_GS_PSMT8) {
                    flags |= BUCKET_8BIT;
                }
                if (Textures[i].TexelFormat == SCE_GS_PSMT8H) {
                    Textures[i].TexelFormat = SCE_GS_PSMT8;
                    flags |= BUCKET_8BIT;
                }
                if (Textures[i].Kind == GM_TEXTYPE_LOCKED) {
                    flags |= BUCKET_RIDER;
                }
                if (Textures[i].Size == buckets[j].Size && flags == buckets[j].Flags) {
                    buckets[j].NumTextures++;
                    buckets[j].NumBlocks++;
                    break;
                }
            }
            j++;
        }
    }

    // The high 8 bits of 32 bit buffers hold 8 bit textures: the locked ones first, then whole buckets, then parts.
    if (high8Size) {
        int left = static_cast<unsigned int>(high8Size) / 4;
        int high8 = left;
        for (int i = 0; i < numBuckets; i++) {
            if ((buckets[i].Flags & (BUCKET_LOCKED_HIGH8 | BUCKET_8BIT | BUCKET_IN_HIGH8 | BUCKET_RIDER)) ==
                (BUCKET_LOCKED_HIGH8 | BUCKET_8BIT)) {
                int size = buckets[i].NumTextures * buckets[i].Size;
                if (size < left) {
                    left -= size;
                    buckets[i].Flags |= BUCKET_IN_HIGH8;
                    debug_printf("Assigning locked high8 to high8 area\n");
                }
            }
        }
        for (int i = 0; i < numBuckets; i++) {
            if ((buckets[i].Flags & (BUCKET_8BIT | BUCKET_IN_HIGH8 | BUCKET_RIDER)) == BUCKET_8BIT) {
                int size = buckets[i].NumTextures * buckets[i].Size;
                if (size < left) {
                    left -= size;
                    buckets[i].Flags |= BUCKET_IN_HIGH8;
                }
            }
        }
        for (int i = 0; i < numBuckets && left; i++) {
            if ((buckets[i].Flags & (BUCKET_8BIT | BUCKET_IN_HIGH8 | BUCKET_RIDER)) == BUCKET_8BIT) {
                int count = left / buckets[i].Size;
                int size = count * buckets[i].Size;
                if (count > 0) {
                    left -= size;
                    buckets[numBuckets] = buckets[i];
                    buckets[numBuckets].NumTextures = count;
                    buckets[numBuckets].NumBlocks = count;
                    buckets[numBuckets].Flags |= BUCKET_IN_HIGH8;
                    numBuckets++;
                    buckets[i].NumTextures -= count;
                    buckets[i].NumBlocks -= count;
                }
            }
        }
        left = high8 - left;
        used -= left;
    }

    // Joins the ordinary buckets of the same size.
    for (int i = 0; i < numBuckets; i++) {
        if (!(buckets[i].Flags & BUCKET_FIXED) && buckets[i].NumTextures) {
            int found;
            do {
                found = -1;
                for (int j = 0; j < numBuckets; j++) {
                    if (i != j && !(buckets[j].Flags & BUCKET_FIXED) && buckets[j].Size == buckets[i].Size) {
                        found = j;
                        buckets[i].NumTextures += buckets[j].NumTextures;
                        buckets[i].NumBlocks += buckets[j].NumBlocks;
                        buckets[j].NumTextures = 0;
                        buckets[j].NumBlocks = 0;
                        break;
                    }
                }
                if (found >= 0) {
                    MEM_copy(&buckets[found], &buckets[found + 1], (numBuckets - (found + 1)) * sizeof(tPS2TexBucket));
                    numBuckets--;
                }
            } while (found >= 0);
        }
    }

    // Takes blocks away until they fit, each time where the textures that share blocks stay the fewest.
    while (used > available) {
        int best = -1;
        float bestShare = 0.0f;
        int last = numBuckets - (buckets[numBuckets - 1].NumBlocks == 1);
        for (int i = 0; i < last; i++) {
            if (buckets[i].NumBlocks > 1 && !(buckets[i].Flags & BUCKET_FIXED)) {
                int missing = 0;
                float share = 0.0f;
                for (int j = 0; j < numBuckets; j++) {
                    int blocks = buckets[j].NumBlocks - (i == j);
                    missing += buckets[j].NumTextures - blocks;
                    if (blocks) {
                        share += static_cast<float>(missing) / static_cast<float>(blocks);
                    }
                }
                if (best < 0 || share < bestShare) {
                    best = i;
                    bestShare = share;
                }
            }
        }
        buckets[best].NumBlocks--;
        used -= buckets[best].Size;
    }

    // Gives blocks back while there is room.
    bool done;
    do {
        done = true;
        for (int i = 0; i < numBuckets && buckets[i].Size < available - used; i++) {
            if (buckets[i].NumBlocks < buckets[i].NumTextures) {
                buckets[i].NumBlocks++;
                used += buckets[i].Size;
                done = false;
            }
        }
    } while (!done);

    // Moves the special buckets to the front.
    int numSpecial = 0;
    for (int i = 0; i < numBuckets; i++) {
        if (buckets[i].Flags & BUCKET_FIXED) {
            if (i > 0 && numSpecial < i) {
                tPS2TexBucket bucket = buckets[i];
                MEM_move(&buckets[1], &buckets[0], i * sizeof(tPS2TexBucket));
                buckets[0] = bucket;
            }
            numSpecial++;
        }
    }
    NumFixedBlockSizes = numSpecial;
    NumBlocks = 0;
    int i;
    int j;
    for (i = 0; i < numBuckets; i++) {
        NumBlocks += buckets[i].NumBlocks;
    }

    // Lays out the block sizes and, behind them, the blocks.
    char* memory = gTexPoolMemory;
    BlockMemory = reinterpret_cast<int>(memory);
    BlockSizes = reinterpret_cast<tPS2TexBlockSize*>(memory);
    NumBlockSizes = numBuckets;
    memory += numBuckets * sizeof(tPS2TexBlockSize);
    Blocks = reinterpret_cast<tPS2TexBlock*>(memory);
    int index = 0;
    for (i = 0; i < NumBlockSizes; i++) {
        BlockSizes[i].Size = buckets[i].Size;
        BlockSizes[i].Count = buckets[i].NumBlocks;
        BlockSizes[i].Flags = 0;
        if (buckets[i].Flags & BUCKET_IN_HIGH8) {
            BlockSizes[i].Flags = BLOCKS_IN_HIGH8;
        }
        if (buckets[i].Flags & BUCKET_LOCKED) {
            BlockSizes[i].Flags |= BLOCKS_LOCKED;
        } else if (buckets[i].Flags & BUCKET_LOCKED_HIGH8) {
            BlockSizes[i].Flags |= BLOCKS_LOCKED_HIGH8;
        } else if (buckets[i].Flags & BUCKET_TARGET) {
            BlockSizes[i].Flags |= BLOCKS_TARGET;
        }
        BlockSizes[i].Unknown10 = BlockSizes[i].Unknown0C = BlockSizes[i].First = &Blocks[index];
        tPS2TexBlock* first = BlockSizes[i].First;
        for (j = 0; j < BlockSizes[i].Count; j++) {
            first[j].Address = -1;
            first[j].Texture = -1;
            first[j].Index = index++;
            if (j == 0) {
                first[0].Previous = 0;
            } else {
                first[j].Previous = &first[j - 1];
            }
            if (j == BlockSizes[i].Count - 1) {
                first[j].Next = 0;
            } else {
                first[j].Next = &first[j + 1];
            }
        }
    }

    // Gives the blocks their addresses.
    int address = high8Start;
    for (i = 0; i < NumBlockSizes; i++) {
        if (BlockSizes[i].Flags & BLOCKS_IN_HIGH8) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size * 4;
            }
        }
    }
    address = start;
    for (i = 0; i < NumBlockSizes; i++) {
        if (BlockSizes[i].Flags & BLOCKS_TARGET) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }
    for (i = 0; i < NumBlockSizes; i++) {
        if (BlockSizes[i].Flags & BLOCKS_LOCKED) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }
    for (i = 0; i < NumBlockSizes; i++) {
        if (!(BlockSizes[i].Flags & (BLOCKS_IN_HIGH8 | BLOCKS_LOCKED | BLOCKS_LOCKED_HIGH8 | BLOCKS_TARGET))) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }

    while (!cAppMan::TheAppMan->GraphicsMan->IsRenderIdle()) {
    }

    // Uploads the locked textures, and as many of the others as fit into the high 8 bits.
    int numLocked = NumLockedTextures;
    for (i = 0; i < NumBlockSizes; i++) {
        if ((BlockSizes[i].Flags & (BLOCKS_IN_HIGH8 | BLOCKS_LOCKED_HIGH8)) == (BLOCKS_IN_HIGH8 | BLOCKS_LOCKED_HIGH8)) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                for (j = 0; j < NumTextures; j++) {
                    if (Textures[j].Block < 0 && Textures[j].Size == BlockSizes[i].Size &&
                        Textures[j].TexelFormat == SCE_GS_PSMT8 && Textures[j].LockType == GM_TEXTYPE_LOCKED8H) {
                        block->Texture = j;
                        Textures[j].Block = block->Index;
                        Textures[j].TexelFormat = SCE_GS_PSMT8H;
                        UploadImage(j, block->Address);
                        numLocked--;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < NumBlockSizes; i++) {
        if ((BlockSizes[i].Flags & (BLOCKS_IN_HIGH8 | BLOCKS_LOCKED_HIGH8)) == BLOCKS_IN_HIGH8) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                for (j = 0; j < NumTextures; j++) {
                    if (Textures[j].Block < 0 && Textures[j].Size == BlockSizes[i].Size &&
                        Textures[j].TexelFormat == SCE_GS_PSMT8 && Textures[j].LockType == GM_TEXTYPE_DYNAMIC &&
                        Textures[j].Kind != GM_TEXTYPE_LOCKED) {
                        block->Texture = j;
                        Textures[j].Block = block->Index;
                        Textures[j].TexelFormat = SCE_GS_PSMT8H;
                        UploadImage(j, block->Address);
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < NumTextures && numLocked; i++) {
        if (Textures[i].LockType == GM_TEXTYPE_WINDOW) {
            bool found = false;
            for (j = 0; j < NumBlockSizes && !found; j++) {
                if ((BlockSizes[j].Flags & BLOCKS_TARGET) && BlockSizes[j].Size == Textures[i].Size) {
                    for (tPS2TexBlock* block = BlockSizes[j].First; block; block = block->Next) {
                        if (block->Texture < 0) {
                            block->Texture = i;
                            Textures[i].Block = block->Index;
                            found = true;
                            break;
                        }
                    }
                }
            }
            numLocked--;
        }
        if (Textures[i].LockType == GM_TEXTYPE_LOCKED) {
            bool found = false;
            for (j = 0; j < NumBlockSizes && !found; j++) {
                if ((BlockSizes[j].Flags & BLOCKS_LOCKED) && BlockSizes[j].Size == Textures[i].Size) {
                    for (tPS2TexBlock* block = BlockSizes[j].First; block; block = block->Next) {
                        if (block->Texture < 0) {
                            block->Texture = i;
                            Textures[i].Block = block->Index;
                            found = true;
                            UploadImage(i, block->Address);
                            break;
                        }
                    }
                }
            }
            numLocked--;
        }
    }

    Slots = gTexSlotList;
    address = slotAddress;
    for (int i = 0; i < NumSlots; i++) {
        Slots[i].Address = address;
        Slots[i].Size = 4;
        Slots[i].Texture = -1;
        address += 4;
    }
    UpdateLodSettings();
    for (int i = 0; i < NumTextures; i++) {
        switch (Textures[i].Kind) {
        case GM_TEXTYPE_DYNAMIC:
        case GM_TEXTYPE_LOCKED:
            Textures[i].LodLCM = LodLCM;
            Textures[i].LodL = LodL;
            Textures[i].LodK = LodK;
            break;
        case GM_TEXTYPE_LOCKED8H:
            Textures[i].LodLCM = 1;
            Textures[i].LodK = 0;
            break;
        }
    }
    if (cAppMan::TheAppMan->Game) {
        if (MipTextureHigh8 >= 0) {
            tPS2TexEntry* texture = &Textures[MipTextureHigh8];
            tPS2TexBlock* block = &Blocks[texture->Block];
            int width = texture->Width >> 6;
            MipAddresses[0] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        if (MipTexture8Bit >= 0) {
            tPS2TexEntry* texture = &Textures[MipTexture8Bit];
            tPS2TexBlock* block = &Blocks[texture->Block];
            int width = texture->Width >> 6;
            MipAddresses[1] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        if (MipTexture32Bit >= 0) {
            tPS2TexEntry* texture = &Textures[MipTexture32Bit];
            tPS2TexBlock* block = &Blocks[texture->Block];
            int width = texture->Width >> 6;
            MipAddresses[2] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        for (int i = 0; i < NumTextures; i++) {
            switch (Textures[i].Kind) {
            case GM_TEXTYPE_DYNAMIC:
            case GM_TEXTYPE_LOCKED:
                Textures[i].NumMipLevels = 1;
                switch (Textures[i].TexelFormat) {
                case SCE_GS_PSMT8:
                    Textures[i].MipKind = MIP_8BIT;
                    break;
                case SCE_GS_PSMCT32:
                    Textures[i].MipKind = MIP_32BIT;
                    break;
                case SCE_GS_PSMT8H:
                    Textures[i].MipKind = MIP_8BIT_HIGH;
                    break;
                }
                break;
            case GM_TEXTYPE_LOCKED8H:
                Textures[i].NumMipLevels = 0;
                break;
            }
        }
    }

    int largest = 0;
    for (int i = 0; i < NumTextures; i++) {
        if (Textures[i].TexelFormat == SCE_GS_PSMT8) {
            int size = Textures[i].Width * Textures[i].Height;
            if (largest < size) {
                largest = size;
            }
        }
    }
    if (largest) {
        char* buffer = static_cast<char*>(REAL__MEM_alloc("swizzle buffer", largest, MEMF_FROMTOP));
        for (int i = 0; i < NumTextures; i++) {
            tPS2TexEntry* texture = &Textures[i];
            if (texture->TexelFormat == SCE_GS_PSMT8) {
                texture->Swizzled = true;
                MEM_copy(buffer, texture->Data, texture->Width * texture->Height);
                Swizzle8(texture->Width, texture->Height, buffer, texture->Data);
            }
        }
        REAL__MEM_free(buffer);
    }
    if (buckets) {
        delete[] buckets;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", UpdateTextures__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::UpdateTextures()
{
    int i;
    for (i = 0; i < NumTextures; i++) {
        Textures[i].Priority = Textures[i].Priority * 0.8f;
    }
    bool changed = false;
    cGame* game = cAppMan::TheAppMan->Game;
    if (game && game->CourseConf) {
        int mode = game->NumViews;
        if (NumViews != mode) {
            NumViews = mode;
            changed = true;
        }
    }
    if (changed) {
        UpdateLodSettings();
        for (i = 0; i < NumTextures; i++) {
            switch (Textures[i].Kind) {
            case GM_TEXTYPE_DYNAMIC:
            case GM_TEXTYPE_LOCKED:
                Textures[i].LodLCM = LodLCM;
                Textures[i].LodL = LodL;
                Textures[i].LodK = LodK;
                break;
            case GM_TEXTYPE_LOCKED8H:
                Textures[i].LodLCM = 1;
                Textures[i].LodK = 0;
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", beginLoad__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::beginLoad(int flags)
{
    NumLoadTextures = 0;
    NumLoadPalettes = 0;
    NumLockedTextures = 0;
    LoadTextures = new ("mLoadTexNodes", flags ^ MEMF_FROMTOP) tPS2TexEntry[0x200];
    LoadMemFlags = flags;
}
#endif

INCLUDE_ASM("render/bxps2tex", freeTextures__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::freeTextures()
{
    for (int i = 0; i < NumTextures; i++) {
        if (Textures[i].DataMemory) {
            delete[] Textures[i].DataMemory;
            Textures[i].DataMemory = 0;
        }
        if (Textures[i].PaletteMemory) {
            delete[] Textures[i].PaletteMemory;
            Textures[i].PaletteMemory = 0;
        }
    }
    NumTextures = 0;
    NumPalettes = 0;
    if (NumBlockSizes) {
        BlockMemory = 0;
        BlockSizes = 0;
        Blocks = 0;
        NumBlockSizes = 0;
        NumBlocks = 0;
    }
    if (Slots) {
        Slots = 0;
    }
    NumSlots = 0;
    BoundTexture1 = -1;
    BoundTexture2 = -1;
    Slots = 0;
}
#endif

INCLUDE_ASM("render/bxps2tex", EvictBlock__10cPS2TexManii);
#ifdef SKIP_ASM
int cPS2TexMan::EvictBlock(int size, int skip)
{
    int best = -1;
    float bestPriority = 0.0f;
    for (int i = NumFixedBlockSizes; i < NumBlockSizes; i++) {
        tPS2TexBlockSize* blockSize = &BlockSizes[i];
        if (blockSize->Size == size || (blockSize->Size > size && blockSize->Count >= 2)) {
            for (tPS2TexBlock* block = blockSize->First; block; block = block->Next) {
                if (block->Texture < 0) {
                    return block->Index;
                }
                float priority = Textures[block->Texture].Priority * BlockSizes[i].Size;
                if (best < 0 || priority < bestPriority) {
                    if (block->Index != skip) {
                        best = block->Index;
                        bestPriority = priority;
                    }
                }
            }
        }
    }
    Textures[Blocks[best].Texture].Block = -1;
    Blocks[best].Texture = -1;
    return best;
}
#endif

INCLUDE_ASM("render/bxps2tex", EvictSlot__10cPS2TexMani);
#ifdef SKIP_ASM
int cPS2TexMan::EvictSlot(int skip)
{
    int best = -1;
    float bestPriority = 0.0f;
    for (int i = 0; i < NumSlots; i++) {
        int texture = Slots[i].Texture;
        if (texture < 0) {
            return i;
        }
        if (i != skip) {
            float priority = Textures[texture].Priority;
            if (best < 0 || priority < bestPriority) {
                bestPriority = priority;
                best = i;
            }
        }
    }
    Textures[Slots[best].Texture].Slot = -1;
    Slots[best].Texture = -1;
    return best;
}
#endif

INCLUDE_ASM("render/bxps2tex", EnsureResident__10cPS2TexManiiRPUl);
#ifdef SKIP_ASM
int cPS2TexMan::EnsureResident(int textureId, int slot, unsigned long*& packet)
{
    tPS2TexEntry* texture = &Textures[textureId];
    texture->Priority += 1.0f;
    int otherBlock;
    int otherSlot;
    if (slot == 1) {
        if (textureId == BoundTexture1) {
            return 0;
        }
        BoundTexture1 = textureId;
        if (BoundTexture2 >= 0) {
            otherBlock = Textures[BoundTexture2].Block;
            otherSlot = Textures[BoundTexture2].Slot;
        } else {
            otherBlock = -1;
            otherSlot = -1;
        }
    } else {
        if (textureId == BoundTexture2) {
            return 0;
        }
        BoundTexture2 = textureId;
        if (BoundTexture1 >= 0) {
            otherBlock = Textures[BoundTexture1].Block;
            otherSlot = Textures[BoundTexture1].Slot;
        } else {
            otherBlock = -1;
            otherSlot = -1;
        }
    }
    unsigned long* p = packet;
    *p++ = DMA_CNT(1);
    p[0] = 0;
    p[1] = VIF_CODES(0, VIF_FLUSH);
    p[2] = 0;
    packet = p + 3;
    int result = 1;
    if (texture->Block < 0) {
        result = 2;
        texture->Block = EvictBlock(texture->Size, otherBlock);
        Blocks[texture->Block].Texture = textureId;
        AddUploadPacket(textureId, packet, Blocks[texture->Block].Address);
    }
    int palette;
    switch (texture->TexelFormat) {
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        if (texture->Slot < 0) {
            texture->Slot = EvictSlot(otherSlot);
            Slots[texture->Slot].Texture = textureId;
            AddClutUploadPacket(textureId, packet, Slots[texture->Slot].Address);
        }
        palette = Slots[texture->Slot].Address;
        break;
    default:
        palette = 0;
        break;
    }
    if (texture->NumMipLevels) {
        unsigned long* p = packet;
        BEGIN_REGISTER_PACKET(p, 3, VIF_FLUSH);
        packet = p + 5;
    } else {
        unsigned long* p = packet;
        BEGIN_REGISTER_PACKET(p, 2, VIF_FLUSH);
        packet = p + 5;
    }
    unsigned long tex0;
    unsigned long tex1;
    unsigned long miptbp;
    if (slot == 1) {
        tex0 = SCE_GS_TEX0_1;
        tex1 = SCE_GS_TEX1_1;
        miptbp = SCE_GS_MIPTBP1_1;
    } else {
        tex0 = SCE_GS_TEX0_2;
        tex1 = SCE_GS_TEX1_2;
        miptbp = SCE_GS_MIPTBP1_2;
    }
    int width = texture->Width;
    if (width < 64) {
        width = 64;
    }
    unsigned long* q = packet;
    // Linear filtering, between the levels too.
    *q++ = SCE_GS_SET_TEX1(texture->LodLCM, texture->NumMipLevels, 1, 5, 0, texture->LodL, texture->LodK);
    q[0] = tex1;
    q[1] = SCE_GS_SET_TEX0(Blocks[texture->Block].Address, width / 64, texture->TexelFormat, texture->WidthLog2,
                           texture->HeightLog2, 1, 0, palette, SCE_GS_PSMCT32, 0, 0, 1);
    q[2] = tex0;
    packet = q + 3;
    if (texture->NumMipLevels) {
        q[3] = MipAddresses[texture->MipKind];
        q[4] = miptbp;
        packet = q + 5;
    }
    return result;
}
#endif

// Descriptive name: a doubleword of the scratchpad, the fast memory that this packet is built in.
static inline unsigned long& scratchpad(int index)
{
    return reinterpret_cast<unsigned long*>(0x70000000)[index];
}

INCLUDE_ASM("render/bxps2tex", UploadImage__10cPS2TexManii);
#ifdef SKIP_ASM
void cPS2TexMan::UploadImage(int textureId, int address)
{
    tPS2TexEntry* texture = &Textures[textureId];
    int bytes;
    switch (texture->TexelFormat) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
        bytes = 4;
        break;
    case SCE_GS_PSMCT16:
        bytes = 2;
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        bytes = 1;
        break;
    default:
        bytes = 0;
        break;
    }
    int width = texture->Width;
    int height = texture->Height;
    unsigned long format = texture->TexelFormat;
    int rowBlocks = width >> 6;
    if (rowBlocks <= 0) {
        rowBlocks = 1;
    }
    int quadwords = (width * bytes * height) >> 4;
    unsigned long bitblt = SCE_GS_SET_BITBLTBUF(0, 0, format, address, rowBlocks, format);
    unsigned long ref = DMA_REF(quadwords) | (static_cast<unsigned long>(reinterpret_cast<int>(texture->Data)) << 32);
    scratchpad(0) = DMA_CNT(6);
    scratchpad(1) = 0;
    scratchpad(2) = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
    scratchpad(3) = GIF_ADDRESS_DATA;
    scratchpad(4) = bitblt;
    scratchpad(5) = SCE_GS_BITBLTBUF;
    scratchpad(6) = 0;
    scratchpad(7) = SCE_GS_TRXPOS;
    scratchpad(8) = SCE_GS_SET_TRXREG(width, height);
    scratchpad(9) = SCE_GS_TRXREG;
    scratchpad(10) = 0;
    scratchpad(11) = SCE_GS_TRXDIR;
    scratchpad(12) = SCE_GIF_SET_TAG(quadwords, 0, 0, 0, SCE_GIF_IMAGE, 0);
    scratchpad(13) = 0;
    scratchpad(14) = ref;
    scratchpad(15) = 0;
    scratchpad(16) = DMA_END(2);
    scratchpad(17) = 0;
    scratchpad(18) = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    scratchpad(19) = GIF_ADDRESS_DATA;
    scratchpad(20) = 0;
    scratchpad(21) = SCE_GS_TEXFLUSH;
    FlushCache(0);
    sendGifChain(reinterpret_cast<void*>(0x70000000), 6);
}
#endif

INCLUDE_ASM("render/bxps2tex", AddUploadPacket__10cPS2TexManiRPUli);
#ifdef SKIP_ASM
void cPS2TexMan::AddUploadPacket(int textureId, unsigned long*& packet, int address)
{
    tPS2TexEntry* texture = &Textures[textureId];
    int format = texture->TexelFormat;
    int width = texture->Width;
    int height = texture->Height;
    int bytes;
    switch (format) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
        bytes = 4;
        break;
    case SCE_GS_PSMCT16:
        bytes = 2;
        break;
    case SCE_GS_PSMT8:
        format = 0;
        width >>= 1;
        height >>= 1;
        bytes = 4;
        break;
    default:
        bytes = 0;
        break;
    }
    int rowBlocks = width >> 6;
    if (rowBlocks <= 0) {
        rowBlocks = 1;
    }
    unsigned long* p = packet;
    *p++ = DMA_CNT(1);
    int quadwords = (width * bytes * height) >> 4;
    p[0] = 0;
    p[1] = 0;
    p[2] = VIF_CODES(0, VIF_DIRECT(quadwords + 6));
    p[3] = DMA_CNT(6);
    p[4] = 0;
    p[5] = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
    p[6] = GIF_ADDRESS_DATA;
    p[7] = SCE_GS_SET_BITBLTBUF(0, 0, format, address, rowBlocks, format);
    p[8] = SCE_GS_BITBLTBUF;
    p[9] = 0;
    p[10] = SCE_GS_TRXPOS;
    p[11] = SCE_GS_SET_TRXREG(width, height);
    p[12] = SCE_GS_TRXREG;
    p[13] = 0;
    p[14] = SCE_GS_TRXDIR;
    p[15] = SCE_GIF_SET_TAG(quadwords, 0, 0, 0, SCE_GIF_IMAGE, 0);
    p[16] = 0;
    p[17] = DMA_REF(quadwords) | (static_cast<unsigned long>(reinterpret_cast<int>(texture->Data)) << 32);
    p[18] = 0;
    p[19] = DMA_CNT(3);
    p[20] = 0;
    p[21] = 0;
    p[22] = VIF_CODES(0, VIF_DIRECT(2));
    p[23] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[24] = GIF_ADDRESS_DATA;
    p[25] = 0;
    p[26] = SCE_GS_TEXFLUSH;
    packet = p + 27;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddClutUploadPacket__10cPS2TexManiRPUli);
#ifdef SKIP_ASM
void cPS2TexMan::AddClutUploadPacket(int textureId, unsigned long*& packet, int address)
{
    unsigned long* p = packet;
    *p++ = DMA_CNT(7);
    p[2] = VIF_CODES(0, VIF_DIRECT(0x48));
    p[3] = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
    p[4] = GIF_ADDRESS_DATA;
    p[5] = SCE_GS_SET_BITBLTBUF(0, 0, 0, address, 1, SCE_GS_PSMCT32);
    p[6] = SCE_GS_BITBLTBUF;
    p[8] = SCE_GS_TRXPOS;
    p[9] = SCE_GS_SET_TRXREG(16, 16);
    p[10] = SCE_GS_TRXREG;
    p[12] = SCE_GS_TRXDIR;
    p[13] = SCE_GIF_SET_TAG(0x40, 0, 0, 0, SCE_GIF_IMAGE, 0);
    p[0] = 0;
    p[1] = 0;
    p[7] = 0;
    p[11] = 0;
    p[14] = 0;
    p[15] = DMA_TAG(DMA_REF(0x40), Textures[textureId].Palette);
    p[16] = 0;
    p[17] = DMA_CNT(2);
    p[18] = 0;
    p[19] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[20] = GIF_ADDRESS_DATA;
    p[21] = 0;
    p[22] = SCE_GS_TEXFLUSH;
    packet = p + 23;
}
#endif

INCLUDE_ASM("render/bxps2tex", Init__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::Init()
{
    NumTexStates = 0;
    TexStates = new ("Texture State Pool", 0) tTexStateNode[0x800];
    NumDrawStates = 0;
    DrawStates = new ("Draw State Pool", 0) tDrawStateNode[0x1000];
    Clear();
}
#endif

INCLUDE_ASM("render/bxps2tex", Purge__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::Purge()
{
    if (TexStates) {
        delete[] TexStates;
    }
    if (DrawStates) {
        delete[] DrawStates;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", Clear__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::Clear()
{
    NumTexStates = 0;
    NumDrawStates = 0;
    ClearBuckets();
    NumSorted = 0;
    CurrentTextureA = -1;
    CurrentTextureB = -1;
    CurrentTexStateValid = false;
    CurrentStateValid = false;
    CurrentDrawState = 0;
    SetDefaultState(&Current);
    NumViewStates = 0;
    CurrentViewState = -1;
    NumWindows = 0;
    CurrentWindow = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetDefaultState__16cPS2DrawStateManP13tPS2DrawState);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetDefaultState(tPS2DrawState* state)
{
    state->DrawLayer = 3;
    state->DepthTest = GM_DEPTHTEST_GEQUAL;
    state->AlphaTest = GM_ALPHATEST_GREATER;
    state->AlphaReference = 12;
    state->AlphaSort = GM_ALPHASORT_FIRST;
    state->AlphaSortKey = 0;
    state->Shader = SHADER_NONE;
    state->ShaderPacket = 0;
    state->DepthMask = 0;
    state->TextureClamp0 = GM_CLAMP_REPEAT;
    state->BlendMode0 = GM_BLEND_OPAQUE;
    state->FixAlpha0 = 0;
    state->TextureClamp1 = GM_CLAMP_REPEAT;
    state->BlendMode1 = GM_BLEND_OPAQUE;
    state->FixAlpha1 = 0;
}
#endif

INCLUDE_ASM("render/bxps2tex", ClearBuckets__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::ClearBuckets()
{
    for (int i = 511; i >= 0; i--) {
        Buckets[i] = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", SortDrawStates__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SortDrawStates()
{
    SORT_radix(NumSorted, SortKeys, SortTemp);
    for (int i = 0; i < NumSorted; i++) {
        int index = SortKeys[i] >> 16;
        SortKeys[i] = (index << 16) | (static_cast<unsigned int>(Sorted[index]->SortKey) >> 16);
    }
    SORT_radix(NumSorted, SortKeys, SortTemp);
}
#endif

INCLUDE_ASM("render/bxps2tex", SelectTexState__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SelectTexState()
{
    int key = CurrentTextureA > -1 ? CurrentTextureA : 0;
    int bucket = key % 512;
    tTexStateNode* first = Buckets[bucket];
    for (tTexStateNode* node = first; node != 0; node = node->Next) {
        if (hasTextures(node, CurrentTextureA, CurrentTextureB)) {
            CurrentTexState = node;
            CurrentTexStateValid = true;
            CurrentStateValid = false;
            return;
        }
    }
    tTexStateNode* added = &TexStates[NumTexStates++];
    added->Next = first;
    Buckets[bucket] = added;
    added->TextureA = CurrentTextureA;
    added->TextureB = CurrentTextureB;
    added->DrawStates = 0;
    CurrentTexState = added;
    CurrentTexStateValid = true;
    CurrentStateValid = false;
}
#endif

INCLUDE_ASM("render/bxps2tex", SelectDrawState__16cPS2DrawStateMani);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
// Makes the draw state node of the current state current: one already queued with the current textures, or a new one.
// A linked node (linked != 0) hangs off the last node instead of being sorted on its own.
void cPS2DrawStateMan::SelectDrawState(int linked)
{
    tDrawStateNode* last = CurrentDrawState;
    tDrawStateNode* first = CurrentTexState->DrawStates;
    for (tDrawStateNode* node = first; node != 0; node = node->Next) {
        if (node->ViewState == CurrentViewState && node->Window == CurrentWindow && node->Linked == 0 &&
            isSameDrawState(&node->State, &Current)) {
            CurrentDrawState = node;
            CurrentStateValid = true;
            return;
        }
    }
    tDrawStateNode* added = &DrawStates[NumDrawStates++];
    added->Next = first;
    CurrentTexState->DrawStates = added;
    added->State = Current;
    added->ViewState = CurrentViewState;
    added->Window = CurrentWindow;
    added->TexState = CurrentTexState;
    added->ChainStart = 0;
    added->ChainEnd = 0;
    added->Linked = linked;
    added->NextLinked = 0;
    CurrentDrawState = added;
    CurrentStateValid = true;
    if (linked && last) {
        last->NextLinked = added;
        last->Linked = 1;
    } else {
        added->SortKey = getSortKey();
        int index = NumSorted;
        SortKeys[index] = (index << 16) | (added->SortKey & 0xFFFF);
        Sorted[index] = added;
        NumSorted++;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", SetZBuffer__16cPS2DrawStateManii);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetZBuffer(int format, int page)
{
    ZBufferFormat = format;
    ZBufferPage = page;
}
#endif

INCLUDE_ASM("render/bxps2tex", SelectViewState__16cPS2DrawStateManPC8t4Matrix);
#ifdef SKIP_ASM
// Descriptive names: isSameVector and isSameMatrix.
static inline bool isSameVector(const t4Vector& a, const t4Vector& b)
{
    return a.Vector.X == b.Vector.X && a.Vector.Y == b.Vector.Y && a.Vector.Z == b.Vector.Z && a.Vector.W == b.Vector.W;
}

static inline bool isSameMatrix(const t4Matrix& a, const t4Matrix& b)
{
    return a.Rows[0].Vector.X == b.Rows[0].Vector.X && a.Rows[0].Vector.Y == b.Rows[0].Vector.Y &&
           a.Rows[0].Vector.Z == b.Rows[0].Vector.Z && a.Rows[0].Vector.W == b.Rows[0].Vector.W &&
           a.Rows[1].Vector.X == b.Rows[1].Vector.X && a.Rows[1].Vector.Y == b.Rows[1].Vector.Y &&
           a.Rows[1].Vector.Z == b.Rows[1].Vector.Z && a.Rows[1].Vector.W == b.Rows[1].Vector.W &&
           a.Rows[2].Vector.X == b.Rows[2].Vector.X && a.Rows[2].Vector.Y == b.Rows[2].Vector.Y &&
           a.Rows[2].Vector.Z == b.Rows[2].Vector.Z && a.Rows[2].Vector.W == b.Rows[2].Vector.W &&
           a.Rows[3].Vector.X == b.Rows[3].Vector.X && a.Rows[3].Vector.Y == b.Rows[3].Vector.Y &&
           a.Rows[3].Vector.Z == b.Rows[3].Vector.Z && a.Rows[3].Vector.W == b.Rows[3].Vector.W;
}

// Finds the cached view state with the same screen offset and scale, projection and clip matrix as the one given (the
// graphics manager's, read as a tDeferViewState) and makes it current, or adds a copy. There is no capacity check.
void cPS2DrawStateMan::SelectViewState(const t4Matrix* matrices)
{
    const tDeferViewState* in = reinterpret_cast<const tDeferViewState*>(matrices);
    CurrentViewState = -1;
    for (int i = 0; i < NumViewStates; i++) {
        if (isSameVector(ViewStates[i].ScreenOffset, in->ScreenOffset) &&
            isSameVector(ViewStates[i].ScreenScale, in->ScreenScale) &&
            isSameMatrix(ViewStates[i].ViewProj, in->ViewProj) &&
            isSameMatrix(ViewStates[i].WorldClip, in->WorldClip)) {
            CurrentViewState = i;
            break;
        }
    }
    if (CurrentViewState < 0) {
        ViewStates[NumViewStates].World = in->World;
        ViewStates[NumViewStates].View = in->View;
        ViewStates[NumViewStates].WorldView = in->WorldView;
        ViewStates[NumViewStates].GuardScale = in->GuardScale;
        ViewStates[NumViewStates].GuardOffset = in->GuardOffset;
        ViewStates[NumViewStates].ViewProj = in->ViewProj;
        ViewStates[NumViewStates].WorldClip = in->WorldClip;
        ViewStates[NumViewStates].ScreenScale = in->ScreenScale;
        ViewStates[NumViewStates].ScreenOffset = in->ScreenOffset;
        CurrentViewState = NumViewStates;
        NumViewStates++;
    }
    CurrentStateValid = false;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetScissor__16cPS2DrawStateManP11tWindowRect);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetScissor(tWindowRect* window)
{
    CurrentWindow = -1;
    for (int i = 0; i < NumWindows; i++) {
        if (Windows[i].X == window->X && Windows[i].Y == window->Y && Windows[i].W == window->W &&
            Windows[i].H == window->H) {
            CurrentWindow = i;
            break;
        }
    }
    if (CurrentWindow < 0) {
        int index = NumWindows;
        CurrentWindow = index;
        Windows[index].X = window->X;
        Windows[index].Y = window->Y;
        Windows[index].W = window->W;
        Windows[index].H = window->H;
        NumWindows++;
    }
    CurrentStateValid = false;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetTextures__16cPS2DrawStateManii);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetTextures(int a, int b)
{
    if (CurrentTextureA != a || CurrentTextureB != b) {
        CurrentTextureA = a;
        CurrentTextureB = b;
        CurrentTexStateValid = false;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", setState__16cPS2DrawStateManP13tPS2DrawState);
#ifdef SKIP_ASM
void cPS2DrawStateMan::setState(tPS2DrawState* state)
{
    if (state->AlphaSort != Current.AlphaSort) {
        Current.AlphaSort = state->AlphaSort;
        CurrentStateValid = false;
    }
    if (state->AlphaSortKey != Current.AlphaSortKey) {
        Current.AlphaSortKey = state->AlphaSortKey;
        CurrentStateValid = false;
    }
    if (state->DrawLayer != Current.DrawLayer) {
        Current.DrawLayer = state->DrawLayer;
        CurrentStateValid = false;
    }
    if (state->Shader != Current.Shader) {
        Current.Shader = state->Shader;
        CurrentStateValid = false;
    }
    if (state->ShaderPacket != Current.ShaderPacket) {
        Current.ShaderPacket = state->ShaderPacket;
        CurrentStateValid = false;
    }
    if (state->DepthMask != Current.DepthMask) {
        Current.DepthMask = state->DepthMask;
        CurrentStateValid = false;
    }
    if (state->DepthTest != Current.DepthTest) {
        Current.DepthTest = state->DepthTest;
        CurrentStateValid = false;
    }
    if (state->AlphaTest != Current.AlphaTest) {
        Current.AlphaTest = state->AlphaTest;
        CurrentStateValid = false;
    }
    if (state->AlphaReference != Current.AlphaReference) {
        Current.AlphaReference = state->AlphaReference;
        CurrentStateValid = false;
    }
    if (state->BlendMode0 != Current.BlendMode0) {
        Current.BlendMode0 = state->BlendMode0;
        CurrentStateValid = false;
    }
    if (state->TextureClamp0 != Current.TextureClamp0) {
        Current.TextureClamp0 = state->TextureClamp0;
        CurrentStateValid = false;
    }
    if (state->FixAlpha0 != Current.FixAlpha0) {
        Current.FixAlpha0 = state->FixAlpha0;
        CurrentStateValid = false;
    }
    if (state->BlendMode1 != Current.BlendMode1) {
        Current.BlendMode1 = state->BlendMode1;
        CurrentStateValid = false;
    }
    if (state->TextureClamp1 != Current.TextureClamp1) {
        Current.TextureClamp1 = state->TextureClamp1;
        CurrentStateValid = false;
    }
    if (state->FixAlpha1 != Current.FixAlpha1) {
        Current.FixAlpha1 = state->FixAlpha1;
        CurrentStateValid = false;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", SetStateAndTextures__16cPS2DrawStateManP13tPS2DrawState);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetStateAndTextures(tPS2DrawState* state)
{
    setState(state);
    SetTextures(state->Texture0, state->Texture1);
}
#endif

INCLUDE_ASM("render/bxps2tex", AddDMA__16cPS2DrawStateManPUlT1i);
#ifdef SKIP_ASM
void cPS2DrawStateMan::AddDMA(unsigned long* start, unsigned long* end, int linked)
{
    if (!CurrentTexStateValid) {
        SelectTexState();
    }
    if (!CurrentStateValid) {
        SelectDrawState(linked);
    }
    if (CurrentDrawState->ChainStart == 0) {
        CurrentDrawState->ChainStart = reinterpret_cast<int>(start);
        CurrentDrawState->ChainEnd = end;
    } else {
        unsigned long* tag = CurrentDrawState->ChainEnd;
        tag[0] = DMA_TAG(DMA_NEXT(0), start);
        tag[1] = 0;
        CurrentDrawState->ChainEnd = end;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", BuildChain__16cPS2DrawStateManRPUl);
#ifdef SKIP_ASM
unsigned long* cPS2DrawStateMan::BuildChain(unsigned long*& chain)
{
    tTexStateNode* texState = 0;
    cPS2TexMan* texMan = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->mTexMan;
    unsigned long* start = chain;
    CurrentViewState = -1;
    CurrentWindow = -1;
    SetDefaultState(&Current);
    WriteDrawState(chain);
    SortDrawStates();
    for (int i = 0; i < NumSorted; i++) {
        for (tDrawStateNode* node = Sorted[SortKeys[i] >> 16]; node; node = node->NextLinked) {
            if (texState != node->TexState) {
                texState = node->TexState;
                if (texState->TextureA >= 0) {
                    texMan->EnsureResident(texState->TextureA, 1, chain);
                }
                if (texState->TextureB >= 0) {
                    texMan->EnsureResident(texState->TextureB, 2, chain);
                }
            }
            SetupDrawState(node, node->ViewState, node->Window, chain);
            node->ChainEnd[0] = DMA_RET(0);
            node->ChainEnd[1] = 0;
            *chain++ = DMA_TAG_NUMBER(DMA_CALL(0), node->ChainStart);
            *chain++ = 0;
        }
    }
    cGame* game = cAppMan::TheAppMan->Game;
    if (game && game->isRunning()) {
        texMan->EnsureResident(cAppMan::TheAppMan->EffectsLoader->Textures[FXTEX_LENS], 1, chain);
    }
    *chain++ = DMA_END(0);
    *chain++ = 0;
    return start;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteDrawState__16cPS2DrawStateManRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteDrawState(unsigned long*& packet)
{
    tPS2DrawState state;
    SetDefaultState(&state);
    unsigned long* p = packet;
    *p++ = DMA_CNT(1);
    p[0] = 0;
    p[1] = 0;
    p[2] = VIF_CODES(0, VIF_FLUSHE);
    packet = p + 3;
    WriteVu1ProgramSetup(state.Shader, 0, reinterpret_cast<int>(state.ShaderPacket), packet);
    cGSPacket list;
    list.NumEntries = 0;
    list.Start = packet;
    list.Next = packet + 6;
    list.setClamp(state.TextureClamp0, 1);
    list.setAlpha(state.BlendMode0, state.FixAlpha0, 1);
    list.setZBuffer(ZBufferPage, ZBufferFormat, state.DepthMask, 1);
    list.setTest(state.DepthTest, state.AlphaTest, state.AlphaReference, 1);
    list.setClamp(state.TextureClamp1, 2);
    list.setAlpha(state.BlendMode1, state.FixAlpha1, 2);
    list.setZBuffer(ZBufferPage, ZBufferFormat, state.DepthMask, 2);
    list.setTest(state.DepthTest, state.AlphaTest, state.AlphaReference, 2);
    list.closeList(packet, 1);
}
#endif

INCLUDE_ASM("render/bxps2tex", SetupDrawState__16cPS2DrawStateManP14tDrawStateNodeiiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetupDrawState(tDrawStateNode* node, int viewState, int window, unsigned long*& packet)
{
    unsigned long* p = packet;
    *p++ = DMA_CNT(1);
    p[0] = 0;
    p[1] = 0;
    p[2] = VIF_CODES(0, VIF_FLUSHE);
    packet = p + 3;
    if (node->State.Shader != SHADER_NONE) {
        if (Current.Shader != node->State.Shader) {
            Current.Shader = node->State.Shader;
            CurrentViewState = viewState;
            Current.ShaderPacket = node->State.ShaderPacket;
            WriteVu1ProgramSetup(Current.Shader, 0, reinterpret_cast<int>(Current.ShaderPacket), packet);
        } else if (viewState != CurrentViewState) {
            Current.Shader = node->State.Shader;
            CurrentViewState = viewState;
            Current.ShaderPacket = node->State.ShaderPacket;
            WriteVu1ProgramSetup(Current.Shader, 1, reinterpret_cast<int>(Current.ShaderPacket), packet);
        }
        if (Current.ShaderPacket != node->State.ShaderPacket) {
            Current.Shader = node->State.Shader;
            Current.ShaderPacket = node->State.ShaderPacket;
            CurrentViewState = viewState;
            WriteVu1ProgramSetup(Current.Shader, 2, reinterpret_cast<int>(Current.ShaderPacket), packet);
        }
    }
    cGSPacket list;
    list.NumEntries = 0;
    list.Start = packet;
    list.Next = packet + 6;
    if (window != CurrentWindow) {
        CurrentWindow = window;
        if (window >= 0) {
            list.setScissor(Windows[window].X, Windows[window].W, Windows[window].Y, Windows[window].H);
        }
    }
    if (Current.DepthMask != node->State.DepthMask) {
        Current.DepthMask = node->State.DepthMask;
        list.setZBuffer(ZBufferPage, ZBufferFormat, Current.DepthMask, 1);
        list.setZBuffer(ZBufferPage, ZBufferFormat, Current.DepthMask, 2);
    }
    if (Current.DepthTest != node->State.DepthTest || Current.AlphaTest != node->State.AlphaTest ||
        Current.AlphaReference != node->State.AlphaReference) {
        Current.DepthTest = node->State.DepthTest;
        Current.AlphaTest = node->State.AlphaTest;
        Current.AlphaReference = node->State.AlphaReference;
        list.setTest(Current.DepthTest, Current.AlphaTest, Current.AlphaReference, 1);
        list.setTest(Current.DepthTest, Current.AlphaTest, Current.AlphaReference, 2);
    }
    if (Current.TextureClamp0 != node->State.TextureClamp0) {
        Current.TextureClamp0 = node->State.TextureClamp0;
        list.setClamp(Current.TextureClamp0, 1);
    }
    if (Current.BlendMode0 != node->State.BlendMode0 || Current.FixAlpha0 != node->State.FixAlpha0) {
        Current.BlendMode0 = node->State.BlendMode0;
        Current.FixAlpha0 = node->State.FixAlpha0;
        list.setAlpha(Current.BlendMode0, Current.FixAlpha0, 1);
    }
    if (Current.TextureClamp1 != node->State.TextureClamp1) {
        Current.TextureClamp1 = node->State.TextureClamp1;
        if (Current.TextureClamp1 != GM_CLAMP_NONE) {
            list.setClamp(Current.TextureClamp1, 2);
        }
    }
    if (Current.BlendMode1 != node->State.BlendMode1 || Current.FixAlpha1 != node->State.FixAlpha1) {
        Current.BlendMode1 = node->State.BlendMode1;
        Current.FixAlpha1 = node->State.FixAlpha1;
        list.setAlpha(Current.BlendMode1, Current.FixAlpha1, 2);
    }
    list.closeList(packet, 1);
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteScissor__16cPS2DrawStateManiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteScissor(int window, unsigned long*& packet)
{
    unsigned long* p = packet;
    BEGIN_REGISTER_PACKET(p, 2, 0);
    p[5] = SCE_GS_SET_SCISSOR(Windows[window].X, Windows[window].X + (Windows[window].W - 1), Windows[window].Y,
                              Windows[window].Y + (Windows[window].H - 1));
    p[6] = SCE_GS_SCISSOR_1;
    p[7] = SCE_GS_SET_SCISSOR(Windows[window].X, Windows[window].X + (Windows[window].W - 1), Windows[window].Y,
                              Windows[window].Y + (Windows[window].H - 1));
    p[8] = SCE_GS_SCISSOR_2;
    packet = p + 9;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteAlpha__16cPS2DrawStateManiiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteAlpha(int mode, int context, unsigned long*& packet)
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
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0), reg);
        break;
    case GM_BLEND_ALPHA:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), reg);
        break;
    case GM_BLEND_DARKEN:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(2, 1, 0, 1, 0), reg);
        break;
    case GM_BLEND_BRIGHTEN:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(1, 2, 0, 1, 0), reg);
        break;
    case GM_BLEND_ADD:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0), reg);
        break;
    case GM_BLEND_INVERT:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(1, 0, 0, 2, 0), reg);
        break;
    case GM_BLEND_SUBTRACT:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(2, 0, 0, 1, 0), reg);
        break;
    case GM_BLEND_SCALE:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0), reg);
        break;
    case GM_BLEND_KEEP:
        ADD_REGISTER_PACKET(packet, SCE_GS_SET_ALPHA(2, 2, 2, 1, 0), reg);
        break;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteClamp__16cPS2DrawStateManiiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteClamp(int mode, int context, unsigned long*& packet)
{
    int reg;
    switch (context) {
    case 1:
        reg = SCE_GS_CLAMP_1;
        break;
    case 2:
        reg = SCE_GS_CLAMP_2;
        break;
    default:
        reg = SCE_GS_CLAMP_1;
        break;
    }
    unsigned long* p = packet;
    BEGIN_REGISTER_PACKET(p, 1, 0);
    packet = p + 5;
    *packet++ = SCE_GS_SET_CLAMP(mode == GM_CLAMP_EDGE, mode == GM_CLAMP_EDGE, 0, 0, 0, 0); // the same in both directions
    *packet++ = reg;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteZBuffer__16cPS2DrawStateManiiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteZBuffer(int mode, int context, unsigned long*& packet)
{
    int reg;
    switch (context) {
    case 1:
        reg = SCE_GS_ZBUF_1;
        break;
    case 2:
        reg = SCE_GS_ZBUF_2;
        break;
    default:
        reg = SCE_GS_ZBUF_1;
        break;
    }
    unsigned long* p = packet;
    BEGIN_REGISTER_PACKET(p, 1, 0);
    unsigned long value = ZBufferPage | (static_cast<unsigned long>(ZBufferFormat - 0x30) << 24);
    packet = p + 6;
    if (mode == 1) {
        value |= 1UL << 32; // no depth writes
    }
    p[5] = value;
    p[6] = reg;
    packet = p + 7;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteTest__16cPS2DrawStateManiiifRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteTest(int depthTest, int alphaTest, int context, float reference, unsigned long*& packet)
{
    int reg;
    switch (context) {
    case 1:
        reg = SCE_GS_TEST_1;
        break;
    case 2:
        reg = SCE_GS_TEST_2;
        break;
    default:
        reg = SCE_GS_TEST_1;
        break;
    }
    int alphaMethod;
    switch (alphaTest) {
    case GM_ALPHATEST_LESS:
        alphaMethod = SCE_GS_ALPHA_LESS;
        break;
    case GM_ALPHATEST_GREATER:
        alphaMethod = SCE_GS_ALPHA_GREATER;
        break;
    case GM_ALPHATEST_NONE:
    default:
        alphaMethod = SCE_GS_ALPHA_ALWAYS;
        break;
    }
    unsigned long* p = packet;
    BEGIN_REGISTER_PACKET(p, 1, 0);
    packet = p + 5;
    int depthMethod = SCE_GS_DEPTH_ALWAYS;
    switch (depthTest) {
    case GM_DEPTHTEST_GREATER:
        depthMethod = SCE_GS_DEPTH_GREATER;
        break;
    case GM_DEPTHTEST_GEQUAL:
        depthMethod = SCE_GS_DEPTH_GEQUAL;
        break;
    case GM_DEPTHTEST_ALWAYS:
        depthMethod = SCE_GS_DEPTH_ALWAYS;
        break;
    }
    *packet++ = SCE_GS_SET_TEST(1, alphaMethod, static_cast<int>(reference * 128.0f), 0, 0, 0, 1, depthMethod);
    *packet++ = reg;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteVu1ProgramSetup__16cPS2DrawStateManiiiRPUl);
#ifdef SKIP_ASM
// Descriptive names: the shaders' VU1 programs, as DMA chains. Shader 9 uses shader 8's.
extern char gVu1Shader1Program[];
extern char gVu1Shader2Program[];
extern char gVu1Shader3Program[];
extern char gVu1Shader4Program[];
extern char gVu1Shader5Program[];
extern char gVu1Shader6Program[];
extern char gVu1Shader7Program[];
extern char gVu1Shader8Program[];

// Descriptive names: what the programs draw. All are shaded and textured, and blended but for the last.
#define STRIP_TEXTURE_0 SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0)
#define STRIP_TEXTURE_1 SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 1, 0)
#define FAN_TEXTURE_0 SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, 0, 1, 0, 0, 0, 0)
#define FAN_TEXTURE_1 SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, 0, 1, 0, 0, 1, 0)
#define OPAQUE_FAN SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, 0, 0, 0, 0, 0, 0)

// Descriptive name. Adds count vectors to the packet, two doublewords each.
static inline void addVectors(unsigned long*& packet, const void* vectors, int count)
{
    const unsigned long* from = reinterpret_cast<const unsigned long*>(vectors);
    while (count--) {
        *packet++ = *from++;
        *packet++ = *from++;
    }
}

// Descriptive name: the view's WorldView matrix, GuardScale and GuardOffset, from p[first] on.
#define SET_VIEW_CONSTANTS(p, first) \
    (p)[(first) + 0] = constants[16]; \
    (p)[(first) + 1] = constants[17]; \
    (p)[(first) + 2] = constants[18]; \
    (p)[(first) + 3] = constants[19]; \
    (p)[(first) + 4] = constants[20]; \
    (p)[(first) + 5] = constants[21]; \
    (p)[(first) + 6] = constants[22]; \
    (p)[(first) + 7] = constants[23]; \
    (p)[(first) + 8] = constants[24]; \
    (p)[(first) + 9] = constants[25]; \
    (p)[(first) + 10] = constants[26]; \
    (p)[(first) + 11] = constants[27]

// Does not match yet, see doc/problematic_functions.md.
// Adds what a patch shader needs to the packet. Stage 0 calls its VU1 program and sends the clip matrix with the
// shader's constants, stage 1 sends the matrix again for another view, stage 2 only calls the microprogram (8 and 9).
void cPS2DrawStateMan::WriteVu1ProgramSetup(int shader, int stage, int microprogram, unsigned long*& packet)
{
    tDeferViewState& view = ViewStates[CurrentViewState];
    const unsigned long* constants = reinterpret_cast<const unsigned long*>(&view);
    switch (shader) {
    case SHADER_NONE:
        break;
    case SHADER_PATCH_4X4:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader3Program);
            p[0] = 0;
            p[1] = DMA_CNT(12);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(45, 0));
            SET_VIEW_CONSTANTS(p, 5);
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[20] = GIF_ST_RGBAQ_XYZF;
            p[21] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[22] = GIF_ST_RGBAQ_XYZF;
            p[23] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[24] = GIF_ST_RGBAQ_XYZF;
            p[25] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[26] = GIF_ST_RGBAQ_XYZF;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            ADD_DMA_TAG(packet, DMA_TAG(DMA_REF(34), bezier->Tables[PATCHLIST_4X4]));
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(7);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 3);
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case SHADER_PATCH_6X6:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader2Program);
            p[0] = 0;
            p[1] = DMA_CNT(12);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(65, 0));
            SET_VIEW_CONSTANTS(p, 5);
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[20] = GIF_ST_RGBAQ_XYZF;
            p[21] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[22] = GIF_ST_RGBAQ_XYZF;
            p[23] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[24] = GIF_ST_RGBAQ_XYZF;
            p[25] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[26] = GIF_ST_RGBAQ_XYZF;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            ADD_DMA_TAG(packet, DMA_TAG(DMA_REF(54), bezier->Tables[PATCHLIST_6X6]));
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(7);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 3);
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case SHADER_PATCH_8X8:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader1Program);
            p[0] = 0;
            p[1] = DMA_CNT(12);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(93, 0));
            SET_VIEW_CONSTANTS(p, 5);
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[20] = GIF_ST_RGBAQ_XYZF;
            p[21] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[22] = GIF_ST_RGBAQ_XYZF;
            p[23] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[24] = GIF_ST_RGBAQ_XYZF;
            p[25] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[26] = GIF_ST_RGBAQ_XYZF;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            ADD_DMA_TAG(packet, DMA_TAG(DMA_REF(82), bezier->Tables[PATCHLIST_8X8]));
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(7);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 3);
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case SHADER_PATCH_MIXED:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader4Program);
            p[0] = 0;
            p[1] = DMA_CNT(12);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(65, 0));
            SET_VIEW_CONSTANTS(p, 5);
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[20] = GIF_ST_RGBAQ_XYZF;
            p[21] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[22] = GIF_ST_RGBAQ_XYZF;
            p[23] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[24] = GIF_ST_RGBAQ_XYZF;
            p[25] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[26] = GIF_ST_RGBAQ_XYZF;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            ADD_DMA_TAG(packet, DMA_TAG(DMA_REF(54), bezier->Tables[PATCHLIST_MIXED]));
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(7);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 3);
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case SHADER_MODEL:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader5Program);
            p[0] = 0;
            p[1] = DMA_CNT(7);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 5);
            p[17] = DMA_CNT(4);
            p[18] = 0;
            p[19] = 0;
            p[20] = VIF_CODES(0, VIF_UNPACK(1, 0x3C8));
            p[21] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[22] = GIF_ST_RGBAQ_XYZF;
            p[23] = 0;
            p[24] = VIF_CODES(0, VIF_UNPACK(1, 0x3E4));
            p[25] = SCE_GIF_SET_TAG(0, 1, 1, FAN_TEXTURE_0, SCE_GIF_PACKED, 3);
            p[26] = GIF_ST_RGBAQ_XYZF;
            packet = p + 27;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(7);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 3);
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case SHADER_PARTICLES:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader6Program);
            p[0] = 0;
            p[1] = DMA_CNT(8);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(7, 0));
            packet = p + 5;
            addVectors(packet, &view.WorldClip, 4);
            t4Vector scale = view.ScreenScale;
            scale.z() *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.z() *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(view.ViewProj.Rows[0].x(), view.ViewProj.Rows[1].y(), 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(8);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(7, 0));
            packet = p + 3;
            addVectors(packet, &view.WorldClip, 4);
            t4Vector scale = view.ScreenScale;
            scale.z() *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.z() *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(view.ViewProj.Rows[0].x(), view.ViewProj.Rows[1].y(), 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 2:
            break;
        }
        break;
    case SHADER_SNOW:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader7Program);
            p[0] = 0;
            p[1] = DMA_CNT(8);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(7, 0));
            packet = p + 5;
            addVectors(packet, &view.WorldClip, 4);
            t4Vector scale = view.ScreenScale;
            scale.z() *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.z() *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(view.ViewProj.Rows[0].x(), view.ViewProj.Rows[1].y(), 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(8);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(7, 0));
            packet = p + 3;
            addVectors(packet, &view.WorldClip, 4);
            t4Vector scale = view.ScreenScale;
            scale.z() *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.z() *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(view.ViewProj.Rows[0].x(), view.ViewProj.Rows[1].y(), 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 2:
            break;
        }
        break;
    case SHADER_CHARACTER:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader8Program);
            p[0] = 0;
            p[1] = DMA_CNT(7);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 5);
            p[17] = DMA_CNT(4);
            p[18] = 0;
            p[19] = 0;
            p[20] = VIF_CODES(0, VIF_UNPACK(1, 0x3C8));
            p[21] = SCE_GIF_SET_TAG(0, 1, 1, OPAQUE_FAN, SCE_GIF_PACKED, 3);
            p[22] = GIF_ST_RGBAQ_XYZF;
            p[23] = 0;
            p[24] = VIF_CODES(0, VIF_UNPACK(1, 0x3E4));
            p[25] = SCE_GIF_SET_TAG(0, 1, 1, OPAQUE_FAN, SCE_GIF_PACKED, 3);
            p[26] = GIF_ST_RGBAQ_XYZF;
            p[27] = DMA_CNT(5);
            p[28] = 0;
            p[29] = 0;
            p[30] = VIF_CODES(0, VIF_UNPACK(4, 0x392));
            p[31] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[32] = GIF_ST_RGBAQ_XYZF;
            packet = p + 33;
            view.World.transpose();
            t4Matrix world = view.World;
            unsigned long* q = packet;
            *q++ = reinterpret_cast<const unsigned long*>(&world)[0];
            q[0] = reinterpret_cast<const unsigned long*>(&world)[1];
            q[1] = reinterpret_cast<const unsigned long*>(&world)[2];
            q[2] = reinterpret_cast<const unsigned long*>(&world)[3];
            q[3] = reinterpret_cast<const unsigned long*>(&world)[4];
            q[4] = reinterpret_cast<const unsigned long*>(&world)[5];
            packet = q + 5;
            if (microprogram) {
                ADD_DMA_TAG(packet, DMA_TAG_NUMBER(DMA_CALL(0), microprogram));
            }
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = DMA_CNT(7);
            p[0] = 0;
            p[1] = 0;
            p[2] = VIF_CODES(0, VIF_UNPACK(6, 0));
            SET_VIEW_CONSTANTS(p, 3);
            p[15] = DMA_CNT(5);
            p[16] = 0;
            p[17] = 0;
            p[18] = VIF_CODES(0, VIF_UNPACK(4, 0x392));
            p[19] = SCE_GIF_SET_TAG(0, 1, 1, STRIP_TEXTURE_1, SCE_GIF_PACKED, 3);
            p[20] = GIF_ST_RGBAQ_XYZF;
            packet = p + 21;
            view.World.transpose();
            t4Matrix world = view.World;
            unsigned long* q = packet;
            *q++ = reinterpret_cast<const unsigned long*>(&world)[0];
            q[0] = reinterpret_cast<const unsigned long*>(&world)[1];
            q[1] = reinterpret_cast<const unsigned long*>(&world)[2];
            q[2] = reinterpret_cast<const unsigned long*>(&world)[3];
            q[3] = reinterpret_cast<const unsigned long*>(&world)[4];
            q[4] = reinterpret_cast<const unsigned long*>(&world)[5];
            packet = q + 5;
            if (microprogram) {
                ADD_DMA_TAG(packet, DMA_TAG_NUMBER(DMA_CALL(0), microprogram));
            }
            break;
        }
        case 2:
            if (microprogram) {
                ADD_DMA_TAG(packet, DMA_TAG_NUMBER(DMA_CALL(0), microprogram));
            }
            break;
        }
        break;
    case SHADER_CHARACTER_SHADOW:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = DMA_TAG(DMA_CALL(0), gVu1Shader8Program);
            p[0] = 0;
            p[1] = DMA_CNT(4);
            p[2] = 0;
            p[3] = 0;
            p[4] = VIF_CODES(0, VIF_UNPACK(1, 0x3C8));
            p[5] = SCE_GIF_SET_TAG(0, 1, 1, OPAQUE_FAN, SCE_GIF_PACKED, 3);
            p[6] = GIF_ST_RGBAQ_XYZF;
            p[7] = 0;
            p[8] = VIF_CODES(0, VIF_UNPACK(1, 0x3E4));
            p[9] = SCE_GIF_SET_TAG(0, 1, 1, OPAQUE_FAN, SCE_GIF_PACKED, 3);
            p[10] = GIF_ST_RGBAQ_XYZF;
            packet = p + 11;
            if (microprogram) {
                ADD_DMA_TAG(packet, DMA_TAG_NUMBER(DMA_CALL(0), microprogram));
            }
            break;
        }
        case 1:
            if (microprogram) {
                ADD_DMA_TAG(packet, DMA_TAG_NUMBER(DMA_CALL(0), microprogram));
            }
            break;
        case 2:
            if (microprogram) {
                ADD_DMA_TAG(packet, DMA_TAG_NUMBER(DMA_CALL(0), microprogram));
            }
            break;
        }
        break;
    case 10:
        break;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", isSameDrawState__FPC13tPS2DrawStateT0);
#ifdef SKIP_ASM
bool isSameDrawState(const tPS2DrawState* a, const tPS2DrawState* b)
{
    if (a->AlphaSortKey == b->AlphaSortKey && a->AlphaSort == b->AlphaSort && a->DrawLayer == b->DrawLayer &&
        a->Shader == b->Shader && a->ShaderPacket == b->ShaderPacket && a->DepthMask == b->DepthMask &&
        a->DepthTest == b->DepthTest && a->AlphaTest == b->AlphaTest && a->AlphaReference == b->AlphaReference &&
        a->TextureClamp0 == b->TextureClamp0 && a->BlendMode0 == b->BlendMode0 && a->FixAlpha0 == b->FixAlpha0 &&
        a->TextureClamp1 == b->TextureClamp1 && a->BlendMode1 == b->BlendMode1 && a->FixAlpha1 == b->FixAlpha1) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("render/bxps2tex", hasTextures__FP13tTexStateNodeii);
#ifdef SKIP_ASM
bool hasTextures(tTexStateNode* node, int a, int b)
{
    if (node->TextureA == a && node->TextureB == b) {
        return true;
    }
    return false;
}
#endif

INCLUDE_RODATA("render/bxps2tex", _vt$13tPS2DrawState);

INCLUDE_ASM("render/bxps2tex", getSortKey__16cPS2DrawStateMan);
#ifdef SKIP_ASM
// The biggest key is drawn first: by layer, then the alpha sort, the shader, the texture and the view.
inline int cPS2DrawStateMan::getSortKey()
{
    int depth = 19 - CurrentDrawState->State.DrawLayer;
    int mode;
    switch (static_cast<int>(CurrentDrawState->State.AlphaSort)) {
    case GM_ALPHASORT_FIRST:
        mode = 0x3FF;
        break;
    case GM_ALPHASORT_SECOND:
        mode = 0x3FE;
        break;
    case GM_ALPHASORT_KEY:
        mode = CurrentDrawState->State.AlphaSortKey;
        break;
    default:
        mode = 0;
        break;
    }
    int type;
    switch (CurrentDrawState->State.Shader) {
    case SHADER_PATCH_4X4:
        type = 4;
        break;
    case SHADER_PATCH_6X6:
        type = 5;
        break;
    case SHADER_PATCH_8X8:
        type = 7;
        break;
    case SHADER_PATCH_MIXED:
        type = 6;
        break;
    case SHADER_MODEL:
        type = 3;
        break;
    case SHADER_CHARACTER:
    case SHADER_CHARACTER_SHADOW:
        type = 2;
        break;
    case SHADER_PARTICLES:
    case SHADER_SNOW:
    case 10:
        type = 1;
        break;
    case SHADER_NONE:
    default:
        type = 0;
        break;
    }
    int view = 0;
    if (CurrentDrawState->ViewState >= 0) {
        view = CurrentDrawState->ViewState;
    }
    int texture = 0;
    if (CurrentTexState->TextureA >= 0) {
        texture = CurrentTexState->TextureA;
    }
    int key = (depth << 27) | view;
    key |= ((type << 14) | (mode << 17));
    key |= texture << 5;
    return key;
}
#endif

INCLUDE_ASM("render/bxps2tex", setDefaults__13tPS2DrawState);

INCLUDE_RODATA("render/bxps2tex", D_00390B10);

INCLUDE_ASM("render/bxps2tex", __tf13tPS2DrawState);

INCLUDE_ASM("render/bxps2tex", func_001C7250__FPv);
