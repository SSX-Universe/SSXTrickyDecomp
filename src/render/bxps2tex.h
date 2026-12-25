#ifndef RENDER_BXPS2TEX_H
#define RENDER_BXPS2TEX_H

#include "render/graphicsman.h"

// How a list of registers gets to the GS (descriptive names).
enum tGSListType {
    kGSList_Call = 0, // the chain calls it as a subroutine
    kGSList_Direct = 1, // it stands in the chain
    kGSList_Unpack = 2, // it goes to the VU1's memory first, for a program to send on
};

// Descriptive name: a list of GS register writes being built. Each entry is a 64-bit value followed by its register number.
// The code is in render/bxps2ds.
struct cGSPacket {
    void setScissor(int x, int w, int y, int h); // SCISSOR_1 and SCISSOR_2
    void texFlush(); // TEXFLUSH, so that the next texture is read again
    void setAlpha(int mode, unsigned char fix, int context); // ALPHA_1 or 2 from a blend mode
    void setClamp(int mode, int context); // CLAMP_1 or 2
    void setZBuffer(unsigned int page, unsigned int format, int mask, int context); // ZBUF_1 or 2; mask 1 stops depth writes
    void setTest(int depthTest, int alphaTest, int reference, int context); // TEST_1 or 2
    void closeList(unsigned long*& chain, int type); // writes the DMA, VIF and GIF tags and adds the list to the chain

    /* 0x0 */ int NumEntries;
    /* 0x4 */ unsigned long* Next; // where the next entry goes
    /* 0x8 */ unsigned long* Start; // the room for the tags, before the entries
};

// Descriptive name: which of the manager's three shared mip textures is a texture's second mip level.
enum eMipKind {
    MIP_8BIT_HIGH = 0, // for 8 bit textures in the high 8 bits of a 32 bit buffer
    MIP_8BIT = 1,
    MIP_32BIT = 2,
    MIP_NONE = 3,
};

// Descriptive name: how many textures there can be.
#define MAX_TEXTURES 0x200
// Descriptive name: how many palettes fit into GS memory at once.
#define MAX_TEXTURE_SLOTS 80

// One texture of the PS2 texture manager (0x5C bytes).
struct tPS2TexEntry {
    /* 0x00 */ eGMTexLockType LockType;
    /* 0x04 */ char Name[8];
    /* 0x0C */ int Size; // in units of 256 bytes, as all sizes and addresses in GS memory
    /* 0x10 */ int Width;
    /* 0x14 */ int WidthLog2; // -1 unless the width is a power of two up to 512
    /* 0x18 */ int Height;
    /* 0x1C */ int HeightLog2;
    /* 0x20 */ int TexelFormat; // SCE_GS_PSMCT32 and so on, from render/gsregs.h
    /* 0x24 */ int Block; // the texture's block in the manager's block table, or -1
    /* 0x28 */ char* DataMemory; // what Data was allocated as, before it was aligned
    /* 0x2C */ char* Data;
    /* 0x30 */ int Slot; // its slot in the manager's slot list, or -1
    /* 0x34 */ char* PaletteMemory; // the same for Palette
    /* 0x38 */ char* Palette;
    /* 0x3C */ bool Swizzled; // whether Data is in the order that a faster 32 bit upload needs
    /* 0x40 */ int NumMipLevels; // 0 or 1, beside the texture itself
    /* 0x44 */ eMipKind MipKind; // which of the manager's MipAddresses it uses
    /* 0x48 */ eGMTexLockType Kind; // by its name: "wrld" is DYNAMIC, "plr" LOCKED, others LOCKED8H
    /* 0x4C */ int LodLCM; // three fields of its TEX1 register
    /* 0x50 */ int LodL;
    /* 0x54 */ int LodK;
    /* 0x58 */ float Priority; // how much it is used; it decays by 0.8 each update
};

// One block of GS memory in the manager's block table (0x14 bytes).
struct tPS2TexBlock {
    /* 0x00 */ int Address;
    /* 0x04 */ int Texture; // the texture that holds it, or -1
    /* 0x08 */ int Index; // its index in the block table
    /* 0x0C */ tPS2TexBlock* Next; // the next block of the same size
    /* 0x10 */ tPS2TexBlock* Previous;
};

// Descriptive name: what the blocks of one size are for. Without a flag their textures come and go.
enum eTexBlockFlags {
    BLOCKS_IN_HIGH8 = 2, // they lie in the high 8 bits of the 32 bit buffers
    BLOCKS_LOCKED = 4,
    BLOCKS_LOCKED_HIGH8 = 8,
    BLOCKS_TARGET = 0x10, // the game draws to them
};

// Descriptive name: the blocks of one size (0x18 bytes).
struct tPS2TexBlockSize {
    /* 0x00 */ int Flags; // eTexBlockFlags
    /* 0x04 */ int Size; // in 256 byte units
    /* 0x08 */ int Count;
    /* 0x0C */ tPS2TexBlock* Unknown0C; // also the first block; nothing reads it
    /* 0x10 */ tPS2TexBlock* Unknown10; // the same
    /* 0x14 */ tPS2TexBlock* First;
};

// Descriptive name: what is special about the textures of a bucket.
enum eTexBucketFlags {
    BUCKET_LOCKED = 1,
    BUCKET_LOCKED_HIGH8 = 2, // locked in the high 8 bits
    BUCKET_TARGET = 4, // the game draws to them
    BUCKET_8BIT = 8,
    BUCKET_IN_HIGH8 = 0x10, // they got a place in the high 8 bits
    BUCKET_RIDER = 0x20, // Kind is GM_TEXTYPE_LOCKED: a rider's texture
    BUCKET_FIXED = BUCKET_LOCKED | BUCKET_LOCKED_HIGH8 | BUCKET_TARGET | BUCKET_IN_HIGH8, // each texture has its own block
};

