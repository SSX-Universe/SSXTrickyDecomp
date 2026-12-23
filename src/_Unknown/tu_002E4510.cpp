#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("_Unknown/tu_002E4510", func_002E4510);

INCLUDE_ASM("_Unknown/tu_002E4510", func_002E45A0);
#ifdef SKIP_ASM
// 0.0%, see doc/problematic_functions.md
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
// 88.7%, see doc/problematic_functions.md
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
// 95.0%, see doc/problematic_functions.md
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

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("_Unknown/tu_002E4510", MIXI_mixscaled);
