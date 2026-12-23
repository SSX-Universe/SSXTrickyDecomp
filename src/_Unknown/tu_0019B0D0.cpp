#include "common.h"
#include "main/loadmodules.h"
#include "render/ps2graphicsman.h"
#include "render/unknown337fe8.h"
#include "ui/overlayman_callees.h"
#include "ui/uidef.h"

INCLUDE_ASM("_Unknown/tu_0019B0D0", __14cUnknown337FE8);
#ifdef SKIP_ASM
cUnknown337FE8::cUnknown337FE8()
{
    Colour.A = 1.0f;
    Colour.R = 1.0f;
    Colour.G = 1.0f;
    Colour.B = 1.0f;
    Unknown10 = 0.01f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019B108__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019B108(float x, float y, float w, float h)
{
    float x2 = x + w;
    float y2 = y + h;
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    tBxVertex verts[4];
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(x, y, z, 1.0f);
    verts[1].U = 1.0f;
    verts[1].V = 0.0f;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(x2, y, z, 1.0f);
    verts[2].U = 0.0f;
    verts[2].V = 1.0f;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r * 128.0f);
    verts[2].G = static_cast<int>(g * 128.0f);
    verts[2].B = static_cast<int>(b * 128.0f);
    verts[2].A = static_cast<int>(a * 128.0f);
    verts[2].Position = t4Vector(x, y2, z, 1.0f);
    verts[3].U = 1.0f;
    verts[3].V = 1.0f;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r * 128.0f);
    verts[3].G = static_cast<int>(g * 128.0f);
    verts[3].B = static_cast<int>(b * 128.0f);
    verts[3].A = static_cast<int>(a * 128.0f);
    verts[3].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019B2A0__14cUnknown337FE8ffffRC5tARGBT5T5T5);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019B2A0(float x, float y, float w, float h, const tARGB& topLeft, const tARGB& topRight,
                                   const tARGB& bottomLeft, const tARGB& bottomRight)
{
    float x2 = x + w;
    float y2 = y + h;
    float z = Unknown10;
    float r0 = topLeft.R;
    float g0 = topLeft.G;
    float b0 = topLeft.B;
    float r1 = topRight.R;
    float g1 = topRight.G;
    float b1 = topRight.B;
    float r2 = bottomLeft.R;
    float g2 = bottomLeft.G;
    float b2 = bottomLeft.B;
    float r3 = bottomRight.R;
    float g3 = bottomRight.G;
    float b3 = bottomRight.B;
    float a0 = topLeft.A;
    float a1 = topRight.A;
    float a2 = bottomLeft.A;
    float a3 = bottomRight.A;
    tBxVertex verts[4];
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r0 * 128.0f);
    verts[0].G = static_cast<int>(g0 * 128.0f);
    verts[0].B = static_cast<int>(b0 * 128.0f);
    verts[0].A = static_cast<int>(a0 * 128.0f);
    verts[0].Position = t4Vector(x, y, z, 1.0f);
    verts[1].U = 1.0f;
    verts[1].V = 0.0f;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r1 * 128.0f);
    verts[1].G = static_cast<int>(g1 * 128.0f);
    verts[1].B = static_cast<int>(b1 * 128.0f);
    verts[1].A = static_cast<int>(a1 * 128.0f);
    verts[1].Position = t4Vector(x2, y, z, 1.0f);
    verts[2].U = 0.0f;
    verts[2].V = 1.0f;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r2 * 128.0f);
    verts[2].G = static_cast<int>(g2 * 128.0f);
    verts[2].B = static_cast<int>(b2 * 128.0f);
    verts[2].A = static_cast<int>(a2 * 128.0f);
    verts[2].Position = t4Vector(x, y2, z, 1.0f);
    verts[3].U = 1.0f;
    verts[3].V = 1.0f;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r3 * 128.0f);
    verts[3].G = static_cast<int>(g3 * 128.0f);
    verts[3].B = static_cast<int>(b3 * 128.0f);
    verts[3].A = static_cast<int>(a3 * 128.0f);
    verts[3].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019B4D8__14cUnknown337FE8ffffRC6tVec4FT5T5T5ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019B4D8(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                                   const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    float z = Unknown10;
    float r0 = topLeft.Y;
    float g0 = topLeft.Z;
    float b0 = topLeft.W;
    float a0 = topLeft.X;
    float r1 = topRight.Y;
    float g1 = topRight.Z;
    float b1 = topRight.W;
    float a1 = topRight.X;
    float r2 = bottomLeft.Y;
    float g2 = bottomLeft.Z;
    float b2 = bottomLeft.W;
    float a2 = bottomLeft.X;
    float r3 = bottomRight.Y;
    float g3 = bottomRight.Z;
    float b3 = bottomRight.W;
    float a3 = bottomRight.X;
    tBxVertex verts[4];
    verts[0].U = left;
    verts[0].V = top;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r0 * 128.0f);
    verts[0].G = static_cast<int>(g0 * 128.0f);
    verts[0].B = static_cast<int>(b0 * 128.0f);
    verts[0].A = static_cast<int>(a0 * 128.0f);
    verts[0].Position = t4Vector(x, y, z, 1.0f);
    verts[1].U = right;
    verts[1].V = top;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r1 * 128.0f);
    verts[1].G = static_cast<int>(g1 * 128.0f);
    verts[1].B = static_cast<int>(b1 * 128.0f);
    verts[1].A = static_cast<int>(a1 * 128.0f);
    verts[1].Position = t4Vector(x2, y, z, 1.0f);
    verts[2].U = left;
    verts[2].V = bottom;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r2 * 128.0f);
    verts[2].G = static_cast<int>(g2 * 128.0f);
    verts[2].B = static_cast<int>(b2 * 128.0f);
    verts[2].A = static_cast<int>(a2 * 128.0f);
    verts[2].Position = t4Vector(x, y2, z, 1.0f);
    verts[3].U = right;
    verts[3].V = bottom;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r3 * 128.0f);
    verts[3].G = static_cast<int>(g3 * 128.0f);
    verts[3].B = static_cast<int>(b3 * 128.0f);
    verts[3].A = static_cast<int>(a3 * 128.0f);
    verts[3].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019B730__14cUnknown337FE8ffffffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019B730(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    tBxVertex verts[4];
    verts[0].U = left;
    verts[0].V = top;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(x, y, z, 1.0f);
    verts[1].U = right;
    verts[1].V = top;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(x2, y, z, 1.0f);
    verts[2].U = left;
    verts[2].V = bottom;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r * 128.0f);
    verts[2].G = static_cast<int>(g * 128.0f);
    verts[2].B = static_cast<int>(b * 128.0f);
    verts[2].A = static_cast<int>(a * 128.0f);
    verts[2].Position = t4Vector(x, y2, z, 1.0f);
    verts[3].U = right;
    verts[3].V = bottom;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r * 128.0f);
    verts[3].G = static_cast<int>(g * 128.0f);
    verts[3].B = static_cast<int>(b * 128.0f);
    verts[3].A = static_cast<int>(a * 128.0f);
    verts[3].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019B8C8__14cUnknown337FE8fffff);