// Descriptive name: the textures of one size and kind, while the manager divides the GS memory up (the allocation is
// tagged "Buckets").
struct tPS2TexBucket {
    /* 0x00 */ int Size; // in 256 byte units
    /* 0x04 */ int Flags; // eTexBucketFlags
    /* 0x08 */ int NumTextures;
    /* 0x0C */ int NumBlocks; // how many of them can be resident at once
};

// One slot of the manager's slot list: a place for a palette in GS memory (0x10 bytes).
struct tPS2TexSlot {
    /* 0x00 */ int Address;
    /* 0x04 */ int Size; // in 256 byte units
    /* 0x08 */ int Unknown08; // nothing uses it
    /* 0x0C */ int Texture; // the texture in the slot, or -1
};

// The PS2 texture manager. Textures are uploaded to the GS's memory when they are drawn with: each needs a block for its image
// and, if it has a palette, a slot. When there is no free one, the least used texture loses its own.
class cPS2TexMan {
public:
    void Init();
    void Purge();
    // Descriptive name: sets the LOD settings for the number of views on the screen.
    void UpdateLodSettings();
    // Descriptive name: lowers every texture's priority, and sets the LOD settings again if the number of views changed.
    void UpdateTextures();
    // Adds a texture that the game draws to. Returns its id.
    int AddLockedFrameTexture(int width, int height, int texelFormat);
    // Makes the texture the one that is drawn to.
    void AddFrameTargetPacket(int textureId, unsigned long*& packet);
    // Fills the texture that is drawn to with a colour.
    void AddClearPacket(int textureId, const tARGB& colour, unsigned long*& packet);
    void SetNewTextureData(const char* data, const char* clut, int textureId);
    // Descriptive name: starts a new list of textures to load.
    void beginLoad(int memFlags);
    // Descriptive name: gives up all textures and the memory laid out for them.
    void freeTextures();
    // Descriptive name: divides the GS memory up among the textures and uploads the locked ones.
    void layOutMemory(int start, int size, int high8Start, int high8Size);
    // Descriptive name: finds a free block for a texture of this size, or takes the least used one but skip.
    int EvictBlock(int size, int skip);
    // Descriptive name: finds a free palette slot, or takes the least used one but skip.
    int EvictSlot(int skip);
    // Descriptive name: selects a texture for texture slot 1 or 2, and uploads it if it isn't in GS memory.
    int EnsureResident(int textureId, int slot, unsigned long*& packet);
    // Descriptive name: sends a texture's image to an address in GS memory at once.
    void UploadImage(int textureId, int address);
    // Descriptive name: adds the upload of a texture's image.
    void AddUploadPacket(int textureId, unsigned long*& packet, int address);
    // Descriptive name: adds the upload of a texture's palette.
    void AddClutUploadPacket(int textureId, unsigned long*& packet, int address);
    // These change the order of a 4 or 8 bit image, so that it can be sent as a 32 bit one. They are in render/ps2screentint.
    int Swizzle4Block(unsigned char* src, unsigned char* dst);
    int Swizzle8Block(unsigned char* src, unsigned char* dst);
    int Swizzle4Tile(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle8Tile(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle4(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle8(int width, int height, char* source, char* dest);

    // Adds a texture to the list being loaded. Returns its id.
    int AddTexture(const char* data, unsigned int width, unsigned int height, unsigned int mipLevels, int texelFormat,
                   const char* name, const char* clut, int clutFormat, eGMTexLockType lockType);

    /* 0x00 */ int LodLCM; // the LOD settings of the current view mode, for the TEX1 register
    /* 0x04 */ int LodL;
    /* 0x08 */ int LodK;
    /* 0x0C */ int NumTextures;
    /* 0x10 */ tPS2TexEntry* Textures; // one entry per texture id
    /* 0x14 */ int NumPalettes;
    /* 0x18 */ int LoadMemFlags; // the memory class that loaded textures are allocated in
    /* 0x1C */ int NumLoadTextures;
    /* 0x20 */ int NumLoadPalettes;
    /* 0x24 */ tPS2TexEntry* LoadTextures;
    /* 0x28 */ int NumLockedTextures;
    /* 0x2C */ int NumBlockSizes;
    /* 0x30 */ int BlockMemory; // holds BlockSizes and Blocks
    /* 0x34 */ tPS2TexBlockSize* BlockSizes;
    /* 0x38 */ int NumBlocks;
    /* 0x3C */ tPS2TexBlock* Blocks;
    /* 0x40 */ int NumFixedBlockSizes; // the first sizes, whose blocks are never taken from their textures
    /* 0x44 */ int MipTextureHigh8; // the textures that are the second mip level of all others, one per eMipKind
    /* 0x48 */ int MipTexture8Bit;
    /* 0x4C */ int MipTexture32Bit;
    /* 0x50 */ long MipAddresses[MIP_NONE]; // their addresses for the MIPTBP1 register, picked by the texture's MipKind
    /* 0x68 */ int NumSlots;
    /* 0x6C */ tPS2TexSlot* Slots;
    /* 0x70 */ int BoundTexture1; // the texture in texture slot 1, or -1
    /* 0x74 */ int BoundTexture2; // and in slot 2
    /* 0x78 */ int NumViews; // of the game, when the LOD settings were made
};

#endif /* RENDER_BXPS2TEX_H */
