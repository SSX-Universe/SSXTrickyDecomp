#include "common.h"
#ifdef SKIP_ASM
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "math/vector.h"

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

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8BC8);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8C38);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8C70);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8CD0);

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
// 86.7%, see doc/problematic_functions.md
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
// 87.5%, see doc/problematic_functions.md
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
// 63.1%, see doc/problematic_functions.md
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
// 57.8%, see doc/problematic_functions.md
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
// 16.5%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C9A18);

INCLUDE_ASM("_Unknown/tu_001C7E90", __tf12cSnowFallMan);

INCLUDE_ASM("_Unknown/tu_001C7E90", _$_12cSnowFallMan);
