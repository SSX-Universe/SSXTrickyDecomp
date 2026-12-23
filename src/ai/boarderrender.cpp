// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/boardspray.h"
#include "camera/camera.h"
#include "math/eamath.h"

#include "bx/appman.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/lightman.h"
#include "render/ps2graphicsman.h"
#include "render/particleman.h"
#include "_Unknown/tu_00203E98.h"
#include "main/game.h"
#include "object/objunknown346488.h"
#include "_Unknown/tu_001C7E90.h"

// Fills the light matrices from seven vectors (render/lightman).
void func_001CE140(tLightMats* mats, const t4Vector* a, const t4Vector* b, const t4Vector* c, const t4Vector* d,
                   const t4Vector* e, const t4Vector* f, const t4Vector* g);

// Descriptive helper: a vector against the matrix's rows, one component each (in line in render).
inline t4Vector operator*(const t4Vector& v, const t4Matrix& m)
{
    return t4Vector(v.Vector.X * m.Rows[0].Vector.X + v.Vector.Y * m.Rows[0].Vector.Y +
                        v.Vector.Z * m.Rows[0].Vector.Z + v.Vector.W * m.Rows[0].Vector.W,
                    v.Vector.X * m.Rows[1].Vector.X + v.Vector.Y * m.Rows[1].Vector.Y +
                        v.Vector.Z * m.Rows[1].Vector.Z + v.Vector.W * m.Rows[1].Vector.W,
                    v.Vector.X * m.Rows[2].Vector.X + v.Vector.Y * m.Rows[2].Vector.Y +
                        v.Vector.Z * m.Rows[2].Vector.Z + v.Vector.W * m.Rows[2].Vector.W,
                    v.Vector.X * m.Rows[3].Vector.X + v.Vector.Y * m.Rows[3].Vector.Y +
                        v.Vector.Z * m.Rows[3].Vector.Z + v.Vector.W * m.Rows[3].Vector.W);
}

// The matrix's third row (a member of t4Matrix in SSX 3).
static inline t4Vector getZAxis(const t4Matrix& matrix)
{
    t4Vector axis;
    axis.Quad = matrix.Rows[2].Quad;
    return axis;
}

// Descriptive name: func_00122E48 in line.
static inline int getUnknown41C(const cBoarder* boarder) { return boarder->Unknown41C; }

// The object at 0x3E4 of cBoarderRender (unnamed; its allocation is called "PlayerIndicator").
class cAIUnknown3E4 {
public:
    cAIUnknown3E4();
    // Descriptive name: sets the sizes of the indicator and clears its points.
    void init();
    // Descriptive name: puts the indicator above the rider's head and pulses its middle rows.
    void update(cBoarder* boarder);
    // Descriptive name: draws the indicator above the rider.
    void render();

    /* 0x000 */ t4Vector Unknown000; // the four corners
    /* 0x010 */ t4Vector Unknown010;
    /* 0x020 */ t4Vector Unknown020;
    /* 0x030 */ t4Vector Unknown030;
    /* 0x040 */ t4Vector Unknown040[8];
    /* 0x0C0 */ tBxVertex Unknown0C0[8];
    /* 0x240 */ float Unknown240;
    /* 0x244 */ float Unknown244;
    /* 0x248 */ float Unknown248;
    /* 0x24C */ float Unknown24C;
    /* 0x250 */ float Unknown250;
    /* 0x254 */ tBoarderValue Unknown254;
};

struct tAIUnknown3E8Entry {
    tAIUnknown3E8Entry() {}

    /* 0x00 */ float Unknown00; // from the count below: up to 1 at 60, up to 2 at 81, over 2 above
    /* 0x04 */ char Unknown04[0xC];
    /* 0x10 */ t4Vector Position; // above the rider's head
    /* 0x20 */ t2Vector Size;
    /* 0x28 */ t2Vector Unknown28; // the texture coordinates of the corners
    /* 0x30 */ t2Vector Unknown30;
    /* 0x38 */ tARGB Colour;
    /* 0x48 */ int IsShown;
    /* 0x4C */ int Unknown4C; // the attack last made on the player
    /* 0x50 */ int Unknown50; // whether the pulse for an attack runs
    /* 0x54 */ float Unknown54;
    /* 0x58 */ signed char Unknown58; // the count of the last frame
    /* 0x5C */ int Unknown5C; // whether the pulse for a higher count runs
    /* 0x60 */ float Unknown60;
    /* 0x64 */ int Unknown64; // whether the value below goes up
    /* 0x68 */ float Unknown68; // goes between 0 and 1
    /* 0x6C */ bool Unknown6C; // whether the rider is angry at this player
    /* 0x70 */ int Unknown70;
    /* 0x74 */ char Unknown74[0xC];
};

// Descriptive name: a colour part of the way between two others.
static inline t4Vector blend(const t4Vector& a, const t4Vector& b, float amount)
{
    return a + amount * (b - a);
}

// The object at 0x3E8 of cBoarderRender (unnamed; its allocation is called "VisualAnger").
class cAIUnknown3E8 {
public:
    cAIUnknown3E8();
    // Descriptive name: works out what the display above another rider shows, for each player.
    void update(cBoarder* boarder);
    // Descriptive name: draws the display above the rider for the player whose view this is.
    void render();

    // Descriptive name: the colour of an attack's row.
    void getAttackColour(int attack, t4Vector& colour) const
    {
        switch (attack) {
        case 2:
            colour = Unknown030;
            break;
        case 1:
            colour = Unknown010;
            break;
        case 0:
        default:
            colour = Unknown000;
            break;
        }
    }
    /* 0x000 */ t4Vector Unknown000; // four colours, alpha first
    /* 0x010 */ t4Vector Unknown010;
    /* 0x020 */ t4Vector Unknown020;
    /* 0x030 */ t4Vector Unknown030;
    /* 0x040 */ int Unknown040;
    /* 0x044 */ char Unknown044[0xC];
    /* 0x050 */ tAIUnknown3E8Entry Unknown050[2];
};

#include "ui/overlaycolours.h"
static tRGB VisualAngerColour = tRGB(0.8f, 0.8f, 0.9f); // descriptive name

#endif

INCLUDE_RODATA("ai/boarderrender", D_00369A50);

INCLUDE_ASM("ai/boarderrender", update__21cAIUnknown3E0Part8020P8cBoarder);
#ifdef SKIP_ASM
// Descriptive names, from update. The match needs along, clamp and cAIUnknown3E0Part8020::fadeEnd in line: retail
// takes the addresses and constants again at each of them, and written in place GCC keeps them in registers.
// The part of a vector along a unit vector.
static inline t4Vector along(const t4Vector& v, const t4Vector& n) { return v * n * n; }

// Half of the trail's width, to one side.
static inline t4Vector half(float width, const t4Vector& side) { return width * 0.5f * side; }

static inline float clamp(float x, float low, float high)
{
    if (x < low) {
        x = low;
    } else if (high < x) {
        x = high;
    }
    return x;
}

