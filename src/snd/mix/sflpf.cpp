#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/sflpf", func_002E3BB0);
#ifdef SKIP_ASM
// Runs a one-pole low-pass filter over a buffer.
void func_002E3BB0(LPFRC* plpf, int frames, short* pdata)
{
    int i;

    for (i = 0; i < frames; i++) {
        plpf->accumulator = (plpf->accumulator * plpf->leakage + plpf->inverse * pdata[i]) >> 15;
        pdata[i] = plpf->accumulator;
    }
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_lpfRC);
#ifdef SKIP_ASM
// The low-pass filter's process function.
int SFILTER_lpfRC(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    LPFRCSTATE* plps = static_cast<LPFRCSTATE*>(pstate);
    int result;

    if (plps->sfn.pfnnext != 0) {
        result = plps->sfn.pfnnext->filterfn(plps->sfn.pfnnext, frames, pdst, psrc, plps->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    SNDI_memcpy(pdst, psrc, frames * 2);
    plps->lpf.filter(&plps->lpf, frames, pdst);
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_modifyLPFRC);
#ifdef SKIP_ASM
// Sets the low-pass filter's ratio.
void SFILTER_modifyLPFRC(LPFRCSTATE* plps, float ratio)
{
    int inverse = (int)(ratio * 32768.0f);
    int leakage = 0x8000 - inverse;

    plps->lpf.inverse = inverse;
    plps->lpf.leakage = leakage;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_createLPFRC);
#ifdef SKIP_ASM
// Sets up a low-pass filter.
void SFILTER_createLPFRC(LPFRCSTATE* plps)
{
    plps->sfn.filterfn = SFILTER_lpfRC;
    plps->lpf.filter = func_002E3BB0;
    plps->lpf.accumulator = 0;
    plps->sfn.restorefn = 0;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SNDI_fir8);
#ifdef SKIP_ASM
// Runs a symmetric 9-tap FIR filter over 16-bit samples, clamping the result.
void SNDI_fir8(FIRSTATE* pfir, int frames, short* psrc, short* pdst)
{
    int i;
    int sample;

    for (i = 0; i < frames; i++) {
        sample = (int)(pfir->gain * (pfir->coef[0] * ((float)psrc[i] + pfir->history[7]) +
                                     pfir->coef[1] * (pfir->history[0] + pfir->history[6]) +
                                     pfir->coef[2] * (pfir->history[1] + pfir->history[5]) +
                                     pfir->coef[3] * (pfir->history[2] + pfir->history[4]) +
                                     pfir->coef[4] * pfir->history[3]));
        if (sample > 0x7FFF) {
            pdst[i] = 0x7FFF;
        } else if (sample < -0x8000) {
            pdst[i] = -0x8000;
        } else {
            pdst[i] = sample;
        }
        pfir->history[7] = pfir->history[6];
        pfir->history[6] = pfir->history[5];
        pfir->history[5] = pfir->history[4];
        pfir->history[4] = pfir->history[3];
        pfir->history[3] = pfir->history[2];
        pfir->history[2] = pfir->history[1];
        pfir->history[1] = pfir->history[0];
        pfir->history[0] = (float)psrc[i];
    }
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_createHPFFIR8);
#ifdef SKIP_ASM
// Sets up a high-pass filter.
void SFILTER_createHPFFIR8(HPFSTATE* phps)
{
    phps->sfn.filterfn = SFILTER_hpfFIR8;
    phps->sfn.restorefn = 0;
    phps->fir.history[0] = 0;
    phps->fir.history[1] = 0;
    phps->fir.history[2] = 0;
    phps->fir.history[3] = 0;
    phps->fir.history[4] = 0;
    phps->fir.history[5] = 0;
    phps->fir.history[6] = 0;
    phps->fir.history[7] = 0;
}
#endif
