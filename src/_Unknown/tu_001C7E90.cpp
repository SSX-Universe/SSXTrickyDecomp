#include "common.h"
#ifdef SKIP_ASM
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "bx/appman.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/ps2graphicsman.h"

extern int D_0032DB6C;
extern t3Vector D_003D0D70;
extern t3Vector D_003D0D80;
extern t3Vector D_003D0D90;
extern t3Vector D_003D0DA0;
extern t3Vector D_003D0DB0;
extern t3Vector D_003D0DC0;

// A shadow-like object with a frame texture of its own (unnamed). Size at least 0x17C.
class cUnknown1C8C38 {
public:
    cUnknown1C8C38();
    void func_001C8BC8(); // queues it with the graphics manager's patch manager
    void func_001C8C70(); // makes its texture if it has none

    /* 0x000 */ char Unknown000[0xC];
    /* 0x00C */ t3Vector Position;
    /* 0x018 */ char Unknown018[0x78];
    /* 0x090 */ t4Matrix Unknown090;
    /* 0x0D0 */ t4Matrix Unknown0D0;
    /* 0x110 */ char Unknown110[0x60];
    /* 0x170 */ int Texture; // -1 until it is made
    /* 0x174 */ int TextureWidth;
    /* 0x178 */ int TextureHeight;
};

// descriptive name
struct tSnowCell {
    /* 0x00 */ int Count;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ t4Vector Seed;
    /* 0x20 */ t4Vector Origin;
    /* 0x30 */ t4Vector AxisX;
    /* 0x40 */ t4Vector AxisY;
    /* 0x50 */ t4Vector AxisZ;
    /* 0x60 */ t4Vector Color;
    /* 0x70 */ t4Vector Unknown70;
    /* 0x80 */ t4Vector Unknown80;
};

class cSnowFallMan : public cBxObjNode {
public:
    cSnowFallMan(int bucket);
    virtual void update();
    void func_001C8EC8();
    void func_001C90C8(float alpha);
    void func_001C90D0(float density);
    void func_001C9130(float size);
    void func_001C91C0(float first, float second);
    void func_001C9208(const t4Vector& velocity);
    void func_001C9218();

    /* 0x010 */ tSnowCell Cells[2][2][2];
    /* 0x490 */ t4Vector Offset;
    /* 0x4A0 */ t4Vector Velocity;
    /* 0x4B0 */ float Alpha;
    /* 0x4B4 */ float Density;
    /* 0x4B8 */ float CellSize;
    /* 0x4BC */ float Unknown4BC;
    /* 0x4C0 */ float Unknown4C0;
};
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C7E90);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8BC8__14cUnknown1C8C38);
#ifdef SKIP_ASM
// 30%, see doc/problematic_functions.md
// Makes a point of a position.
static inline void setPoint(t4Vector& point, const t3Vector& position)
{
    point.Vector.X = position.Vector.X;
    point.Vector.Y = position.Vector.Y;
    point.Vector.Z = position.Vector.Z;
    point.Vector.W = 1.0f;
}

void cUnknown1C8C38::func_001C8BC8()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    t4Vector point;
    setPoint(point, Position);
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
// 93%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_001C7E90", __12cSnowFallMani);
#ifdef SKIP_ASM
cSnowFallMan::cSnowFallMan(int bucket) : cBxObjNode(bucket)
{
    Offset = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Velocity = t4Vector(0.0f, 0.0f, -300.0f, 0.0f);
    Density = 0.5f;
    Alpha = 0.1875f;
    CellSize = 350.0f;
    Unknown4BC = 2.0f;
    Unknown4C0 = 3.0f;
    func_001C8EC8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8EC8__12cSnowFallMan);
#ifdef SKIP_ASM
// 96%, see doc/problematic_functions.md
void cSnowFallMan::func_001C8EC8()
{
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowCell* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Count = count;
        cell->Unknown04 = Unknown4BC + Unknown4BC - Unknown4C0;
        cell->Unknown08 = Unknown4C0 - Unknown4BC;
        cell->Seed.Vector.X = frand(1.0f, 2.0f);
        cell->Seed.Vector.Z = frand(1.0f, 2.0f);
        cell->Seed.Vector.W = frand(1.0f, 2.0f);
        cell->Seed.Vector.Y = frand(1.0f, 2.0f);
        cell->AxisX = t4Vector(CellSize, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, CellSize, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, CellSize, 0.0f);
        cell->Color = t4Vector(128.0f, 128.0f, 128.0f, Alpha * 128.0f);
        cell->Unknown70 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        cell->Unknown80 = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C90C8__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C90C8(float alpha)
{
    Alpha = alpha;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C90D0__12cSnowFallManf);
#ifdef SKIP_ASM
// 87%, see doc/problematic_functions.md
void cSnowFallMan::func_001C90D0(float density)
{
    Density = density;
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowCell* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Count = count;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9130__12cSnowFallManf);
#ifdef SKIP_ASM
// 63%, see doc/problematic_functions.md
void cSnowFallMan::func_001C9130(float size)
{
    CellSize = size;
    tSnowCell* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->AxisX = t4Vector(size, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, size, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, size, 0.0f);
    }
    func_001C9218();
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C91C0__12cSnowFallManff);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C91C0(float first, float second)
{
    Unknown4BC = first;
    Unknown4C0 = second;
    tSnowCell* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Unknown04 = Unknown4BC + Unknown4BC - Unknown4C0;
        cell->Unknown08 = Unknown4C0 - Unknown4BC;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9208__12cSnowFallManRC8t4Vector);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C9208(const t4Vector& velocity)
{
    Velocity = velocity;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9218__12cSnowFallMan);
#ifdef SKIP_ASM
// 57%, see doc/problematic_functions.md
void cSnowFallMan::func_001C9218()
{
    float span = CellSize + CellSize;
    float inverse = 1.0f / span;
    t4Vector shift(static_cast<int>(Offset.Vector.X * inverse) * span,
                   static_cast<int>(Offset.Vector.Y * inverse) * span,
                   static_cast<int>(Offset.Vector.Z * inverse) * span, 0.0f);
    Offset.Vector.X -= shift.Vector.X;
    Offset.Vector.Y -= shift.Vector.Y;
    Offset.Vector.Z -= shift.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", update__12cSnowFallMan);
#ifdef SKIP_ASM
// 0%, see doc/problematic_functions.md
void cSnowFallMan::update()
{
    for (int i = 0; i < 4; i++) {
        Offset.Array.M[i] += Velocity.Array.M[i] * (1.0f / 60.0f);
    }
    func_001C9218();
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9310);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9388);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9740);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9A18__Fv);
#ifdef SKIP_ASM
// 93%, see doc/problematic_functions.md
// Sets three vectors (unnamed globals).
void func_001C9A18()
{
    D_003D0DC0.Vector.X = 1.0f;
    D_003D0DC0.Vector.Y = 0.0758f;
    D_003D0DC0.Vector.Z = 0.002f;
    D_003D0DB0.Vector.X = 1.0f;
    D_003D0DB0.Vector.Y = 0.4746f;
    D_003D0DB0.Vector.Z = 0.0f;
    D_003D0DA0.Vector.X = 1.0f;
    D_003D0DA0.Vector.Y = 0.9645f;
    D_003D0DA0.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", __tf12cSnowFallMan);

INCLUDE_ASM("_Unknown/tu_001C7E90", _$_12cSnowFallMan);