// A place 10 units over the ground under the rider.
static inline t4Vector above(cBoarder* boarder) { return boarder->Unknown2D0 + 10.0f * boarder->GroundNormal; }

// t4vect::operator-() const in the PSP build.
static inline t4Vector operator-(const t4Vector& a) { return -1.0f * a; }

// Makes the trail of the board: a new record when the rider has moved or turned far enough.
void cAIUnknown3E0Part8020::update(cBoarder* boarder)
{
    float textureScale = 0.0f;
    bool isMade;
    switch (boarder->SurfaceType) {
    case 1:
    case 2:
    case 8:
    case 15:
    case 16:
        textureScale = 0.02855919f;
        isMade = true;
        break;
    case 5:
        textureScale = 0.19974777f;
        isMade = true;
        break;
    case 3:
    case 4:
        textureScale = 0.016661247f;
        isMade = true;
        break;
    case 0:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 17:
    case 18:
    case 19:
    default:
        isMade = false;
        break;
    }
    if (boarder->Unknown424 != 2 && boarder->Unknown424 != 5 && boarder->Unknown424 != 6) {
        isMade = false;
    }
    if (boarder->Unknown2E0 == 2 || boarder->Unknown2E0 == 3) {
        isMade = false;
    }
    if (!isMade) {
        if (TrailFade != 0.0f) {
            float fade = 0.0f;
            int index = NextRecord - 1;
            for (int i = 0; i < NumRecords; i++) {
                if (index < 0) {
                    index += 100;
                }
                Records[index].Unknown28 *= fade;
                Records[index].LeftAlpha = Records[index].Unknown20 * Records[index].Unknown28;
                Records[index].RightAlpha = Records[index].Unknown24 * Records[index].Unknown28;
                fade += 0.3f;
                if (fade >= 1.0f) {
                    break;
                }
                index--;
            }
        }
        TrailFade = 0.0f;
        RecordDrawn = false;
        Records[NextRecord].Unknown28 = Records[NextRecord].Unknown20 = Records[NextRecord].Unknown24 =
            Records[NextRecord].LeftAlpha = Records[NextRecord].RightAlpha = TrailFade;
        return;
    }

    t4Vector rightFront; // the names of the four corners are guesses
    t4Vector leftFront;
    t4Vector leftBack;
    t4Vector rightBack;
    if (boarder->Unknown424 == 2) {
        rightFront = boarder->Unknown5760.Rows[0];
        leftFront = boarder->Unknown5760.Rows[1];
        leftBack = boarder->Unknown5760.Rows[2];
        rightBack = boarder->Unknown5760.Rows[3];
    } else {
        const t4Matrix* bones = boarder->Unknown79C.Unknown3CF8[0] ? boarder->Unknown79C.Unknown3CF8[0]->Unknown04 : 0;
        rightFront = bones[12].getOffset();
        leftFront = bones[8].getOffset();
        leftBack = boarder->Unknown5760.Rows[0];
        rightBack = boarder->Unknown5760.Rows[3];
    }

    t4Vector side = !(boarder->Velocity % boarder->GroundNormal);
    t4Vector across = rightFront - rightBack;
    t4Vector other = leftFront - leftBack;
    float acrossWidth = across * side;
    float otherWidth = other * side;
    bool isRight = getLight(boarder->Unknown5AE0, side) < getLight(boarder->Unknown5AE0, -side);
    float ramp = TrailFade;
    if (ramp == 0.0f) {
        LightSide = isRight ? 1.0f : -1.0f;
    } else {
        LightSide = clamp(LightSide + (isRight ? 1.0f / 30.0f : -1.0f / 30.0f), -1.0f, 1.0f);
    }
    float left = LightSide * (2.0f / 3.0f);
    float right = -LightSide * (2.0f / 3.0f);
    float tilt = boarder->Lean.X;
    if (tilt > 0.0f) {
        left *= tilt * 0.5f + 1.0f;
    } else {
        right *= 1.0f - tilt * 0.5f;
    }

    t4Vector move;
    move = boarder->Unknown2D0 - LastPosition;
    float distance = ~move;
    if (distance != 0.0f) {
        move /= distance;
    }
    float width = EA::Math::fAbs(acrossWidth);
    float otherAbs = EA::Math::fAbs(otherWidth);
    if (width < otherAbs) {
        width = otherAbs;
    }
    if (boarder->Brake.X == 0.0f) {
        width *= 1.0f - EA::Math::fAbs(tilt) * 0.85f;
    }
    float speed = ~boarder->Velocity;
    if (distance > 110.141884f || ramp == 0.0f ||
        (speed > 138.88889f && (EA::Math::fAbs(width - LastWidth) > 10.0799465f || move * LastDirection < 0.99604887f))) {
        t4Vector offset = half(width, side);
        t4Vector centre = above(boarder);
        LastPosition = boarder->Unknown2D0;
        LastDirection = move;
        LastWidth = width;
        Records[NextRecord].Left = centre + offset;
        Records[NextRecord].Right = centre - offset;
        Records[NextRecord].Width = width * textureScale;
        Records[NextRecord].Unknown34 = static_cast<tAIUnknownSurface>(boarder->SurfaceType);
        Records[NextRecord].IsEnd = TrailFade == 0.0f;
        NextRecord = (NextRecord + 1) % 100;
        TrailFade += 0.3f;
        if (TrailFade > 1.0f) {
            TrailFade = 1.0f;
        }
        float fade = TrailFade;
        Records[NextRecord].RightAlpha = right * fade;
        Records[NextRecord].LeftAlpha = left * fade;
        Records[NextRecord].Unknown28 = fade;
        Records[NextRecord].Unknown24 = right;
        Records[NextRecord].Unknown20 = left;
        if (NumRecords < 100) {
            NumRecords++;
        }
        fadeEnd(NumRecords - 90);
    }

    across = rightFront - leftFront;
    other = rightFront - leftBack;
    acrossWidth = side * across;
    otherWidth = side * other;
    if (EA::Math::fAbs(otherWidth) > EA::Math::fAbs(acrossWidth)) {
        across = other;
    }
    float length = ~across;
    t4Vector edge = across / length;
    edge = !(edge - along(edge, boarder->GroundNormal));
    if (edge * side < 0.0f) {
        edge = -edge;
    }
    t4Vector offset = half(length, edge);
    t4Vector centre = above(boarder);
    Current.Width = length * textureScale;
    Current.Left = centre + offset;
    Current.Right = centre - offset;
    Current.LeftAlpha = left * TrailFade;
    Current.RightAlpha = right * TrailFade;
    if (NumRecords >= 2) {
        int index = NextRecord - 1;
        if (index < 0) {
            index += 100;
        }
        tAIUnknownTrail& last = Records[index];
        t4Vector step = Current.Left - last.Left;
        if (step * boarder->Velocity < 0.0f) {
            Current.Left = last.Left;
        }
        step = Current.Right - last.Right;
        if (step * boarder->Velocity < 0.0f) {
            Current.Right = last.Right;
        }
    }
    RecordDrawn = true;
}
#endif

