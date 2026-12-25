#include "common.h"
#ifdef SKIP_ASM
#include "visualfx/snowfall.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "main/game.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "render/graphicsman.h"

// Descriptive name: the volume that the density counts the flakes of.
static const float kDensityVolume = 1000000.0f;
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
    RangeFirst = 2.0f;
    RangeSecond = 3.0f;
    initCells();
}
#endif

INCLUDE_ASM("visualfx/snowfall", initCells__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::initCells()
{
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / kDensityVolume));
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < kNumSnowBoxes; i++, cell++) {
        cell->Count = count;
        cell->RangeBase = RangeFirst + RangeFirst - RangeSecond;
        cell->RangeScale = RangeSecond - RangeFirst;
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

INCLUDE_ASM("visualfx/snowfall", setAlpha__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::setAlpha(float alpha)
{
    Alpha = alpha;
}
#endif

INCLUDE_ASM("visualfx/snowfall", setDensity__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::setDensity(float density)
{
    Density = density;
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / kDensityVolume));
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < kNumSnowBoxes; i++, cell++) {
        cell->Count = count;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", setCellSize__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::setCellSize(float size)
{
    CellSize = size;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < kNumSnowBoxes; i++, cell++) {
        cell->AxisX = t4Vector(CellSize, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, CellSize, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, CellSize, 0.0f);
    }
    wrapOffset();
}
#endif

INCLUDE_ASM("visualfx/snowfall", setRange__12cSnowFallManff);
#ifdef SKIP_ASM
void cSnowFallMan::setRange(float first, float second)
{
    RangeFirst = first;
    RangeSecond = second;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < kNumSnowBoxes; i++, cell++) {
        cell->RangeBase = RangeFirst + RangeFirst - RangeSecond;
        cell->RangeScale = RangeSecond - RangeFirst;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", setVelocity__12cSnowFallManRC8t4Vector);
#ifdef SKIP_ASM
void cSnowFallMan::setVelocity(const t4Vector& velocity)
{
    Velocity = velocity;
}
#endif

INCLUDE_ASM("visualfx/snowfall", wrapOffset__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::wrapOffset()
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
    wrapOffset();
}
#endif

INCLUDE_ASM("visualfx/snowfall", drawBox__12cSnowFallManRC8t4VectorP12tSnowBoxData);
#ifdef SKIP_ASM
// Draws one box at a corner.
void cSnowFallMan::drawBox(const t4Vector& corner, tSnowBoxData* cell)
{
    if (cell->Count) {
        t4Vector origin = corner - t4Vector(CellSize, CellSize, CellSize, 0.0f);
        cell->Origin = origin;
        cAppMan::TheAppMan->GraphicsMan->RenderSnowBoxFlakes(*cell);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", drawBoxes__12cSnowFallManRC8t4Vectoriiiii);
#ifdef SKIP_ASM
// Descriptive names: the cube is halved this often until one box is left, and the snow ends so many boxes from the view.
enum { kCellDepth = 4 };
static const float kSnowDistance = 7.0f;

// Descriptive name: the remainder, moved into [0, range).
inline int wrapIndex(int value, int range)
{
    int index = value % range;
    return index >= 0 ? index : index + range;
}

// Splits the cube of 16 boxes around the view into eighths, skips those out of sight and draws the boxes that are left,
// faded out towards seven boxes away.
void cSnowFallMan::drawBoxes(const t4Vector& centre, int x, int y, int z, int depth, int inside)
{
    if (depth == kCellDepth) {
        float half = CellSize * 0.5f;
        t4Vector corner = centre - t4Vector(half, half, half, 0.0f);
        tSnowBoxData* cell = &Cells[wrapIndex(x, 2)][wrapIndex(y, 2)][wrapIndex(z, 2)];
        cGame* game = cAppMan::TheAppMan->Game;
        tGameView* view = &game->Views[game->CurrentView];
        float distance = ~(corner - view->View.Position);
        float limit = CellSize * kSnowDistance;
        if (distance < limit) {
            float alpha = Alpha;
            if (distance > limit - CellSize) {
                alpha *= (limit - distance) / CellSize;
            }
            cell->Color = t4Vector(128.0f, 128.0f, 128.0f, alpha * 128.0f);
            drawBox(corner, cell);
        }
    } else {
        int count = 1 << (kCellDepth - 1 - depth); // the boxes along an edge of each eighth
        int high = count >> 1;
        int low = -((count + 1) >> 1);
        float half = CellSize * 0.5f * count;
        t4Vector extent(half, half, half, 0.0f);
        // The eighths: bit 0 of i set is the low half along x, bit 1 along y and bit 2 along z.
        for (int i = 0; i < 8; i++) {
            t4Vector part = centre;
            part.x() += i & 1 ? -half : half;
            part.y() += i & 2 ? -half : half;
            part.z() += i & 4 ? -half : half;
            int seen = inside;
            if (!seen) {
                t4Vector min = part - extent;
                t4Vector max = part + extent;
                int clip = cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(min, max);
                seen = 1;
                if (clip == GM_CLIPCODE_OUTSIDE) {
                    continue;
                }
                if (clip != GM_CLIPCODE_INSIDE) {
                    seen = 0;
                }
            }
            drawBoxes(part, i & 1 ? x + low : x + high, i & 2 ? y + low : y + high, i & 4 ? z + low : z + high,
                          depth + 1, seen);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", render__12cSnowFallMan);
#ifdef SKIP_ASM
// Descriptive name: the cell that a position is in, rounded to the nearest.
static inline int nearestCell(float position, float size)
{
    return static_cast<int>(EA::Math::fFloor(position / size + 0.5f));
}

// Draws the snow around the current view.
void cSnowFallMan::render()
{
    if (!cAppMan::TheAppMan->Game->IsSnowing) {
        return;
    }
    tGameView* view = &cAppMan::TheAppMan->Game->Views[cAppMan::TheAppMan->Game->CurrentView];
    float density = view->Boarder->SnowDensity;
    if (density != Density) {
        setDensity(density);
    }
    cRenderView* eye = &cAppMan::TheAppMan->Game->Views[cAppMan::TheAppMan->Game->CurrentView].View;
    t4Vector position = eye->Position - Offset;
    int x = nearestCell(position.Vector.X, CellSize);
    int y = nearestCell(position.Vector.Y, CellSize);
    int z = nearestCell(position.Vector.Z, CellSize);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    graphics->SetBlendMode(GM_BLEND_ADD);
    graphics->SetTexture(cAppMan::TheAppMan->EffectsLoader->Textures[FXTEX_STR2], 0);
    t4Vector centre = Offset + CellSize * t4Vector(x, y, z, 0.0f);
    drawBoxes(centre, x, y, z, 0, 0);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    graphics->SetDepthMask(0);
}
#endif

INCLUDE_ASM("visualfx/snowfall", _GLOBAL_$I$__12cSnowFallMani);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_RODATA("visualfx/snowfall", _vt$12cSnowFallMan);

INCLUDE_ASM("visualfx/snowfall", __tf12cSnowFallMan);

INCLUDE_ASM("visualfx/snowfall", _$_12cSnowFallMan);

INCLUDE_ASM("visualfx/snowfall", func_001C9AF0);