#ifdef SKIP_ASM
// 99.9%: retail multiplies y by the sine before the cosine.
void cUnknown337FE8::func_0019B8C8(float angle, float x, float y, float w, float h)
{
    tBxVertex verts[4];
    float radians = angle * 0.017453292f;
    float sine = func_00250D60(radians);
    float cosine = func_00250E98(radians);
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    float midX = x + w * 0.5f;
    float midY = y + h * 0.5f;
    x -= midX;
    y -= midY;
    float x2 = x + w;
    float y2 = y + h;
    float leftSin = x * sine;
    float leftCos = x * cosine;
    float topSin = y * sine;
    float drawX = midX + leftCos - topSin;
    float drawY = midY + leftSin + y * cosine;
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(drawX, drawY, z, 1.0f);
    float rightCos = x2 * cosine;
    float rightSin = x2 * sine;
    drawX = midX + rightCos - topSin;
    drawY = midY + rightSin + y * cosine;
    verts[1].U = 1.0f;
    verts[1].V = 0.0f;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(drawX, drawY, z, 1.0f);
    float bottomSin = y2 * sine;
    float bottomCos = y2 * cosine;
    drawX = midX + leftCos - bottomSin;
    drawY = midY + leftSin + bottomCos;
    verts[2].U = 0.0f;
    verts[2].V = 1.0f;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r * 128.0f);
    verts[2].G = static_cast<int>(g * 128.0f);
    verts[2].B = static_cast<int>(b * 128.0f);
    verts[2].A = static_cast<int>(a * 128.0f);
    verts[2].Position = t4Vector(drawX, drawY, z, 1.0f);
    drawX = midX + rightCos - bottomSin;
    drawY = midY + rightSin + bottomCos;
    verts[3].U = 1.0f;
    verts[3].V = 1.0f;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r * 128.0f);
    verts[3].G = static_cast<int>(g * 128.0f);
    verts[3].B = static_cast<int>(b * 128.0f);
    verts[3].A = static_cast<int>(a * 128.0f);
    verts[3].Position = t4Vector(drawX, drawY, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019BB48__14cUnknown337FE8fffffffff);
