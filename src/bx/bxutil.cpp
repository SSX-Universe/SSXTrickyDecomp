#include "common.h"
#include "bx/bxutil.h"

#ifdef SKIP_ASM
void debug_printf(const char* format, ...);
#endif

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
// A float in [lo, hi): random mantissa bits with the exponent of 1.0 give a value in [1, 2).
float AIfrand(float lo, float hi)
{
    union {
        unsigned int i;
        float f;
    } value;

    value.i = (_AIrand() & 0x7FFFFF) | 0x3F800000;
    return lo + (hi - lo) * (value.f - 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", AIrangernd__Fff);
#ifdef SKIP_ASM
// A float in [c - r, c + r).
float AIrangernd(float c, float r)
{
    return c + r * AIfrand(-1.0f, 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", saveAIRandom__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void saveAIRandom(cBxReplayFrame* data)
{
    AIrandom.func_002401B0(data);
}
#endif

INCLUDE_ASM("bx/bxutil", restoreAIRandom__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void restoreAIRandom(cBxReplayFrame* data)
{
    AIrandom.func_002401C8(data);
}
#endif

INCLUDE_ASM("bx/bxutil", debug_printf__FPCce);
#ifdef SKIP_ASM
// The game's own printf; empty in retail.
void debug_printf(const char* format, ...)
{
}
#endif

INCLUDE_ASM("bx/bxutil", _GLOBAL_$I$BXsrand__FUi);
#ifdef SKIP_ASM
cRandom BXrandom;
cRandom AIrandom;
#endif
