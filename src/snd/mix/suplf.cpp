#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/mix/suplf", SFILTER_unpacklf);
#ifdef SKIP_ASM
// Reads 16-bit PCM, going back to the start of the sustain loop at its end; it never ends by itself.
int SFILTER_unpacklf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKLFSTATE* pups = static_cast<UNPACKLFSTATE*>(pstate);
    int frames;

    while (framestoup > 0) {
        frames = pups->sustainend - pups->curframe + 1;
        if (framestoup < frames) {
            frames = framestoup;
        }
        if (pups->bits16 != 0) {
            SNDI_memcpy(pdst, pups->psample + pups->curframe, frames * sizeof(short));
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
void SFILTER_unpacklfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKLFSTATE* pups = static_cast<UNPACKLFSTATE*>(pstate);

    pups->sfn.filterfn = SFILTER_unpacklf;
    pups->psample = static_cast<short*>(pupip->psample);
    pups->curframe = 0;
    pups->sustainstart = pupip->sustainstart;
    pups->sustainend = pupip->sustainend;
    pups->bits16 = pupip->bits16;
    pupip->unpackgetframe = SFILTER_unpacklfgetframe;
}
#endif
