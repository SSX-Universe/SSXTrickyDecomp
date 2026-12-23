#include "common.h"

#include "ai/ai.h"
#include "math/eamath.h"

#ifdef SKIP_ASM
t3Vector func_00102F80(const t3Vector& vector, float scale);
t3Vector func_00202520(const t3Vector& from, const t3Vector& to);
void func_00202758(const t3Vector& from, const t3Vector& to, t3Vector& out, float amount);
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_00202520__FRC8t3VectorT0);
#ifdef SKIP_ASM
// The shortest turn from one set of angles to the other: straight, or by way of the same direction written with every angle
// half a turn further and the second one reversed.
t3Vector func_00202520(const t3Vector& from, const t3Vector& to)
{
    t3Vector direct;
    t3Vector other;
    direct.Vector.X = minradian(to.Vector.X - from.Vector.X);
    other.Vector.X = minradian(to.Vector.X - from.Vector.X + 3.1415927f);
    direct.Vector.Y = minradian(to.Vector.Y - from.Vector.Y);
    other.Vector.Y = minradian(-to.Vector.Y - from.Vector.Y + 3.1415927f);
    direct.Vector.Z = minradian(to.Vector.Z - from.Vector.Z);
    other.Vector.Z = minradian(to.Vector.Z - from.Vector.Z + 3.1415927f);
    if (EA::Math::fAbs(direct.Vector.X) + EA::Math::fAbs(direct.Vector.Y) + EA::Math::fAbs(direct.Vector.Z)
        < EA::Math::fAbs(other.Vector.X) + EA::Math::fAbs(other.Vector.Y) + EA::Math::fAbs(other.Vector.Z)) {
        return direct;
    }
    return other;
}
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_00202758__FRC8t3VectorT0R8t3Vectorf);
#ifdef SKIP_ASM
// Turns part of the way.
void func_00202758(const t3Vector& from, const t3Vector& to, t3Vector& out, float amount)
{
    t3Vector turn = func_00202520(from, to);
    out = from + func_00102F80(turn, amount);
}
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_002027F0__FPP8t3VectorT0Pfi);
#ifdef SKIP_ASM
void func_002027F0(t3Vector** angles, t3Vector** targets, float* amounts, int count)
{
    for (int i = 0; i < count; i++) {
        func_00202758(*angles[i], *targets[i], *angles[i], amounts[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_00202868__13cAIUnknown7C0);
#ifdef SKIP_ASM
// Starts over: no animations, and the joints as the model has them.
void cAIUnknown7C0::func_00202868()
{
    Unknown28C = 0;
    Unknown288 = 0;
    if (Unknown388) {
        for (int i = 0; i < Unknown38C; i++) {
            Unknown000[i] = Unknown388[i].Unknown24;
            Unknown108[i] = Unknown388[i].Unknown18;
        }
    } else {
        for (int i = 0; i < Unknown38C; i++) {
            Unknown210[i] = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_00202930__13cAIUnknown7C0P13tSequenceAnimffifi);
#ifdef SKIP_ASM
// 82.3%, see doc/problematic_functions.md
// Adds an animation to the ones that are mixed.
void cAIUnknown7C0::func_00202930(tSequenceAnim* anim, float frame, float weight, int arg, float value, int count)
{
    int index = Unknown28C;
    if (index < 10) {
        Unknown2B8[index] = frame;
        Unknown330[index] = arg;
        Unknown2E0[index] = weight;
        Unknown308[index] = value;
        Unknown358[index] = count;
        Unknown290[Unknown28C++] = anim;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_00202990__13cAIUnknown7C0);
#ifdef SKIP_ASM
void cAIUnknown7C0::func_00202990()
{
    if (!Unknown28C) {
        return;
    }
    if (Unknown388) {
        func_00202B00();
    } else {
        func_002029D8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_002029D8__13cAIUnknown7C0);
#ifdef SKIP_ASM
// Adds up the weights of the morph targets.
void cAIUnknown7C0::func_002029D8()
{
    for (int i = 0; i < Unknown28C; i++) {
        Unknown290[i]->func_00159910(Unknown388, Unknown38C);
        for (int j = 0; j < Unknown38C; j++) {
            tSequenceAnim* anim = Unknown290[i];
            tAnimTrack* track = reinterpret_cast<tAnimTrack*>(&anim->Unknown0A4[anim->Unknown02C[j]]);
            Unknown210[j] += Unknown2E0[i] * track->func_00157ED8(Unknown2B8[i]);
        }
    }
    Unknown288 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00202520", func_00202B00__13cAIUnknown7C0);
