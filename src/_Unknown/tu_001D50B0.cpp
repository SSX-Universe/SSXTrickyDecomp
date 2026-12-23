#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "bx/bxutil.h"
#include "render/particle.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "bx/appman.h"
#include "render/bxps2tex.h"

extern int D_00392CF8[]; // blend modes
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", init__16tParticleEmitteriiffRC8t4Vectorf);
#ifdef SKIP_ASM
void tParticleEmitter::init(int numParticles, int numBlur, float endTime, float blurStep, const t4Vector& force,
                            float damp)
{
    NumParticles = numParticles;
    TimeStep = endTime * damp / static_cast<float>(numParticles);
    Force = force / damp / damp;
    Damp = damp;
    NumBlur = numBlur;
    BlurAlpha = 1.0f / static_cast<float>(numBlur);
    BlurStep = blurStep * damp;
    UpperUV = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    LowerUV = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", randomize__16tParticleEmitter);
#ifdef SKIP_ASM
// Picks new random seeds, each in [1, 2).
void tParticleEmitter::randomize()
{
    SeedX0 = frand(1.0f) + 1.0f;
    SeedX1 = frand(1.0f) + 1.0f;
    SeedV0 = frand(1.0f) + 1.0f;
    SeedV1 = frand(1.0f) + 1.0f;
    SeedV2 = frand(1.0f) + 1.0f;
    SeedC0 = frand(1.0f) + 1.0f;
    SeedC1 = frand(1.0f) + 1.0f;
    SeedSize = frand(1.0f) + 1.0f;
    SeedLife = frand(1.0f) + 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setSize__16tParticleEmitterff);
#ifdef SKIP_ASM
void tParticleEmitter::setSize(float minSize, float maxSize)
{
    SizeR = maxSize - minSize;
    Size0 = minSize - SizeR;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setLife__16tParticleEmitterff);
#ifdef SKIP_ASM
void tParticleEmitter::setLife(float minLife, float maxLife)
{
    LifeR = (maxLife - minLife) * Damp;
    Life0 = minLife * Damp - LifeR;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setEternal__16tParticleEmitter);
#ifdef SKIP_ASM
void tParticleEmitter::setEternal()
{
    LifeR = 0.0f;
    Life0 = 1.0e20f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setPoint__16tParticleEmitterRC8t4Vector);
#ifdef SKIP_ASM
void tParticleEmitter::setPoint(const t4Vector& point)
{
    Position = point;
    Xr0 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Xr1 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setLine__16tParticleEmitterRC8t4VectorT1);
#ifdef SKIP_ASM
void tParticleEmitter::setLine(const t4Vector& start, const t4Vector& end)
{
    Position = 2.0f * start - end;
    Xr0 = end - start;
    Xr1 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setPlane__16tParticleEmitterRC8t4VectorT1T1);
#ifdef SKIP_ASM
// Particles start on the plane around center spanned by the two axes.
void tParticleEmitter::setPlane(const t4Vector& center, const t4Vector& axis0, const t4Vector& axis1)
{
    Position = center - 3.0f * (axis0 + axis1);
    Xr0 = 2.0f * axis0;
    Xr1 = 2.0f * axis1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setMotion__16tParticleEmitterRC8t4Vectorf);
#ifdef SKIP_ASM
void tParticleEmitter::setMotion(const t4Vector& motion, float duration)
{
    Xi = TimeStep * motion / (duration * Damp);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", stopMotion__16tParticleEmitter);
#ifdef SKIP_ASM
void tParticleEmitter::stopMotion()
{
    Xi = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setVelocity__16tParticleEmitterRC8t4Vectorf);
#ifdef SKIP_ASM
// A random cone around velocity: spread is the half-width as a fraction of the speed.
void tParticleEmitter::setVelocity(const t4Vector& velocity, float spread)
{
    V0 = velocity / Damp;
    float speed = ~V0; // named for the match (83.8% without it)
    t4Vector side = !(velocity.x() != 0.0f ? velocity % t4Vector(0.0f, 1.0f, 0.0f, 0.0f)
                                           : velocity % t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
    Vr0 = side * spread * speed;
    Vr1 = V0 % side * spread;
    Vr2 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    V0 -= 1.5f * (Vr0 + Vr1 + Vr2);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setVelocity__16tParticleEmitterRC8t4VectorT1T1T1);
#ifdef SKIP_ASM
void tParticleEmitter::setVelocity(const t4Vector& velocity, const t4Vector& range0, const t4Vector& range1,
                                   const t4Vector& range2)
{
    V0 = velocity / Damp;
    Vr0 = range0 / Damp;
    Vr1 = range1 / Damp;
    Vr2 = range2 / Damp;
    V0 = velocity / Damp - 1.5f * (Vr0 + Vr1 + Vr2);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setColour__16tParticleEmitterRC8t4VectorT1T1T1f);
#ifdef SKIP_ASM
void tParticleEmitter::setColour(const t4Vector& start, const t4Vector& end, const t4Vector& range0,
                                 const t4Vector& range1, float duration)
{
    C0 = start - 1.5f * (range0 + range1);
    Ct = (end - start) / (duration * Damp);
    Cr0 = range0;
    Cr1 = range1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", setTime__16tParticleEmitterf);
#ifdef SKIP_ASM
void tParticleEmitter::setTime(float time)
{
    EndTime = time * Damp;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", step__16tParticleEmitterf);
#ifdef SKIP_ASM
void tParticleEmitter::step(float time)
{
    EndTime += time * Damp;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", nextRand__16tParticleEmitterRf);
#ifdef SKIP_ASM
float tParticleEmitter::nextRand(float& seed)
{
    seed = EA::Math::fVURandom(seed);
    return seed;
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", stepContinous__16tParticleEmitterf);
#ifdef SKIP_ASM
// Steps time, then replaces each particle that ran out: moves the emitter on and seeds it again.
void tParticleEmitter::stepContinous(float time)
{
    step(time);
    while (static_cast<float>(NumParticles) * TimeStep < EndTime) {
        EndTime -= TimeStep;
        Position += Xi;
        nextRand(SeedX0);
        nextRand(SeedX1);
        nextRand(SeedV0);
        nextRand(SeedV1);
        nextRand(SeedV2);
        nextRand(SeedC0);
        nextRand(SeedC1);
        nextRand(SeedSize);
        nextRand(SeedLife);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", calcBoundBox__16tParticleEmitterR9tBoundBox);
#ifdef SKIP_ASM
// A box round every particle the emitter can make over its life: the spawn box (the random seeds are in [1, 2)),
// moved along each corner's path to the end of the longest life (the drag time capped at 2.7) and to each axis's
// turning point, where the drag curve stops the motion, when that comes first.
void tParticleEmitter::calcBoundBox(tBoundBox& box)
{
    float lifeA = Life0 + LifeR;
    float lifeB = Life0 + LifeR * 2.0f;
    float life = lifeA > lifeB ? lifeA : lifeB;

    box.MinPoint = box.MaxPoint = Position + Xr0 + Xr1;
    box.add(Position + 2.0f * Xr0 + Xr1);
    box.add(Position + Xr0 + 2.0f * Xr1);
    box.add(Position + 2.0f * Xr0 + 2.0f * Xr1);
    box.add(Position + 2.0f * Xr0 + Xr1 + static_cast<float>(NumParticles) * Xi);
    box.add(Position + Xr0 + 2.0f * Xr1 + static_cast<float>(NumParticles) * Xi);
    box.add(Position + 2.0f * Xr0 + 2.0f * Xr1 + static_cast<float>(NumParticles) * Xi);
    tBoundBox start = box;

    tBoundBox velocity;
    velocity.MinPoint = velocity.MaxPoint = V0 + Vr0 + Vr1 + Vr2;
    velocity.add(V0 + 2.0f * Vr0 + Vr1 + Vr2);
    velocity.add(V0 + Vr0 + 2.0f * Vr1 + Vr2);
    velocity.add(V0 + Vr0 + Vr1 + 2.0f * Vr2);
    velocity.add(V0 + 2.0f * Vr0 + 2.0f * Vr1 + Vr2);
    velocity.add(V0 + 2.0f * Vr0 + Vr1 + 2.0f * Vr2);
    velocity.add(V0 + Vr0 + 2.0f * Vr1 + 2.0f * Vr2);
    velocity.add(V0 + 2.0f * Vr0 + 2.0f * Vr1 + 2.0f * Vr2);

    float time = life < 2.7f ? life : 2.7f;
    t4Vector offsetMax = Force - velocity.MaxPoint;
    t4Vector offsetMin = Force - velocity.MinPoint;
    // Where each corner is at the end of the longest life, then at each axis's turning point; the drag curve
    // is t * (0.113 * t - 0.73).
    {
        float drag = time * (time * 0.113f + -0.73f);
        box.add(start.MinPoint + life * Force + offsetMax * drag);
        box.add(start.MinPoint + life * Force + offsetMin * drag);
        box.add(start.MaxPoint + life * Force + offsetMax * drag);
        box.add(start.MaxPoint + life * Force + offsetMin * drag);
    }

    float turnX0 = (Force.x() / (velocity.MinPoint.x() - Force.x()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnX1 = (Force.x() / (velocity.MaxPoint.x() - Force.x()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnY0 = (Force.y() / (velocity.MinPoint.y() - Force.y()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnY1 = (Force.y() / (velocity.MaxPoint.y() - Force.y()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnZ0 = (Force.z() / (velocity.MinPoint.z() - Force.z()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnZ1 = (Force.z() / (velocity.MaxPoint.z() - Force.z()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    if (turnX0 > 0.0f) {
        turnX0 = turnX0 < 2.7f ? turnX0 : 2.7f;
        {
            float drag = turnX0 * (turnX0 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnX0 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnX0 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnX0 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnX0 * Force + offsetMin * drag);
        }
    }
    if (turnX1 > 0.0f) {
        turnX1 = turnX1 < 2.7f ? turnX1 : 2.7f;
        {
            float drag = turnX1 * (turnX1 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnX1 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnX1 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnX1 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnX1 * Force + offsetMin * drag);
        }
    }
    if (turnY0 > 0.0f) {
        turnY0 = turnY0 < 2.7f ? turnY0 : 2.7f;
        {
            float drag = turnY0 * (turnY0 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnY0 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnY0 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnY0 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnY0 * Force + offsetMin * drag);
        }
    }
    if (turnY1 > 0.0f) {
        turnY1 = turnY1 < 2.7f ? turnY1 : 2.7f;
        {
            float drag = turnY1 * (turnY1 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnY1 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnY1 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnY1 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnY1 * Force + offsetMin * drag);
        }
    }
    if (turnZ0 > 0.0f) {
        turnZ0 = turnZ0 < 2.7f ? turnZ0 : 2.7f;
        {
            float drag = turnZ0 * (turnZ0 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnZ0 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnZ0 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnZ0 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnZ0 * Force + offsetMin * drag);
        }
    }
    if (turnZ1 > 0.0f) {
        turnZ1 = turnZ1 < 2.7f ? turnZ1 : 2.7f;
        {
            float drag = turnZ1 * (turnZ1 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnZ1 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnZ1 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnZ1 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnZ1 * Force + offsetMin * drag);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", __11tNodeEffect);
#ifdef SKIP_ASM
tNodeEffect::tNodeEffect()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", func_001D8490__11tNodeEffectRC8t4MatrixPC13tParticleData);
#ifdef SKIP_ASM
// Sets the effect up from a particle effect's data, in the space of transform. A negative duration plays forever and
// starts at the longest life.
void tNodeEffect::func_001D8490(const t4Matrix& transform, const tParticleData* data)
{
    TextureId = data->TextureId;
    BlendMode = data->BlendMode;
    float endTime = data->Duration < 0.0f ? data->Life + data->LifeR * 0.5f : data->Duration;
    // The effect lasts until its last particle dies.
    Unknown00 = data->Duration < 0.0f ? data->Duration : data->Duration + data->Life + data->LifeR * 0.5f;
    Emitter.init(data->NumParticles, data->NumBlur, endTime, data->BlurStep,
                 t4Vector(data->ForceX, data->ForceY, data->ForceZ, 0.0f), data->Damp);
    Emitter.setSize(data->Size - data->SizeR * 0.5f, data->Size + data->SizeR * 0.5f);
    Emitter.setLife(data->Life - data->LifeR * 0.5f, data->Life + data->LifeR * 0.5f);
    Emitter.randomize();
    Emitter.stopMotion();
    Emitter.Position = transform * t4Vector(data->OffX, data->OffY, data->OffZ, 1.0f);
    Emitter.Xr0 = transform * t4Vector(data->R0X, data->R0Y, data->R0Z, 0.0f);
    Emitter.Xr1 = transform * t4Vector(data->R1X, data->R1Y, data->R1Z, 0.0f);
    Emitter.Position -= (Emitter.Xr0 + Emitter.Xr1) * 1.5f;
    Emitter.V0 = transform * t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f) / data->Damp;
    Emitter.Vr0 = transform * t4Vector(data->R0VX, data->R0VY, data->R0VZ, 0.0f) / data->Damp;
    Emitter.Vr1 = transform * t4Vector(data->R1VX, data->R1VY, data->R1VZ, 0.0f) / data->Damp;
    Emitter.Vr2 = transform * t4Vector(data->R2VX, data->R2VY, data->R2VZ, 0.0f) / data->Damp;
    Emitter.V0 -= (Emitter.Vr0 + Emitter.Vr1 + Emitter.Vr2) * 1.5f;
    Emitter.setColour(128.0f * t4Vector(data->StartColR, data->StartColG, data->StartColB, data->StartColA),
                      128.0f * t4Vector(data->EndColR, data->EndColG, data->EndColB, data->EndColA),
                      128.0f * t4Vector(data->R0R, data->R0G, data->R0B, data->R0A),
                      128.0f * t4Vector(data->R1R, data->R1G, data->R1B, data->R1A),
                      data->Life + data->LifeR * 0.5f);
    if (Unknown00 < 0.0f) {
        Emitter.setTime(endTime);
    } else {
        Emitter.setTime(0.0f);
    }
    Emitter.calcBoundBox(BoundBox);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", func_001D8AC8__11tNodeEffectf);
#ifdef SKIP_ASM
// Sets how long the effect lasts; 0 stops the emitter without changing it.
void tNodeEffect::func_001D8AC8(float duration)
{
    if (duration == 0.0f) {
        Emitter.setTime(0.0f);
    } else {
        Unknown00 = duration;
        Emitter.setTime(duration);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", _$_11tNodeEffect);
#ifdef SKIP_ASM
tNodeEffect::~tNodeEffect()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", func_001D8B20__11tNodeEffect);
#ifdef SKIP_ASM
// Moves the particles on a sixtieth of a second; a negative duration never runs out.
void tNodeEffect::func_001D8B20()
{
    if (Unknown00 == 0.0f) {
        return;
    }
    if (Unknown00 < 0.0f) {
        Emitter.stepContinous(1.0f / 60.0f);
    } else {
        Emitter.step(1.0f / 60.0f);
        Unknown00 -= 1.0f / 60.0f;
        if (Unknown00 < 0.0f) {
            Unknown00 = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", func_001D8BC8__11tNodeEffect);
#ifdef SKIP_ASM
// Draws the emitter unless its bounds are outside the view (SSX 3's cStaticEmitter::render).
// 87.6%, see doc/problematic_functions.md
void tNodeEffect::func_001D8BC8()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (graphics->func_001E1B10(BoundBox.MinPoint, BoundBox.MaxPoint) == 1) {
        return;
    }
    // Looked up before the calls below, as in retail.
    int blendMode = D_00392CF8[bracket(0, BlendMode, 10)];
    graphics->func_001E94E8(1);
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E9418(blendMode);
    graphics->SetTexture(D_00337C58->Unknown30->Textures[TextureId], 0);
    graphics->RenderParticleEmitter(Emitter);
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", writeToReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::writeToReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    values[0] = Unknown00;
    values[1] = Emitter.EndTime;
    data->write(reinterpret_cast<const char*>(values), sizeof(values));
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", readFromReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::readFromReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    data->read(reinterpret_cast<char*>(values), sizeof(values));
    Unknown00 = values[0];
    Emitter.EndTime = values[1];
}
#endif

INCLUDE_ASM("_Unknown/tu_001D50B0", func_001D8DC0);

INCLUDE_ASM("_Unknown/tu_001D50B0", func_001D8DF0__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_001D8DF0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_001D50B0", D_00392CF8);
