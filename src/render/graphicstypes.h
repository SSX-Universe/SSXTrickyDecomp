// Descriptive file name: small types of the graphics manager that other headers need too.
#ifndef RENDER_GRAPHICSTYPES_H
#define RENDER_GRAPHICSTYPES_H

// How what is drawn is blended with the picture (our names; the values from cGSPacket::setAlpha). S is the new colour, A its
// alpha, D the picture and F the value given to SetFixAlpha.
enum eGMBlendMode {
    GM_BLEND_OPAQUE = 0, // S
    GM_BLEND_KEEP = 1, // D: only the depth and the alpha are drawn
    GM_BLEND_SCALE = 2, // D * A
    GM_BLEND_ALPHA = 3, // S * A + D * (1 - A)
    GM_BLEND_DARKEN = 4, // D * (1 - A)
    GM_BLEND_ADD = 5, // S * A + D
    GM_BLEND_INVERT = 6, // (D - S) * A
    GM_BLEND_SUBTRACT = 7, // D - S * A
    GM_BLEND_BRIGHTEN = 8, // D * (1 + A)
    GM_BLEND_ALPHA_FIXED = 9, // S * F + D * (1 - F)
    GM_BLEND_ADD_FIXED = 10, // S * F + D
};

// cEffectsLoader::Textures, after their names in data/textures/particle.ssh.
enum tEffectTexture {
    FXTEX_PART, FXTEX_SNFL, FXTEX_CLOD, FXTEX_SPRY, FXTEX_HALO, FXTEX_BRK1, FXTEX_BRK2, FXTEX_BRK3, FXTEX_NDL1,
    FXTEX_NDL2, FXTEX_SWD1, FXTEX_SWD2, FXTEX_SWP1, FXTEX_SWP2, FXTEX_CNF1, FXTEX_CNF2, FXTEX_BLB1, FXTEX_BLB2,
    FXTEX_STR1, FXTEX_STR2, FXTEX_STR3, FXTEX_NOIS, FXTEX_STRK, FXTEX_TRAL, FXTEX_EX06, FXTEX_EX07, FXTEX_EX08,
    FXTEX_EX09, FXTEX_LENS, FXTEX_BLNK, FXTEX_MIP1_8H, FXTEX_MIP1, FXTEX_MIP2, FXTEX_BEAM, FXTEX_FOG0, FXTEX_SPEC,
    FXTEX_ENVR, FXTEX_EXLM, FXTEX_COUNT,
};

// The display format the TV is set to.
struct tTVDisplayFormat {
    /* 0x00 */ int mDisplayFormat;
    /* 0x04 */ float mfTVYOffset;
    /* 0x08 */ float mfTVYScale;
    /* 0x0C */ float mfXAspectAdjust;
    /* 0x10 */ float mfYAspectAdjust;
};

// A colour with float components, 0 to 1.
struct tRGB {
    tRGB() {}
    tRGB(float r, float g, float b)
    {
        R = r;
        G = g;
        B = b;
    }
    // Written out: the match needs it.
    tRGB(const tRGB& c)
    {
        R = c.R;
        G = c.G;
        B = c.B;
    }
    float& operator[](int channel) { return (&R)[channel]; }
    /* 0x00 */ float R;
    /* 0x04 */ float G;
    /* 0x08 */ float B;
};

// A colour with float components, 0 to 1.
struct tARGB {
    tARGB() {}
    tARGB(float a, float r, float g, float b)
        : A(a),
          R(r),
          G(g),
          B(b)
    {
    }
    tARGB(float alpha, const tRGB& colour)
    {
        A = alpha;
        R = colour.R;
        G = colour.G;
        B = colour.B;
    }
    tARGB& operator+=(const tARGB& c)
    {
        A += c.A;
        R += c.R;
        G += c.G;
        B += c.B;
        return *this;
    }
    /* 0x0 */ float A;
    /* 0x4 */ float R;
    /* 0x8 */ float G;
    /* 0xC */ float B;
};

#endif /* RENDER_GRAPHICSTYPES_H */
