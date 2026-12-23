#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("_Unknown/tu_002E4510", func_002E4510);
#ifdef SKIP_ASM
// Resamples by taking the nearest earlier sample, four frames a pass.
void func_002E4510(RSFSTATE* prss, int frames, short* psrc, short* pdst)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "sll        %0, %0, 1\n"
                     "lw         $24, 0x24(%2)\n"
                     "lw         $8, 0x14(%2)\n"
                     "add        %0, %0, %1\n"
                     "lw         $9, 0x18(%2)\n"
                     "lw         $10, 0x1C(%2)\n"
                     "lw         $11, 0x20(%2)\n"
                     "1:\n"
                     "addu       $13, $24, $8\n"
                     "addu       $14, $24, $9\n"
                     "addu       $15, $24, $10\n"
                     "srl        $12, $24, 16\n"
                     "srl        $13, $13, 16\n"
                     "srl        $14, $14, 16\n"
                     "srl        $15, $15, 16\n"
                     "sll        $12, $12, 1\n"
                     "sll        $13, $13, 1\n"
                     "sll        $14, $14, 1\n"
                     "sll        $15, $15, 1\n"
                     "addu       $12, $12, %3\n"
                     "addu       $13, $13, %3\n"
                     "addu       $14, $14, %3\n"
                     "addu       $15, $15, %3\n"
                     "lhu        $12, 0x0($12)\n"
                     "addiu      %1, %1, 0x8\n"
                     "lhu        $13, 0x0($13)\n"
                     "lhu        $14, 0x0($14)\n"
                     "lhu        $15, 0x0($15)\n"
                     "addu       $24, $24, $11\n"
                     "sh         $12, -0x8(%1)\n"
                     "sh         $13, -0x6(%1)\n"
                     "sh         $14, -0x4(%1)\n"
                     "bne        %1, %0, 1b\n"
                     "sh         $15, -0x2(%1)\n"
                     "sw         $24, 0x24(%2)\n"
                     ".set pop\n"
                     : "+r"(frames), "+r"(pdst)
                     : "r"(prss), "r"(psrc)
                     : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "memory");
}
#endif

