#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/suplf", SFILTER_unpacklf);
#ifdef SKIP_ASM
// 87.0%, see doc/problematic_functions.md
// Reads looped 16-bit PCM.
int SFILTER_unpacklf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKLFSTATE* pups = (UNPACKLFSTATE*)pstate;
    int frames;

    while (framestoup > 0) {
        frames = pups->sustainend - pups->curframe + 1;
        if (framestoup < frames) {
            frames = framestoup;
        }
        if (pups->bits16 != 0) {
            func_002DECAC(pdst, pups->psample + pups->curframe, frames * 2);
        }
        pdst += frames;
        pups->curframe += frames;
        framestoup -= frames;
        if (pups->curframe > pups->sustainend) {
            pups->curframe = pups->sustainstart;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/suplf", SFILTER_unpacklfinit);
#ifdef SKIP_ASM
// 33.8%, see doc/problematic_functions.md
void SFILTER_unpacklfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKLFSTATE* pups = (UNPACKLFSTATE*)pstate;

    pups->sfn.filterfn = SFILTER_unpacklf;
    pups->psample = (short*)pupip->psample;
    pups->curframe = 0;
    pups->sustainstart = pupip->sustainstart;
    pups->sustainend = pupip->sustainend;
    pups->bits16 = pupip->bits16;
    pupip->unpackgetframe = SFILTER_unpacklfgetframe;
}
#endif
