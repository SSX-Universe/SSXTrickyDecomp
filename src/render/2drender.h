#ifndef RENDER_2DRENDER_H
#define RENDER_2DRENDER_H

#include "render/bxps2tex.h"
#include "render/rect.h"

struct tVec4F;

// Draws lines, triangles and rectangles on the screen (SSX 3's name for the class that does this).
class c2DRender {
public:
    c2DRender(); // white

    // Descriptive name: sets the colour things are drawn with.
    void setColour(const tARGB& colour) { setColour(colour.A, colour.R, colour.G, colour.B); }
    // Descriptive name: the same without an alpha, which becomes 1.
    void setColour(const tRGB& colour) { setColour(colour.R, colour.G, colour.B); }
    // Descriptive name: sets the colour and its alpha.
    void setColour(float alpha, tRGB colour) { setColour(alpha, colour.R, colour.G, colour.B); }
    // Descriptive name: sets the colour with an alpha of 1.
    void setColour(float r, float g, float b)
    {
        Colour.A = 1.0f;
        Colour.R = r;
        Colour.G = g;
        Colour.B = b;
    }
    // Descriptive name: sets the colour from its four parts.
    void setColour(float a, float r, float g, float b)
    {
        Colour.A = a;
        Colour.R = r;
        Colour.G = g;
        Colour.B = b;
    }
    // Descriptive name: fades the colour.
    void scaleAlpha(float alpha) { Colour.A *= alpha; }

    // The drawing functions. Places and sizes are in the units of the view that is set, angles in degrees; top, left, right and
    // bottom are the edges of the part of the texture that is shown. drawRect, drawRotRect and drawLine are SSX 3's names, the
    // others are descriptive.
    void drawLine(float x1, float y1, float x2, float y2);
    void drawLine(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end);
    void drawRectOutline(float x, float y, float w, float h);
    void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3); // filled
    void drawRect(float x, float y, float w, float h); // filled
    void drawRect(float x, float y, float w, float h, const tARGB& topLeft, const tARGB& topRight,
                  const tARGB& bottomLeft, const tARGB& bottomRight);
    void drawTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom);
    // The colours of the corners are alpha, red, green and blue in X, Y, Z and W.
    void drawTexturedRect(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                          const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    // Turned about the rectangle's middle.
    void drawRotatedRect(float angle, float x, float y, float w, float h);
    void drawRotatedTexturedRect(float angle, float x, float y, float w, float h, float top, float left, float right, float bottom);
    // An upright rectangle with the texture on its side: the texture's right edge is at the top.
    void drawRotRect(float x, float y, float w, float h, float top, float left, float right, float bottom);
    void drawRotRect(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                     const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void drawRect(const tRect& rect) { drawRect(rect.X, rect.Y, rect.W, rect.H); }

    /* 0x00 */ tARGB Colour; // descriptive name
    /* 0x10 */ float Depth; // descriptive name: the z of everything it draws
};

// Descriptive name: the one object that all files draw with.
extern c2DRender gShapeRenderer;
// Descriptive name: whether the cursor of render/font's typed texts shows.
extern int gTextCursorVisible;

#endif /* RENDER_2DRENDER_H */
