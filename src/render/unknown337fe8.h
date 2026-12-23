#ifndef RENDER_UNKNOWN337FE8_H
#define RENDER_UNKNOWN337FE8_H

#include "render/bxps2tex.h"
#include "util/menu.h"

// Draws lines and filled rectangles in one colour (unnamed class; SSX 3's c2DRender does this job).
class cUnknown337FE8 {
public:
    void func_00182040(float r, float g, float b); // the colour, with an alpha of 1
    void func_00181A48(const tRGB& colour) { func_00182040(colour.R, colour.G, colour.B); }
    void func_0014F5F0(float a, float r, float g, float b);
    // Descriptive name: sets the colour from its channels. Retail stores a 0.0f channel from a float register
    // (func_001D22C8__12cSaveOverlay); a plain assignment of 0.0f stores $zero.
    void setColour(float a, float r, float g, float b)
    {
        Colour.A = a;
        Colour.R = r;
        Colour.G = g;
        Colour.B = b;
    }
    // Descriptive name: fades the colour. func_001957D8__14cUnknown195FF0ii reads the factor before the alpha, as an
    // argument is; most other files write the product out.
    void fade(float alpha) { Colour.A *= alpha; }
    void func_0018DF60(tRGB colour, float alpha) { func_0014F5F0(alpha, colour.R, colour.G, colour.B); }
    void func_001966E8(float a, float r, float g, float b); // a copy of func_0014F5F0
    void func_0014EEE8(const tARGB& colour); // sets the colour
    // The copies of func_0014EEE8 that five other files hold; nothing calls them.
    void func_00196690(const tARGB& colour);
    void func_001A6AB8(const tARGB& colour);
    void func_001BDA18(const tARGB& colour);
    void func_001F0560(const tARGB& colour);
    void func_00268CE0(const tARGB& colour);
    void func_0019C1E8(float x1, float y1, float x2, float y2); // a line
    void func_0019B108(float x, float y, float w, float h); // a filled rectangle
    void func_0019B730(float x, float y, float w, float h, float a, float b, float c, float d);
    void func_0018DF38(const tRect& rect) { func_0019B108(rect.X, rect.Y, rect.W, rect.H); }
    // A rectangle with a colour per corner.
    void func_0019B2A0(float x, float y, float w, float h, const tARGB& a, const tARGB& b, const tARGB& c, const tARGB& d);

    /* 0x00 */ tARGB Colour; // descriptive name
    /* 0x10 */ float Unknown10; // the depth it draws at
};

extern cUnknown337FE8 D_00337FE8;

#endif /* RENDER_UNKNOWN337FE8_H */
