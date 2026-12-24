#include "math/eamath.h"
#include "math.h"
#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "util/menu.h"
#include "main/game.h"
#endif
#include "render/bxps2tex.h"
#include "render/ps2drawstateman.h"
#include "render/dmautil.h"
#include "string.h"
#include "sort.h"
#include "eekernel.h"
#include "memmove.h"
#include "bx/bxutil.h"
#include "realmem.h"

int func_002FD478(const char* a, const char* b, int length);

INCLUDE_ASM("render/bxps2tex", Init__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Init()
{
    NumTextures = 0;
    Unknown14 = 0;
    Textures = new ("mTexNodes", 0) tPS2TexEntry[0x200];
    Unknown70 = -1;
    Unknown74 = -1;
    Unknown18 = 0;
    NumLoadTextures = 0;
    Unknown20 = 0;
    LoadTextures = 0;
    Unknown2C = 0;
    Unknown30 = 0;
    BlockSizes = 0;
    NumSlots = 0;
    Slots = 0;
    debug_printf("Init Tex Man\n");
    Unknown44 = -1;
    Unknown48 = -1;
    Unknown4C = -1;
    MipAddresses[0] = 0;
    MipAddresses[1] = 0;
    MipAddresses[2] = 0;
    Unknown78 = 1;
    UpdateLodSettings();
}
#endif

INCLUDE_ASM("render/bxps2tex", UpdateLodSettings__10cPS2TexMan);
#ifdef SKIP_ASM
// The course has a pair of settings for one player and another for more; TEX1's K is -log2 of the first number, shifted
// by L (the second), with four fraction bits. The bias has its name because the match needs it (99.8% without).
void cPS2TexMan::UpdateLodSettings()
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game && game->CourseConf && game->CourseConf->Unknown68) {
        float bias;
        if (game->NumViews == 1) {
            Unknown00 = 0;
            Unknown04 = game->CourseConf->Unknown70;
            bias = -(logf(game->CourseConf->Unknown6C) / 0.6931472f * (1 << Unknown04));
            Unknown08 = EA::Math::floatToInt(bias * 16.0f);
        } else {
            Unknown00 = 0;
            Unknown04 = game->CourseConf->Unknown78;
            bias = -(logf(game->CourseConf->Unknown74) / 0.6931472f * (1 << Unknown04));
            Unknown08 = EA::Math::floatToInt(bias * 16.0f);
        }
    } else {
        Unknown00 = 1;
        Unknown04 = 0;
        Unknown08 = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", Purge__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Purge()
{
    if (Unknown2C) {
        Unknown30 = 0;
        BlockSizes = 0;
        Blocks = 0;
        Unknown2C = 0;
        Unknown38 = 0;
    }
    Unknown44 = -1;
    Unknown48 = -1;
    Unknown4C = -1;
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
    if (func_002FD478(name, "wrld", 4) == 0) {
        kind = GM_TEXTYPE_DYNAMIC;
        lcm = Unknown00;
        l = Unknown04;
        k = Unknown08;
    } else if (func_002FD478(name, "plr", 3) == 0) {
        kind = GM_TEXTYPE_LOCKED;
        lcm = Unknown00;
        l = Unknown04;
        k = Unknown08;
    }
    if (lockType) {
        NumLockedTextures++;
    }
    switch (texelFormat) {
    case 0: {
        strncpy(LoadTextures[NumLoadTextures].Name, name, 8);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 4;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 0;
        LoadTextures[NumLoadTextures].Unknown48 = kind;
        LoadTextures[NumLoadTextures].Unknown4C = lcm;
        LoadTextures[NumLoadTextures].Unknown50 = l;
        LoadTextures[NumLoadTextures].Unknown54 = k;
        LoadTextures[NumLoadTextures].Unknown00 = lockType;
        LoadTextures[NumLoadTextures].Unknown40 = 0;
        LoadTextures[NumLoadTextures].Unknown44 = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Unknown3C = false;
        LoadTextures[NumLoadTextures].Unknown0C = pages;
        LoadTextures[NumLoadTextures].Unknown28 = new (name, Unknown18) char[size + 0x7F];
        LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
            (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].Unknown28) + 0x7F) & ~0x7F);
        MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
        LoadTextures[NumLoadTextures].Unknown34 = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case 2: {
        strncpy(LoadTextures[NumLoadTextures].Name, name, 8);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 2;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 2;
        LoadTextures[NumLoadTextures].Unknown48 = kind;
        LoadTextures[NumLoadTextures].Unknown4C = lcm;
        LoadTextures[NumLoadTextures].Unknown50 = l;
        LoadTextures[NumLoadTextures].Unknown54 = k;
        LoadTextures[NumLoadTextures].Unknown00 = lockType;
        LoadTextures[NumLoadTextures].Unknown40 = 0;
        LoadTextures[NumLoadTextures].Unknown44 = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Unknown3C = false;
        LoadTextures[NumLoadTextures].Unknown0C = pages;
        LoadTextures[NumLoadTextures].Unknown28 = new (name, Unknown18) char[size + 0x7F];
        LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
            (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].Unknown28) + 0x7F) & ~0x7F);
        MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
        LoadTextures[NumLoadTextures].Unknown34 = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case 4:
        if (clutFormat == 1) {
            strncpy(LoadTextures[NumLoadTextures].Name, name, 8);
            LoadTextures[NumLoadTextures].Width = width;
            LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
            LoadTextures[NumLoadTextures].Height = height;
            LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
            int size = width * height;
            int pages = (size + 0xFF) / 256;
            LoadTextures[NumLoadTextures].TexelFormat = 0x13;
            LoadTextures[NumLoadTextures].Unknown48 = kind;
            LoadTextures[NumLoadTextures].Unknown4C = lcm;
            LoadTextures[NumLoadTextures].Unknown50 = l;
            LoadTextures[NumLoadTextures].Unknown54 = k;
            LoadTextures[NumLoadTextures].Unknown00 = lockType;
            LoadTextures[NumLoadTextures].Unknown40 = 0;
            LoadTextures[NumLoadTextures].Unknown44 = GM_TEXTYPE_WINDOW;
            LoadTextures[NumLoadTextures].Unknown3C = false;
            LoadTextures[NumLoadTextures].Unknown0C = pages;
            LoadTextures[NumLoadTextures].Unknown28 = new (name, Unknown18) char[size + 0x7F];
            LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
                (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].Unknown28) + 0x7F) & ~0x7F);
            MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
            LoadTextures[NumLoadTextures].Unknown34 = new (name, Unknown18) char[0x47F];
            LoadTextures[NumLoadTextures].Palette = reinterpret_cast<char*>(
                (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].Unknown34) + 0x7F) & ~0x7F);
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
            Unknown20++;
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
    case 2: {
        strncpy(LoadTextures[NumLoadTextures].Name, "LOCK", 5);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 2;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 2;
        LoadTextures[NumLoadTextures].Unknown48 = GM_TEXTYPE_LOCKED8H;
        LoadTextures[NumLoadTextures].Unknown4C = 1;
        LoadTextures[NumLoadTextures].Unknown50 = 0;
        LoadTextures[NumLoadTextures].Unknown54 = 0;
        LoadTextures[NumLoadTextures].Unknown0C = 0;
        LoadTextures[NumLoadTextures].Unknown00 = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Unknown40 = 0;
        LoadTextures[NumLoadTextures].Unknown44 = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Unknown3C = false;
        LoadTextures[NumLoadTextures].Unknown0C += pages;
        LoadTextures[NumLoadTextures].Unknown28 = 0;
        LoadTextures[NumLoadTextures].Data = 0;
        LoadTextures[NumLoadTextures].Unknown34 = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case 0: {
        strncpy(LoadTextures[NumLoadTextures].Name, "LOCK", 5);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 4;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 0;
        LoadTextures[NumLoadTextures].Unknown48 = GM_TEXTYPE_LOCKED8H;
        LoadTextures[NumLoadTextures].Unknown4C = 1;
        LoadTextures[NumLoadTextures].Unknown50 = 0;
        LoadTextures[NumLoadTextures].Unknown54 = 0;
        LoadTextures[NumLoadTextures].Unknown0C = 0;
        LoadTextures[NumLoadTextures].Unknown00 = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Unknown40 = 0;
        LoadTextures[NumLoadTextures].Unknown44 = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Unknown3C = false;
        LoadTextures[NumLoadTextures].Unknown0C += pages;
        LoadTextures[NumLoadTextures].Unknown28 = 0;
        LoadTextures[NumLoadTextures].Data = 0;
        LoadTextures[NumLoadTextures].Unknown34 = 0;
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
    *p++ = 0x10000005;
    p[1] = 0x1300000000000000;
    p[2] = 0x5000000400000000;
    p[3] = 0x1000000000008003;
    p[4] = 0xE;
    p[5] = static_cast<long>(block->Address >> 5) | (static_cast<long>(texture->Width >> 6) << 16) |
           (static_cast<long>(texture->TexelFormat) << 24);
    p[6] = 0x4C;
    p[7] = (static_cast<long>(texture->Width - 1) << 16) | (static_cast<long>(texture->Height - 1) << 48);
    p[8] = 0x40;
    p[9] = (0x800 - (texture->Width >> 1) << 4) | (static_cast<long>(0x800 - (texture->Height >> 1) << 4) << 32);
    p[10] = 0x18;
    p[0] = 0;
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
    *p++ = 0x10000006;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000500000000;
    p[3] = 0x4400000000000001;
    p[4] = 0x5510;
    p[5] = 0x10E;
    int r = EA::Math::floatToInt(colour.R * 128.0f);
    q.f = 1.0f;
    int b = EA::Math::floatToInt(colour.B * 128.0f);
    int g = EA::Math::floatToInt(colour.G * 128.0f);
    int a = EA::Math::floatToInt(colour.A * 128.0f);
    p[6] = static_cast<unsigned long>(r) | (static_cast<unsigned long>(g) << 8) |
           (static_cast<unsigned long>(b) << 16) | (static_cast<unsigned long>(a) << 24) |
                   (static_cast<unsigned long>(q.i) << 32);
    p[7] = static_cast<unsigned long>((0x800 - (texture->Width >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (texture->Height >> 1)) << 4) << 16) | 0x100000000;
    p[8] = static_cast<unsigned long>(((texture->Width >> 1) + 0x801) << 4) |
           (static_cast<unsigned long>(((texture->Height >> 1) + 0x801) << 4) << 16) | 0x100000000;
    p[9] = 0x1000000000008001;
    p[10] = 0xE;
    p[11] = 1 | (static_cast<unsigned long>(texture->Width - 2) << 16) | (static_cast<unsigned long>(1) << 32) |
            (static_cast<unsigned long>(texture->Height - 2) << 48);
    p[12] = 0x40;
    packet = p + 13;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetNewTextureData__10cPS2TexManPCcT1i);
#ifdef SKIP_ASM
void cPS2TexMan::SetNewTextureData(const char* data, const char* clut, int textureId)
{
    switch (Textures[textureId].TexelFormat) {
    case 0:
        MEM_copy(Textures[textureId].Data, data, Textures[textureId].Width * Textures[textureId].Height * 4);
        break;
    case 2:
        MEM_copy(Textures[textureId].Data, data, Textures[textureId].Width * Textures[textureId].Height * 2);
        break;
    case 19:
        if (Textures[textureId].Unknown3C) {
            Swizzle8(Textures[textureId].Width, Textures[textureId].Height, const_cast<char*>(data),
                    Textures[textureId].Data);
        } else {
            MEM_copy(Textures[textureId].Data, data, Textures[textureId].Width * Textures[textureId].Height);
        }
        break;
    }
    if (Unknown70 == textureId) {
        Unknown70 = -1;
    }
    if (Blocks) {
        int block = Textures[textureId].Block;
        if (block > 0) {
            Blocks[block].Texture = -1;
            Textures[textureId].Block = -1;
        }
    }
    if (Textures[textureId].TexelFormat == 19) {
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
// Descriptive name: Room for the texture manager's block sizes and blocks.
static char gTexPoolMemory[0x2000];      // room for the block sizes and the blocks
// Descriptive name: The texture manager's slot list.
static tPS2TexSlot gTexSlotList[80]; // the slot list

// Divides the GS memory from a, b blocks long, up among the textures, and uploads the locked ones. c is the start of
// the 32 bit buffers whose high 8 bits hold 8 bit textures and d their size.
void cPS2TexMan::layOutMemory(int a, int b, int c, int d)
{
    if (LoadTextures) {
        NumTextures = NumLoadTextures;
        Unknown14 = Unknown20;
        MEM_copy(Textures, LoadTextures, NumLoadTextures * sizeof(tPS2TexEntry));
        if (LoadTextures) {
            delete[] LoadTextures;
        }
        LoadTextures = 0;
        NumLoadTextures = 0;
        Unknown20 = 0;
    }
    if (NumTextures == 0) {
        return;
    }
    if (cAppMan::TheAppMan->Game == 0) {
        Unknown44 = -1;
        Unknown48 = -1;
        Unknown4C = -1;
        MipAddresses[0] = 0;
        MipAddresses[1] = 0;
        MipAddresses[2] = 0;
    }
    if (Unknown2C) {
        Unknown30 = 0;
        BlockSizes = 0;
        Blocks = 0;
        Unknown2C = 0;
        Unknown38 = 0;
    }
    if (Slots) {
        Slots = 0;
    }
    int available;
    int slotAddress;
    tPS2TexBucket* buckets = new ("Buckets", 0x10) tPS2TexBucket[NumTextures];
    int numBuckets = 0;
    int used = 0;
    int slotSize = Unknown14 * 4;
    if (Unknown14 < 80) {
        NumSlots = Unknown14;
    } else {
        NumSlots = 80;
        slotSize = NumSlots * 4;
    }
    available = b - slotSize;
    slotAddress = a + available;
    debug_printf("uploading textures\n");

    // One bucket per texture size and set of flags, smallest size first.
    for (int i = 0; i < NumTextures; i++) {
        Textures[i].Block = -1;
        Textures[i].Slot = -1;
        Textures[i].Unknown58 = 0.0f;
        used += Textures[i].Unknown0C;
        int j = 0;
        while (1) {
            if (Textures[i].Unknown0C < buckets[j].Size || j == numBuckets) {
                MEM_move(&buckets[j + 1], &buckets[j], (numBuckets - j) * sizeof(tPS2TexBucket));
                buckets[j].Size = Textures[i].Unknown0C;
                buckets[j].Flags = 0;
                if (Textures[i].Unknown00 == GM_TEXTYPE_LOCKED) {
                    buckets[j].Flags = 0x21;
                } else if (Textures[i].Unknown00 == GM_TEXTYPE_WINDOW) {
                    buckets[j].Flags = 4;
                } else if (Textures[i].Unknown00 == GM_TEXTYPE_LOCKED8H) {
                    buckets[j].Flags = 2;
                }
                if (Textures[i].TexelFormat == 0x13) {
                    buckets[j].Flags |= 8;
                }
                if (Textures[i].TexelFormat == 0x1B) {
                    Textures[i].TexelFormat = 0x13;
                    buckets[j].Flags |= 8;
                }
                if (Textures[i].Unknown48 == GM_TEXTYPE_LOCKED) {
                    buckets[j].Flags |= 0x20;
                }
                buckets[j].NumBlocks = buckets[j].NumTextures = 1;
                numBuckets++;
                break;
            } else {
                int flags = 0;
                if (Textures[i].Unknown00 == GM_TEXTYPE_LOCKED) {
                    flags = 0x21;
                } else if (Textures[i].Unknown00 == GM_TEXTYPE_WINDOW) {
                    flags = 4;
                } else if (Textures[i].Unknown00 == GM_TEXTYPE_LOCKED8H) {
                    flags = 2;
                }
                if (Textures[i].TexelFormat == 0x13) {
                    flags |= 8;
                }
                if (Textures[i].TexelFormat == 0x1B) {
                    Textures[i].TexelFormat = 0x13;
                    flags |= 8;
                }
                if (Textures[i].Unknown48 == GM_TEXTYPE_LOCKED) {
                    flags |= 0x20;
                }
                if (Textures[i].Unknown0C == buckets[j].Size && flags == buckets[j].Flags) {
                    buckets[j].NumTextures++;
                    buckets[j].NumBlocks++;
                    break;
                }
            }
            j++;
        }
    }

    // The high 8 bits of 32 bit buffers hold 8 bit textures: the locked ones first, then whole buckets, then parts.
    if (d) {
        int left = static_cast<unsigned int>(d) / 4;
        int high8 = left;
        for (int i = 0; i < numBuckets; i++) {
            if ((buckets[i].Flags & 0x3A) == 0xA) {
                int size = buckets[i].NumTextures * buckets[i].Size;
                if (size < left) {
                    left -= size;
                    buckets[i].Flags |= 0x10;
                    debug_printf("Assigning locked high8 to high8 area\n");
                }
            }
        }
        for (int i = 0; i < numBuckets; i++) {
            if ((buckets[i].Flags & 0x38) == 8) {
                int size = buckets[i].NumTextures * buckets[i].Size;
                if (size < left) {
                    left -= size;
                    buckets[i].Flags |= 0x10;
                }
            }
        }
        for (int i = 0; i < numBuckets && left; i++) {
            if ((buckets[i].Flags & 0x38) == 8) {
                int count = left / buckets[i].Size;
                int size = count * buckets[i].Size;
                if (count > 0) {
                    left -= size;
                    buckets[numBuckets] = buckets[i];
                    buckets[numBuckets].NumTextures = count;
                    buckets[numBuckets].NumBlocks = count;
                    buckets[numBuckets].Flags |= 0x10;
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
        if (!(buckets[i].Flags & 0x17) && buckets[i].NumTextures) {
            int found;
            do {
                found = -1;
                for (int j = 0; j < numBuckets; j++) {
                    if (i != j && !(buckets[j].Flags & 0x17) && buckets[j].Size == buckets[i].Size) {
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
            if (buckets[i].NumBlocks > 1 && !(buckets[i].Flags & 0x17)) {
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
        if (buckets[i].Flags & 0x17) {
            if (i > 0 && numSpecial < i) {
                tPS2TexBucket bucket = buckets[i];
                MEM_move(&buckets[1], &buckets[0], i * sizeof(tPS2TexBucket));
                buckets[0] = bucket;
            }
            numSpecial++;
        }
    }
    Unknown40 = numSpecial;
    Unknown38 = 0;
    int i;
    int j;
    for (i = 0; i < numBuckets; i++) {
        Unknown38 += buckets[i].NumBlocks;
    }

    // Lays out the block sizes and, behind them, the blocks.
    char* memory = gTexPoolMemory;
    Unknown30 = reinterpret_cast<int>(memory);
    BlockSizes = reinterpret_cast<tPS2TexBlockSize*>(memory);
    Unknown2C = numBuckets;
    memory += numBuckets * sizeof(tPS2TexBlockSize);
    Blocks = reinterpret_cast<tPS2TexBlock*>(memory);
    int index = 0;
    for (i = 0; i < Unknown2C; i++) {
        BlockSizes[i].Size = buckets[i].Size;
        BlockSizes[i].Count = buckets[i].NumBlocks;
        BlockSizes[i].Unknown00 = 0;
        if (buckets[i].Flags & 0x10) {
            BlockSizes[i].Unknown00 = 2;
        }
        if (buckets[i].Flags & 1) {
            BlockSizes[i].Unknown00 |= 4;
        } else if (buckets[i].Flags & 2) {
            BlockSizes[i].Unknown00 |= 8;
        } else if (buckets[i].Flags & 4) {
            BlockSizes[i].Unknown00 |= 0x10;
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
    int address = c;
    for (i = 0; i < Unknown2C; i++) {
        if (BlockSizes[i].Unknown00 & 2) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size * 4;
            }
        }
    }
    address = a;
    for (i = 0; i < Unknown2C; i++) {
        if (BlockSizes[i].Unknown00 & 0x10) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }
    for (i = 0; i < Unknown2C; i++) {
        if (BlockSizes[i].Unknown00 & 4) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }
    for (i = 0; i < Unknown2C; i++) {
        if (!(BlockSizes[i].Unknown00 & 0x1E)) {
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
    for (i = 0; i < Unknown2C; i++) {
        if ((BlockSizes[i].Unknown00 & 0xA) == 0xA) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                for (j = 0; j < NumTextures; j++) {
                    if (Textures[j].Block < 0 && Textures[j].Unknown0C == BlockSizes[i].Size &&
                        Textures[j].TexelFormat == 0x13 && Textures[j].Unknown00 == GM_TEXTYPE_LOCKED8H) {
                        block->Texture = j;
                        Textures[j].Block = block->Index;
                        Textures[j].TexelFormat = 0x1B;
                        UploadImage(j, block->Address);
                        numLocked--;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < Unknown2C; i++) {
        if ((BlockSizes[i].Unknown00 & 0xA) == 2) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                for (j = 0; j < NumTextures; j++) {
                    if (Textures[j].Block < 0 && Textures[j].Unknown0C == BlockSizes[i].Size &&
                        Textures[j].TexelFormat == 0x13 && Textures[j].Unknown00 == GM_TEXTYPE_DYNAMIC &&
                        Textures[j].Unknown48 != GM_TEXTYPE_LOCKED) {
                        block->Texture = j;
                        Textures[j].Block = block->Index;
                        Textures[j].TexelFormat = 0x1B;
                        UploadImage(j, block->Address);
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < NumTextures && numLocked; i++) {
        if (Textures[i].Unknown00 == GM_TEXTYPE_WINDOW) {
            bool found = false;
            for (j = 0; j < Unknown2C && !found; j++) {
                if ((BlockSizes[j].Unknown00 & 0x10) && BlockSizes[j].Size == Textures[i].Unknown0C) {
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
        if (Textures[i].Unknown00 == GM_TEXTYPE_LOCKED) {
            bool found = false;
            for (j = 0; j < Unknown2C && !found; j++) {
                if ((BlockSizes[j].Unknown00 & 4) && BlockSizes[j].Size == Textures[i].Unknown0C) {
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
        Slots[i].Unknown00 = address;
        Slots[i].Unknown04 = 4;
        Slots[i].Texture = -1;
        address += 4;
    }
    UpdateLodSettings();
    for (int i = 0; i < NumTextures; i++) {
        switch (Textures[i].Unknown48) {
        case 0:
        case 1:
            Textures[i].Unknown4C = Unknown00;
            Textures[i].Unknown50 = Unknown04;
            Textures[i].Unknown54 = Unknown08;
            break;
        case 2:
            Textures[i].Unknown4C = 1;
            Textures[i].Unknown54 = 0;
            break;
        }
    }
    if (cAppMan::TheAppMan->Game) {
        if (Unknown44 >= 0) {
            tPS2TexEntry* texture = &Textures[Unknown44];
            tPS2TexBlock* block = &Blocks[texture->Block];
            int width = texture->Width >> 6;
            MipAddresses[0] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        if (Unknown48 >= 0) {
            tPS2TexEntry* texture = &Textures[Unknown48];
            tPS2TexBlock* block = &Blocks[texture->Block];
            int width = texture->Width >> 6;
            MipAddresses[1] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        if (Unknown4C >= 0) {
            tPS2TexEntry* texture = &Textures[Unknown4C];
            tPS2TexBlock* block = &Blocks[texture->Block];
            int width = texture->Width >> 6;
            MipAddresses[2] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        for (int i = 0; i < NumTextures; i++) {
            switch (Textures[i].Unknown48) {
            case 0:
            case 1:
                Textures[i].Unknown40 = 1;
                switch (Textures[i].TexelFormat) {
                case 0x13:
                    Textures[i].Unknown44 = GM_TEXTYPE_LOCKED;
                    break;
                case 0:
                    Textures[i].Unknown44 = GM_TEXTYPE_LOCKED8H;
                    break;
                case 0x1B:
                    Textures[i].Unknown44 = GM_TEXTYPE_DYNAMIC;
                    break;
                }
                break;
            case 2:
                Textures[i].Unknown40 = 0;
                break;
            }
        }
    }

    int largest = 0;
    for (int i = 0; i < NumTextures; i++) {
        if (Textures[i].TexelFormat == 0x13) {
            int size = Textures[i].Width * Textures[i].Height;
            if (largest < size) {
                largest = size;
            }
        }
    }
    if (largest) {
        char* buffer = static_cast<char*>(REAL__MEM_alloc("swizzle buffer", largest, 0x10));
        for (int i = 0; i < NumTextures; i++) {
            tPS2TexEntry* texture = &Textures[i];
            if (texture->TexelFormat == 0x13) {
                texture->Unknown3C = true;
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
        Textures[i].Unknown58 = Textures[i].Unknown58 * 0.8f;
    }
    bool changed = false;
    cGame* game = cAppMan::TheAppMan->Game;
    if (game && game->CourseConf) {
        int mode = game->NumViews;
        if (Unknown78 != mode) {
            Unknown78 = mode;
            changed = true;
        }
    }
    if (changed) {
        UpdateLodSettings();
        for (i = 0; i < NumTextures; i++) {
            switch (Textures[i].Unknown48) {
            case 0:
            case 1:
                Textures[i].Unknown4C = Unknown00;
                Textures[i].Unknown50 = Unknown04;
                Textures[i].Unknown54 = Unknown08;
                break;
            case 2:
                Textures[i].Unknown4C = 1;
                Textures[i].Unknown54 = 0;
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
    Unknown20 = 0;
    NumLockedTextures = 0;
    LoadTextures = new ("mLoadTexNodes", flags ^ 0x10) tPS2TexEntry[0x200];
    Unknown18 = flags;
}
#endif

INCLUDE_ASM("render/bxps2tex", freeTextures__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::freeTextures()
{
    for (int i = 0; i < NumTextures; i++) {
        if (Textures[i].Unknown28) {
            delete[] Textures[i].Unknown28;
            Textures[i].Unknown28 = 0;
        }
        if (Textures[i].Unknown34) {
            delete[] Textures[i].Unknown34;
            Textures[i].Unknown34 = 0;
        }
    }
    NumTextures = 0;
    Unknown14 = 0;
    if (Unknown2C) {
        Unknown30 = 0;
        BlockSizes = 0;
        Blocks = 0;
        Unknown2C = 0;
        Unknown38 = 0;
    }
    if (Slots) {
        Slots = 0;
    }
    NumSlots = 0;
    Unknown70 = -1;
    Unknown74 = -1;
    Slots = 0;
}
#endif

INCLUDE_ASM("render/bxps2tex", EvictBlock__10cPS2TexManii);
#ifdef SKIP_ASM
int cPS2TexMan::EvictBlock(int size, int skip)
{
    int best = -1;
    float bestPriority = 0.0f;
    for (int i = Unknown40; i < Unknown2C; i++) {
        tPS2TexBlockSize* blockSize = &BlockSizes[i];
        if (blockSize->Size == size || (blockSize->Size > size && blockSize->Count >= 2)) {
            for (tPS2TexBlock* block = blockSize->First; block; block = block->Next) {
                if (block->Texture < 0) {
                    return block->Index;
                }
                float priority = Textures[block->Texture].Unknown58 * BlockSizes[i].Size;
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
            float priority = Textures[texture].Unknown58;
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
    texture->Unknown58 += 1.0f;
    int otherBlock;
    int otherSlot;
    if (slot == 1) {
        if (textureId == Unknown70) {
            return 0;
        }
        Unknown70 = textureId;
        if (Unknown74 >= 0) {
            otherBlock = Textures[Unknown74].Block;
            otherSlot = Textures[Unknown74].Slot;
        } else {
            otherBlock = -1;
            otherSlot = -1;
        }
    } else {
        if (textureId == Unknown74) {
            return 0;
        }
        Unknown74 = textureId;
        if (Unknown70 >= 0) {
            otherBlock = Textures[Unknown70].Block;
            otherSlot = Textures[Unknown70].Slot;
        } else {
            otherBlock = -1;
            otherSlot = -1;
        }
    }
    unsigned long* p = packet;
    *p++ = 0x10000001;
    p[0] = 0;
    p[1] = 0x1100000000000000;
    p[2] = 0;
    packet = p + 3;
    int result = 1;
    if (texture->Block < 0) {
        result = 2;
        texture->Block = EvictBlock(texture->Unknown0C, otherBlock);
        Blocks[texture->Block].Texture = textureId;
        AddUploadPacket(textureId, packet, Blocks[texture->Block].Address);
    }
    int palette;
    switch (texture->TexelFormat) {
    case 0x13:
    case 0x1B:
        if (texture->Slot < 0) {
            texture->Slot = EvictSlot(otherSlot);
            Slots[texture->Slot].Texture = textureId;
            AddClutUploadPacket(textureId, packet, Slots[texture->Slot].Unknown00);
        }
        palette = Slots[texture->Slot].Unknown00;
        break;
    default:
        palette = 0;
        break;
    }
    if (texture->Unknown40) {
        unsigned long* p = packet;
        *p++ = 0x10000005;
        p[0] = 0;
        p[1] = 0x1100000000000000;
        p[2] = 0x5000000400000000;
        p[3] = 0x1000000000008003;
        p[4] = 0xE;
        packet = p + 5;
    } else {
        unsigned long* p = packet;
        *p++ = 0x10000004;
        p[0] = 0;
        p[1] = 0x1100000000000000;
        p[2] = 0x5000000300000000;
        p[3] = 0x1000000000008002;
        p[4] = 0xE;
        packet = p + 5;
    }
    unsigned long tex0;
    unsigned long tex1;
    unsigned long miptbp;
    if (slot == 1) {
        tex0 = 6;
        tex1 = 0x14;
        miptbp = 0x34;
    } else {
        tex0 = 7;
        tex1 = 0x15;
        miptbp = 0x35;
    }
    int width = texture->Width;
    if (width < 64) {
        width = 64;
    }
    unsigned long* q = packet;
    *q++ = texture->Unknown4C | (static_cast<unsigned long>(texture->Unknown40) << 2) |
            (static_cast<unsigned long>(1) << 5) | (static_cast<unsigned long>(5) << 6) |
            (static_cast<unsigned long>(texture->Unknown50) << 19) |
            (static_cast<unsigned long>(texture->Unknown54) << 32);
    q[0] = tex1;
    q[1] = Blocks[texture->Block].Address | (static_cast<unsigned long>(width / 64) << 14) |
            (static_cast<unsigned long>(texture->TexelFormat) << 20) |
            (static_cast<unsigned long>(texture->WidthLog2) << 26) |
            (static_cast<unsigned long>(texture->HeightLog2) << 30) | (static_cast<unsigned long>(1) << 34) |
            (static_cast<unsigned long>(palette) << 37) | (static_cast<unsigned long>(1) << 61);
    q[2] = tex0;
    packet = q + 3;
    if (texture->Unknown40) {
        q[3] = MipAddresses[texture->Unknown44];
        q[4] = miptbp;
        packet = q + 5;
    }
    return result;
}
#endif

// Descriptive name: a doubleword of the scratchpad (0x70000000), where retail builds the packet.
static inline unsigned long& scratchpad(int offset)
{
    return *reinterpret_cast<unsigned long*>(0x70000000 + offset);
}

INCLUDE_ASM("render/bxps2tex", UploadImage__10cPS2TexManii);
#ifdef SKIP_ASM
void cPS2TexMan::UploadImage(int textureId, int address)
{
    tPS2TexEntry* texture = &Textures[textureId];
    int bytes;
    switch (texture->TexelFormat) {
    case 0:
    case 1:
        bytes = 4;
        break;
    case 2:
        bytes = 2;
        break;
    case 19:
    case 27:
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
    unsigned long bitblt = (format << 24) | ((format << 56) | ((static_cast<unsigned long>(rowBlocks) << 48) |
            (static_cast<unsigned long>(address) << 32)));
    unsigned long ref = (quadwords | 0x30000000) |
            (static_cast<unsigned long>(reinterpret_cast<int>(texture->Data)) << 32);
    scratchpad(0x0) = 0x10000006;
    scratchpad(0x8) = 0;
    scratchpad(0x10) = 0x1000000000000004;
    scratchpad(0x18) = 0xE;
    scratchpad(0x20) = bitblt;
    scratchpad(0x28) = 0x50;
    scratchpad(0x30) = 0;
    scratchpad(0x38) = 0x51;
    scratchpad(0x40) = width | (static_cast<unsigned long>(height) << 32);
    scratchpad(0x48) = 0x52;
    scratchpad(0x50) = 0;
    scratchpad(0x58) = 0x53;
    scratchpad(0x60) = quadwords | 0x800000000000000;
    scratchpad(0x68) = 0;
    scratchpad(0x70) = ref;
    scratchpad(0x78) = 0;
    scratchpad(0x80) = 0x70000002;
    scratchpad(0x88) = 0;
    scratchpad(0x90) = 0x1000000000008001;
    scratchpad(0x98) = 0xE;
    scratchpad(0xA0) = 0;
    scratchpad(0xA8) = 0x3F;
    FlushCache(0);
    sendGifChain(reinterpret_cast<void*>(0x70000000), 6);
}
#endif

INCLUDE_ASM("render/bxps2tex", AddUploadPacket__10cPS2TexManiRPUli);
#ifdef SKIP_ASM
void cPS2TexMan::AddUploadPacket(int textureId, unsigned long*& packet, int value)
{
    tPS2TexEntry* texture = &Textures[textureId];
    int format = texture->TexelFormat;
    int width = texture->Width;
    int height = texture->Height;
    int bytes;
    switch (format) {
    case 0:
    case 1:
        bytes = 4;
        break;
    case 2:
        bytes = 2;
        break;
    case 19:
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
    *p++ = 0x10000001;
    int quadwords = (width * bytes * height) >> 4;
    p[0] = 0;
    p[1] = 0;
    p[2] = static_cast<unsigned long>(static_cast<unsigned int>(quadwords + 6) | 0x50000000) << 32;
    p[3] = 0x10000006;
    p[4] = 0;
    p[5] = 0x1000000000000004;
    p[6] = 0xE;
    p[7] = (static_cast<unsigned long>(format) << 24) | ((static_cast<unsigned long>(format) << 56) |
            ((static_cast<unsigned long>(rowBlocks) << 48) | (static_cast<unsigned long>(value) << 32)));
    p[8] = 0x50;
    p[9] = 0;
    p[10] = 0x51;
    p[11] = width | (static_cast<unsigned long>(height) << 32);
    p[12] = 0x52;
    p[13] = 0;
    p[14] = 0x53;
    p[15] = quadwords | 0x800000000000000;
    p[16] = 0;
    p[17] = (quadwords | 0x30000000) | (static_cast<unsigned long>(reinterpret_cast<int>(texture->Data)) << 32);
    p[18] = 0;
    p[19] = 0x10000003;
    p[20] = 0;
    p[21] = 0;
    p[22] = 0x5000000200000000;
    p[23] = 0x1000000000008001;
    p[24] = 0xE;
    p[25] = 0;
    p[26] = 0x3F;
    packet = p + 27;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddClutUploadPacket__10cPS2TexManiRPUli);
#ifdef SKIP_ASM
void cPS2TexMan::AddClutUploadPacket(int textureId, unsigned long*& packet, int value)
{
    unsigned long* p = packet;
    *p++ = 0x10000007;
    p[2] = 0x5000004800000000;
    p[3] = 0x1000000000000004;
    p[4] = 0xE;
    p[5] = (static_cast<unsigned long>(value) << 32) | 0x1000000000000;
    p[6] = 0x50;
    p[8] = 0x51;
    p[9] = 0x1000000010;
    p[10] = 0x52;
    p[12] = 0x53;
    p[13] = 0x800000000000040;
    p[0] = 0;
    p[1] = 0;
    p[7] = 0;
    p[11] = 0;
    p[14] = 0;
    p[15] = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(Textures[textureId].Palette)) << 32) |
            0x30000040;
    p[16] = 0;
    p[17] = 0x10000002;
    p[18] = 0;
    p[19] = 0x1000000000008001;
    p[20] = 0xE;
    p[21] = 0;
    p[22] = 0x3F;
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
    CurrentUnknown1C = -1;
    NumWindows = 0;
    CurrentUnknown20 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetDefaultState__16cPS2DrawStateManP13tPS2DrawState);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetDefaultState(tPS2DrawState* state)
{
    state->Unknown0F = 3;
    state->Unknown12 = 1;
    state->Unknown13 = 2;
    state->Unknown06 = 12;
    state->Unknown0E = 0;
    state->Unknown04 = 0;
    state->Unknown10 = 0;
    state->Unknown00 = 0;
    state->Unknown11 = 0;
    state->Unknown14 = 0;
    state->Unknown15 = 0;
    state->Unknown0C = 0;
    state->Unknown16 = 0;
    state->Unknown17 = 0;
    state->Unknown0D = 0;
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
    func_002CFC00(NumSorted, SortKeys, SortTemp);
    for (int i = 0; i < NumSorted; i++) {
        int index = SortKeys[i] >> 16;
        SortKeys[i] = (index << 16) | (static_cast<unsigned int>(Sorted[index]->SortKey) >> 16);
    }
    func_002CFC00(NumSorted, SortKeys, SortTemp);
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
// 97.3%, see doc/problematic_functions.md
// Makes the draw state node of the current state current: one already queued with the current textures, or a new one.
// A linked node (linked != 0) hangs off the last node instead of being sorted on its own.
void cPS2DrawStateMan::SelectDrawState(int linked)
{
    tDrawStateNode* last = CurrentDrawState;
    tDrawStateNode* first = CurrentTexState->DrawStates;
    for (tDrawStateNode* node = first; node != 0; node = node->Next) {
        if (node->Unknown1C == CurrentUnknown1C && node->Unknown20 == CurrentUnknown20 && node->Unknown34 == 0 &&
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
    added->Unknown1C = CurrentUnknown1C;
    added->Unknown20 = CurrentUnknown20;
    added->TexState = CurrentTexState;
    added->Unknown2C = 0;
    added->Unknown30 = 0;
    added->Unknown34 = linked;
    added->Unknown38 = 0;
    CurrentDrawState = added;
    CurrentStateValid = true;
    if (linked && last) {
        last->Unknown38 = added;
        last->Unknown34 = 1;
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
void cPS2DrawStateMan::SetZBuffer(int a, int b)
{
    Unknown_FA64 = a;
    Unknown_FA68 = b;
}
#endif

INCLUDE_ASM("render/bxps2tex", SelectViewState__16cPS2DrawStateManPC8t4Matrix);
#ifdef SKIP_ASM
// Descriptive names: isSameVector and isSameMatrix. SSX 3's bxps2deferman.cpp has this pair.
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
    CurrentUnknown1C = -1;
    for (int i = 0; i < NumViewStates; i++) {
        if (isSameVector(ViewStates[i].ScreenOffset, in->ScreenOffset) &&
            isSameVector(ViewStates[i].ScreenScale, in->ScreenScale) &&
            isSameMatrix(ViewStates[i].ViewProj, in->ViewProj) &&
            isSameMatrix(ViewStates[i].WorldClip, in->WorldClip)) {
            CurrentUnknown1C = i;
            break;
        }
    }
    if (CurrentUnknown1C < 0) {
        ViewStates[NumViewStates].World = in->World;
        ViewStates[NumViewStates].View = in->View;
        ViewStates[NumViewStates].WorldView = in->WorldView;
        ViewStates[NumViewStates].GuardScale = in->GuardScale;
        ViewStates[NumViewStates].GuardOffset = in->GuardOffset;
        ViewStates[NumViewStates].ViewProj = in->ViewProj;
        ViewStates[NumViewStates].WorldClip = in->WorldClip;
        ViewStates[NumViewStates].ScreenScale = in->ScreenScale;
        ViewStates[NumViewStates].ScreenOffset = in->ScreenOffset;
        CurrentUnknown1C = NumViewStates;
        NumViewStates++;
    }
    CurrentStateValid = false;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetScissor__16cPS2DrawStateManP11tWindowRect);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetScissor(tWindowRect* window)
{
    CurrentUnknown20 = -1;
    for (int i = 0; i < NumWindows; i++) {
        if (Windows[i].X == window->X && Windows[i].Y == window->Y && Windows[i].W == window->W &&
            Windows[i].H == window->H) {
            CurrentUnknown20 = i;
            break;
        }
    }
    if (CurrentUnknown20 < 0) {
        int index = NumWindows;
        CurrentUnknown20 = index;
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
    if (state->Unknown0E != Current.Unknown0E) {
        Current.Unknown0E = state->Unknown0E;
        CurrentStateValid = false;
    }
    if (state->Unknown04 != Current.Unknown04) {
        Current.Unknown04 = state->Unknown04;
        CurrentStateValid = false;
    }
    if (state->Unknown0F != Current.Unknown0F) {
        Current.Unknown0F = state->Unknown0F;
        CurrentStateValid = false;
    }
    if (state->Unknown10 != Current.Unknown10) {
        Current.Unknown10 = state->Unknown10;
        CurrentStateValid = false;
    }
    if (state->Unknown00 != Current.Unknown00) {
        Current.Unknown00 = state->Unknown00;
        CurrentStateValid = false;
    }
    if (state->Unknown11 != Current.Unknown11) {
        Current.Unknown11 = state->Unknown11;
        CurrentStateValid = false;
    }
    if (state->Unknown12 != Current.Unknown12) {
        Current.Unknown12 = state->Unknown12;
        CurrentStateValid = false;
    }
    if (state->Unknown13 != Current.Unknown13) {
        Current.Unknown13 = state->Unknown13;
        CurrentStateValid = false;
    }
    if (state->Unknown06 != Current.Unknown06) {
        Current.Unknown06 = state->Unknown06;
        CurrentStateValid = false;
    }
    if (state->Unknown15 != Current.Unknown15) {
        Current.Unknown15 = state->Unknown15;
        CurrentStateValid = false;
    }
    if (state->Unknown14 != Current.Unknown14) {
        Current.Unknown14 = state->Unknown14;
        CurrentStateValid = false;
    }
    if (state->Unknown0C != Current.Unknown0C) {
        Current.Unknown0C = state->Unknown0C;
        CurrentStateValid = false;
    }
    if (state->Unknown17 != Current.Unknown17) {
        Current.Unknown17 = state->Unknown17;
        CurrentStateValid = false;
    }
    if (state->Unknown16 != Current.Unknown16) {
        Current.Unknown16 = state->Unknown16;
        CurrentStateValid = false;
    }
    if (state->Unknown0D != Current.Unknown0D) {
        Current.Unknown0D = state->Unknown0D;
        CurrentStateValid = false;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", SetStateAndTextures__16cPS2DrawStateManP13tPS2DrawState);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetStateAndTextures(tPS2DrawState* state)
{
    setState(state);
    SetTextures(state->Unknown08, state->Unknown0A);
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
    if (CurrentDrawState->Unknown2C == 0) {
        CurrentDrawState->Unknown2C = reinterpret_cast<int>(start);
        CurrentDrawState->Unknown30 = end;
    } else {
        unsigned long* tag = CurrentDrawState->Unknown30;
        tag[0] = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(start)) << 32) | 0x20000000;
        tag[1] = 0;
        CurrentDrawState->Unknown30 = end;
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
    CurrentUnknown1C = -1;
    CurrentUnknown20 = -1;
    SetDefaultState(&Current);
    WriteDrawState(chain);
    SortDrawStates();
    for (int i = 0; i < NumSorted; i++) {
        for (tDrawStateNode* node = Sorted[SortKeys[i] >> 16]; node; node = node->Unknown38) {
            if (texState != node->TexState) {
                texState = node->TexState;
                if (texState->TextureA >= 0) {
                    texMan->EnsureResident(texState->TextureA, 1, chain);
                }
                if (texState->TextureB >= 0) {
                    texMan->EnsureResident(texState->TextureB, 2, chain);
                }
            }
            SetupDrawState(node, node->Unknown1C, node->Unknown20, chain);
            node->Unknown30[0] = 0x60000000;
            node->Unknown30[1] = 0;
            *chain++ = static_cast<unsigned long>(static_cast<unsigned int>(node->Unknown2C)) << 32 | 0x50000000;
            *chain++ = 0;
        }
    }
    cGame* game = cAppMan::TheAppMan->Game;
    if (game && game->unknownSlot3()) {
        texMan->EnsureResident(cAppMan::TheAppMan->EffectsLoader->Textures[28], 1, chain);
    }
    *chain++ = 0x70000000;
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
    *p++ = 0x10000001;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x1000000000000000;
    packet = p + 3;
    WriteVu1ProgramSetup(state.Unknown10, 0, reinterpret_cast<int>(state.Unknown00), packet);
    cGSPacket list;
    list.NumEntries = 0;
    list.Start = packet;
    list.Next = packet + 6;
    list.setClamp(state.Unknown14, 1);
    list.setAlpha(state.Unknown15, state.Unknown0C, 1);
    list.setZBuffer(Unknown_FA68, Unknown_FA64, state.Unknown11, 1);
    list.setTest(state.Unknown12, state.Unknown13, state.Unknown06, 1);
    list.setClamp(state.Unknown16, 2);
    list.setAlpha(state.Unknown17, state.Unknown0D, 2);
    list.setZBuffer(Unknown_FA68, Unknown_FA64, state.Unknown11, 2);
    list.setTest(state.Unknown12, state.Unknown13, state.Unknown06, 2);
    list.closeList(packet, 1);
}
#endif

INCLUDE_ASM("render/bxps2tex", SetupDrawState__16cPS2DrawStateManP14tDrawStateNodeiiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetupDrawState(tDrawStateNode* node, int viewState, int window, unsigned long*& packet)
{
    unsigned long* p = packet;
    *p++ = 0x10000001;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x1000000000000000;
    packet = p + 3;
    if (node->State.Unknown10) {
        if (Current.Unknown10 != node->State.Unknown10) {
            Current.Unknown10 = node->State.Unknown10;
            CurrentUnknown1C = viewState;
            Current.Unknown00 = node->State.Unknown00;
            WriteVu1ProgramSetup(Current.Unknown10, 0, reinterpret_cast<int>(Current.Unknown00), packet);
        } else if (viewState != CurrentUnknown1C) {
            Current.Unknown10 = node->State.Unknown10;
            CurrentUnknown1C = viewState;
            Current.Unknown00 = node->State.Unknown00;
            WriteVu1ProgramSetup(Current.Unknown10, 1, reinterpret_cast<int>(Current.Unknown00), packet);
        }
        if (Current.Unknown00 != node->State.Unknown00) {
            Current.Unknown10 = node->State.Unknown10;
            Current.Unknown00 = node->State.Unknown00;
            CurrentUnknown1C = viewState;
            WriteVu1ProgramSetup(Current.Unknown10, 2, reinterpret_cast<int>(Current.Unknown00), packet);
        }
    }
    cGSPacket list;
    list.NumEntries = 0;
    list.Start = packet;
    list.Next = packet + 6;
    if (window != CurrentUnknown20) {
        CurrentUnknown20 = window;
        if (window >= 0) {
            list.setScissor(Windows[window].X, Windows[window].W, Windows[window].Y, Windows[window].H);
        }
    }
    if (Current.Unknown11 != node->State.Unknown11) {
        Current.Unknown11 = node->State.Unknown11;
        list.setZBuffer(Unknown_FA68, Unknown_FA64, Current.Unknown11, 1);
        list.setZBuffer(Unknown_FA68, Unknown_FA64, Current.Unknown11, 2);
    }
    if (Current.Unknown12 != node->State.Unknown12 || Current.Unknown13 != node->State.Unknown13 ||
        Current.Unknown06 != node->State.Unknown06) {
        Current.Unknown12 = node->State.Unknown12;
        Current.Unknown13 = node->State.Unknown13;
        Current.Unknown06 = node->State.Unknown06;
        list.setTest(Current.Unknown12, Current.Unknown13, Current.Unknown06, 1);
        list.setTest(Current.Unknown12, Current.Unknown13, Current.Unknown06, 2);
    }
    if (Current.Unknown14 != node->State.Unknown14) {
        Current.Unknown14 = node->State.Unknown14;
        list.setClamp(Current.Unknown14, 1);
    }
    if (Current.Unknown15 != node->State.Unknown15 || Current.Unknown0C != node->State.Unknown0C) {
        Current.Unknown15 = node->State.Unknown15;
        Current.Unknown0C = node->State.Unknown0C;
        list.setAlpha(Current.Unknown15, Current.Unknown0C, 1);
    }
    if (Current.Unknown16 != node->State.Unknown16) {
        Current.Unknown16 = node->State.Unknown16;
        if (Current.Unknown16 != 2) {
            list.setClamp(Current.Unknown16, 2);
        }
    }
    if (Current.Unknown17 != node->State.Unknown17 || Current.Unknown0D != node->State.Unknown0D) {
        Current.Unknown17 = node->State.Unknown17;
        Current.Unknown0D = node->State.Unknown0D;
        list.setAlpha(Current.Unknown17, Current.Unknown0D, 2);
    }
    list.closeList(packet, 1);
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteScissor__16cPS2DrawStateManiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteScissor(int window, unsigned long*& packet)
{
    unsigned long* p = packet;
    *p++ = 0x10000004;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000300000000;
    p[3] = 0x1000000000008002;
    p[4] = 0xE;
    p[5] = Windows[window].X | (static_cast<unsigned long>(Windows[window].X + (Windows[window].W - 1)) << 16) |
            (static_cast<unsigned long>(Windows[window].Y) << 32) |
            (static_cast<unsigned long>(Windows[window].Y + (Windows[window].H - 1)) << 48);
    p[6] = 0x40;
    p[7] = Windows[window].X | (static_cast<unsigned long>(Windows[window].X + (Windows[window].W - 1)) << 16) |
            (static_cast<unsigned long>(Windows[window].Y) << 32) |
            (static_cast<unsigned long>(Windows[window].Y + (Windows[window].H - 1)) << 48);
    p[8] = 0x41;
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
    case 0: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x2A;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 3: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x44;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 4: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x46;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 8: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x49;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 5: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x48;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 6: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x81;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 7: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x42;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 2: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x89;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 1: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x6A;
        p[6] = reg;
        packet = p + 7;
        break;
    }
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
        reg = 8;
        break;
    case 2:
        reg = 9;
        break;
    default:
        reg = 8;
        break;
    }
    unsigned long* p = packet;
    *p++ = 0x10000003;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000200000000;
    p[3] = 0x1000000000008001;
    p[4] = 0xE;
    packet = p + 5;
    // The GS's CLAMP register: how u and v wrap, then the region's lowest u.
    *packet++ = static_cast<unsigned long>(mode == 1 ? 1 : 0) | (static_cast<unsigned long>(mode == 1 ? 1 : 0) << 2) |
            (static_cast<unsigned long>(0) << 4);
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
        reg = 0x4E;
        break;
    case 2:
        reg = 0x4F;
        break;
    default:
        reg = 0x4E;
        break;
    }
    unsigned long* p = packet;
    *p++ = 0x10000003;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000200000000;
    p[3] = 0x1000000000008001;
    p[4] = 0xE;
    unsigned long value = Unknown_FA68 | (static_cast<unsigned long>(Unknown_FA64 - 0x30) << 24);
    packet = p + 6;
    if (mode == 1) {
        value |= 0x100000000;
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
        reg = 0x47;
        break;
    case 2:
        reg = 0x48;
        break;
    default:
        reg = 0x47;
        break;
    }
    int alphaMethod;
    switch (alphaTest) {
    case 1:
        alphaMethod = 2;
        break;
    case 2:
        alphaMethod = 6;
        break;
    case 0:
    default:
        alphaMethod = 1;
        break;
    }
    unsigned long* p = packet;
    *p++ = 0x10000003;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000200000000;
    p[3] = 0x1000000000008001;
    p[4] = 0xE;
    packet = p + 5;
    int depthMethod = 1;
    switch (depthTest) {
    case 0:
        depthMethod = 3;
        break;
    case 1:
        depthMethod = 2;
        break;
    case 2:
        depthMethod = 1;
        break;
    }
    *packet++ = 1 | (static_cast<unsigned long>(alphaMethod) << 1) |
            (static_cast<unsigned long>(static_cast<int>(reference * 128.0f)) << 4) |
            (static_cast<unsigned long>(1) << 16) | (static_cast<unsigned long>(depthMethod) << 17);
    *packet++ = reg;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteVu1ProgramSetup__16cPS2DrawStateManiiiRPUl);
#ifdef SKIP_ASM
// 93.1%, see doc/problematic_functions.md
// The patch shaders' VU1 programs (DMA chains).
// Descriptive name: The VU1 program of shader 1.
extern char gVu1Shader1Program[];
// Descriptive name: The VU1 program of shader 2.
extern char gVu1Shader2Program[];
// Descriptive name: The VU1 program of shader 3.
extern char gVu1Shader3Program[];
// Descriptive name: The VU1 program of shader 4.
extern char gVu1Shader4Program[];
// Descriptive name: The VU1 program of shader 5.
extern char gVu1Shader5Program[];
// Descriptive name: The VU1 program of shader 6.
extern char gVu1Shader6Program[];
// Descriptive name: The VU1 program of shader 7.
extern char gVu1Shader7Program[];
// Descriptive name: The VU1 program of shaders 8 and 9.
extern char gVu1Shader8Program[];

// Descriptive name. Adds count vectors to the packet, two doublewords each.
static inline void addVectors(unsigned long*& packet, const void* vectors, int count)
{
    const unsigned long* from = reinterpret_cast<const unsigned long*>(vectors);
    while (count--) {
        *packet++ = *from++;
        *packet++ = *from++;
    }
}

// Adds what a patch shader needs to the packet. Stage 0 calls its VU1 program and sends the clip matrix with the
// shader's constants, stage 1 sends the matrix again for another view, stage 2 only calls the microprogram (8 and 9).
void cPS2DrawStateMan::WriteVu1ProgramSetup(int shader, int stage, int microprogram, unsigned long*& packet)
{
    tDeferViewState& view = ViewStates[CurrentUnknown1C];
    const unsigned long* constants = reinterpret_cast<const unsigned long*>(&view);
    switch (shader) {
    case 0:
        break;
    case 3:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader3Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C2D000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Unknown534[0]) << 32) | 0x30000022;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 2:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader2Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C41000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Unknown534[1]) << 32) | 0x30000036;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 1:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader1Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C5D000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Unknown534[2]) << 32) | 0x30000052;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 4:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader4Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C41000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = static_cast<cPS2BezierMan*>(cAppMan::TheAppMan->GraphicsMan->GetBezierMan());
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Unknown534[3]) << 32) | 0x30000036;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 5:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader5Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000007;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C06000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            p[17] = 0x10000004;
            p[18] = 0;
            p[19] = 0;
            p[20] = 0x6C0103C800000000;
            p[21] = 0x302EC00000008000;
            p[22] = 0x412;
            p[23] = 0;
            p[24] = 0x6C0103E400000000;
            p[25] = 0x302EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 6:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader6Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000008;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C07000000000000;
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
            *p++ = 0x10000008;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C07000000000000;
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
    case 7:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader7Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000008;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C07000000000000;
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
            *p++ = 0x10000008;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C07000000000000;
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
    case 8:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader8Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000007;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C06000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            p[17] = 0x10000004;
            p[18] = 0;
            p[19] = 0;
            p[20] = 0x6C0103C800000000;
            p[21] = 0x300EC00000008000;
            p[22] = 0x412;
            p[23] = 0;
            p[24] = 0x6C0103E400000000;
            p[25] = 0x300EC00000008000;
            p[26] = 0x412;
            p[27] = 0x10000005;
            p[28] = 0;
            p[29] = 0;
            p[30] = 0x6C04039200000000;
            p[31] = 0x312E400000008000;
            p[32] = 0x412;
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
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            p[15] = 0x10000005;
            p[16] = 0;
            p[17] = 0;
            p[18] = 0x6C04039200000000;
            p[19] = 0x312E400000008000;
            p[20] = 0x412;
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
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        case 2:
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        break;
    case 9:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader8Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000004;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C0103C800000000;
            p[5] = 0x300EC00000008000;
            p[6] = 0x412;
            p[7] = 0;
            p[8] = 0x6C0103E400000000;
            p[9] = 0x300EC00000008000;
            p[10] = 0x412;
            packet = p + 11;
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        case 1:
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        case 2:
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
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
    if (a->Unknown04 == b->Unknown04 && a->Unknown0E == b->Unknown0E && a->Unknown0F == b->Unknown0F &&
        a->Unknown10 == b->Unknown10 && a->Unknown00 == b->Unknown00 && a->Unknown11 == b->Unknown11 &&
        a->Unknown12 == b->Unknown12 && a->Unknown13 == b->Unknown13 && a->Unknown06 == b->Unknown06 &&
        a->Unknown14 == b->Unknown14 && a->Unknown15 == b->Unknown15 && a->Unknown0C == b->Unknown0C &&
        a->Unknown16 == b->Unknown16 && a->Unknown17 == b->Unknown17 && a->Unknown0D == b->Unknown0D) {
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
int cPS2DrawStateMan::getSortKey()
{
    int depth = 19 - CurrentDrawState->State.Unknown0F;
    int mode;
    switch (static_cast<int>(CurrentDrawState->State.Unknown0E)) {
    case 0:
        mode = 0x3FF;
        break;
    case 1:
        mode = 0x3FE;
        break;
    case 2:
        mode = CurrentDrawState->State.Unknown04;
        break;
    default:
        mode = 0;
        break;
    }
    int type;
    switch (CurrentDrawState->State.Unknown10) {
    case 3:
        type = 4;
        break;
    case 2:
        type = 5;
        break;
    case 1:
        type = 7;
        break;
    case 4:
        type = 6;
        break;
    case 5:
        type = 3;
        break;
    case 8:
    case 9:
        type = 2;
        break;
    case 6:
    case 7:
    case 10:
        type = 1;
        break;
    case 0:
    default:
        type = 0;
        break;
    }
    int unknown = 0;
    if (CurrentDrawState->Unknown1C >= 0) {
        unknown = CurrentDrawState->Unknown1C;
    }
    int texture = 0;
    if (CurrentTexState->TextureA >= 0) {
        texture = CurrentTexState->TextureA;
    }
    int key = (depth << 27) | unknown;
    key |= ((type << 14) | (mode << 17));
    key |= texture << 5;
    return key;
}
#endif

INCLUDE_ASM("render/bxps2tex", setDefaults__13tPS2DrawState);

INCLUDE_RODATA("render/bxps2tex", D_00390B10);

INCLUDE_ASM("render/bxps2tex", __tf13tPS2DrawState);

INCLUDE_ASM("render/bxps2tex", func_001C7250__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001C7250(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
