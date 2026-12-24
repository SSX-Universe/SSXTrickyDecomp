// Descriptive file name: small types of the graphics manager that other headers need too.
#ifndef RENDER_GRAPHICSTYPES_H
#define RENDER_GRAPHICSTYPES_H

// The display format the TV is set to (SSX 3 name, size 0x14).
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
    // Retail copies by-value arguments channel by channel, and block-copies the last class argument a second time;
    // without this constructor there is only the block copy.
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

// A colour with float components, 0 to 1 (SSX 3's name; the order follows the name).
struct tARGB {
    tARGB() {}
    // cColorMenuItem::render loads all the channels before it stores them, as with a constructor.
    tARGB(float a, float r, float g, float b)
    {
        A = a;
        R = r;
        G = g;
        B = b;
    }
    /* 0x0 */ float A;
    /* 0x4 */ float R;
    /* 0x8 */ float G;
    /* 0xC */ float B;
};

#endif /* RENDER_GRAPHICSTYPES_H */
