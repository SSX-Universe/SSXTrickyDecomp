#ifndef RENDER_BXPS2TEX_H
#define RENDER_BXPS2TEX_H

#include "render/graphicsman.h"

// The game's debug print (0x0023D5D0).
void debug_printf(const char* format, ...);

// A list of GS register writes being built: each entry is a 64-bit value followed by its register number. The code is
// in tu_001C03E8; the class and function names are the SSX 3 decomp's stand-ins
// (render/bxps2ds.h), the members' are descriptive.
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

// One texture of the PS2 texture manager (0x5C bytes; SSX 3 has a pointer to a 0x58 byte record per texture
// instead). Only what decompiled code uses is named.
struct tPS2TexEntry {
    /* 0x00 */ eGMTexLockType Unknown00;
    /* 0x04 */ char Name[8];
    /* 0x0C */ int Unknown0C; // its size in 256 byte units
    /* 0x10 */ int Width;
    /* 0x14 */ int WidthLog2; // -1 unless the width is a power of two up to 512
    /* 0x18 */ int Height;
    /* 0x1C */ int HeightLog2;
    /* 0x20 */ int TexelFormat; // 0 is 32 bit, 2 is 16 bit, 0x13 is 8 bit with a palette
    /* 0x24 */ int Block; // the texture's block in the manager's block table, or -1
    /* 0x28 */ char* Unknown28; // freed with the texture
    /* 0x2C */ char* Data;
    /* 0x30 */ int Slot; // its slot in the manager's slot list, or -1
    /* 0x34 */ char* Unknown34; // freed with the texture
    /* 0x38 */ char* Palette;
    /* 0x3C */ bool Unknown3C; // the data is swizzled
    /* 0x40 */ int Unknown40;
    /* 0x44 */ eGMTexLockType Unknown44;
    /* 0x48 */ eGMTexLockType Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ float Unknown58; // how much the texture is wanted; it decays by 0.8 each update
};

// One block of GS memory in the manager's block table (0x14 bytes).
struct tPS2TexBlock {
    /* 0x00 */ int Address;
    /* 0x04 */ int Texture; // the texture that holds it, or -1
    /* 0x08 */ int Index; // its index in the block table
    /* 0x0C */ tPS2TexBlock* Next; // the next block of the same size
    /* 0x10 */ tPS2TexBlock* Previous;
};

// descriptive name: the blocks of one size (0x18 bytes).
struct tPS2TexBlockSize {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Size; // in 256 byte units
    /* 0x08 */ int Count;
    /* 0x0C */ tPS2TexBlock* Unknown0C; // set to the first block too
    /* 0x10 */ tPS2TexBlock* Unknown10;
    /* 0x14 */ tPS2TexBlock* First;
};

// Descriptive name: the textures of one size and kind, while the manager divides the GS memory up (the allocation is
// tagged "Buckets").
struct tPS2TexBucket {
    /* 0x00 */ int Size; // in 256 byte units
    // 1 locked, 2 locked in the high 8 bits, 4 a render target, 8 an 8 bit format, 0x10 in the high 8 bits' area
    /* 0x04 */ int Flags;
    /* 0x08 */ int NumTextures;
    /* 0x0C */ int NumBlocks; // how many of them can be resident at once
};

// One slot of the manager's slot list (0x10 bytes).
struct tPS2TexSlot {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Texture; // the texture in the slot, or -1
};

// The PS2 texture manager (SSX 3's cPS2TexMan, from its source file bxps2tex). Tricky's is an older layout: the
// textures are 0x5C byte entries in an array, not pointers to records. Only what decompiled code uses is declared.
class cPS2TexMan {
public:
    void Init(); // SSX 3's name (cGraphicsMan::Init calls it right after creating the manager)
    void Purge(); // SSX 3's name (cGraphicsMan::Purge calls it before deleting the manager)
    // Descriptive name: Works out the texture LOD settings from the game's current view mode.
    void UpdateLodSettings(); // sets the texture filter bias from the game's view
    // Descriptive name: Lowers every texture's use count each frame and sets the LOD values again when the view mode
    // changes.
    void UpdateTextures();
    int AddLockedFrameTexture(int width, int height, int texelFormat);
    void AddFrameTargetPacket(int textureId, unsigned long*& packet); // makes the texture the render target
    void AddClearPacket(int textureId, const tARGB& colour, unsigned long*& packet);
    void SetNewTextureData(const char* data, const char* clut, int textureId);
    // Descriptive name: starts a new list of textures to load.
    void beginLoad(int flags);
    // Descriptive name: gives up all textures and the memory laid out for them.
    void freeTextures();
    // Descriptive name: divides the GS memory up among the textures and uploads the locked ones.
    // sets the manager up (called with the four values at graphics manager 0x1714)
    void layOutMemory(int a, int b, int c, int d);
    // Descriptive name: Returns a free texture block of this size, or frees the least used one.
    int EvictBlock(int size, int skip); // finds a block for a texture of this size, throwing out the least wanted one
    // Descriptive name: Returns a free palette slot, or frees the least used one.
    int EvictSlot(int skip);
    // Descriptive name: Makes sure that a texture is in GS memory, and adds the uploads if it isn't.
    int EnsureResident(int textureId, int slot, unsigned long*& packet); // makes a texture resident for texture slot 1 or 2
    // Descriptive name: Sends a texture's image to an address in GS memory.
    void UploadImage(int textureId, int address);
    // Descriptive name: Adds the upload of a texture's image.
    void AddUploadPacket(int textureId, unsigned long*& packet, int value);
    // Descriptive name: Adds the upload of a texture's palette.
    void AddClutUploadPacket(int textureId, unsigned long*& packet, int value);
    // The texture swizzle (SSX 3's names), in render/ps2screentint.
    int Swizzle4Block(unsigned char* src, unsigned char* dst);
    int Swizzle8Block(unsigned char* src, unsigned char* dst);
    int Swizzle4Tile(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle8Tile(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle4(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle8(int width, int height, char* buffer, char* data);

    // Adds a texture (SSX 3's takes the arguments in another order). Returns its id.
    int AddTexture(const char* data, unsigned int width, unsigned int height, unsigned int mipLevels, int texelFormat,
                   const char* name, const char* clut, int clutFormat, eGMTexLockType lockType);

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int NumTextures;
    /* 0x10 */ tPS2TexEntry* Textures; // one entry per texture id
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int NumLoadTextures;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ tPS2TexEntry* LoadTextures;
    /* 0x28 */ int NumLockedTextures;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ tPS2TexBlockSize* BlockSizes; // descriptive name
    /* 0x38 */ int Unknown38;
    /* 0x3C */ tPS2TexBlock* Blocks;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ long MipAddresses[3]; // descriptive name: MIPTBP1 values, picked by the texture's Unknown44
    /* 0x68 */ int NumSlots;
    /* 0x6C */ tPS2TexSlot* Slots;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ int Unknown74;
    /* 0x78 */ int Unknown78;
};

#endif /* RENDER_BXPS2TEX_H */
