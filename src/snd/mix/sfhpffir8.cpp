#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_calcHPFFIR8);
#ifdef SKIP_ASM
// Works out the high-pass filter's coefficients for a cutoff frequency: a Hamming-windowed sinc, turned into a high
// pass and scaled to unity gain at half the rate.
void SFILTER_calcHPFFIR8(HPFSTATE* phps, int frequency, int rate)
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
    angle = 3.1415927f / 4.0f;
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

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_modifyHPFFIR8);
#ifdef SKIP_ASM
void SFILTER_modifyHPFFIR8(HPFSTATE* phps, int frequency, int rate)
{
    phps->fir.gain = 1.0f;
    SFILTER_calcHPFFIR8(phps, frequency, rate);
}
#endif

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_modifyHPFFIR8gain);
#ifdef SKIP_ASM
void SFILTER_modifyHPFFIR8gain(HPFSTATE* phps, int frequency, int rate, float gain)
{
    phps->fir.gain = gain;
    SFILTER_calcHPFFIR8(phps, frequency, rate);
}
#endif

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_hpfFIR8);
#ifdef SKIP_ASM
// The high-pass filter's process function.
int SFILTER_hpfFIR8(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    HPFSTATE* phps = static_cast<HPFSTATE*>(pstate);
    int result;

    if (phps->sfn.pfnnext != 0) {
        result = phps->sfn.pfnnext->filterfn(phps->sfn.pfnnext, frames, pdst, psrc, phps->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    SNDI_fir8(&phps->fir, frames, psrc, pdst);
    return frames;
}
#endif
