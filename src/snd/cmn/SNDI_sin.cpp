#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/SNDI_sin", SNDI_sin__Ff);
#ifdef SKIP_ASM
// 85.4%, see doc/problematic_functions.md
// Taylor series up to x^13, after bringing the angle down to at most 2 pi.
float SNDI_sin(float angle)
{
    while (angle > 6.28318548f) {
        angle -= 6.28318548f;
    }
    float x2 = angle * angle;
    float x3 = x2 * angle;
    float x5 = x2 * x3;
    float x7 = x2 * x5;
    float x9 = x2 * x7;
    float x11 = x2 * x9;
    float x13 = x2 * x11;
    return angle - x3 * 0.166666672f + x5 * 0.00833333004f - x7 * 0.000198412701f + x9 * 2.75573188e-06f -
           x11 * 2.50521079e-08f + x13 * 1.6059e-10f;
}
#endif
