#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "render/ps2graphicsman.h"

extern t3Vector D_003D0DA0;
extern t3Vector D_003D0DB0;
extern t3Vector D_003D0DC0;

// A box of snow, sent to VU1 as it is (SSX 3 has another layout under this name). Size 0x90.
struct tSnowBoxData {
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
    virtual void func_0017DF00();
    void func_001C8EC8();
    void func_001C90C8(float alpha);
    void func_001C90D0(float density);
    void func_001C9130(float size);
    void func_001C91C0(float first, float second);
    void func_001C9208(const t4Vector& velocity);
    void func_001C9218();
    void func_001C9310(const t4Vector& corner, tSnowBoxData* cell);
    void func_001C9388(const t4Vector& centre, int x, int y, int z, int depth, int inside);

    /* 0x010 */ tSnowBoxData Cells[2][2][2];
    /* 0x490 */ t4Vector Offset;
    /* 0x4A0 */ t4Vector Velocity;
    /* 0x4B0 */ float Alpha;
    /* 0x4B4 */ float Density;
    /* 0x4B8 */ float CellSize;
    /* 0x4BC */ float Unknown4BC;
    /* 0x4C0 */ float Unknown4C0;
};
#endif

INCLUDE_ASM("visualfx/snowfall", __12cSnowFallMani);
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

