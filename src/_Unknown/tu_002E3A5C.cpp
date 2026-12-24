#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("_Unknown/tu_002E3A5C", func_002E3A5C);
#ifdef SKIP_ASM
// Clamps floats to 16 bits and converts them: one at a time for a count that isn't a multiple of 4, then four a pass.
void func_002E3A5C(int frames, float* psrc, short* pdst)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "addiu      $8, $0, -0x8000\n"
                     "addiu      $9, $0, 0x7FFF\n"
                     "mtc1       $8, $f16\n"
                     "mtc1       $9, $f17\n"
                     "cvt.s.w    $f16, $f16\n"
                     "cvt.s.w    $f17, $f17\n"
                     "andi       $15, %0, 0x3\n"
                     "1:\n"
                     "blez       $15, 2f\n"
                     "nop\n"
                     "lwc1       $f8, 0x0(%1)\n"
                     "max.s      $f8, $f8, $f16\n"
                     "addi       %0, %0, -0x1\n"
                     "min.s      $f8, $f8, $f17\n"
                     "addi       %1, %1, 0x4\n"
                     "cvt.w.s    $f8, $f8\n"
                     "addi       $15, $15, -0x1\n"
                     "mfc1       $8, $f8\n"
                     "sh         $8, 0x0(%2)\n"
                     "addi       %2, %2, 0x2\n"
                     "j          1b\n"
                     "nop\n"
                     "2:\n"
                     "lwc1       $f8, 0x0(%1)\n"
                     "lwc1       $f9, 0x4(%1)\n"
                     "lwc1       $f10, 0x8(%1)\n"
                     "lwc1       $f11, 0xC(%1)\n"
                     "max.s      $f8, $f8, $f16\n"
                     "max.s      $f9, $f9, $f16\n"
                     "max.s      $f10, $f10, $f16\n"
                     "max.s      $f11, $f11, $f16\n"
                     "addi       %0, %0, -0x4\n"
                     "min.s      $f8, $f8, $f17\n"
                     "min.s      $f9, $f9, $f17\n"
                     "min.s      $f10, $f10, $f17\n"
                     "min.s      $f11, $f11, $f17\n"
                     "addi       %1, %1, 0x10\n"
                     "cvt.w.s    $f8, $f8\n"
                     "cvt.w.s    $f9, $f9\n"
                     "cvt.w.s    $f10, $f10\n"
                     "cvt.w.s    $f11, $f11\n"
                     "mfc1       $8, $f8\n"
                     "mfc1       $9, $f9\n"
                     "mfc1       $10, $f10\n"
                     "mfc1       $11, $f11\n"
                     "sh         $8, 0x0(%2)\n"
                     "sh         $9, 0x2(%2)\n"
                     "sh         $10, 0x4(%2)\n"
                     "sh         $11, 0x6(%2)\n"
                     "addi       %2, %2, 0x8\n"
                     "bgtzl      %0, 2b\n"
                     "nop\n"
                     ".set pop\n"
                     : "+r"(frames), "+r"(psrc), "+r"(pdst)
                     :
                     : "$8", "$9", "$10", "$11", "$15", "$f8", "$f9", "$f10", "$f11", "$f16", "$f17", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("_Unknown/tu_002E3A5C", func_002E3B2C);
#ifdef SKIP_ASM
// Turns the mix buffer into 16-bit samples: shifts out the 7 fraction bits and clamps, 16 frames a pass.
void func_002E3B2C(int frames, int* psrc, short* pdst)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "addi       $8, $0, -0x8000\n"
                     "addi       $9, $0, 0x7FFF\n"
                     "pextlw     $8, $8, $8\n"
                     "pextlw     $9, $9, $9\n"
                     "pcpyld     $8, $8, $8\n"
                     "pcpyld     $9, $9, $9\n"
                     "1:\n"
                     "lq         $10, 0x0(%1)\n"
                     "addi       %0, %0, -0x10\n"
                     "lq         $11, 0x10(%1)\n"
                     "psraw      $10, $10, 7\n"
                     "lq         $12, 0x20(%1)\n"
                     "psraw      $11, $11, 7\n"
                     "pminw      $10, $10, $9\n"
                     "lq         $13, 0x30(%1)\n"
                     "psraw      $12, $12, 7\n"
                     "pminw      $11, $11, $9\n"
                     "pmaxw      $10, $10, $8\n"
                     "psraw      $13, $13, 7\n"
                     "pminw      $12, $12, $9\n"
                     "pmaxw      $11, $11, $8\n"
                     "pminw      $13, $13, $9\n"
                     "ppach      $14, $11, $10\n"
                     "pmaxw      $12, $12, $8\n"
                     "pmaxw      $13, $13, $8\n"
                     "sq         $14, 0x0(%2)\n"
                     "ppach      $15, $13, $12\n"
                     "sq         $15, 0x10(%2)\n"
                     "addi       %1, %1, 0x40\n"
                     "addi       %2, %2, 0x20\n"
                     "bgtzl      %0, 1b\n"
                     "nop\n"
                     ".set pop\n"
                     : "+r"(frames), "+r"(psrc), "+r"(pdst)
                     :
                     : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
#endif

INCLUDE_ASM("_Unknown/tu_002E3A5C", func_002E3BB0);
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

INCLUDE_ASM("_Unknown/tu_002E3A5C", SFILTER_lpfRC);
#ifdef SKIP_ASM
// The low-pass filter's process function.
int SFILTER_lpfRC(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    LPFRCSTATE* plps = (LPFRCSTATE*)pstate;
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

INCLUDE_ASM("_Unknown/tu_002E3A5C", SFILTER_modifyLPFRC);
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

INCLUDE_ASM("_Unknown/tu_002E3A5C", SFILTER_createLPFRC);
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

INCLUDE_ASM("_Unknown/tu_002E3A5C", SNDI_fir8);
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

INCLUDE_ASM("_Unknown/tu_002E3A5C", SFILTER_createHPFFIR8);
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
