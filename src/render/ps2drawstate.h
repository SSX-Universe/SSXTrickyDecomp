#ifndef RENDER_PS2DRAWSTATE_H
#define RENDER_PS2DRAWSTATE_H

// Descriptive file name.

// The state of one GS draw call that the draw state manager (render/ps2drawstateman.h) compares and caches (0x1C bytes; the
// vtable pointer is at 0x18, its one virtual resets the state). Only the offsets are known. Which members are
// bit-fields shows in the order the compiler stores them against the bool flags (they do not alias, plain bytes do).
class tPS2DrawState {
public:
    // Descriptive name: sets every field to its default.
    virtual void setDefaults();
    /* 0x00 */ unsigned long* ShaderPacket; // the packet that sets the shader up, 0 for none
    /* 0x04 */ unsigned short AlphaSortKey; // where a sorted transparent call comes in the order
    /* 0x06 */ int AlphaReference : 16; // what the alpha test compares with (128 is 1.0f)
    /* 0x08 */ short Texture0; // -1 for none
    /* 0x0A */ short Texture1;
    /* 0x0C */ unsigned char FixAlpha0; // the constant alpha of blend modes 9 and 10
    /* 0x0D */ unsigned char FixAlpha1;
    /* 0x0E */ unsigned int AlphaSort : 8; // 0 first in its layer, 1 next, 2 by AlphaSortKey
    /* 0x0F */ unsigned int DrawLayer : 8; // higher layers are drawn later
    /* 0x10 */ unsigned int Shader : 8; // which VU1 program draws
    /* 0x11 */ unsigned int DepthMask : 8; // 1 stops depth writes
    /* 0x12 */ unsigned int DepthTest : 8;
    /* 0x13 */ unsigned int AlphaTest : 8;
    /* 0x14 */ unsigned char TextureClamp0;
    /* 0x15 */ unsigned int BlendMode0 : 8;
    /* 0x16 */ unsigned int TextureClamp1 : 8;
    /* 0x17 */ unsigned int BlendMode1 : 8;
};

inline void tPS2DrawState::setDefaults()
{
    DrawLayer = 3;
    DepthTest = 1;
    AlphaTest = 2;
    AlphaReference = 12;
    AlphaSort = 0;
    AlphaSortKey = 0;
    Shader = 0;
    ShaderPacket = 0;
    DepthMask = 0;
    TextureClamp0 = 0;
    BlendMode0 = 0;
    FixAlpha0 = 0;
    TextureClamp1 = 0;
    BlendMode1 = 0;
    FixAlpha1 = 0;
    Texture0 = -1;
    Texture1 = -1;
}

#endif /* RENDER_PS2DRAWSTATE_H */
