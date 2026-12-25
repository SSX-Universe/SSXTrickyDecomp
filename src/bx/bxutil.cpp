#include "common.h"
#include "bx/bxutil.h"

INCLUDE_ASM("bx/bxutil", BXsrand__FUi);
#ifdef SKIP_ASM
void BXsrand(unsigned int seed)
{
    BXrandom.seed(seed);
}
#endif

INCLUDE_ASM("bx/bxutil", BXrand__Fv);
#ifdef SKIP_ASM
unsigned int BXrand()
{
    return BXrandom.random();
}
#endif

INCLUDE_ASM("bx/bxutil", seedAIRandom__FUi);
#ifdef SKIP_ASM
void seedAIRandom(unsigned int seed)
{
    AIrandom.seed(seed);
}
#endif

INCLUDE_ASM("bx/bxutil", _AIrand__Fv);
#ifdef SKIP_ASM
unsigned int _AIrand()
{
    return AIrandom.random();
}
#endif

INCLUDE_ASM("bx/bxutil", AIfrand__Fff);
#ifdef SKIP_ASM
// A float in [lo, hi).
float AIfrand(float lo, float hi)
{
    union {
        unsigned int i;
        float f;
    } value;

    value.i = (_AIrand() & FLOAT_MANTISSA_MASK) | FLOAT_ONE_BITS;
    return lo + (hi - lo) * (value.f - 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", AIrangernd__Fff);
#ifdef SKIP_ASM
// A float in [centre - range, centre + range).
float AIrangernd(float centre, float range)
{
    return centre + range * AIfrand(-1.0f, 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", saveAIRandom__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void saveAIRandom(cBxReplayFrame* frame)
{
    AIrandom.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("bx/bxutil", restoreAIRandom__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void restoreAIRandom(cBxReplayFrame* frame)
{
    AIrandom.readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("bx/bxutil", debug_printf__FPCce);
#ifdef SKIP_ASM
// The game's own printf; it does nothing.
void debug_printf(const char* format, ...)
{
}
#endif

INCLUDE_ASM("bx/bxutil", _GLOBAL_$I$BXsrand__FUi);
#ifdef SKIP_ASM
cRandom BXrandom;
cRandom AIrandom;
#endif