INCLUDE_ASM("ai/boarderrender", render__21cAIUnknown3E0Part8020);
#ifdef SKIP_ASM
void cAIUnknown3E0Part8020::render()
{
    if (NumRecords >= 2) {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        int previous = graphics->GetDrawLayer();
        graphics->SetDrawLayer(2);
        graphics->SetTexture(cAppMan::TheAppMan->Unknown30->Textures[23], 0);
        graphics->SetPixelTest(0, 0, 0.08f);
        graphics->SetDepthMask(1);
        graphics->SetAlphaSort(2, 0);
        graphics->SetTextureClamp(1, 0);
        graphics->SetBlendMode(4);
        renderSide(0);
        graphics->SetBlendMode(8);
        renderSide(1);
        graphics->SetPixelTest(0, 2, 0.08f);
        graphics->SetDepthMask(0);
        graphics->SetAlphaSort(0, 0);
        graphics->SetBlendMode(3);
        graphics->SetTextureClamp(0, 0);
        graphics->SetDrawLayer(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", renderSide__21cAIUnknown3E0Part8020i);
#ifdef SKIP_ASM
// Draws one side of the trail as strips; the texture's narrow end is at the fainter edge.
void cAIUnknown3E0Part8020::renderSide(int side)
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    t4Vector offset = 10.0f * getRow(graphics->GetView(), 2);
    int brightness = side ? 0x80 : -0x40;
    int count = 0;
    int odd = 0;
    tBxVertex vertices[202];
    int wide = -1; // which edge has the wide end, 0 right and 1 left
    tBxVertex* last[2];
    last[0] = 0;
    last[1] = 0;
    if (RecordDrawn) {
        int left = static_cast<int>(Current.LeftAlpha * brightness);
        int right = static_cast<int>(Current.RightAlpha * brightness);
        if (left < 0) {
            left = 0;
        }
        if (right < 0) {
            right = 0;
        }
        float leftU;
        float rightU;
        if (right < left) {
            leftU = 0.0f;
            rightU = Current.Width;
            wide = 0;
        } else {
            leftU = Current.Width;
            rightU = 0.0f;
            wide = 1;
        }
        vertices[count].Position = Current.Left - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = left;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = leftU;
        vertices[count].V = 0.0f;
        last[0] = &vertices[count];
        count++;
        vertices[count].Position = Current.Right - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = right;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = rightU;
        vertices[count].V = 0.0f;
        last[1] = &vertices[count];
        count++;
        odd = !odd;
    }
    int index = NextRecord - 1;
    for (int i = 0; i < NumRecords - 1; i++) {
        if (index < 0) {
            index += 100;
        }
        int left = static_cast<int>(Records[index].LeftAlpha * brightness);
        int right = static_cast<int>(Records[index].RightAlpha * brightness);
        if (left < 0) {
            left = 0;
        }
        if (right < 0) {
            right = 0;
        }
        float leftU;
        float rightU;
        if (right < left) {
            leftU = 0.0f;
            rightU = Records[index].Width;
            if (wide != 0) {
                if (wide != -1) {
                    right = 0;
                    left = 0;
                    last[0]->A = 0;
                    last[1]->A = 0;
                }
                wide = 0;
            }
        } else {
            leftU = Records[index].Width;
            rightU = 0.0f;
            if (wide != 1) {
                if (wide != -1) {
                    right = 0;
                    left = 0;
                    last[0]->A = 0;
                    last[1]->A = 0;
                }
                wide = 1;
            }
        }
        vertices[count].Position = Records[index].Left - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = left;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = leftU;
        vertices[count].V = odd ? 1.0f : 0.0f;
        last[0] = &vertices[count];
        count++;
        vertices[count].Position = Records[index].Right - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = right;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = rightU;
        vertices[count].V = odd ? 1.0f : 0.0f;
        last[1] = &vertices[count];
        count++;
        odd = !odd;
        if (Records[index].IsEnd) {
            if (count >= 3) {
                graphics->DrawMenuStrip(count, vertices, 0);
            }
            count = 0;
        }
        index--;
    }
    if (count >= 3) {
        graphics->DrawMenuStrip(count, vertices, 0);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", __13cAIUnknown3E4);
#ifdef SKIP_ASM
cAIUnknown3E4::cAIUnknown3E4()
{
    init();
}
#endif

INCLUDE_ASM("ai/boarderrender", init__13cAIUnknown3E4);
#ifdef SKIP_ASM
void cAIUnknown3E4::init()
{
    for (int i = 0; i < 8; i++) {
        Unknown040[i] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Unknown0C0[i].Unknown08 = 1.0f;
    }
    Unknown240 = 20000.0f;
    Unknown244 = -130.90843f;
    Unknown248 = 132.54291f;
    Unknown24C = 50.5f;
    Unknown250 = 300.13037f;
    Unknown254.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", update__13cAIUnknown3E4P8cBoarder);
#ifdef SKIP_ASM
// Puts the indicator above the rider's head and pulses its two middle rows.
void cAIUnknown3E4::update(cBoarder* boarder)
{
    t4Matrix* bones = boarder->Unknown79C.Unknown3CF8[0] ? boarder->Unknown79C.Unknown3CF8[0]->Unknown04 : 0;
    Unknown010 = bones[4].getOffset() + t4Vector(0.0f, 0.0f, -Unknown244, 0.0f);
    Unknown000 = Unknown010 + t4Vector(0.0f, 0.0f, -Unknown248, 0.0f);
    Unknown020 = Unknown010 + t4Vector(0.0f, 0.0f, Unknown240 * 0.5f, 0.0f);
    Unknown030 = Unknown010 + t4Vector(0.0f, 0.0f, Unknown240, 0.0f);

    // The four rows of the texture. Written in place, the top one costs the match (89.9%).
    float top = 0.0f;
    float bottom = (Unknown240 + Unknown248) / Unknown250;
    float lower = bottom - Unknown248 / Unknown250;
    float upper = lower - Unknown240 * 0.5f / Unknown250;
    Unknown0C0[0].U = 0.0f;
    Unknown0C0[0].V = bottom;
    Unknown0C0[1].U = 1.0f;
    Unknown0C0[1].V = bottom;
    Unknown0C0[2].U = 0.0f;
    Unknown0C0[2].V = lower;
    Unknown0C0[3].U = 1.0f;
    Unknown0C0[3].V = lower;
    Unknown0C0[4].U = 0.0f;
    Unknown0C0[4].V = upper;
    Unknown0C0[5].U = 1.0f;
    Unknown0C0[5].V = upper;
    Unknown0C0[6].U = 0.0f;
    Unknown0C0[6].V = top;
    Unknown0C0[7].U = 1.0f;
    Unknown0C0[7].V = top;
    if (!boarder->Unknown464->Unknown65) {
        for (int i = 0; i < 8; i++) {
            Unknown0C0[i].R = 0x80;
            Unknown0C0[i].G = 0;
            Unknown0C0[i].B = 0;
        }
    } else {
        for (int i = 0; i < 8; i++) {
            Unknown0C0[i].R = 0x80;
            Unknown0C0[i].G = 0x6E;
            Unknown0C0[i].B = 0;
        }
    }

    if (Unknown254.X <= 20.0f) {
        Unknown254.RateSlide(40.0f, 45.192516f);
    } else if (Unknown254.X >= 40.0f) {
        Unknown254.RateSlide(20.0f, 45.192516f);
    }
    Unknown254.update();
    for (int i = 2; i < 6; i++) {
        Unknown0C0[i].A = static_cast<int>(Unknown254.X);
    }
    Unknown0C0[0].A = 0;
    Unknown0C0[1].A = 0;
    Unknown0C0[6].A = 0;
    Unknown0C0[7].A = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", render__13cAIUnknown3E4);
#ifdef SKIP_ASM
// Draws the indicator: a strip through the four points, as wide on the screen at any distance within a range.
void cAIUnknown3E4::render()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetTexture(cAppMan::TheAppMan->Unknown30->Textures[33], 0);
    graphics->SetPixelTest(0, 0, 0.08f);
    graphics->SetDepthMask(1);
    graphics->SetAlphaSort(2, 0);
    graphics->SetBlendMode(3);
    t4Matrix view = graphics->GetView();
    t4Vector seen = Unknown020 * view;
    float size;
    if (seen.Vector.Z <= 0.0f) {
        size = 76.48759f;
    } else if (seen.Vector.Z >= 31128.541f) {
        size = 139.85631f;
    } else {
        size = seen.Vector.Z / 31128.541f * 63.36872f + 76.48759f;
    }
    t4Vector right(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector side = right * view * size;
    side.Vector.W = 0.0f;
    t4Vector above(0.0f, 0.0f, 1.0f, 0.0f);
    t4Vector up = above * view * Unknown24C;
    up.Vector.W = 0.0f;
    Unknown0C0[0].Position = Unknown000 - side + up;
    Unknown0C0[1].Position = Unknown000 + side + up;
    Unknown0C0[2].Position = Unknown010 - side + up;
    Unknown0C0[3].Position = Unknown010 + side + up;
    Unknown0C0[4].Position = Unknown020 - side + up;
    Unknown0C0[5].Position = Unknown020 + side + up;
    Unknown0C0[6].Position = Unknown030 - side + up;
    Unknown0C0[7].Position = Unknown030 + side + up;
    graphics->DrawMenuStrip(8, Unknown0C0, 0);
    graphics->SetBlendMode(3);
    graphics->SetPixelTest(0, 2, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetAlphaSort(0, 0);
}
#endif

INCLUDE_ASM("ai/boarderrender", __13cAIUnknown3E8);
#ifdef SKIP_ASM
cAIUnknown3E8::cAIUnknown3E8()
{
    Unknown000 = t4Vector(0.33327362f, 1.0f, 1.0f, 1.0f);
    Unknown010 = t4Vector(0.33327362f, 1.99f, 1.99f, 0.0f);
    Unknown020 = t4Vector(0.33327362f, 1.99f, 1.0f, 0.0f);
    Unknown030 = t4Vector(0.33327362f, 1.99f, 0.0f, 0.0f);
    Unknown040 = 1;
    for (int i = 0; i < 2; i++) {
        Unknown050[i].Unknown00 = 0;
        Unknown050[i].IsShown = 0;
        Unknown050[i].Colour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
        Unknown050[i].Unknown28.Vector.X = 0.0f;
        Unknown050[i].Unknown28.Vector.Y = 1.0f;
        Unknown050[i].Unknown30.Vector.X = 1.0f;
        Unknown050[i].Unknown30.Vector.Y = 0.0f;
        Unknown050[i].Unknown58 = 0;
        Unknown050[i].Unknown5C = 0;
        Unknown050[i].Unknown60 = 0;
        Unknown050[i].Unknown4C = 3;
        Unknown050[i].Unknown50 = 0;
        Unknown050[i].Unknown54 = 0;
        Unknown050[i].Unknown64 = 1;
        Unknown050[i].Unknown68 = 0;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", update__13cAIUnknown3E8P8cBoarder);
#ifdef SKIP_ASM
// Works out what the display above another rider shows: how much he has against each player.
void cAIUnknown3E8::update(cBoarder* boarder)
{
    int mode = D_0032B390.getRoster()->getMode();
    Unknown050[0].IsShown = 0;
    Unknown050[1].IsShown = 0;
    if (mode != 4 && mode != 2) {
        return;
    }
    if (cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->isPlayback()) {
        return;
    }
    cAI* ai = cAppMan::TheAppMan->Unknown730->Unknown1C;
    if (ai->CurrentAIState != 4 || boarder->Unknown41C == 1) {
        return;
    }
    int players[2];
    if (cAppMan::TheAppMan->Unknown730->Unknown298 >= 2 && ai->Unknown7C >= 2) {
        Unknown040 = 2;
        players[0] = D_0032B390.findEntry(0);
        players[1] = D_0032B390.findEntry(1);
    } else {
        Unknown040 = 1;
        players[0] = D_0032B390.findEntry(0);
    }
    for (int i = 0; i < Unknown040; i++) {
        Unknown050[i].IsShown = 1;
        float amount = boarder->Slots[players[i]].Unknown10;
        Unknown050[i].Unknown00 = amount < 60.0f ? amount / 60.0f
            : amount < 80.98926f                 ? (amount - 60.0f) / 20.989258f + 1.0f
                                                 : (amount - 80.98926f) / 40.0f + 2.0f;

        if (Unknown050[i].Unknown50) {
            if (Unknown050[i].Unknown54 >= 1.0f) {
                Unknown050[i].Unknown54 = 0.0f;
                Unknown050[i].Unknown50 = 0;
            }
            Unknown050[i].Unknown54 += 0.016386366f;
            if (Unknown050[i].Unknown54 > 1.0f) {
                Unknown050[i].Unknown54 = 1.0f;
            }
        } else if (Unknown050[i].Unknown5C) {
            if (Unknown050[i].Unknown60 >= 1.0f) {
                Unknown050[i].Unknown60 = 0.0f;
                Unknown050[i].Unknown5C = 0;
            }
            Unknown050[i].Unknown60 += 0.016652344f;
            if (Unknown050[i].Unknown60 > 1.0f) {
                Unknown050[i].Unknown60 = 1.0f;
            }
        }

        if (Unknown050[i].Unknown64) {
            Unknown050[i].Unknown68 += 0.066181876f;
            if (Unknown050[i].Unknown68 >= 1.0f) {
                Unknown050[i].Unknown64 = 0;
                Unknown050[i].Unknown68 = 1.0f - (Unknown050[i].Unknown68 - 1.0f);
            }
        } else {
            Unknown050[i].Unknown68 -= 0.066181876f;
            if (Unknown050[i].Unknown68 <= 0.0f) {
                Unknown050[i].Unknown64 = 1;
                Unknown050[i].Unknown68 = -Unknown050[i].Unknown68;
            }
        }

        Unknown050[i].Unknown6C = false;
        if (boarder->Unknown118 && boarder->Unknown120 == players[i]) {
            int attack = boarder->Unknown124;
            Unknown050[i].Unknown6C = true;
            Unknown050[i].Unknown70 = attack;
            if (attack != Unknown050[i].Unknown4C) {
                Unknown050[i].Unknown4C = attack;
                Unknown050[i].Unknown50 = 1;
                Unknown050[i].Unknown54 = 0.0f;
                if (Unknown050[i].Unknown5C) {
                    Unknown050[i].Unknown5C = 0;
                    Unknown050[i].Unknown60 = 0.0f;
                }
            }
        }
        if (!Unknown050[i].Unknown50 && Unknown050[i].Unknown58 < boarder->Slots[players[i]].Unknown13) {
            Unknown050[i].Unknown60 = 0.0f;
            Unknown050[i].Unknown5C = 1;
        }
        Unknown050[i].Unknown58 = boarder->Slots[players[i]].Unknown13;
        t4Matrix* bones = boarder->Unknown79C.Unknown3CF8[0] ? boarder->Unknown79C.Unknown3CF8[0]->Unknown04 : 0;
        Unknown050[i].Position = bones[4].getOffset() + getZAxis(boarder->Unknown4AA0) * 95.90865f;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", render__13cAIUnknown3E8);
#ifdef SKIP_ASM
// Draws the display above the rider for the player whose view this is.
void cAIUnknown3E8::render()
{
    tGameView* gameView = &cAppMan::TheAppMan->Unknown730->Views[cAppMan::TheAppMan->Unknown730->CurrentView];
    cBoarder* viewer = gameView->Unknown10->getRider();
    int i = 1;
    if (viewer->Unknown460 == D_0032B390.findEntry(0)) {
        i = 0;
    }
    if (!Unknown050[i].IsShown || (!Unknown050[i].Unknown6C && !Unknown050[i].Unknown5C)) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    t4Matrix view = graphics->GetView();
    t4Vector position = view * Unknown050[i].Position;
    if (position.Vector.Z <= 0.0f || position.Vector.Z >= 3700.0784f) {
        return;
    }

    t2Vector scale(1.0f, 1.0f);
    t4Vector colour(1.0f, 1.0f, 1.0f, 1.0f);
    if (Unknown050[i].Unknown5C) {
        float amount = Unknown050[i].Unknown60;
        float fade = amount < 0.1f ? amount / 0.1f : 1.0f - (amount - 0.1f) / 0.9f;
        if (!Unknown050[i].Unknown6C) {
            float level = Unknown050[i].Unknown00;
            if (level < 1.0f) {
                colour = Unknown000 + level * (Unknown010 - Unknown000);
            } else if (level < 2.0f) {
                colour = Unknown010 + (level - 1.0f) * (Unknown020 - Unknown010);
            } else {
                colour = Unknown020 + (level - 2.0f) * (Unknown030 - Unknown020);
            }
            colour.Vector.X = fade * 0.77786f;
        } else {
            t4Vector from;
            getAttackColour(Unknown050[i].Unknown70, from);
            t4Vector to;
            float level = Unknown050[i].Unknown00;
            if (level < 1.0f) {
                to = Unknown000 + level * (Unknown010 - Unknown000);
            } else if (level < 2.0f) {
                to = Unknown010 + (level - 1.0f) * (Unknown020 - Unknown010);
            } else {
                to = Unknown020 + (level - 2.0f) * (Unknown030 - Unknown020);
            }
            colour = blend(from, to, fade);
            scale.Vector.Y = scale.Vector.X = fade * (1.3f - 1.0f) + 1.0f;
            colour.Vector.X += fade * (0.77786f - colour.Vector.X);
        }
    } else if (Unknown050[i].Unknown50) {
        getAttackColour(Unknown050[i].Unknown70, colour);
        float part;
        float time = Unknown050[i].Unknown54;
        if (time < 1.0f / 3.0f) {
            part = time * 3.0f;
            scale.Vector.X = part * (0.2f - 0.2f) + 0.2f;
            scale.Vector.Y = part * (1.401849f - 0.3f) + 0.3f;
        } else if (time < 2.0f / 3.0f) {
            part = (time - 1.0f / 3.0f) * 3.0f;
            scale.Vector.X = part * (1.5982834f - 0.2f) + 0.2f;
            scale.Vector.Y = part * (0.4342727f - 1.401849f) + 1.401849f;
        } else {
            part = (time - 2.0f / 3.0f) * 3.0f;
            scale.Vector.X = part * (1.0f - 1.5982834f) + 1.5982834f;
            scale.Vector.Y = part * (1.0f - 0.4342727f) + 0.4342727f;
        }
        Unknown050[i].Unknown68 = 0.0f;
    } else {
        getAttackColour(Unknown050[i].Unknown70, colour);
        scale.Vector.Y = scale.Vector.X = Unknown050[i].Unknown68 * (1.3408505f - 1.0f) + 1.0f;
        colour.Vector.X += Unknown050[i].Unknown68 * (0.77786f - colour.Vector.X);
    }
    Unknown050[i].Colour.A = colour.Vector.X;
    Unknown050[i].Colour.R = colour.Vector.Y;
    Unknown050[i].Colour.G = colour.Vector.Z;
    Unknown050[i].Colour.B = colour.Vector.W;

    graphics->PushDrawState();
    graphics->SetPixelTest(0, 2, 0.01f);
    graphics->SetAlphaSort(2, 0);
    graphics->SetTexture(cAppMan::TheAppMan->Unknown30->Textures[37], 0);
    if (position.Vector.Z <= 500.0f) {
        Unknown050[i].Size.Vector.Y = Unknown050[i].Size.Vector.X = position.Vector.Z / 500.0f * 33.20431f;
    } else if (position.Vector.Z >= 3000.0f) {
        Unknown050[i].Size.Vector.Y = Unknown050[i].Size.Vector.X = position.Vector.Z / 3000.0f * 33.20431f;
    } else {
        Unknown050[i].Size.Vector.Y = Unknown050[i].Size.Vector.X = 33.20431f;
    }
    Unknown050[i].Size[0] *= scale[0];
    Unknown050[i].Size[1] *= scale[1];
    if (position.Vector.Z > 2777.4009f) {
        Unknown050[i].Colour.A *= 1.0f - (position.Vector.Z - 2777.4009f) / (3700.0784f - 2777.4009f);
    }
    graphics->DrawSprite(Unknown050[i].Position, Unknown050[i].Size, Unknown050[i].Unknown28, Unknown050[i].Unknown30,
                         Unknown050[i].Colour);
    graphics->PopDrawState();
}
#endif

INCLUDE_ASM("ai/boarderrender", update__13cAIUnknown3E0P8cBoarder);
#ifdef SKIP_ASM
void cAIUnknown3E0::update(cBoarder* boarder)
{
    Unknown0000.update(boarder);
    Unknown1C20.update(boarder);
    Unknown4B60.update(boarder);
    Unknown99B0.update(boarder);
    UnknownB600.update(boarder);
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (game->Unknown298 < 2 || game->Unknown1C->Unknown88 < 3) {
        Unknown8020.update(boarder);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", render__13cAIUnknown3E0);
#ifdef SKIP_ASM
void cAIUnknown3E0::render()
{
    Unknown0000.render();
    Unknown1C20.render();
    Unknown4B60.render();
    Unknown99B0.render();
    UnknownB600.render();
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (game->Unknown298 < 2 || game->Unknown1C->Unknown88 < 3) {
        Unknown8020.render();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__13cAIUnknown3E0);
#ifdef SKIP_ASM
void cAIUnknown3E0::reset()
{
    Unknown0000.reset();
    Unknown1C20.reset();
    Unknown4B60.reset();
    Unknown8020.reset();
    Unknown99B0.reset();
    UnknownB600.reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", addTrail__13cAIUnknown3E0P8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
void cAIUnknown3E0::addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Unknown99B0.addTrail(boarder, position, a, b);
}
#endif

INCLUDE_ASM("ai/boarderrender", addLanding__13cAIUnknown3E0P8cBoarderf);
#ifdef SKIP_ASM
void cAIUnknown3E0::addLanding(cBoarder* boarder, float speed)
{
    Unknown99B0.addLanding(boarder, speed);
}
#endif

INCLUDE_ASM("ai/boarderrender", __14cBoarderRenderi);
#ifdef SKIP_ASM
cBoarderRender::cBoarderRender()
{
    Unknown200.Unknown1C8 = tBoarderRenderVector(0.0f, VisualAngerColour);
    Unknown3E0 = new ("BoardSpray", 0) cAIUnknown3E0;
    Unknown008 = new ("BoaderShadow", 0) cPlayerShadow;
    Unknown3E4 = new ("PlayerIndicator", 0) cAIUnknown3E4;
    Unknown3E8 = new ("VisualAnger", 0) cAIUnknown3E8;
    Unknown00C.clear();
    Unknown3EC = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", _$_14cBoarderRender);
#ifdef SKIP_ASM
cBoarderRender::~cBoarderRender()
{
    delete Unknown3E0;
    delete Unknown008;
    delete Unknown3E4;
    delete Unknown3E8;
    Unknown3EC = 0;
    Unknown3F0[0] = -1;
    Unknown3F0[1] = -1;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__14cBoarderRender);
#ifdef SKIP_ASM
t3Vector scaled(const t3Vector& v, float scale);

// `scale * vector` in line over `vector * scale` (0x00102F80), as math/vector.h has it for t4Vector.
static inline t3Vector operator*(float scale, const t3Vector& v) { return scaled(v, scale); }

// Descriptive name: the vector scaled to unit length, or itself when it has none.
static inline t3vect normalized(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// Updates the rider's lighting and effects, and runs the two particle systems at his feet.
void cBoarderRender::update()
{
    updateLights();
    t4Matrix* bones = Unknown79C.Unknown3CF8[0] ? Unknown79C.Unknown3CF8[0]->Unknown04 : 0;
    Unknown004 = 0;
    if (Unknown13C) {
        if (!Unknown3EC) {
            tParticleSettings settings;
            Unknown3EC = 1;
            settings.LastPosition = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
            settings.Velocity = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
            settings.Damp = 0.9903558f;
            settings.Count = 0.4455377f;
            settings.CountR = 0.0f;
            settings.CountRest = 0.0f;
            settings.StartColour = t4Vector(1.0f, 1.3134012f, 1.2891573f, 1.0417476f);
            settings.StartColourR = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            settings.EndColour = t4Vector(0.0f, 0.0f, 0.0f, 1.2399222f);
            settings.EndColourR = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            settings.Force = t4Vector(0.0f, 0.0f, -52.315754f, 60.0f) / 60.0f;
            settings.Life = 60;
            settings.LifeR = 0;
            settings.StartSize = 22.386444f;
            settings.StartSizeR = 0.0f;
            settings.EndSize = 2.5005205f;
            settings.EndSizeR = 0.0f;
            settings.TextureId = cAppMan::TheAppMan->Unknown30->Textures[20];

            t3Vector toe0;
            t3Vector foot0;
            t3Vector direction0;
            foot0 = asVector3(bones[12].getOffset());
            toe0 = asVector3(bones[11].getOffset());
            direction0 = normalized(foot0 - toe0);
            settings.Position = t4Vector(foot0 + 3.0679526f * direction0, 1.0f);
            Unknown3F0[0] = cAppMan::TheAppMan->Unknown730->ParticleMan->addSlot(&settings);

            t3Vector toe1;
            t3Vector foot1;
            t3Vector direction1;
            foot1 = asVector3(bones[8].getOffset());
            toe1 = asVector3(bones[7].getOffset());
            direction1 = normalized(foot1 - toe1);
            settings.Position = t4Vector(foot1 + 3.0679526f * direction1, 1.0f);
            Unknown3F0[1] = cAppMan::TheAppMan->Unknown730->ParticleMan->addSlot(&settings);
        }
    } else if (Unknown3EC) {
        Unknown3EC = 0;
        debug_printf("deleting 0 = %d\n", Unknown3F0[0]);
        cAppMan::TheAppMan->Unknown730->ParticleMan->removeSlot(Unknown3F0[0]);
        Unknown3F0[0] = -1;
        debug_printf("deleting 1 = %d\n", Unknown3F0[1]);
        cAppMan::TheAppMan->Unknown730->ParticleMan->removeSlot(Unknown3F0[1]);
        Unknown3F0[1] = -1;
    }
    if (!cAppMan::TheAppMan->Unknown730->isPaused()) {
        Unknown3E0->update(this);
        updateStreamers();
        if (Unknown3EC) {
            for (int i = 0; i < 2; i++) {
                cAppMan::TheAppMan->Unknown730->ParticleMan->getSettings(Unknown3F0[i])->Brightness = Unknown00C.X;
            }
            t4Vector back0;
            t4Vector front0;
            t4Vector heading0;
            front0 = bones[12].getOffset();
            back0 = bones[11].getOffset();
            heading0 = !(front0 - back0);
            cAppMan::TheAppMan->Unknown730->ParticleMan->updateSlot(
                Unknown3F0[0], front0 + 3.0679526f * heading0, Velocity * (1.0f / 60.0f));

            t4Vector back1;
            t4Vector front1;
            t4Vector heading1;
            front1 = bones[8].getOffset();
            back1 = bones[7].getOffset();
            heading1 = !(front1 - back1);
            cAppMan::TheAppMan->Unknown730->ParticleMan->updateSlot(
                Unknown3F0[1], front1 + 3.0679526f * heading1, Velocity * (1.0f / 60.0f));
        }
    }
    if (getUnknown41C(this) == 1) {
        Unknown3E4->update(this);
    }
    if (getUnknown41C(this) != 1) {
        Unknown3E8->update(this);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", updateLights__14cBoarderRender);
#ifdef SKIP_ASM
void func_0025A160(cObjUnknown346488* table, const t4vect* line, tBoarderRenderVector* ambient,
    tBoarderRenderVector* colours, tBoarderRenderVector* directions);

// Takes the light at the rider from the world: an ambient colour, three lights, and their sum in Unknown470.
void cBoarderRender::updateLights()
{
    {
        t4vect line[2];
        line[0] = line[1] = Unknown4AA0.Rows[3];
        func_0025A160(&gCourseData, line, &Unknown400, Unknown410, Unknown440);
    }
    cAIUnknown2C* world = cAppMan::TheAppMan->Unknown730->Unknown2C;
    t3Vector colour(Unknown400.Values[1], Unknown400.Values[2], Unknown400.Values[3]);
    t3Vector target(world->Unknown84.R, world->Unknown84.G, world->Unknown84.B);
    float amount = world->Unknown80;
    t3Vector mixed = colour + scaled(target - colour, amount);
    float brightness = world->Unknown90;
    mixed.Vector.X *= brightness;
    mixed.Vector.Y *= brightness;
    mixed.Vector.Z *= brightness;
    Unknown400.Values[1] = mixed.Vector.X;
    Unknown400.Values[2] = mixed.Vector.Y;
    Unknown400.Values[3] = mixed.Vector.Z;
    for (int i = 0; i < 3; i++) {
        Unknown410[i].Values[1] *= brightness;
        Unknown410[i].Values[2] *= brightness;
        Unknown410[i].Values[3] *= brightness;
    }
    Unknown400 += Unknown3E0->Unknown4B60.Unknown0024;
    Unknown470 = Unknown400;
    tBoarderRenderVector lights = Unknown410[0];
    lights += Unknown410[1];
    lights += Unknown410[2];
    Unknown470 += lights;
}
#endif

INCLUDE_ASM("ai/boarderrender", updateStreamers__14cBoarderRender);
#ifdef SKIP_ASM
void cBoarderRender::updateStreamers()
{
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Tick % 3 == 0) {
        if (Unknown130 > 0.0f || SpeedBoostSec > 0.0f) {
            if (SpeedBoostSec > 0.0f) {
                Unknown020.Unknown1C8 = tBoarderRenderVector(0.0f, OverlayRed);
            } else if (Unknown130 > 0.66599226f) {
                Unknown020.Unknown1C8 = tBoarderRenderVector(0.0f, OverlayRed);
            } else if (Unknown130 > 0.333629936f) {
                Unknown020.Unknown1C8 = tBoarderRenderVector(0.0f, OverlayOrange);
            } else {
                Unknown020.Unknown1C8 = tBoarderRenderVector(0.0f, OverlayYellow);
            }
            getHandPoints(Unknown020.next());
            Unknown020.add();
        } else {
            Unknown020.remove();
        }
    }
    if (Unknown428 == CS_Spin) {
        getBoardPoints(Unknown200.next());
        Unknown200.add();
    } else {
        Unknown200.remove();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", updateLOD__14cBoarderRender);
#ifdef SKIP_ASM
void fSinCos(float angle, float* sine, float* cosine);

// Picks the rider's two levels of detail from how large he is on the screen.
void cBoarderRender::updateLOD()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    t4Vector position = graphics->GetView() * Position;
    float distance = position.Vector.Z;
    float sine;
    float cosine;
    fSinCos(graphics->GetViewportFOV(), &sine, &cosine);
    distance *= sine / cosine;
    distance *= 0.05f;
    if (distance < 26.020023f) {
        Unknown3F8 = 0;
        Unknown3FC = 0;
    } else if (distance < 45.182713f) {
        Unknown3F8 = 1;
        Unknown3FC = 1;
    } else {
        Unknown3F8 = 2;
        Unknown3FC = 1;
    }
    int last = Unknown79C.Unknown3F1C - 2;
    if (Unknown3F8 > last) {
        Unknown3F8 = last;
    }
    if (Unknown3FC > last) {
        Unknown3FC = last;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", renderEffects__15cBoarderHandler);
#ifdef SKIP_ASM
// Draws the rider and what goes with him: the trails, the displays above him and his shadow.
void cBoarderHandler::renderEffects()
{
    if (!Unknown79C.Unknown3F14 || cAppMan::TheAppMan->Unknown730->Unknown1C->CurrentAIState == 6 || Unknown448 == 0.0f) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    if (Unknown020.isDrawable()) {
        tBoarderRenderMatrix newest;
        getHandPoints(&newest);
        Unknown020.func_001F08D0(&newest);
    }
    if (Unknown200.isDrawable() && !Unknown464->Unknown78) {
        tBoarderRenderMatrix newest;
        getBoardPoints(&newest);
        Unknown200.func_001F08D0(&newest);
    }
    Unknown3E0->render();
    if (cAppMan::TheAppMan->Unknown730->Unknown298 >= 2 && cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown7C >= 2 && getUnknown41C(this) == 1) {
        tGameView* view = &cAppMan::TheAppMan->Unknown730->Views[cAppMan::TheAppMan->Unknown730->CurrentView];
        if (view->Unknown10->getRider() != static_cast<cBoarder*>(this)) {
            Unknown3E4->render();
        }
    }
    if (getUnknown41C(this) != 1) {
        Unknown3E8->render();
    }

    t4Vector position = Unknown4AA0.getOffset();
    float radius = 70.0f;
    if (Unknown418 >= 0) {
        radius = 100.0f;
    }
    t4Vector min;
    t4Vector max;
    min.x() = position.x() - radius;
    min.y() = position.y() - radius;
    min.z() = position.z() + -50.0f;
    min.w() = 1.0f;
    max.x() = position.x() + radius;
    max.y() = position.y() + radius;
    max.z() = position.z() + 150.0f;
    max.w() = 1.0f;
    if (graphics->ClipBoxToView(min, max) == 1) {
        return;
    }

    updateLOD();
    Unknown79C.copyBones();
    if (Unknown464->Unknown65 != -1) {
        cAppMan::TheAppMan->Unknown724->SetShinyBoarder(D_0032B390.func_00167038(Unknown464->Unknown65));
    } else {
        cAppMan::TheAppMan->Unknown724->SetShinyBoarder(false);
    }
    tLightMats lights;
    func_001CE140(&lights, reinterpret_cast<const t4Vector*>(&Unknown400), reinterpret_cast<const t4Vector*>(&Unknown440[0]), reinterpret_cast<const t4Vector*>(&Unknown410[0]), reinterpret_cast<const t4Vector*>(&Unknown440[1]), reinterpret_cast<const t4Vector*>(&Unknown410[1]), reinterpret_cast<const t4Vector*>(&Unknown440[2]), reinterpret_cast<const t4Vector*>(&Unknown410[2]));
    graphics->SetViewportZBias(-35.02286f, Position);
    if (Unknown448 < 0.95f) {
        graphics->SetLightMats(lights);
        graphics->SetBlendMode(1);
        graphics->SetAlphaSort(0, 0);
        Unknown79C.render(Unknown3F8);
        graphics->SetPixelTest(1, 0, 0.08f);
        graphics->SetBlendMode(3);
        graphics->SetAlphaSort(2, 0);
        Unknown79C.render(Unknown3F8);
        graphics->SetAlphaSort(0, 0);
        graphics->SetPixelTest(0, 2, 0.08f);
    } else {
        graphics->SetLightMats(lights);
        graphics->SetBlendMode(3);
        Unknown79C.render(Unknown3F8);
    }
    graphics->SetViewportZBias(0.0f, Position);

    if (cAppMan::TheAppMan->Unknown730) {
        if (!Unknown004) {
            Unknown004 = 1;
            t4Matrix* bones = Unknown79C.Unknown3CF8[0] ? Unknown79C.Unknown3CF8[0]->Unknown04 : 0;
            t3Vector middle;
            t3Vector light;
            {
                const t4Vector& centre = (bones[15].getOffset() + bones[18].getOffset()) * 0.5f;
                middle.Vector.X = centre.Vector.X;
                middle.Vector.Y = centre.Vector.Y;
                middle.Vector.Z = centre.Vector.Z;
            }
            light.Vector.X = 0.0f;
            light.Vector.Y = 0.0f;
            light.Vector.Z = -1.0f;
            Unknown008->CalculateShadowProjection(middle, reinterpret_cast<const t3Vector&>(Unknown1A0), light,
                                                  Unknown4AE0, Unknown5760.Rows);
            int previous = graphics->GetDrawLayer();
            graphics->SetDrawLayer(1);
            graphics->SetPixelTest(2, 0, 0.08f);
            graphics->SetDepthMask(1);
            graphics->SetBlendMode(0);
            graphics->LockFrameToTexture(Unknown008->GetShadowLockTID());
            graphics->ShadowClearLockTexture(Unknown008->GetShadowLockTID(), tARGB(0.0f, 0.0f, 0.0f, 0.0f));
            float height = 0.0f;
            if (Unknown424 == 2) {
                height = SnowOffset >= 0.0f ? 0.0f : SnowOffset < -5.0f ? -5.0f : SnowOffset;
            }
            float shade = 0.3f - height / -5.0f * 0.3f;
            tARGB colour(1.0f, shade, shade, shade);
            tARGB colour2(1.0f, 0.3f, 0.3f, 0.3f);
            Unknown79C.renderShadow(Unknown008, colour, colour2);
            graphics->RestoreFrameLock();
            graphics->SetPixelTest(0, 2, 0.08f);
            graphics->SetDepthMask(0);
            graphics->SetDrawLayer(previous);
        }
        Unknown008->AddShadow();
    }
    graphics->SetBlendMode(3);
}
#endif

INCLUDE_ASM("ai/boarderrender", getHandPoints__14cBoarderRenderP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
// Two points 15 units past bones 8 and 12, on the line from the bone before, and bones 6 and 10.
void cBoarderRender::getHandPoints(tBoarderRenderMatrix* out)
{
    t4Matrix* bones = Unknown79C.Unknown3CF8[0] ? Unknown79C.Unknown3CF8[0]->Unknown04 : 0;
    {
        t4Vector end = bones[8].getOffset();
        t4Vector start = bones[7].getOffset();
        t4Vector direction = !(end - start);
        out->Row0 = t4Vector(asVector3(end + 15.000990f * direction), 1.0f);
        out->Row1 = bones[6].getOffset();
    }
    {
        t4Vector end = bones[12].getOffset();
        t4Vector start = bones[11].getOffset();
        t4Vector direction = !(end - start);
        out->Row2 = t4Vector(asVector3(end + 15.000990f * direction), 1.0f);
        out->Row3 = bones[10].getOffset();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", getBoardPoints__14cBoarderRenderP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
void cBoarderRender::getBoardPoints(tBoarderRenderMatrix* out)
{
    out->Row0.t4vect::operator=(Unknown5760.Rows[0]);
    out->Row1.t4vect::operator=(Unknown5760.Rows[1]);
    out->Row2.t4vect::operator=(Unknown5760.Rows[2]);
    out->Row3.t4vect::operator=(Unknown5760.Rows[3]);
}
#endif

INCLUDE_ASM("ai/boarderrender", addTrail__15cBoarderHandlerRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cBoarderHandler::addTrail(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Unknown3E0->addTrail(this, position, a, b);
}
#endif

INCLUDE_ASM("ai/boarderrender", addLanding__15cBoarderHandlerf);
#ifdef SKIP_ASM
void cBoarderHandler::addLanding(float speed)
{
    Unknown3E0->addLanding(this, speed);
}
#endif

INCLUDE_ASM("ai/boarderrender", resetHandlerEffects__FP15cBoarderHandler);
#ifdef SKIP_ASM
void resetHandlerEffects(cBoarderHandler* object)
{
    object->Unknown3E0->reset();
    object->Unknown020.clear();
    object->Unknown200.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", _GLOBAL_$I$update__21cAIUnknown3E0Part8020P8cBoarder);

INCLUDE_ASM("ai/boarderrender", _$_13cAIUnknown3E0);

INCLUDE_ASM("ai/boarderrender", getLightDirection__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getLightDirection(int index)
{
    return &Unknown440[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", getLightColour__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getLightColour(int index)
{
    return &Unknown410[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", getAmbient__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getAmbient()
{
    return &Unknown400;
}
#endif

INCLUDE_ASM("ai/boarderrender", getTotalLight__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getTotalLight()
{
    return &Unknown470;
}
#endif

INCLUDE_ASM("ai/boarderrender", clearStreamers__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::clearStreamers()
{
    Unknown020.clear();
    Unknown200.clear();
}
#endif

INCLUDE_RODATA("ai/boarderrender", _vt$14cBoarderRender$8cBoarder);

INCLUDE_RODATA("ai/boarderrender", D_00369C68);

INCLUDE_ASM("ai/boarderrender", __tf14cBoarderRender);

INCLUDE_ASM("ai/boarderrender", func_00137098__Fv);
#ifdef SKIP_ASM
int func_00137098()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001370A0__Fv);
#ifdef SKIP_ASM
int func_001370A0()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001370A8__Fv);
#ifdef SKIP_ASM
void func_001370A8()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001370B0__Fv);
#ifdef SKIP_ASM
void func_001370B0()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001370B8__Fv);
#ifdef SKIP_ASM
void func_001370B8()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001370C0__Fv);
#ifdef SKIP_ASM
void func_001370C0()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001370C8);

INCLUDE_ASM("ai/boarderrender", func_001370D8);

INCLUDE_ASM("ai/boarderrender", __dv__C6t3vectf);

INCLUDE_ASM("ai/boarderrender", __ml__C6t3vectRC6t3vect);

INCLUDE_ASM("ai/boarderrender", func_00137170);

INCLUDE_ASM("ai/boarderrender", func_001371A0);
