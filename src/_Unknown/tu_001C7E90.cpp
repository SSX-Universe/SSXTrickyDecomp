#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/ps2graphicsman.h"
#include "_Unknown/tu_001C7E90.h"

extern int D_0032DB6C;
extern t3Vector D_003D0D70;
extern t3Vector D_003D0D80;
extern t3Vector D_003D0D90;
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C7E90__14cUnknown1C8C38RC6t3vectRC6t4vectT1PC8t4MatrixT4);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8BC8__14cUnknown1C8C38);
#ifdef SKIP_ASM
// 24.6%, see doc/problematic_functions.md
void cUnknown1C8C38::func_001C8BC8()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    t4Vector point;
    point.Vector.X = Position.Vector.X;
    point.Vector.Y = Position.Vector.Y;
    point.Vector.Z = Position.Vector.Z;
    point.Vector.W = 1.0f;
    graphics->func_001E8FD8(&point, &Unknown090, &Unknown0D0, 1.0f, Texture);
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", __14cUnknown1C8C38);
#ifdef SKIP_ASM
// 23%, see doc/problematic_functions.md
cUnknown1C8C38::cUnknown1C8C38()
{
    Texture = -1;
    if (D_0032DB6C == 1) {
        TextureWidth = TextureHeight = 0x100;
    } else {
        TextureWidth = TextureHeight = 0x80;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8C70__14cUnknown1C8C38);
#ifdef SKIP_ASM
void cUnknown1C8C38::func_001C8C70()
{
    if (Texture < 0) {
        Texture = D_00337C58->Unknown724->AddLockedFrameTexture(TextureWidth, TextureHeight, 2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8CD0__Fv);
#ifdef SKIP_ASM
// Sets three vectors (unnamed globals).
void func_001C8CD0()
{
    D_003D0D90.Vector.X = 1.0f;
    D_003D0D90.Vector.Y = 0.0758f;
    D_003D0D90.Vector.Z = 0.002f;
    D_003D0D80.Vector.X = 1.0f;
    D_003D0D80.Vector.Y = 0.4746f;
    D_003D0D80.Vector.Z = 0.0f;
    D_003D0D70.Vector.X = 1.0f;
    D_003D0D70.Vector.Y = 0.9645f;
    D_003D0D70.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8D50);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8D88);
