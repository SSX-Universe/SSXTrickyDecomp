#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("_Unknown/tu_002E3FE0", func_002E3FE0);
#ifdef SKIP_ASM
// 84.4%, see doc/problematic_functions.md
// Works out the high-pass filter's coefficients for a cutoff frequency: a Hamming-windowed sinc, turned into a high pass
// and scaled to unity gain at half the rate.
void func_002E3FE0(HPFSTATE* phps, int frequency, int rate)
{
    short i;
    int order;
    float angle;
    float sum;

    phps->fir.cutoff = (float)frequency * 2.0f / (float)rate;
    if (phps->fir.cutoff > 0.8f) {
        phps->fir.cutoff = 0.8f;
    }
    phps->fir.order = 4;
    order = 4;
    phps->fir.coef[order] = phps->fir.cutoff;
    for (i = 1; i <= order; i++) {
        angle = (float)i * 3.1415927f;
        phps->fir.coef[order - i] = SNDI_sin(phps->fir.cutoff * angle) / angle;
    }
    angle = 0.7853982f;
    sum = 0.0f;
    for (i = 0; i <= order; i++) {
        phps->fir.coef[i] *= -(0.54f - 0.46f * SNDI_cos(angle * (float)i));
        if ((i & 1) == 0) {
            sum += phps->fir.coef[i];
        } else {
            sum -= phps->fir.coef[i];
        }
    }
    phps->fir.coef[order] += 1.0f;
    sum += 1.0f;
    sum = sum * 2.0f - phps->fir.coef[order];
    if (sum < 0.0f) {
        sum *= -1.0;
    }
    for (i = 0; i <= order; i++) {
        phps->fir.coef[i] /= sum;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002E3FE0", func_002E4238);
#ifdef SKIP_ASM
// 44.0%, see doc/problematic_functions.md
void func_002E4238(HPFSTATE* phps, int frequency, int rate)
{
    phps->fir.gain = 1.0f;
    func_002E3FE0(phps, frequency, rate);
}
#endif

INCLUDE_ASM("_Unknown/tu_002E3FE0", func_002E4260);
#ifdef SKIP_ASM
// 17.5%, see doc/problematic_functions.md
void func_002E4260(HPFSTATE* phps, int frequency, int rate, float gain)
{
    phps->fir.gain = gain;
    func_002E3FE0(phps, frequency, rate);
}
#endif

INCLUDE_ASM("_Unknown/tu_002E3FE0", func_002E4280);
#ifdef SKIP_ASM
// 79.4%, see doc/problematic_functions.md
// The high-pass filter's process function.
int func_002E4280(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    HPFSTATE* phps = (HPFSTATE*)pstate;
    int result;

    if (phps->sfn.pfnnext != 0) {
        result = phps->sfn.pfnnext->filterfn(phps->sfn.pfnnext, frames, pdst, psrc, phps->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    func_002E3CE8(&phps->fir, frames, psrc, pdst);
    return frames;
}
#endif
