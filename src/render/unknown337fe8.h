#ifndef RENDER_UNKNOWN337FE8_H
#define RENDER_UNKNOWN337FE8_H

#include "render/bxps2tex.h"
#include "util/menu.h"

struct tVec4F;

// Draws lines and filled rectangles in one colour (unnamed class; SSX 3's c2DRender does this job).
class cUnknown337FE8 {
public:
    cUnknown337FE8(); // white
    // Descriptive name: sets the colour, with an alpha of 1.
    void setColour(float r, float g, float b); // the colour, with an alpha of 1
    void func_00181A48(const tRGB& colour) { setColour(colour.R, colour.G, colour.B); }
    void func_0014F5F0(float a, float r, float g, float b);
    // Descriptive name: sets the colour from its channels. Retail stores a 0.0f channel from a float register
    // (drawSaving__12cSaveOverlay); a plain assignment of 0.0f stores $zero.
    void setColour(float a, float r, float g, float b)
    {
        Colour.A = a;
        Colour.R = r;
        Colour.G = g;
        Colour.B = b;
    }
    // Descriptive name: fades the colour. Retail reads the factor before the alpha it multiplies
    // (drawMenu__16cBackdropOverlayiffPCUsfPPCUsiiiiiPb).
    void scaleAlpha(float alpha) { Colour.A *= alpha; }
    void func_0018DF60(tRGB colour, float alpha) { func_0014F5F0(alpha, colour.R, colour.G, colour.B); }
    void func_001966E8(float a, float r, float g, float b); // a copy of func_0014F5F0
    // Copies of the two above and of func_00181A48 that other files hold; nothing calls them.
    void func_0018E818(float a, float r, float g, float b);
    void func_001C0328(float a, float r, float g, float b);
    void func_001D5098(float a, float r, float g, float b);
    void func_0018E830(float r, float g, float b);
    // Descriptive name: sets the colour from red, green and blue.
    void setColour(const tRGB& colour);
    // The copies of the two functions above that _Unknown/tu_001FF6A0 holds; nothing calls them.
    void func_001FF6C8(tRGB colour, float alpha);
    void func_001FF6D8(float a, float r, float g, float b);
    // Descriptive name: sets the colour things are drawn with.
    void setColour(const tARGB& colour); // sets the colour
    // The copies of setColour that seven other files hold; nothing calls them.
    void func_00196690(const tARGB& colour);
    void func_001A6AB8(const tARGB& colour);
    void func_001BDA18(const tARGB& colour);
    void func_001F0560(const tARGB& colour);
    void func_00268CE0(const tARGB& colour);
    void func_001D5028(const tARGB& colour);
    void func_00250000(const tARGB& colour);
    // Descriptive name: Draws a line.
    void drawLine(float x1, float y1, float x2, float y2); // a line
    // Descriptive name: Draws a line with a colour for each end.
    void drawLine(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end); // from one colour to another
    // Descriptive name: Draws the four sides of a rectangle.
    void drawRectOutline(float x, float y, float w, float h); // a rectangle's outline
    // Descriptive name: Draws a filled triangle.
    void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3); // a filled triangle
    // Descriptive name: Draws a filled rectangle.
    void drawRect(float x, float y, float w, float h); // a filled rectangle
    // Descriptive name: Draws a textured rectangle.
    void drawTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom); // with the texture
    // The same with a colour for each corner.
    // Descriptive name: Draws a textured rectangle with a colour for each corner.
    void drawTexturedRect(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    // Descriptive name: Draws a filled rectangle turned by an angle.
    void drawRotatedRect(float angle, float x, float y, float w, float h); // filled, turned about its middle
    // Descriptive name: Draws a textured rectangle turned by an angle.
    void drawRotatedTexturedRect(float angle, float x, float y, float w, float h, float top, float left, float right, float bottom);
    // The first two with the texture on its side.
    void func_0019BDF8(float x, float y, float w, float h, float top, float left, float right, float bottom);
    void func_0019BF90(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void func_0018DF38(const tRect& rect) { drawRect(rect.X, rect.Y, rect.W, rect.H); }
    // A rectangle with a colour per corner.
    // Descriptive name: Draws a filled rectangle with a colour for each corner.
    void drawRect(float x, float y, float w, float h, const tARGB& a, const tARGB& b, const tARGB& c, const tARGB& d);

    /* 0x00 */ tARGB Colour; // descriptive name
    /* 0x10 */ float Unknown10; // the depth it draws at
};

extern cUnknown337FE8 D_00337FE8;

#endif /* RENDER_UNKNOWN337FE8_H */
