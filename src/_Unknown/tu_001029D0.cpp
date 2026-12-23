#include "common.h"
#include "ai/boarderhandler.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_001029D0", loseFocus__12cSpinControli);
#ifdef SKIP_ASM
// Takes the spin and the flip into the rider's own rotation, about the bone's height.
void cSpinControl::loseFocus(int next)
{
    if (Unknown1D0 != 0.0f || Unknown1D4 != 0.0f) {
        float sine;
        float cosine;
        func_00250C10(Unknown1D0 * -0.5f, &sine, &cosine);
        tquat rotation(cosine, 0.0f, 0.0f, sine);
        func_00250C10(Unknown1D4 * -0.5f, &sine, &cosine);
        rotation *= tquat(cosine, sine, 0.0f, 0.0f);
        Unknown170 *= rotation;
        func_00129008();
        t4Vector pivot(0.0f, 0.0f, Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108().Vector.Z, 0.0f);
        Unknown140 += Unknown170.xform(rotation.invxform(pivot) - pivot);
        Unknown1D0 = 0.0f;
        Unknown1D4 = 0.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001029D0", writeToReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cSpinControlState& state = *this;
    state.StateMarker = 0xDEADBF19;
    state.StateSize = sizeof(cSpinControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_001029D0", readFromReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cSpinControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_001029D0", _GLOBAL_$I$loseFocus__12cSpinControli);

INCLUDE_ASM("_Unknown/tu_001029D0", func_00102E80__FRC5tquatT0);
#ifdef SKIP_ASM
tquat func_00102E80(const tquat& a, const tquat& b)
{
    tquat q(a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z,
            a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y,
            a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z,
            a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X);
    return q;
}
#endif

// A copy of the inline operator (math/vector.h).
INCLUDE_ASM("_Unknown/tu_001029D0", __ml__FRC8t4Vectorf);

INCLUDE_ASM("_Unknown/tu_001029D0", func_00102F80__FRC8t3Vectorf);
#ifdef SKIP_ASM
t3Vector func_00102F80(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
#endif
