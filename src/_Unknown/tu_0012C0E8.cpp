#include "common.h"
#ifdef SKIP_ASM
#include "ai/boardspray.h"
#include "bx/bxutil.h"
#include "math/matrix.h"
#include "math/eamath.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "main/game.h"
#include "render/ps2graphicsman.h"

// Descriptive name: the larger of the two.
static inline float maxFloat(float a, float b) { return a < b ? b : a; }
// Descriptive name: the smaller of the two.
static inline float minFloat(float a, float b) { return b < a ? b : a; }

// Descriptive name: the age a strip goes at.
static const float kStripLife = 0.9949894f;
// Descriptive name: the speed the strips stop growing at.
static const float kStripMaxSpeed = 608.3426f;

// Descriptive name: the velocity of thrown snow, from the rider's along the snow and the snow's normal.
static inline t4Vector throwVelocity(const t4Vector& flat, const t4Vector& normal)
{
    static const float kMaxSpeed = 833.33333f;
    float speed = ~flat * 0.7f;
    if (speed > kMaxSpeed) {
        return (kMaxSpeed / speed) * flat + (kMaxSpeed * 0.07f) * normal;
    }
    return flat + (speed * 0.07f) * normal;
}

// Descriptive name: moves the colour part of the way to the grey of the same brightness.
static inline void greyOut(tBoarderRenderVector& colour, float amount)
{
    float average = (colour.Values[1] + colour.Values[2] + colour.Values[3]) * (1.0f / 3.0f);
    colour.Values[1] += amount * (average - colour.Values[1]);
    colour.Values[2] += amount * (average - colour.Values[2]);
    colour.Values[3] += amount * (average - colour.Values[3]);
}

