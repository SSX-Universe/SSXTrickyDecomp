#ifndef RENDER_BXPS2TEX_H
#define RENDER_BXPS2TEX_H

#include "render/ps2graphicsman.h"

// The PS2 texture manager (SSX 3's cPS2TexMan, from its source file bxps2tex). Tricky's is an older layout: only what
// decompiled code calls is declared. Its code is still asm in _Unknown/tu_001C0CD8.
struct tPS2TexEntry {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int Width;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Height;
    /* 0x1C */ char Unknown1C[0x40];
};

class cPS2TexMan {
public:
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ tPS2TexEntry* Textures; // one entry per texture id

    int AddLockedFrameTexture(int width, int height, int texelFormat);
    int AddFrameTargetPacket(int textureId, unsigned long*& packet); // makes the texture the render target

    // Adds a texture (SSX 3's takes the arguments in another order). Returns its id.
    int AddTexture(const char* data, unsigned int width, unsigned int height, unsigned int mipLevels, int texelFormat,
                   const char* name, const char* clut, int clutFormat, eGMTexLockType lockType);
};

#endif /* RENDER_BXPS2TEX_H */
