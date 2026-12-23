#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackf);
#ifdef SKIP_ASM
// 88.4%, see doc/problematic_functions.md
// Reads 16-bit PCM, clearing what lies past the end of the sample; -1 once it has ended.
int SFILTER_unpackf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKFSTATE* pups = (UNPACKFSTATE*)pstate;
    unsigned int curframe = pups->curframe;
    int frames;

    if (curframe >= pups->totalframes) {
        return -1;
    }
    pups->curframe = curframe + framestoup;
    if (pups->curframe < pups->totalframes) {
        if (pups->bits16 != 0) {
            func_002DECAC(pdst, pups->psample + curframe, framestoup * 2);
        }
    } else {
        frames = pups->totalframes - curframe;
        if (pups->bits16 != 0) {
            func_002DECAC(pdst, pups->psample + curframe, frames * 2);
        }
        libc__unoptimized_memset(pdst + frames, 0, (framestoup - frames) * 2);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackfinit);
#ifdef SKIP_ASM
// 47.5%, see doc/problematic_functions.md
void SFILTER_unpackfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKFSTATE* pups = (UNPACKFSTATE*)pstate;

    pups->sfn.filterfn = SFILTER_unpackf;
    pups->psample = (short*)pupip->psample;
    pups->curframe = 0;
    pups->totalframes = pupip->totalframes;
    pups->bits16 = pupip->bits16;
    pupip->unpackgetframe = SFILTER_unpackfgetframe;
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpacklfgetframe);
#ifdef SKIP_ASM
int SFILTER_unpacklfgetframe(void* pstate)
{
    return ((UNPACKLFSTATE*)pstate)->curframe;
}
#endif