INCLUDE_ASM("visualfx/snowfall", func_001C8EC8__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C8EC8()
{
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowBoxData* cell = &Cells[0][0][0];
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

INCLUDE_ASM("visualfx/snowfall", func_001C90C8__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C90C8(float alpha)
{
    Alpha = alpha;
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C90D0__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C90D0(float density)
{
    Density = density;
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Count = count;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C9130__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C9130(float size)
{
    CellSize = size;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->AxisX = t4Vector(CellSize, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, CellSize, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, CellSize, 0.0f);
    }
    func_001C9218();
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C91C0__12cSnowFallManff);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C91C0(float first, float second)
{
    Unknown4BC = first;
    Unknown4C0 = second;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Unknown04 = Unknown4BC + Unknown4BC - Unknown4C0;
        cell->Unknown08 = Unknown4C0 - Unknown4BC;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C9208__12cSnowFallManRC8t4Vector);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C9208(const t4Vector& velocity)
{
    Velocity = velocity;
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C9218__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C9218()
{
    float span = CellSize + CellSize;
    float inverse = 1.0f / span;
    t4Vector shift(static_cast<int>(Offset.Vector.X * inverse) * span,
                   static_cast<int>(Offset.Vector.Y * inverse) * span,
                   static_cast<int>(Offset.Vector.Z * inverse) * span, 0.0f);
    Offset -= shift;
}
#endif

INCLUDE_ASM("visualfx/snowfall", update__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::update()
{
    t4Vector step = Velocity * (1.0f / 60.0f);
    Offset += step;
    func_001C9218();
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C9310__12cSnowFallManRC8t4VectorP12tSnowBoxData);
#ifdef SKIP_ASM
// Draws one box at a corner.
void cSnowFallMan::func_001C9310(const t4Vector& corner, tSnowBoxData* cell)
{
    if (cell->Count) {
        t4Vector origin = corner - t4Vector(CellSize, CellSize, CellSize, 0.0f);
        cell->Origin = origin;
        D_00337C58->Unknown724->RenderSnowBoxFlakes(*cell);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C9388__12cSnowFallManRC8t4Vectoriiiii);
#ifdef SKIP_ASM
// Descriptive name: the remainder, moved into [0, range).
inline int wrapIndex(int value, int range)
{
    int index = value % range;
    return index >= 0 ? index : index + range;
}

// Splits the cube of 16 boxes around the view into eighths, skips those out of sight and draws the boxes that are left,
// faded out towards seven boxes away.
void cSnowFallMan::func_001C9388(const t4Vector& centre, int x, int y, int z, int depth, int inside)
{
    if (depth == 4) {
        float half = CellSize * 0.5f;
        t4Vector corner = centre - t4Vector(half, half, half, 0.0f);
        tSnowBoxData* cell = &Cells[wrapIndex(x, 2)][wrapIndex(y, 2)][wrapIndex(z, 2)];
        cGame* game = D_00337C58->Unknown730;
        tGameView* view = &game->Views[game->CurrentView];
        float distance = ~(corner - view->View.Position);
        float limit = CellSize * 7.0f;
        if (distance < limit) {
            float alpha = Alpha;
            if (distance > limit - CellSize) {
                alpha *= (limit - distance) / CellSize;
            }
            cell->Color = t4Vector(128.0f, 128.0f, 128.0f, alpha * 128.0f);
            func_001C9310(corner, cell);
        }
    } else {
        int count = 1 << (3 - depth);
        int high = count >> 1;
        int low = -((count + 1) >> 1);
        float half = CellSize * 0.5f * count;
        t4Vector extent(half, half, half, 0.0f);
        for (int i = 0; i < 8; i++) {
            t4Vector part = centre;
            part.x() += i & 1 ? -half : half;
            part.y() += i & 2 ? -half : half;
            part.z() += i & 4 ? -half : half;
            int seen = inside;
            if (!seen) {
                t4Vector min = part - extent;
                t4Vector max = part + extent;
                int clip = D_00337C58->Unknown724->func_001E1B10(min, max);
                seen = 1;
                if (clip == 1) {
                    continue;
                }
                if (clip) {
                    seen = 0;
                }
            }
            func_001C9388(part, i & 1 ? x + low : x + high, i & 2 ? y + low : y + high, i & 4 ? z + low : z + high,
                          depth + 1, seen);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_0017DF00__12cSnowFallMan);
#ifdef SKIP_ASM
// Draws the snow around the current view.
void cSnowFallMan::func_0017DF00()
{
    if (!D_00337C58->Unknown730->Unknown74) {
        return;
    }
    tGameView* view = &D_00337C58->Unknown730->Views[D_00337C58->Unknown730->CurrentView];
    float density = view->Unknown14->Unknown18;
    if (density != Density) {
        func_001C90D0(density);
    }
    cAIUnknownView* eye = &D_00337C58->Unknown730->Views[D_00337C58->Unknown730->CurrentView].View;
    t4Vector position = eye->Position - Offset;
    // The cell the view is in, rounded to the nearest. Not fFloor: retail keeps one register for each of the two floats.
    float cell = position.Vector.X / CellSize + 0.5f;
    float whole = EA::Math::fTrunc(cell);
    if (cell < whole) {
        whole -= 1.0f;
    }
    int x = static_cast<int>(whole);
    cell = position.Vector.Y / CellSize + 0.5f;
    whole = EA::Math::fTrunc(cell);
    if (cell < whole) {
        whole -= 1.0f;
    }
    int y = static_cast<int>(whole);
    cell = position.Vector.Z / CellSize + 0.5f;
    whole = EA::Math::fTrunc(cell);
    if (cell < whole) {
        whole -= 1.0f;
    }
    int z = static_cast<int>(whole);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E94E8(1);
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E9418(5);
    graphics->SetTexture(D_00337C58->Unknown30->Textures[19], 0);
    t4Vector centre = Offset + CellSize * t4Vector(x, y, z, 0.0f);
    func_001C9388(centre, x, y, z, 0, 0);
    graphics->func_001E9418(3);
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C9A18__Fv);
#ifdef SKIP_ASM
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

INCLUDE_RODATA("visualfx/snowfall", _vt$12cSnowFallMan);

INCLUDE_ASM("visualfx/snowfall", __tf12cSnowFallMan);

INCLUDE_ASM("visualfx/snowfall", _$_12cSnowFallMan);

INCLUDE_ASM("visualfx/snowfall", func_001C9AF0);