INCLUDE_ASM("_Unknown/tu_002E4510", func_002E45A0);
#ifdef SKIP_ASM
// 84.8%, see doc/problematic_functions.md
// Resamples with linear interpolation, four frames a pass.
void func_002E45A0(RSFSTATE* prss, int frames, short* psrc, short* pdst)
{
    int i;
    unsigned int pos0;
    unsigned int pos1;
    unsigned int pos2;
    unsigned int pos3;
    unsigned int frac0;
    unsigned int frac1;
    unsigned int frac2;
    unsigned int frac3;
    int index0;
    int index1;
    int index2;
    int index3;
    int delta0;
    int delta1;
    int delta2;
    int delta3;

    for (i = 0; i < frames; i += 4) {
        pos0 = prss->acc16_16;
        frac0 = pos0 & 0xFFFF;
        index0 = pos0 >> 16;
        pos1 = prss->acc16_16 + prss->incr16_16;
        frac1 = pos1 & 0xFFFF;
        index1 = pos1 >> 16;
        pos2 = prss->acc16_16 + prss->incr16_16x2;
        frac2 = pos2 & 0xFFFF;
        index2 = pos2 >> 16;
        pos3 = prss->acc16_16 + prss->incr16_16x3;
        frac3 = pos3 & 0xFFFF;
        index3 = pos3 >> 16;
        delta0 = psrc[index0 + 1] - psrc[index0];
        delta1 = psrc[index1 + 1] - psrc[index1];
        delta2 = psrc[index2 + 1] - psrc[index2];
        delta3 = psrc[index3 + 1] - psrc[index3];
        pdst[i] = psrc[index0] + (delta0 * frac0 >> 16);
        pdst[i + 1] = psrc[index1] + (delta1 * frac1 >> 16);
        pdst[i + 2] = psrc[index2] + (delta2 * frac2 >> 16);
        pdst[i + 3] = psrc[index3] + (delta3 * frac3 >> 16);
        prss->acc16_16 += prss->incr16_16x4;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002E4510", SFILTER_rsfsetpitch);
#ifdef SKIP_ASM
void SFILTER_rsfsetpitch(RSFSTATE* prss, int incrementor)
{
    prss->incr16_16 = incrementor;
    prss->incr16_16x2 = incrementor * 2;
    prss->incr16_16x3 = incrementor + incrementor * 2;
    prss->incr16_16x4 = incrementor * 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E4510", SFILTER_rsf);
#ifdef SKIP_ASM
// Produces frames samples into pdst, resampling the source when the step is not 1.0; psrc is scratch for the input.
// Returns frames, or what the source returned when it had nothing.
int SFILTER_rsf(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    RSFSTATE* prss = (RSFSTATE*)pstate;
    short* psample = psrc;
    short* pout = pdst;
    int result = 1;
    int need = frames;
    int i;

    if (prss->incr16_16 == 0x10000) {
        if (!prss->firstdone) {
            need += prss->numhistory - prss->centersample;
        } else {
            for (i = 0; i < prss->numhistory - prss->centersample; i++) {
                pdst[i] = prss->history[i + prss->centersample];
            }
            pout = pdst + (prss->numhistory - prss->centersample);
        }
        if (prss->sfn.pfnnext != 0) {
            result = prss->sfn.pfnnext->filterfn(prss->sfn.pfnnext, need, psrc, pout, prss->sfn.requester);
        }
        if (result <= 0) {
            prss->firstdone = 1;
            for (i = 0; i < prss->numhistory; i++) {
                prss->history[i] = 0;
            }
            return result;
        }
        if (!prss->firstdone) {
            prss->firstdone = 1;
            for (i = 0; i < prss->numhistory; i++) {
                prss->history[i] = pout[frames + i - prss->centersample];
            }
        } else {
            for (i = 0; i < prss->numhistory; i++) {
                prss->history[i] = pout[frames + i - prss->numhistory];
            }
        }
        return frames;
    }

    need = (unsigned int)(prss->incr16_16 * frames + prss->acc16_16) >> 16;
    if (!prss->firstdone) {
        need += prss->numhistory - prss->centersample;
        for (i = 0; i < prss->centersample; i++) {
            *psample++ = 0;
        }
    } else {
        for (i = 0; i < prss->numhistory; i++) {
            psample[i] = prss->history[i];
        }
        psample = psrc + prss->numhistory;
    }
    if (need > 0 && prss->sfn.pfnnext != 0) {
        result = prss->sfn.pfnnext->filterfn(prss->sfn.pfnnext, need, pdst, psample, prss->sfn.requester);
        if (result <= 0) {
            prss->firstdone = 1;
            for (i = 0; i < prss->numhistory; i++) {
                prss->history[i] = 0;
            }
            return result;
        }
    }
    if (prss->firstdone) {
        psample -= prss->numhistory - prss->centersample;
    } else {
        prss->firstdone = 1;
    }
    prss->resample(prss, frames, psample, pdst);
    for (i = 0; i < prss->numhistory; i++) {
        prss->history[i] = psample[(prss->acc16_16 >> 16) + i - prss->centersample];
    }
    prss->acc16_16 &= 0xFFFF;
    return frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E4510", SFILTER_rsfinit);
#ifdef SKIP_ASM
// Sets up a resampler: method 1 interpolates, any other takes the nearest sample. cpu is unused.
void SFILTER_rsfinit(RSFSTATE* prss, int cpu, int method)
{
    int i;

    prss->sfn.filterfn = SFILTER_rsf;
    prss->sfn.restorefn = 0;
    prss->acc16_16 = 0;
    prss->firstdone = 0;
    if (method == 1) {
        prss->numhistory = 2;
        prss->centersample = 0;
        prss->resample = func_002E45A0;
    } else {
        prss->numhistory = 1;
        prss->centersample = 0;
        prss->resample = func_002E4510;
    }
    for (i = 0; i < prss->numhistory; i++) {
        prss->history[i] = 0;
    }
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("_Unknown/tu_002E4510", MIXI_mixscaled);
#ifdef SKIP_ASM
// Adds a voice's samples, times the gain, to a mix buffer: one at a time until both sides are aligned, then 16 a pass.
void MIXI_mixscaled(int frames, int gain, short* psrc, int* pdst)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "sra        $8, %3, 8\n"
                     "andi       %0, %0, 0xFFFF\n"
                     "pextlh     $8, $8, $8\n"
                     "pextlw     $8, $8, $8\n"
                     "pcpyld     $8, $8, $8\n"
                     "1:\n"
                     "andi       $10, %0, 0xF\n"
                     "blez       $10, 3f\n"
                     "nop\n"
                     "2:\n"
                     "lh         $9, 0x0(%1)\n"
                     "lw         $11, 0x0(%2)\n"
                     "pmtlo      $11\n"
                     "pmaddh     $10, $9, $8\n"
                     "sw         $10, 0x0(%2)\n"
                     "addi       %1, %1, 0x2\n"
                     "addi       %2, %2, 0x4\n"
                     "addiu      %0, %0, -0x1\n"
                     "blez       %0, 5f\n"
                     "nop\n"
                     "j          1b\n"
                     "nop\n"
                     "3:\n"
                     "andi       $10, %1, 0xF\n"
                     "bgtz       $10, 2b\n"
                     "nop\n"
                     "andi       $10, %2, 0xF\n"
                     "bgtz       $10, 2b\n"
                     "nop\n"
                     "4:\n"
                     "lq         $9, 0x0(%1)\n"
                     "lq         $13, 0x10(%1)\n"
                     "pexcw      $9, $9\n"
                     "pexcw      $13, $13\n"
                     "lq         $11, 0x0(%2)\n"
                     "lq         $12, 0x10(%2)\n"
                     "pmtlo      $11\n"
                     "pmthi      $12\n"
                     "pmaddh     $10, $9, $8\n"
                     "lq         $14, 0x20(%2)\n"
                     "lq         $15, 0x30(%2)\n"
                     "pmflo      $11\n"
                     "pmfhi      $12\n"
                     "pmtlo      $14\n"
                     "pmthi      $15\n"
                     "pmaddh     $10, $13, $8\n"
                     "sq         $11, 0x0(%2)\n"
                     "sq         $12, 0x10(%2)\n"
                     "pmflo      $14\n"
                     "pmfhi      $15\n"
                     "sq         $14, 0x20(%2)\n"
                     "sq         $15, 0x30(%2)\n"
                     "addi       %0, %0, -0x10\n"
                     "addi       %1, %1, 0x20\n"
                     "addi       %2, %2, 0x40\n"
                     "bgtzl      %0, 4b\n"
                     "nop\n"
                     "5:\n"
                     ".set pop\n"
                     : "+r"(frames), "+r"(psrc), "+r"(pdst)
                     : "r"(gain)
                     : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "hi", "lo", "memory");
}
#endif
