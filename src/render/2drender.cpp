#include "common.h"
#include "bx/appman.h"
#include "render/graphicsman.h"
#include "render/2drender.h"

// The vertices of a rectangle go to the graphics manager in strip order: top left, top right, bottom left, bottom right.

// Descriptive name: fills a vertex with its place in the texture, its colour (0 to 1, in the vertex 0 to 128) and its place on
// the screen.
#define SET_VERTEX_RGBA(vertex, u, v, r, g, b, a, x, y) \
    (vertex).U = (u); \
    (vertex).V = (v); \
    (vertex).Q = 1.0f; \
    (vertex).R = static_cast<int>((r) * 128.0f); \
    (vertex).G = static_cast<int>((g) * 128.0f); \
    (vertex).B = static_cast<int>((b) * 128.0f); \
    (vertex).A = static_cast<int>((a) * 128.0f); \
    (vertex).Position = t4Vector((x), (y), Depth, 1.0f)

// Descriptive name: the same with a tARGB.
#define SET_VERTEX(vertex, u, v, colour, x, y) \
    SET_VERTEX_RGBA(vertex, u, v, (colour).R, (colour).G, (colour).B, (colour).A, x, y)

INCLUDE_ASM("render/2drender", __9c2DRender);
#ifdef SKIP_ASM
c2DRender::c2DRender()
{
    Colour.A = 1.0f;
    Colour.R = 1.0f;
    Colour.G = 1.0f;
    Colour.B = 1.0f;
    Depth = 0.01f;
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawRect(float x, float y, float w, float h)
{
    float x2 = x + w;
    float y2 = y + h;
    tBxVertex verts[4];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, x2, y);
    SET_VERTEX(verts[2], 0.0f, 1.0f, Colour, x, y2);
    SET_VERTEX(verts[3], 1.0f, 1.0f, Colour, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderffffRC5tARGBT5T5T5);
#ifdef SKIP_ASM
void c2DRender::drawRect(float x, float y, float w, float h, const tARGB& topLeft, const tARGB& topRight,
                         const tARGB& bottomLeft, const tARGB& bottomRight)
{
    float x2 = x + w;
    float y2 = y + h;
    tBxVertex verts[4];
    SET_VERTEX(verts[0], 0.0f, 0.0f, topLeft, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, topRight, x2, y);
    SET_VERTEX(verts[2], 0.0f, 1.0f, bottomLeft, x, y2);
    SET_VERTEX(verts[3], 1.0f, 1.0f, bottomRight, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawTexturedRect__9c2DRenderffffRC6tVec4FT5T5T5ffff);
#ifdef SKIP_ASM
void c2DRender::drawTexturedRect(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                                 const tVec4F& bottomLeft, const tVec4F& bottomRight,
                                 float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    tBxVertex verts[4];
    SET_VERTEX_RGBA(verts[0], left, top, topLeft.Y, topLeft.Z, topLeft.W, topLeft.X, x, y);
    SET_VERTEX_RGBA(verts[1], right, top, topRight.Y, topRight.Z, topRight.W, topRight.X, x2, y);
    SET_VERTEX_RGBA(verts[2], left, bottom, bottomLeft.Y, bottomLeft.Z, bottomLeft.W, bottomLeft.X, x, y2);
    SET_VERTEX_RGBA(verts[3], right, bottom, bottomRight.Y, bottomRight.Z, bottomRight.W, bottomRight.X, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawTexturedRect__9c2DRenderffffffff);
#ifdef SKIP_ASM
void c2DRender::drawTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    tBxVertex verts[4];
    SET_VERTEX(verts[0], left, top, Colour, x, y);
    SET_VERTEX(verts[1], right, top, Colour, x2, y);
    SET_VERTEX(verts[2], left, bottom, Colour, x, y2);
    SET_VERTEX(verts[3], right, bottom, Colour, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotatedRect__9c2DRenderfffff);
#ifdef SKIP_ASM
void c2DRender::drawRotatedRect(float angle, float x, float y, float w, float h)
{
    tBxVertex verts[4];
    float radians = angle * 0.017453292f; // pi / 180
    float sine = fSin(radians);
    float cosine = fCos(radians);
    // Turn each corner about the middle.
    float midX = x + w * 0.5f;
    float midY = y + h * 0.5f;
    x -= midX;
    y -= midY;
    float leftCos = x * cosine;
    float leftSin = x * sine;
    float drawX = midX + leftCos - y * sine;
    float drawY = midY + leftSin + y * cosine;
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, drawX, drawY);
    float x2 = x + w;
    float rightCos = x2 * cosine;
    float rightSin = x2 * sine;
    drawX = midX + rightCos - y * sine;
    drawY = midY + rightSin + y * cosine;
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, drawX, drawY);
    float y2 = y + h;
    float bottomSin = y2 * sine;
    float bottomCos = y2 * cosine;
    drawX = midX + leftCos - bottomSin;
    drawY = midY + leftSin + bottomCos;
    SET_VERTEX(verts[2], 0.0f, 1.0f, Colour, drawX, drawY);
    drawX = midX + rightCos - bottomSin;
    drawY = midY + rightSin + bottomCos;
    SET_VERTEX(verts[3], 1.0f, 1.0f, Colour, drawX, drawY);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotatedTexturedRect__9c2DRenderfffffffff);
#ifdef SKIP_ASM
void c2DRender::drawRotatedTexturedRect(float angle, float x, float y, float w, float h, float top, float left, float right,
                                        float bottom)
{
    tBxVertex verts[4];
    float radians = angle * 0.017453292f; // pi / 180
    float sine = fSin(radians);
    float cosine = fCos(radians);
    // Turn each corner about the middle.
    float midX = x + w * 0.5f;
    float midY = y + h * 0.5f;
    x -= midX;
    y -= midY;
    float leftCos = x * cosine;
    float leftSin = x * sine;
    float drawX = midX + leftCos - y * sine;
    float drawY = midY + leftSin + y * cosine;
    SET_VERTEX(verts[0], left, top, Colour, drawX, drawY);
    float x2 = x + w;
    float rightCos = x2 * cosine;
    float rightSin = x2 * sine;
    drawX = midX + rightCos - y * sine;
    drawY = midY + rightSin + y * cosine;
    SET_VERTEX(verts[1], right, top, Colour, drawX, drawY);
    float y2 = y + h;
    float bottomSin = y2 * sine;
    float bottomCos = y2 * cosine;
    drawX = midX + leftCos - bottomSin;
    drawY = midY + leftSin + bottomCos;
    SET_VERTEX(verts[2], left, bottom, Colour, drawX, drawY);
    drawX = midX + rightCos - bottomSin;
    drawY = midY + rightSin + bottomCos;
    SET_VERTEX(verts[3], right, bottom, Colour, drawX, drawY);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotRect__9c2DRenderffffffff);
#ifdef SKIP_ASM
void c2DRender::drawRotRect(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    tBxVertex verts[4];
    SET_VERTEX(verts[0], right, top, Colour, x, y);
    SET_VERTEX(verts[1], right, bottom, Colour, x2, y);
    SET_VERTEX(verts[2], left, top, Colour, x, y2);
    SET_VERTEX(verts[3], left, bottom, Colour, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotRect__9c2DRenderffffRC6tVec4FT5T5T5ffff);
#ifdef SKIP_ASM
void c2DRender::drawRotRect(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                            const tVec4F& bottomLeft, const tVec4F& bottomRight,
                            float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    tBxVertex verts[4];
    SET_VERTEX_RGBA(verts[0], right, top, topRight.Y, topRight.Z, topRight.W, topRight.X, x, y);
    SET_VERTEX_RGBA(verts[1], right, bottom, bottomRight.Y, bottomRight.Z, bottomRight.W, bottomRight.X, x2, y);
    SET_VERTEX_RGBA(verts[2], left, top, topLeft.Y, topLeft.Z, topLeft.W, topLeft.X, x, y2);
    SET_VERTEX_RGBA(verts[3], left, bottom, bottomLeft.Y, bottomLeft.Z, bottomLeft.W, bottomLeft.X, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawLine__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawLine(float x1, float y1, float x2, float y2)
{
    tBxVertex verts[2];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x1, y1);
    SET_VERTEX(verts[1], 1.0f, 1.0f, Colour, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawLine__9c2DRenderffffRC5tARGBT5);
#ifdef SKIP_ASM
void c2DRender::drawLine(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end)
{
    tBxVertex verts[2];
    SET_VERTEX(verts[0], 0.0f, 0.0f, start, x1, y1);
    SET_VERTEX(verts[1], 1.0f, 1.0f, end, x2, y2);
    cAppMan::TheAppMan->GraphicsMan->RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRectOutline__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawRectOutline(float x, float y, float w, float h)
{
    float x2 = x + w;
    float y2 = y + h;
    tBxVertex verts[5];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, x2, y);
    SET_VERTEX(verts[2], 1.0f, 1.0f, Colour, x2, y2);
    SET_VERTEX(verts[3], 0.0f, 1.0f, Colour, x, y2);
    SET_VERTEX(verts[4], 0.0f, 0.0f, Colour, x, y);
    cAppMan::TheAppMan->GraphicsMan->RenderLineStrip(5, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawTriangle__9c2DRenderffffff);
#ifdef SKIP_ASM
void c2DRender::drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    tBxVertex verts[3];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x1, y1);
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, x2, y2);
    SET_VERTEX(verts[2], 1.0f, 1.0f, Colour, x3, y3);
    cAppMan::TheAppMan->GraphicsMan->DrawMenuStrip(3, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", _GLOBAL_$I$__9c2DRender);
#ifdef SKIP_ASM
c2DRender gShapeRenderer;
int gTextCursorVisible;
#endif

INCLUDE_RODATA("render/2drender", D_0038C958);
