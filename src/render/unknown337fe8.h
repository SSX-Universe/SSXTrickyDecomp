#ifndef RENDER_UNKNOWN337FE8_H
#define RENDER_UNKNOWN337FE8_H

#include "render/bxps2tex.h"
#include "util/menu.h"

struct tVec4F;

// Draws lines and filled rectangles in one colour (unnamed class; SSX 3's c2DRender does this job).
class cUnknown337FE8 {
public:
    cUnknown337FE8(); // white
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
    // Copies of the two above and of func_00181A48 that other files hold; nothing calls them.
    void func_0018E818(float a, float r, float g, float b);
    void func_001C0328(float a, float r, float g, float b);
    void func_001D5098(float a, float r, float g, float b);
    void func_0018E830(float r, float g, float b);
    void func_00184528(const tRGB& colour);
    // The copies of the two functions above that _Unknown/tu_001FF6A0 holds; nothing calls them.
    void func_001FF6C8(tRGB colour, float alpha);
    void func_001FF6D8(float a, float r, float g, float b);
    void func_0014EEE8(const tARGB& colour); // sets the colour
    // The copies of func_0014EEE8 that seven other files hold; nothing calls them.
    void func_00196690(const tARGB& colour);
    void func_001A6AB8(const tARGB& colour);
    void func_001BDA18(const tARGB& colour);
    void func_001F0560(const tARGB& colour);
    void func_00268CE0(const tARGB& colour);
    void func_001D5028(const tARGB& colour);
    void func_00250000(const tARGB& colour);
    void func_0019C1E8(float x1, float y1, float x2, float y2); // a line
    void func_0019C310(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end); // from one colour to another
    void func_0019C458(float x, float y, float w, float h); // a rectangle's outline
    void func_0019C620(float x1, float y1, float x2, float y2, float x3, float y3); // a filled triangle
    void func_0019B108(float x, float y, float w, float h); // a filled rectangle
    void func_0019B730(float x, float y, float w, float h, float top, float left, float right, float bottom); // with the texture
    // The same with a colour for each corner.
    void func_0019B4D8(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void func_0019B8C8(float angle, float x, float y, float w, float h); // filled, turned about its middle
    void func_0019BB48(float angle, float x, float y, float w, float h, float top, float left, float right, float bottom);
    // The first two with the texture on its side.
    void func_0019BDF8(float x, float y, float w, float h, float top, float left, float right, float bottom);
    void func_0019BF90(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void func_0018DF38(const tRect& rect) { func_0019B108(rect.X, rect.Y, rect.W, rect.H); }
    // A rectangle with a colour per corner.
    void func_0019B2A0(float x, float y, float w, float h, const tARGB& a, const tARGB& b, const tARGB& c, const tARGB& d);

    /* 0x00 */ tARGB Colour; // descriptive name
    /* 0x10 */ float Unknown10; // the depth it draws at
};

extern cUnknown337FE8 D_00337FE8;

#endif /* RENDER_UNKNOWN337FE8_H */