#ifdef SKIP_ASM
// 99.9%: the same two multiplications as in the function above.
void cUnknown337FE8::func_0019BB48(float angle, float x, float y, float w, float h, float top, float left, float right,
                                   float bottom)
{
    tBxVertex verts[4];
    float radians = angle * 0.017453292f;
    float sine = func_00250D60(radians);
    float cosine = func_00250E98(radians);
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    float midX = x + w * 0.5f;
    float midY = y + h * 0.5f;
    x -= midX;
    y -= midY;
    float x2 = x + w;
    float y2 = y + h;
    float leftSin = x * sine;
    float leftCos = x * cosine;
    float topSin = y * sine;
    float drawX = midX + leftCos - topSin;
    float drawY = midY + leftSin + y * cosine;
    verts[0].U = left;
    verts[0].V = top;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(drawX, drawY, z, 1.0f);
    float rightCos = x2 * cosine;
    float rightSin = x2 * sine;
    drawX = midX + rightCos - topSin;
    drawY = midY + rightSin + y * cosine;
    verts[1].U = right;
    verts[1].V = top;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(drawX, drawY, z, 1.0f);
    float bottomSin = y2 * sine;
    float bottomCos = y2 * cosine;
    drawX = midX + leftCos - bottomSin;
    drawY = midY + leftSin + bottomCos;
    verts[2].U = left;
    verts[2].V = bottom;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r * 128.0f);
    verts[2].G = static_cast<int>(g * 128.0f);
    verts[2].B = static_cast<int>(b * 128.0f);
    verts[2].A = static_cast<int>(a * 128.0f);
    verts[2].Position = t4Vector(drawX, drawY, z, 1.0f);
    drawX = midX + rightCos - bottomSin;
    drawY = midY + rightSin + bottomCos;
    verts[3].U = right;
    verts[3].V = bottom;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r * 128.0f);
    verts[3].G = static_cast<int>(g * 128.0f);
    verts[3].B = static_cast<int>(b * 128.0f);
    verts[3].A = static_cast<int>(a * 128.0f);
    verts[3].Position = t4Vector(drawX, drawY, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019BDF8__14cUnknown337FE8ffffffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019BDF8(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    tBxVertex verts[4];
    verts[0].U = right;
    verts[0].V = top;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(x, y, z, 1.0f);
    verts[1].U = right;
    verts[1].V = bottom;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(x2, y, z, 1.0f);
    verts[2].U = left;
    verts[2].V = top;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r * 128.0f);
    verts[2].G = static_cast<int>(g * 128.0f);
    verts[2].B = static_cast<int>(b * 128.0f);
    verts[2].A = static_cast<int>(a * 128.0f);
    verts[2].Position = t4Vector(x, y2, z, 1.0f);
    verts[3].U = left;
    verts[3].V = bottom;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r * 128.0f);
    verts[3].G = static_cast<int>(g * 128.0f);
    verts[3].B = static_cast<int>(b * 128.0f);
    verts[3].A = static_cast<int>(a * 128.0f);
    verts[3].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019BF90__14cUnknown337FE8ffffRC6tVec4FT5T5T5ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019BF90(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                                   const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom)
{
    float x2 = x + w;
    float y2 = y + h;
    float z = Unknown10;
    float r1 = topRight.Y;
    float g1 = topRight.Z;
    float b1 = topRight.W;
    float a1 = topRight.X;
    float r3 = bottomRight.Y;
    float g3 = bottomRight.Z;
    float b3 = bottomRight.W;
    float a3 = bottomRight.X;
    float r0 = topLeft.Y;
    float g0 = topLeft.Z;
    float b0 = topLeft.W;
    float a0 = topLeft.X;
    float r2 = bottomLeft.Y;
    float g2 = bottomLeft.Z;
    float b2 = bottomLeft.W;
    float a2 = bottomLeft.X;
    tBxVertex verts[4];
    verts[0].U = right;
    verts[0].V = top;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r1 * 128.0f);
    verts[0].G = static_cast<int>(g1 * 128.0f);
    verts[0].B = static_cast<int>(b1 * 128.0f);
    verts[0].A = static_cast<int>(a1 * 128.0f);
    verts[0].Position = t4Vector(x, y, z, 1.0f);
    verts[1].U = right;
    verts[1].V = bottom;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r3 * 128.0f);
    verts[1].G = static_cast<int>(g3 * 128.0f);
    verts[1].B = static_cast<int>(b3 * 128.0f);
    verts[1].A = static_cast<int>(a3 * 128.0f);
    verts[1].Position = t4Vector(x2, y, z, 1.0f);
    verts[2].U = left;
    verts[2].V = top;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r0 * 128.0f);
    verts[2].G = static_cast<int>(g0 * 128.0f);
    verts[2].B = static_cast<int>(b0 * 128.0f);
    verts[2].A = static_cast<int>(a0 * 128.0f);
    verts[2].Position = t4Vector(x, y2, z, 1.0f);
    verts[3].U = left;
    verts[3].V = bottom;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r2 * 128.0f);
    verts[3].G = static_cast<int>(g2 * 128.0f);
    verts[3].B = static_cast<int>(b2 * 128.0f);
    verts[3].A = static_cast<int>(a2 * 128.0f);
    verts[3].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019C1E8__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019C1E8(float x1, float y1, float x2, float y2)
{
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    tBxVertex verts[2];
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(x1, y1, z, 1.0f);
    verts[1].U = 1.0f;
    verts[1].V = 1.0f;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019C310__14cUnknown337FE8ffffRC5tARGBT5);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019C310(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end)
{
    float z = Unknown10;
    float r0 = start.R;
    float g0 = start.G;
    float b0 = start.B;
    float a0 = start.A;
    float r1 = end.R;
    float g1 = end.G;
    float b1 = end.B;
    float a1 = end.A;
    tBxVertex verts[2];
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r0 * 128.0f);
    verts[0].G = static_cast<int>(g0 * 128.0f);
    verts[0].B = static_cast<int>(b0 * 128.0f);
    verts[0].A = static_cast<int>(a0 * 128.0f);
    verts[0].Position = t4Vector(x1, y1, z, 1.0f);
    verts[1].U = 1.0f;
    verts[1].V = 1.0f;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r1 * 128.0f);
    verts[1].G = static_cast<int>(g1 * 128.0f);
    verts[1].B = static_cast<int>(b1 * 128.0f);
    verts[1].A = static_cast<int>(a1 * 128.0f);
    verts[1].Position = t4Vector(x2, y2, z, 1.0f);
    D_00337C58->Unknown724->RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019C458__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019C458(float x, float y, float w, float h)
{
    float x2 = x + w;
    float y2 = y + h;
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    tBxVertex verts[5];
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(x, y, z, 1.0f);
    verts[1].U = 1.0f;
    verts[1].V = 0.0f;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(x2, y, z, 1.0f);
    verts[2].U = 1.0f;
    verts[2].V = 1.0f;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r * 128.0f);
    verts[2].G = static_cast<int>(g * 128.0f);
    verts[2].B = static_cast<int>(b * 128.0f);
    verts[2].A = static_cast<int>(a * 128.0f);
    verts[2].Position = t4Vector(x2, y2, z, 1.0f);
    verts[3].U = 0.0f;
    verts[3].V = 1.0f;
    verts[3].Unknown08 = 1.0f;
    verts[3].R = static_cast<int>(r * 128.0f);
    verts[3].G = static_cast<int>(g * 128.0f);
    verts[3].B = static_cast<int>(b * 128.0f);
    verts[3].A = static_cast<int>(a * 128.0f);
    verts[3].Position = t4Vector(x, y2, z, 1.0f);
    verts[4].U = 0.0f;
    verts[4].V = 0.0f;
    verts[4].Unknown08 = 1.0f;
    verts[4].R = static_cast<int>(r * 128.0f);
    verts[4].G = static_cast<int>(g * 128.0f);
    verts[4].B = static_cast<int>(b * 128.0f);
    verts[4].A = static_cast<int>(a * 128.0f);
    verts[4].Position = t4Vector(x, y, z, 1.0f);
    D_00337C58->Unknown724->RenderLineStrip(5, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", func_0019C620__14cUnknown337FE8ffffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0019C620(float x1, float y1, float x2, float y2, float x3, float y3)
{
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Unknown10;
    tBxVertex verts[3];
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Unknown08 = 1.0f;
    verts[0].R = static_cast<int>(r * 128.0f);
    verts[0].G = static_cast<int>(g * 128.0f);
    verts[0].B = static_cast<int>(b * 128.0f);
    verts[0].A = static_cast<int>(a * 128.0f);
    verts[0].Position = t4Vector(x1, y1, z, 1.0f);
    verts[1].U = 1.0f;
    verts[1].V = 0.0f;
    verts[1].Unknown08 = 1.0f;
    verts[1].R = static_cast<int>(r * 128.0f);
    verts[1].G = static_cast<int>(g * 128.0f);
    verts[1].B = static_cast<int>(b * 128.0f);
    verts[1].A = static_cast<int>(a * 128.0f);
    verts[1].Position = t4Vector(x2, y2, z, 1.0f);
    verts[2].U = 1.0f;
    verts[2].V = 1.0f;
    verts[2].Unknown08 = 1.0f;
    verts[2].R = static_cast<int>(r * 128.0f);
    verts[2].G = static_cast<int>(g * 128.0f);
    verts[2].B = static_cast<int>(b * 128.0f);
    verts[2].A = static_cast<int>(a * 128.0f);
    verts[2].Position = t4Vector(x3, y3, z, 1.0f);
    D_00337C58->Unknown724->DrawMenuStrip(3, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019B0D0", _GLOBAL_$I$__14cUnknown337FE8);
#ifdef SKIP_ASM
cUnknown337FE8 D_00337FE8;
#endif