// Descriptive name: keeps every channel of the colour inside the range.
static inline void clampColour(tBoarderRenderVector& colour, float lo, float hi)
{
    colour.Values[1] = bracket(lo, colour.Values[1], hi);
    colour.Values[2] = bracket(lo, colour.Values[2], hi);
    colour.Values[3] = bracket(lo, colour.Values[3], hi);
    colour.Values[0] = bracket(lo, colour.Values[0], hi);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", __21cAIUnknown3E0PartA320);
#ifdef SKIP_ASM
cAIUnknown3E0PartA320::cAIUnknown3E0PartA320()
{
    func_0012C178();
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012C178__21cAIUnknown3E0PartA320);
#ifdef SKIP_ASM
void cAIUnknown3E0PartA320::func_0012C178()
{
    Unknown0018 = 0;
    Unknown001C = 0;
    Unknown0010 = 0;
    Unknown0014 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012C190__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3fff);
#ifdef SKIP_ASM
// Shapes a strip as an arch of a jittered radius, leaning along the velocity.
void cAIUnknown3E0PartA320::func_0012C190(tBoardSprayStrip& strip, float size, const t4Vector& velocity, const t4Vector& side, const t4Vector& up, float jitter, float alpha, float along)
{
    float scale = 1.0f; // the random share of the radius
    for (int i = 0; i < strip.Unknown3B4 - 1; i++) {
        scale += frand(-0.3f, 0.3f);
        if (scale < 0.8f) {
            scale = 1.6f - scale;
        }
        if (scale > 1.2f) {
            scale = 2.4f - scale;
        }
        float angle = (i * 2) * EA::Math::kPi / (strip.Unknown3B4 - 1.0f);
        float wave = fabsf(minradian(angle) / EA::Math::kPi) * 2.0f - 1.0f;
        float sine, cosine;
        func_00250C10(angle, &sine, &cosine);
        t4Vector offset = cosine * side + sine * up;
        float radius = (1.0f - jitter * wave) * scale * size;
        strip.Unknown000[i] = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        strip.Unknown190[i] = radius * (offset + along * velocity);
        strip.Unknown340[i] = alpha * scale;
    }
    strip.Unknown000[strip.Unknown3B4 - 1] = strip.Unknown000[0];
    strip.Unknown190[strip.Unknown3B4 - 1] = strip.Unknown190[0];
    strip.Unknown340[strip.Unknown3B4 - 1] = strip.Unknown340[0];
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012C4D0__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3T3fff);
#ifdef SKIP_ASM
// Shapes a strip as a fan, tapering to its two ends.
// Partial, 97.9% (doc/problematic_functions.md).
void cAIUnknown3E0PartA320::func_0012C4D0(tBoardSprayStrip& strip, float size, const t4Vector& lean, const t4Vector& side,
                                          const t4Vector& up, const t4Vector& across, float width,
                                          float alpha, float along)
{
    float scale = 1.0f; // the random share of the radius
    float spread = frand(EA::Math::kPi / 6.0f, EA::Math::kPi * 55.0f / 180.0f); // half the fan's angle
    for (int i = 0; i < strip.Unknown3B4; i++) {
        scale += frand(-0.3f, 0.3f);
        if (scale < 0.8f) {
            scale = 1.6f - scale;
        }
        if (scale > 1.2f) {
            scale = 2.4f - scale;
        }
        float place = i / (strip.Unknown3B4 - 1.0f) * 2.0f - 1.0f; // from -1 to 1
        float square = place * place;
        float sine, cosine;
        func_00250C10(place * spread, &sine, &cosine);
        float taper = 1.0f - square * square;
        t4Vector offset = cosine * side + sine * up;
        float radius = scale * size * taper;
        strip.Unknown000[i] = across * width * place;
        strip.Unknown190[i] = radius * (offset + along * lean);
        strip.Unknown340[i] = alpha * scale * taper;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012C7E0__21cAIUnknown3E0PartA320P8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
// Lays a strip where the rider is, when he has moved far enough.
void cAIUnknown3E0PartA320::func_0012C7E0(cBoarder* boarder, const t4Vector& position, const t4Vector& a,
                                          const t4Vector& b)
{
    const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[boarder->Unknown290];
    if (boarder->Unknown2E0 == tUnknown2E0_2 || surface->Unknown58 < 0.02f || b.Vector.Z < 0.3f) {
        return;
    }
    float distance = ~(position - Unknown0000);
    if (Unknown0018 != 0 && (distance == 0.0f || Unknown0010 > 0.3f)) {
        return;
    }
    Unknown0000 = position;
    Unknown0010 += 100.0f / distance;
    if (Unknown0018 < 5) {
        Unknown0018++;
    }
    Unknown001C = (Unknown001C + 4) % 5;
    tBoardSprayStrip& strip = Unknown0020[Unknown001C];
    t4Vector flat = a - b * (a * b);
    t4Vector side = !(flat % b);
    t4Vector up = b % side;
    strip.Unknown3BC = kStripLife;
    strip.Unknown3B4 = 25;
    strip.Unknown3B8 = 0.0f;
    strip.Unknown3A4 = boarder->Unknown5AE0->Unknown470;
    strip.Unknown320 = position + 5.0f * b;
    strip.Unknown330 = throwVelocity(boarder->Unknown150 - b * (boarder->Unknown150 * b), b);
    float size = frand(250.0f, 400.0f);
    func_0012C190(strip, size, b, up, side, frand(0.0f, 0.3f), surface->Unknown58 * 0.8f, 0.4f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012CCC8__21cAIUnknown3E0PartA320P8cBoarderf);
#ifdef SKIP_ASM
// Throws up a strip from a landing.
void cAIUnknown3E0PartA320::func_0012CCC8(cBoarder* boarder, float amount)
{
    const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[boarder->Unknown290];
    if (boarder->Unknown2E0 == tUnknown2E0_2 || surface->Unknown58 < 0.02f) {
        return;
    }
    float speed = amount * -0.28114587f;
    if (speed <= 154.46002f) {
        return;
    }
    if (speed > 490.53189f) {
        speed = 490.53189f;
    }
    if (Unknown0018 < 5) {
        Unknown0018++;
    }
    Unknown001C = (Unknown001C + 4) % 5;
    tBoardSprayStrip& strip = Unknown0020[Unknown001C];
    t4Vector flat = boarder->Unknown150 - boarder->Unknown2A0 * (boarder->Unknown150 * boarder->Unknown2A0);
    t4Vector side = !(flat % boarder->Unknown2A0);
    t4Vector up = boarder->Unknown2A0 % side;
    strip.Unknown3BC = (speed * (0.8f / 490.53189f) + 0.2f) * kStripLife;
    strip.Unknown3B4 = 25;
    strip.Unknown3B8 = 0.0f;
    strip.Unknown3A4 = boarder->Unknown5AE0->Unknown470;
    strip.Unknown320 = boarder->Unknown2D0 + 3.0f * boarder->Unknown2A0;
    strip.Unknown330 = throwVelocity(flat, boarder->Unknown2A0);
    func_0012C190(strip, speed, boarder->Unknown2A0, up, side, bracket(0.2f, ~flat / ~boarder->Unknown150, 0.8f), surface->Unknown58 * 0.8f, 0.4f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012D108__21cAIUnknown3E0PartA320P8cBoarder);
#ifdef SKIP_ASM
// Throws up a new strip when the rider digs an edge in, and moves the old ones.
void cAIUnknown3E0PartA320::func_0012D108(cBoarder* boarder)
{
    Unknown0010 *= 0.6666666f;
    float lean = EA::Math::fAbs(boarder->Unknown1FC.X); // named: the match needs it
    if (boarder->Unknown2E0 != tUnknown2E0_2 && lean > 0.7f && boarder->Unknown424 == MS_Ground) {
        const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[boarder->Unknown290];
        if (Unknown0014 <= 0.0f || surface->Unknown58 < 0.02f) {
            float speed = ~boarder->Unknown150 * 0.5396713f;
            if (speed > 71.93751f) {
                if (speed > kStripMaxSpeed) {
                    speed = kStripMaxSpeed;
                }
                if (Unknown0018 < 5) {
                    Unknown0018++;
                }
                Unknown001C = (Unknown001C + 4) % 5;
                tBoardSprayStrip& strip = Unknown0020[Unknown001C];
                const t4Vector& normal = boarder->Unknown2A0;
                t4Vector flat = boarder->Unknown150 - normal * (boarder->Unknown150 * normal);
                t4Vector across = getRow(boarder->Unknown4A60, 0);
                across = !(across - (across * normal) * normal);
                t4Vector forward = !flat;
                t4Vector side = forward % normal;
                if (across * side < 0.0f) {
                    side = -1.0f * side;
                }
                strip.Unknown3B8 = 0.0f;
                strip.Unknown3B4 = 12;
                strip.Unknown3BC = (speed * (0.8f / kStripMaxSpeed) + 0.2f) * kStripLife;
                strip.Unknown3A4 = boarder->Unknown5AE0->Unknown470;
                strip.Unknown320 = boarder->Unknown2D0;
                strip.Unknown330 = flat;
                func_0012C4D0(strip, speed, normal, forward, side, across, 80.0f, surface->Unknown58 * 0.4f, 0.4f);
                Unknown0014 += (1.0f - speed * (0.6f / kStripMaxSpeed)) * 0.25f + frand(0.0f, 0.08f);
            }
        } else {
            Unknown0014 -= 1.0f / 60.0f;
        }
    } else {
        Unknown0014 = 0.0f;
    }
    for (int i = 0; i < Unknown0018; i++) {
        tBoardSprayStrip& strip = Unknown0020[(Unknown001C + i) % 5];
        strip.Unknown3B8 += 1.0f / 60.0f;
        if (strip.Unknown3B8 > kStripLife) {
            Unknown0018 = i;
            break;
        }
        strip.Unknown330 *= 0.98197895f;
        strip.Unknown320 += (1.0f / 60.0f) * strip.Unknown330;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012D6C0__21cAIUnknown3E0PartA320PC16tBoardSprayStripif);
#ifdef SKIP_ASM
// Descriptive name: e to the power of -x, as the reciprocal of the fourth power of a polynomial for e to the x/4.
static inline float expNeg(float x)
{
    float quarter =
        x * (x * (x * (x * (x * (x * 6.906e-07f + 5.4302e-06f) + 0.000171562f) + 0.0025913713f) + 0.031257585f) +
             0.24999869f) + 1.0f;
    quarter *= quarter;
    quarter *= quarter;
    return 1.0f / quarter;
}

t4Vector cAIUnknown3E0PartA320::func_0012D6C0(const tBoardSprayStrip* strip, int index, float time)
{
    float age = strip->Unknown3B8;
    t4Vector gravity(0.0f, 0.0f, -55.555553f, 0.0f);
    t4Vector drift = strip->Unknown190[index] * time;
    t4Vector fall = gravity * time * (time * 0.2f + 0.8f);
    return strip->Unknown320 + strip->Unknown000[index] + drift * (1.0f - expNeg(age * 1.25f)) + fall * age;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012D890__21cAIUnknown3E0PartA320);
#ifdef SKIP_ASM
// Descriptive name: a colour channel of a strip, brightened, as the GS takes it. Written in place three times, two of
// the draw function's stack slots swap (99.99%).
static inline int brightChannel(float value)
{
    return static_cast<int>(bracket(0.0f, value + 0.5286169f, 1.9941003f) * 128.0f);
}

// Draws every strip that is still alive and in view, as four bands reaching back along its flight.
void cAIUnknown3E0PartA320::func_0012D890()
{
    if (Unknown0018 != 0) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->func_001E94E8(1);
        graphics->func_001E9478(0, 0, 0.08f);
        graphics->func_001E9418(3);
        graphics->func_001E93E8(2, 0);
        graphics->SetTexture(D_00337C58->Unknown30->Textures[3], 0);
        graphics->func_001E9338(0, 0);
        for (int i = 0; i < Unknown0018; i++) {
            tBoardSprayStrip& strip = Unknown0020[(Unknown001C + i) % 5];
            if (strip.Unknown3B8 > strip.Unknown3BC) {
                continue;
            }
            t4Vector min = strip.Unknown320 - t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f);
            t4Vector max = strip.Unknown320 + t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f);
            if (graphics->func_001E1B10(min, max) == 1) {
                continue;
            }
            tBoarderRenderVector colour = strip.Unknown3A4;
            greyOut(colour, 0.75041556f);
            int red = brightChannel(colour.Values[1]);
            int green = brightChannel(colour.Values[2]);
            int blue = brightChannel(colour.Values[3]);
            float lastV = 0.0f; // the texture row of the band's near edge
            t4Vector previous[25]; // where each point of the far edge of the last band was
            for (int k = 0; k < strip.Unknown3B4; k++) {
                previous[k] = func_0012D6C0(&strip, k, 0.0f);
            }
            for (int band = 1; band < 5; band++) {
                float time = band * 0.25f; // how far back the band's far edge is
                float v = 1.0f - time;
                int count = 0;
                tBxVertex vertices[50];
                for (int k = 0; k < strip.Unknown3B4; k++) {
                    int alpha = static_cast<int>((strip.Unknown3BC - strip.Unknown3B8) *
                                                 (strip.Unknown340[k] * 128.0f / kStripLife));
                    float along = k * 0.25f; // the point's place across the texture
                    t4Vector point = func_0012D6C0(&strip, k, time);
                    vertices[count].U = along * 3.0f;
                    vertices[count].V = lastV;
                    vertices[count].Unknown08 = 1.0f;
                    vertices[count].R = red;
                    vertices[count].G = green;
                    vertices[count].B = blue;
                    vertices[count].A = band == 1 ? 0 : alpha;
                    vertices[count].Position = previous[k];
                    count++;
                    vertices[count].U = along * 3.0f;
                    vertices[count].V = v;
                    vertices[count].Unknown08 = 1.0f;
                    vertices[count].R = red;
                    vertices[count].G = green;
                    vertices[count].B = blue;
                    vertices[count].A = alpha;
                    vertices[count].Position = point;
                    count++;
                    previous[k] = point;
                }
                lastV = v;
                graphics->DrawMenuStrip(count, vertices, 0);
            }
        }
        graphics->func_001E94E8(0);
        graphics->func_001E9478(0, 2, 0.08f);
        graphics->func_001E93E8(0, 0);
        graphics->func_001E9418(3);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", __21cAIUnknown3E0Part99B0);
#ifdef SKIP_ASM
cAIUnknown3E0Part99B0::cAIUnknown3E0Part99B0()
{
    func_0012DFD0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012DFD0__21cAIUnknown3E0Part99B0);
#ifdef SKIP_ASM
void cAIUnknown3E0Part99B0::func_0012DFD0()
{
    Unknown0970.func_0012C178();
    Unknown0960 = 0;
    Unknown0964 = 0;
    Unknown096C = 0;
    Unknown0968 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012E008__21cAIUnknown3E0Part99B0P8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
void cAIUnknown3E0Part99B0::func_0012E008(cBoarder* boarder, const t4Vector& position, const t4Vector& a,
                                         const t4Vector& b)
{
    Unknown0970.func_0012C7E0(boarder, position, a, b);
    if (boarder->Unknown2E0 != tUnknown2E0_2) {
        if (Unknown0968 < 0.7f) {
            func_0012E330(boarder->Unknown5AE0->Unknown470, position, b, a, 0.1f);
        }
        Unknown096C = minFloat(Unknown096C + 0.5f, 2.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012E0E8__21cAIUnknown3E0Part99B0P8cBoarderf);
#ifdef SKIP_ASM
// Descriptive name: the value kept inside the range.
static inline int clampInt(int x, int lo, int hi)
{
    return x < lo ? lo : (x > hi ? hi : x);
}

// Throws up spray around the board, more of it the faster the rider goes.
void cAIUnknown3E0Part99B0::func_0012E0E8(cBoarder* boarder, float speed)
{
    Unknown0970.func_0012CCC8(boarder, speed);
    if (boarder->Unknown2E0 == tUnknown2E0_2) {
        return;
    }
    const tBoarderRenderVector& light = boarder->Unknown5AE0->Unknown470;
    int count = static_cast<int>(speed * -0.00090000004f);
    count = clampInt(count, 2, 8);
    float spread = (0.2f - speed * 0.00051428576f) * 1.5f;
    for (int i = 0; i < count; i++) {
        t4Vector position = boarder->Unknown140;
        position += frand(-40.0f, 40.0f) * boarder->Unknown320;
        position += frand(-40.0f, 40.0f) * boarder->Unknown330;
        func_0012E330(light, position, boarder->Unknown2A0, boarder->Unknown150, 0.1f);
    }
    Unknown096C = minFloat(Unknown096C + spread, 1.5f);
    Unknown0968 = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012E330__21cAIUnknown3E0Part99B0RC20tBoarderRenderVectorRC8t4VectorT2T2f);
#ifdef SKIP_ASM
// Adds one particle of the light's colour, half greyed, moving along b over the surface with the normal a.
// Partial, 97.7% (doc/problematic_functions.md).
void cAIUnknown3E0Part99B0::func_0012E330(const tBoarderRenderVector& colour, const t4Vector& position,
                                         const t4Vector& a, const t4Vector& b, float amount)
{
    if (Unknown0960 == 30) {
        Unknown0964 = (Unknown0964 + 1) % 30;
        Unknown0960 = 29;
    }
    tBoardSprayParticle99B0& particle = Unknown0000[(Unknown0964 + Unknown0960) % 30];
    Unknown0960++;
    int flipX = BXrand() & 1;
    int flipY = BXrand() & 1;
    particle.Unknown40 = 0.0f;
    particle.Unknown00 = position + (b - (b * a) * a) * frand(0.1f, 0.2f);
    particle.Unknown10 = a;
    particle.Unknown30[0] = t2Vector(flipX, flipY);
    particle.Unknown30[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
    particle.Unknown44 = BXrand() & 3;
    particle.Unknown48 = amount;
    particle.Unknown20 = colour;
    greyOut(particle.Unknown20, 0.5f);
    particle.Unknown20.Values[0] = 0.0f;
    clampColour(particle.Unknown20, 0.0f, 1.0f);
    Unknown0968 += 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012E6E8__21cAIUnknown3E0Part99B0P8cBoarder);
#ifdef SKIP_ASM
void cAIUnknown3E0Part99B0::func_0012E6E8(cBoarder* boarder)
{
    Unknown0970.func_0012D108(boarder);
    float speed = ~boarder->Unknown150; // the rider's speed; named: the match needs it
    if (boarder->Unknown2E0 != tUnknown2E0_2 && fabsf(boarder->Unknown1FC.X) > 0.7f &&
        boarder->Unknown424 == MS_Ground && speed > 277.77777f) {
        Unknown096C = minFloat(Unknown096C + 0.05f, 1.0f);
    }
    if (Unknown096C > 0.0f) {
        float amount = Unknown096C * 0.1f; // how much is thrown up
        if (Unknown0968 < amount + 0.5f) {
            func_0012E330(boarder->Unknown5AE0->Unknown470, boarder->Unknown2D0, boarder->Unknown2A0,
                          boarder->Unknown150, amount * 0.5f);
        }
        Unknown096C -= 1.0f / 60.0f;
    }
    Unknown0968 *= 0.6666666f;
    for (int i = Unknown0960 - 1; i >= 0; i--) {
        int index = Unknown0964 + i;
        tBoardSprayParticle99B0& particle = Unknown0000[index % 30];
        particle.Unknown40 += 1.0f / 60.0f;
        if (particle.Unknown40 > 2.0f) {
            Unknown0960 -= i + 1;
            Unknown0964 = (index + 1) % 30;
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012E918__21cAIUnknown3E0Part99B0);
#ifdef SKIP_ASM
void cAIUnknown3E0Part99B0::func_0012E918()
{
    Unknown0970.func_0012D890();
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E94E8(1);
    graphics->func_001E9418(5);
    graphics->func_001E93E8(2, 0);
    for (int i = 0; i < Unknown0960; i++) {
        tBoardSprayParticle99B0& particle = Unknown0000[(Unknown0964 + i) % 30];
        graphics->SetTexture(D_00337C58->Unknown30->Textures[particle.Unknown44 + 24], 0);
        float size;
        if (particle.Unknown40 < 0.2f) {
            particle.Unknown20.Values[0] = particle.Unknown40 * particle.Unknown48 / 0.2f;
            size = particle.Unknown40 * 120.0f / 0.2f;
        } else {
            float left = (2.0f - particle.Unknown40) * (1.0f / 1.8f); // the share of its life left after fading in
            size = (particle.Unknown40 - 0.2f) * 130.0f / 1.8f + 120.0f;
            particle.Unknown20.Values[0] = left * (left * 0.4f + 0.6f) * particle.Unknown48;
        }
        // where the particle is drawn; named: the match needs it
        t4Vector position = particle.Unknown00 + (size * 0.9f) * particle.Unknown10;
        graphics->DrawSprite(position, t2Vector(size, size), particle.Unknown30[0], particle.Unknown30[1],
                             reinterpret_cast<const tARGB&>(particle.Unknown20));
    }
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E93E8(0, 0);
    graphics->func_001E9418(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", __18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
cAIUnknown3E0Part0::cAIUnknown3E0Part0()
{
    func_0012EC98();
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", _$_18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
cAIUnknown3E0Part0::~cAIUnknown3E0Part0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012EC98__18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
void cAIUnknown3E0Part0::func_0012EC98()
{
    Unknown1C10 = 0;
    Unknown1C14 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012ECA8__18cAIUnknown3E0Part0P8cBoarder);
#ifdef SKIP_ASM
// Ages the particles and adds one where the board has moved far enough.
void cAIUnknown3E0Part0::func_0012ECA8(cBoarder* boarder)
{
    for (int i = Unknown1C10 - 1; i >= 0; i--) {
        int index = Unknown1C14 + i;
        tBoardSprayParticle0& particle = Unknown0010[index % 64];
        particle.Unknown00 += 1.0f / 60.0f;
        if (particle.Unknown00 > 2.0f) {
            Unknown1C10 -= i + 1;
            Unknown1C14 = (index + 1) % 64;
            break;
        }
    }
    if (boarder->Unknown2E0 == tUnknown2E0_2 || boarder->Unknown424 != MS_Ground) {
        return;
    }
    int surface = boarder->Unknown290;
    t4Vector position = getRow(boarder->Unknown4A60, 3);
    bool isPowder = surface == 3 || surface == 4;
    if (!isPowder && !(EA::Math::fAbs(boarder->Unknown214.X) > 0.2f)) {
        return;
    }
    if (~(position - Unknown0000) > 70.0f) {
        if (Unknown1C10 == 64) {
            Unknown1C14 = (Unknown1C14 + 1) % 64;
            Unknown1C10 = 63;
        }
        tBoardSprayParticle0& particle = Unknown0010[(Unknown1C14 + Unknown1C10) % 64];
        Unknown1C10++;
        float amount = EA::Math::fAbs(boarder->Unknown214.X);
        if (isPowder) {
            amount = 1.0f;
        }
        int flipX = BXrand() & 1;
        int flipY = BXrand() & 1;
        particle.Unknown00 = 0.0f;
        particle.Unknown20 = position;
        particle.Unknown30 = boarder->Unknown1A0;
        particle.Unknown04[0] = t2Vector(flipX, flipY);
        particle.Unknown04[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
        particle.Unknown40 = BXrand() & 3;
        particle.Unknown44 = amount * 0.2f;
        particle.Unknown48 = boarder->Unknown5AE0->Unknown470;
        greyOut(particle.Unknown48, 0.5f);
        particle.Unknown48.Values[0] = 0.0f;
        clampColour(particle.Unknown48, 0.0f, 1.0f);
        particle.Unknown58 = isPowder ? 0.0f : 0.2f;
        particle.Unknown5C = 2.0f;
        particle.Unknown60 = 80.0f;
        particle.Unknown64 = 400.0f;
        Unknown0000 = position;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012F178__18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
void cAIUnknown3E0Part0::func_0012F178()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E94E8(1);
    graphics->func_001E9418(5);
    graphics->func_001E93E8(2, 0);
    for (int i = 0; i < Unknown1C10; i++) {
        tBoardSprayParticle0& particle = Unknown0010[(Unknown1C14 + i) % 64];
        if (particle.Unknown00 > particle.Unknown5C) {
            continue;
        }
        graphics->SetTexture(D_00337C58->Unknown30->Textures[particle.Unknown40 + 24], 0);
        float size = maxFloat(particle.Unknown64 / particle.Unknown5C * particle.Unknown00, particle.Unknown60);
        if (particle.Unknown00 < particle.Unknown58) {
            particle.Unknown48.Values[0] = particle.Unknown44 * particle.Unknown00 / particle.Unknown58;
        } else {
            particle.Unknown48.Values[0] = (particle.Unknown5C - particle.Unknown00) * particle.Unknown44 /
                                   (particle.Unknown5C - particle.Unknown58);
        }
        // where the particle is drawn; named: the match needs it
        t4Vector position = particle.Unknown20 + (size * 0.5f) * particle.Unknown30;
        graphics->DrawSprite(position, t2Vector(size, size), particle.Unknown04[0], particle.Unknown04[1],
                             reinterpret_cast<const tARGB&>(particle.Unknown48));
    }
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E93E8(0, 0);
    graphics->func_001E9418(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", __21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
cAIUnknown3E0PartB600::cAIUnknown3E0PartB600()
{
    func_0012F4B0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", _$_21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
cAIUnknown3E0PartB600::~cAIUnknown3E0PartB600()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012F4B0__21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
void cAIUnknown3E0PartB600::func_0012F4B0()
{
    Unknown0D50 = 0;
    Unknown0D54 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012F4C0__21cAIUnknown3E0PartB600P8cBoarder);
#ifdef SKIP_ASM
// Ages the particles and, on powder, adds some along the board, more the faster the rider goes.
void cAIUnknown3E0PartB600::func_0012F4C0(cBoarder* boarder)
{
    for (int i = Unknown0D50 - 1; i >= 0; i--) {
        int index = Unknown0D54 + i;
        tBoardSprayParticleB600& particle = Unknown0050[index % 64];
        particle.Unknown00 += 1.0f / 60.0f;
        if (particle.Unknown00 > 1.0f) {
            Unknown0D50 -= i + 1;
            Unknown0D54 = (index + 1) % 64;
            break;
        }
    }
    Unknown0040 = boarder->Unknown5AE0->Unknown470;
    greyOut(Unknown0040, 0.5f);
    Unknown0040.Values[0] = 0.0f;
    clampColour(Unknown0040, 0.0f, 0.7f);
    if (boarder->Unknown424 == MS_Ground) {
        Unknown0000 = boarder->Unknown2D0;
    } else {
        Unknown0000 = boarder->Unknown140;
    }
    Unknown0010 = !(boarder->Unknown150 - (boarder->Unknown150 * boarder->Unknown2A0) * boarder->Unknown2A0);
    Unknown0020 = Unknown0010 % boarder->Unknown2A0;
    Unknown0030 = boarder->Unknown2A0;
    if (boarder->Unknown2E0 == tUnknown2E0_2 || boarder->Unknown424 != MS_Ground ||
        (boarder->Unknown290 != 3 && boarder->Unknown290 != 4)) {
        return;
    }
    float speed = ~boarder->Unknown150;
    int count = static_cast<int>(speed / 1270.69507f + 0.5f);
    if (count <= 0) {
        count = 1;
    }
    for (int i = 0; i < count; i++) {
        if (Unknown0D50 == 64) {
            Unknown0D54 = (Unknown0D54 + 1) % 64;
            Unknown0D50 = 63;
        }
        tBoardSprayParticleB600& particle = Unknown0050[(Unknown0D54 + Unknown0D50++) % 64];
        int flipX = BXrand() & 1;
        int flipY = BXrand() & 1;
        particle.Unknown00 = 0.0f;
        particle.Unknown14 = frand(-44.168846f, 44.168846f);
        particle.Unknown18 = frand(-44.168846f, 44.168846f);
        particle.Unknown04[0] = t2Vector(flipX, flipY);
        particle.Unknown04[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
        particle.Unknown1C = BXrand() & 3;
        particle.Unknown20 = 0.1699688f;
        particle.Unknown24 = 0.0f;
        particle.Unknown28 = frand(0.8f, 1.2f) * 0.44652596f * (speed / 972.222168f > 1.0f ? 1.0f : speed / 972.222168f);
        particle.Unknown2C = frand(0.8f, 1.2f) * 18.493296f;
        particle.Unknown30 = frand(0.8f, 1.2f) * 113.950874f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012FB40__21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
void cAIUnknown3E0PartB600::func_0012FB40()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E94E8(1);
    graphics->func_001E9418(5);
    graphics->func_001E93E8(2, 0);
    for (int i = 0; i < Unknown0D50; i++) {
        tBoardSprayParticleB600& particle = Unknown0050[(Unknown0D54 + i) % 64];
        if (particle.Unknown00 > particle.Unknown28) {
            continue;
        }
        graphics->SetTexture(D_00337C58->Unknown30->Textures[particle.Unknown1C + 24], 0);
        float size = maxFloat(particle.Unknown30 / particle.Unknown28 * particle.Unknown00, particle.Unknown2C);
        if (particle.Unknown00 < particle.Unknown24) {
            Unknown0040.Values[0] = particle.Unknown20 * particle.Unknown00 / particle.Unknown24;
        } else {
            Unknown0040.Values[0] = (particle.Unknown28 - particle.Unknown00) * particle.Unknown20 /
                            (particle.Unknown28 - particle.Unknown24);
        }
        // where the particle is drawn; named: the match needs it
        t4Vector position = Unknown0000 + (particle.Unknown14 - particle.Unknown00 * 200.0f) * Unknown0010 +
                            particle.Unknown18 * Unknown0020 + (size * 0.5f) * Unknown0030;
        graphics->DrawSprite(position, t2Vector(size, size), particle.Unknown04[0], particle.Unknown04[1],
                             reinterpret_cast<const tARGB&>(Unknown0040));
    }
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E93E8(0, 0);
    graphics->func_001E9418(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", __21cAIUnknown3E0Part1C20);
#ifdef SKIP_ASM
cAIUnknown3E0Part1C20::cAIUnknown3E0Part1C20()
{
    func_0012FED8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012FED8__21cAIUnknown3E0Part1C20);
#ifdef SKIP_ASM
void cAIUnknown3E0Part1C20::func_0012FED8()
{
    Unknown0030 = 0;
    Unknown0050 = 0;
    Unknown0054 = 0;
    Unknown0000 = false;
    Unknown0004 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_0012FEF0__21cAIUnknown3E0Part1C20P8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the vector, pointing the other way when flip is set.
static inline t4Vector flipped(const t4Vector& v, bool flip)
{
    if (flip) {
        return -1.0f * v;
    }
    return v;
}

// Moves the trail's particles and adds to it while the rider carves through the snow.
void cAIUnknown3E0Part1C20::func_0012FEF0(cBoarder* boarder)
{
    for (int i = 0; i < Unknown0050; i++) {
        tBoardSprayParticle1C20& particle = Unknown0060[(Unknown0054 + i) % 75];
        particle.Unknown94 += 1.0f / 60.0f;
        if (particle.Unknown94 > 0.9f) {
            Unknown0050 = i;
            break;
        }
        for (int j = 0; j < 4; j++) {
            float share = j * 0.25f;
            t4Vector acceleration =
                -3.5f * particle.Unknown40[j] + t4Vector(0.0f, 0.0f, share * -2800.0f * share, 0.0f);
            particle.Unknown00[j] += particle.Unknown40[j] * (1.0f / 60.0f);
            particle.Unknown40[j] += acceleration * (1.0f / 60.0f);
        }
    }
    float lean = boarder->Unknown214.X;
    lean *= 1.0f - EA::Math::fAbs(boarder->Unknown1FC.X);
    if (boarder->Unknown1B4) {
        lean = -lean;
    }
    const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[boarder->Unknown290];
    const t4Vector& axis = boarder->Unknown4A60.getXAxis();
    t4Vector edge = !((axis % boarder->Unknown2A0) + (lean > 0.0f ? surface->Unknown5C : -surface->Unknown5C) * boarder->Unknown2A0);
    t4Vector position = boarder->Unknown2D0;
    float push = surface->Unknown60 * ~boarder->Unknown150 * lean;
    float amount = surface->Unknown58 * (EA::Math::fAbs(lean) - 0.2f) < 0.0f ? 0.0f : surface->Unknown58 * (EA::Math::fAbs(lean) - 0.2f);
    if (Unknown0000) {
        if (Unknown0034 != 0.0f && (push < 0.0f) != (Unknown0034 < 0.0f)) {
            Unknown0000 = false;
            func_001306B0(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150,
                          Unknown0030 * Unknown0034 + Unknown0034, 0.0f);
        } else {
            Unknown0034 = push * (1.0f / 30.0f) + Unknown0034 * (29.0f / 30.0f);
            Unknown0040 = !(edge * (1.0f / 6.0f) + (5.0f / 6.0f) * Unknown0040);
            if (boarder->Unknown424 != MS_Ground || boarder->Unknown2E0 == tUnknown2E0_2) {
                amount = 0.0f;
            }
            Unknown0038 = amount * (1.0f / 3.0f) + Unknown0038 * 0.6666666f;
            if (Unknown0038 > 0.02f) {
                if (~(position - Unknown0010) > 25.0f) {
                    func_00130960(boarder->Unknown5AE0->Unknown470, false);
                    Unknown0010 = position;
                }
                func_001306B0(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, Unknown0038);
            } else {
                Unknown0000 = false;
                func_001306B0(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, 0.0f);
            }
        }
    } else if (boarder->Unknown424 == MS_Ground && EA::Math::fAbs(lean) > 0.3f && boarder->Unknown2E0 != tUnknown2E0_2) {
        Unknown0040 = edge;
        Unknown0034 = 0.0f;
        Unknown0038 = amount;
        Unknown0004 = 0;
        func_00130960(boarder->Unknown5AE0->Unknown470, true);
        func_001306B0(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, 0.0f);
        Unknown0010 = position;
        func_00130960(boarder->Unknown5AE0->Unknown470, false);
        func_001306B0(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, Unknown0038);
        Unknown0000 = true;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_001306B0__21cAIUnknown3E0Part1C20RC8t4VectorT1T1T1ff);
#ifdef SKIP_ASM
void cAIUnknown3E0Part1C20::func_001306B0(const t4Vector& position, const t4Vector& across, const t4Vector& direction,
                                          const t4Vector& velocity, float width, float alpha)
{
    tBoardSprayParticle1C20& particle = Unknown0060[Unknown0054];
    float size = width * (Unknown0030 + 1.0f);
    particle.Unknown80.Values[0] = alpha * (Unknown0030 * 1.2f + 1.0f);
    particle.Unknown94 = 0.0f;
    clampColour(particle.Unknown80, 0.0f, 1.0f);
    float scale = 100.0f / ~velocity;
    for (int i = 0; i < 4; i++) {
        particle.Unknown40[i] = i * 0.25f * size * direction;
        particle.Unknown00[i] = position - 50.0f * across + particle.Unknown40[i] * scale;
    }
    Unknown0020 = position + 50.0f * across;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_00130960__21cAIUnknown3E0Part1C20RC20tBoarderRenderVectorb);
#ifdef SKIP_ASM
// Adds a particle of about this colour at the start of the trail.
void cAIUnknown3E0Part1C20::func_00130960(const tBoarderRenderVector& colour, bool isEnd)
{
    Unknown0030 += frand(-0.13333334f, 0.13333334f);
    if (Unknown0030 > 0.3f) {
        Unknown0030 = 0.6f - Unknown0030;
    }
    if (Unknown0030 < -0.3f) {
        Unknown0030 = -0.6f - Unknown0030;
    }
    if (Unknown0050 < 75) {
        Unknown0050++;
    }
    Unknown0054 = (Unknown0054 + 74) % 75;
    tBoardSprayParticle1C20& particle = Unknown0060[Unknown0054];
    particle.Unknown80 = colour;
    greyOut(particle.Unknown80, 0.8f);
    float scroll = Unknown0004 * 0.25f;
    Unknown0004++;
    particle.Unknown90 = scroll - (static_cast<int>(scroll * (1.0f / 64.0f)) * 64.0f + 32.0f);
    particle.Unknown9C = isEnd;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_00130B98__21cAIUnknown3E0Part1C20);
#ifdef SKIP_ASM
// Draws the trail: a fan from the board to the newest particle, then three bands along the older ones.
void cAIUnknown3E0Part1C20::func_00130B98()
{
    if (Unknown0050 != 0) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->SetTexture(D_00337C58->Unknown30->Textures[3], 0);
        graphics->func_001E9338(0, 0);
        graphics->func_001E9418(5);
        graphics->func_001E94E8(1);
        graphics->func_001E9478(0, 0, 0.08f);
        graphics->func_001E93E8(2, 0);
        const tBoardSprayParticle1C20& newest = Unknown0060[Unknown0054];
        float fade = (0.9f - newest.Unknown94) * (1.0f / 0.9f); // the share of its life the newest has left
        // the newest particle's colour as the GS takes it
        int red = static_cast<int>(newest.Unknown80.Values[1] * 128.0f);
        int green = static_cast<int>(newest.Unknown80.Values[2] * 128.0f);
        int blue = static_cast<int>(newest.Unknown80.Values[3] * 128.0f);
        int alpha = static_cast<int>(newest.Unknown80.Values[0] * fade * 128.0f);
        int count = 0;
        tBxVertex fan[8];
        for (int i = 0; i < 4; i++) {
            fan[count].U = newest.Unknown90 + 1.0f;
            fan[count].V = 0.5f;
            fan[count].Unknown08 = 1.0f;
            fan[count].R = red;
            fan[count].G = green;
            fan[count].B = blue;
            fan[count].A = 0;
            fan[count].Position = Unknown0020;
            count++;
            fan[count].U = newest.Unknown90;
            fan[count].V = 0.98f - i * 0.32f;
            fan[count].Unknown08 = 1.0f;
            fan[count].R = red;
            fan[count].G = green;
            fan[count].B = blue;
            fan[count].A = alpha;
            fan[count].Position = newest.Unknown00[i];
            count++;
        }
        graphics->DrawMenuStrip(count, fan, 0);
        tBxVertex vertices[150];
        for (int band = 1; band < 4; band++) {
            int count = 0;
            for (int i = 0; i < Unknown0050 - 1; i++) {
                const tBoardSprayParticle1C20* particle = &Unknown0060[(Unknown0054 + i) % 75];
                float left = (0.9f - particle->Unknown94) * (1.0f / 0.9f); // the share of its life left
                // its colour as the GS takes it
                int red = static_cast<int>(particle->Unknown80.Values[1] * 128.0f);
                int green = static_cast<int>(particle->Unknown80.Values[2] * 128.0f);
                int blue = static_cast<int>(particle->Unknown80.Values[3] * 128.0f);
                int alpha = static_cast<int>(particle->Unknown80.Values[0] * left * 128.0f);
                vertices[count].U = particle->Unknown90;
                vertices[count].V = 0.98f - (band - 1) * 0.32f;
                vertices[count].Unknown08 = 1.0f;
                vertices[count].R = red;
                vertices[count].G = green;
                vertices[count].B = blue;
                vertices[count].A = alpha;
                vertices[count].Position = particle->Unknown00[band - 1];
                count++;
                vertices[count].U = particle->Unknown90;
                vertices[count].V = 0.98f - band * 0.32f;
                vertices[count].Unknown08 = 1.0f;
                vertices[count].R = red;
                vertices[count].G = green;
                vertices[count].B = blue;
                vertices[count].A = alpha;
                vertices[count].Position = particle->Unknown00[band];
                count++;
                if (particle->Unknown9C) {
                    if (count >= 3) {
                        graphics->DrawMenuStrip(count, vertices, 0);
                    }
                    count = 0;
                }
            }
            if (count >= 3) {
                graphics->DrawMenuStrip(count, vertices, 0);
            }
        }
        graphics->func_001E94E8(0);
        graphics->func_001E9478(0, 2, 0.08f);
        graphics->func_001E93E8(0, 0);
        graphics->func_001E9418(3);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", __21cAIUnknown3E0Part4B60);
#ifdef SKIP_ASM
cAIUnknown3E0Part4B60::cAIUnknown3E0Part4B60()
{
    func_00131160();
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_00131160__21cAIUnknown3E0Part4B60);
#ifdef SKIP_ASM
void cAIUnknown3E0Part4B60::func_00131160()
{
    Unknown0000 = 0;
    Unknown0004 = 0;
    Unknown0008 = 0;
    Unknown0020 = 0;
    Unknown0024 = tBoarderRenderVector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_001311B0__21cAIUnknown3E0Part4B60P8cBoarder);
#ifdef SKIP_ASM
// Partial, 99.97% (doc/problematic_functions.md).
// Steps the emitters, then throws a new one behind the board: powder on snow, a trail in the air, chips on a rail, and
// sparks on the hard surfaces.
void cAIUnknown3E0Part4B60::func_001311B0(cBoarder* boarder)
{
    for (int i = 0; i < Unknown0000; i++) {
        Unknown0040[(Unknown0004 + i) % 40].Unknown000.step(1.0f / 60.0f);
    }

    const t4Matrix& matrix = boarder->Unknown4A60; // the board's frame
    t4Vector forward = matrix.getYAxis();
    t4Vector up = matrix.getZAxis();
    t4Vector side = matrix.getXAxis();
    t4Vector throwing(0.0f, 0.0f, 0.0f, 0.0f); // the emitter's velocity
    tBoardSprayBlend blend = tBoardSprayBlend_5;
    float upSpeed = 400.0f;   // the spread of the velocities along the board's up,
    int texture = 0;
    float forwardSpeed = 50.0f; // along its heading
    float sideSpeed = 400.0f;   // and across it
    float minSize = 2.0f;
    float maxSize = 4.0f;
    float minLife = 0.4f;
    float maxLife = 0.6f;
    float opacity = 0.25f;
    float grey = 0.7f;  // how far the colour goes to grey
    float lighten = 0.2f; // and how much is added to it
    float speed = ~boarder->Unknown150;
    float rate = 0.0f; // particles a second

    if (boarder->Unknown424 == MS_Ground && boarder->Unknown2E0 != tUnknown2E0_2) {
        if (boarder->Unknown290 == 9 || boarder->Unknown290 == 13 || boarder->Unknown290 == 18 ||
            boarder->Unknown290 == 19) {
            throwing = boarder->Unknown150;
            texture = 13;
            rate = 0.0f;
            Unknown0008 = 0;
        } else {
            throwing = boarder->Unknown150;
            rate = speed * 0.006f;
            float lean = boarder->Unknown214.X; // which way and how far the board is leaning
            if (boarder->Unknown1B4) {
                lean = -lean;
            }
            Unknown0008 = 0;
            throwing += up * (lean * 1.1f * speed);
            rate *= lean * lean * 149.0f + 1.0f;
            float across = throwing * up; // how much of it goes along the board's up
            if (EA::Math::fAbs(across) < 450.0f) {
                upSpeed = 300.0f;
            } else {
                upSpeed = EA::Math::fAbs(across) - 150.0f;
                if (across < 0.0f) {
                    throwing -= ((across + 450.0f) * 0.5f) * up;
                } else {
                    throwing += ((450.0f - across) * 0.5f) * up;
                }
            }
            float along = throwing * side; // and how much goes across it
            throwing -= (along * 0.5f) * side;
            sideSpeed = along;
            forwardSpeed = 0.0f;
            const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[boarder->Unknown290];
            rate *= surface->Unknown34;
            minSize = surface->Unknown38 * 0.8f;
            maxSize = surface->Unknown38 * 1.2f;
            minLife = surface->Unknown3C;
            maxLife = surface->Unknown40;
            texture = surface->Unknown44;
            opacity = surface->Unknown50;
            grey = surface->Unknown48;
            lighten = surface->Unknown4C;
            blend = static_cast<tBoardSprayBlend>(surface->Unknown54);
        }
    } else if (boarder->Unknown424 == MS_Air) {
        if (Unknown0008 == 0) {
            Unknown000C = 70.0f;
        } else if (Unknown000C > 10.0f) {
            Unknown000C *= 0.94666666f;
        }
        Unknown0008 = 1;
        float share = speed / 277.77777f;
        rate = Unknown000C * (share > 1.0f ? 1.0f : share);
        throwing = boarder->Unknown150;
        texture = 13;
    } else if (boarder->Unknown424 == MS_Railslide) {
        Unknown0008 = 0;
        if (boarder->Unknown290 == 13 || boarder->Unknown290 == 18 || boarder->Unknown290 == 19) {
            rate = 0.0f;
        } else {
            rate = 30.0f;
        }
        texture = 13;
        throwing = boarder->Unknown150;
    } else {
        Unknown0008 = 0;
    }

    int count = static_cast<int>(rate * (1.0f / 60.0f) + frand(0.0f, 1.0f));
    if (count != 0) {
        if (Unknown0000 == 40) {
            Unknown0004 = (Unknown0004 + 1) % 40;
            Unknown0000--;
        }
        int index = (Unknown0004 + Unknown0000++) % 40;
        t4Vector position;
        if (boarder->Unknown424 != MS_Ground) {
            position = matrix.Rows[3];
        } else {
            position = boarder->Unknown2D0;
        }
        tBoarderRenderVector colour = boarder->Unknown5AE0->Unknown470;
        greyOut(colour, grey);
        colour.Values[1] += lighten;
        colour.Values[2] += lighten;
        colour.Values[3] += lighten;
        clampColour(colour, 0.0f, 1.0f);
        t4Vector start;
        start.x() = colour.Values[1] * 128.0f;
        start.y() = colour.Values[2] * 128.0f;
        start.z() = colour.Values[3] * 128.0f;
        start.w() = opacity * 128.0f;
        t4Vector end(colour.Values[1] * 128.0f, colour.Values[2] * 128.0f, colour.Values[3] * 128.0f, 0.0f);
        Unknown0040[index].Unknown000.init(count, 1, 0.025f, 0.005f, t4Vector(0.0f, 0.0f, -100.0f, 0.0f), 5.0f);
        Unknown0040[index].Unknown000.randomize();
        Unknown0040[index].Unknown000.setSize(minSize, maxSize);
        Unknown0040[index].Unknown000.setLife(minLife, maxLife);
        Unknown0040[index].Unknown000.setPlane(position, up * 15.0f, side * 90.0f);
        Unknown0040[index].Unknown000.setVelocity(throwing, upSpeed * up, forwardSpeed * forward, sideSpeed * side);
        Unknown0040[index].Unknown000.stopMotion();
        Unknown0040[index].Unknown000.setColour(start, end, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f), maxLife);
        Unknown0040[index].Unknown000.setTime(0.0f);
        Unknown0040[index].Unknown140 = D_00337C58->Unknown30->Textures[texture];
        Unknown0040[index].Unknown144 = blend;
    }

    if (boarder->Unknown13C) {
        if (boarder->Unknown5AE0->Unknown00C.X <= 0.0f) {
            boarder->Unknown5AE0->Unknown00C.RateSlide(1.0f, 0.0f);
        } else if (boarder->Unknown5AE0->Unknown00C.X >= 1.0f) {
            boarder->Unknown5AE0->Unknown00C.RateSlide(0.0f, 0.0f);
        }
        boarder->Unknown5AE0->Unknown00C.update();
        float glow = boarder->Unknown5AE0->Unknown00C.X; // how brightly the sparks glow
        Unknown0024 = tBoarderRenderVector(0.0f, glow, glow, glow);
    } else {
        boarder->Unknown5AE0->Unknown00C.clear();
    }

    int onRail = boarder->Unknown424 == MS_Railslide; // whether the sparks come off a rail
    if ((boarder->Unknown424 == MS_Ground || onRail) &&
        (boarder->Unknown290 == 13 || boarder->Unknown290 == 18 || boarder->Unknown290 == 19 ||
         boarder->Unknown290 == 9)) {
        t4Vector position = boarder->Unknown2D0 + 0.02f * boarder->Unknown150;
        if (onRail) {
            position += 0.02f * boarder->Unknown150;
        }
        if (Unknown0020 == 0) {
            Unknown0010 = position;
        }
        Unknown0020 = 1;
        float sparkRate = 50.0f;
        float sparkLife = 0.25f;
        float widening = 2.0f; // how much the sparks' speed counts
        if (frand(0.0f, 1.0f) < 1.0f / 60.0f) {
            Unknown0024 = tBoarderRenderVector(0.0f, 0.8f, 0.6f, 0.2f);
            sparkRate = 1050.0f;
            sparkLife = 0.65f;
            widening = 3.0f;
        }
        int count = static_cast<int>(sparkRate * (1.0f / 60.0f) + frand(0.0f, 1.0f));
        if (count != 0) {
            if (Unknown0000 == 40) {
                Unknown0004 = (Unknown0004 + 1) % 40;
                Unknown0000--;
            }
            int index = (Unknown0004 + Unknown0000++) % 40;
            float spread = widening * (speed < 1666.6666f ? speed : 1666.6666f);
            float upSpread = spread * 0.35f < 1111.1111f ? spread * 0.35f : 1111.1111f;
            Unknown0040[index].Unknown000.init(count, 7, 0.025f, 0.007f, t4Vector(0.0f, 0.0f, -2000.0f, 0.0f), 12.0f);
            Unknown0040[index].Unknown000.randomize();
            Unknown0040[index].Unknown000.setSize(0.75f, 1.25f);
            Unknown0040[index].Unknown000.setLife(0.1f, sparkLife);
            if (boarder->Unknown424 == MS_Railslide) {
                Unknown0040[index].Unknown000.setLine(position, Unknown0010);
            } else {
                Unknown0040[index].Unknown000.setPlane(position, up * 15.0f, side * 90.0f);
            }
            Unknown0040[index].Unknown000.setVelocity((spread * 0.05f) * boarder->Unknown1A0 + (spread * -0.1f) * boarder->Unknown180,
                                upSpread * boarder->Unknown190, (spread * 0.2f) * boarder->Unknown180,
                                (spread * 0.2f) * boarder->Unknown1A0);
            Unknown0040[index].Unknown000.stopMotion();
            Unknown0040[index].Unknown000.setColour(t4Vector(200.0f, 90.0f, 0.0f, 80.0f), t4Vector(200.0f, 90.0f, 90.0f, 0.0f),
                              t4Vector(0.0f, 50.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 50.0f, 0.0f), sparkLife);
            Unknown0040[index].Unknown000.setTime(0.03f);
            Unknown0040[index].Unknown144 = tBoardSprayBlend_5;
            Unknown0040[index].Unknown140 = D_00337C58->Unknown30->Textures[0];
        }
        Unknown0010 = position;
    } else {
        Unknown0020 = 0;
    }

    Unknown0024 += tBoarderRenderVector(0.0f, -0.083333336f, -0.083333336f, -0.083333336f);
    clampColour(Unknown0024, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_00132308__21cAIUnknown3E0Part4B60);
#ifdef SKIP_ASM
void cAIUnknown3E0Part4B60::func_00132308()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E94E8(1);
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E93E8(2, 0);
    for (int i = 0; i < Unknown0000; i++) {
        tBoardSprayParticle4B60& particle = Unknown0040[(Unknown0004 + i) % 40];
        if (particle.Unknown000.NumParticles) {
            graphics->SetTexture(particle.Unknown140, 0);
            graphics->func_001E9418(particle.Unknown144);
            graphics->RenderParticleEmitter(particle.Unknown000);
        }
    }
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E93E8(0, 0);
    graphics->func_001E9418(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", __21cAIUnknown3E0Part8020);
#ifdef SKIP_ASM
cAIUnknown3E0Part8020::cAIUnknown3E0Part8020()
{
    func_00132518();
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_00132518__21cAIUnknown3E0Part8020);
#ifdef SKIP_ASM
void cAIUnknown3E0Part8020::func_00132518()
{
    Unknown194C = 0.0f;
    Unknown1944 = 0;
    Unknown1940 = 0;
    Unknown1948 = 0.0f;
    for (int i = 0; i < 100; i++) {
        Records[i].Unknown28 = Records[i].Unknown20 = Records[i].Unknown24 = Records[i].LeftAlpha =
            Records[i].RightAlpha = 0.0f;
    }
    Unknown1960 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown1950 = false;
    Unknown1970 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown1980 = 0.0f;
    Current.Unknown28 = Current.Unknown20 = Current.Unknown24 = Current.LeftAlpha = Current.RightAlpha = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012C0E8", func_001325B8__21cAIUnknown3E0Part8020P15cBoarderHandlerRC8t4Vector);
#ifdef SKIP_ASM
// The three below have descriptive names. They are inferred: with the members read in place the loop runs over the
// directions instead of the colours (83.9%).
// The sum of a colour's red, green and blue.
static inline float brightness(const tBoarderRenderVector& colour)
{
    return colour.Values[1] + colour.Values[2] + colour.Values[3];
}
// The colour of one of the rider's three lights,
static inline const tBoarderRenderVector& lightColour(const cBoarderHandler* handler, int light)
{
    return handler->Unknown410[light];
}
// and where it comes from.
static inline const t4Vector& lightDirection(const cBoarderHandler* handler, int light)
{
    return reinterpret_cast<const t4Vector&>(handler->Unknown440[light]);
}

// How much light the rider gets from a direction: the ambient colour, and each light that shines from that side.
float cAIUnknown3E0Part8020::func_001325B8(cBoarderHandler* handler, const t4Vector& direction)
{
    float total = brightness(handler->Unknown400);
    for (int i = 0; i < 3; i++) {
        float facing = direction * lightDirection(handler, i);
        if (facing > 0.0f) {
            total += facing * brightness(lightColour(handler, i));
        }
    }
    return total;
}
#endif
