#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/SNDI_cos", SNDI_cos__Ff);
#ifdef SKIP_ASM
// 85.4%, see doc/problematic_functions.md
// Taylor series up to x^12, after bringing the angle down to at most 2 pi.
float SNDI_cos(float angle)
{
    while (angle > 6.28318548f) {
        angle -= 6.28318548f;
    }
    float x2 = angle * angle;
    float x4 = x2 * x2;
    float x6 = x2 * x4;
    float x8 = x4 * x4;
    float x10 = x2 * x8;
    float x12 = x6 * x6;
    return 1.0f - x2 * 0.5f + x4 * 0.0416666679f - x6 * 0.00138888892f + x8 * 2.48015876e-05f - x10 * 2.755732e-07f +
           x12 * 2.08767581e-09f;
}
#endif
