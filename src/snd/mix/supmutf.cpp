#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtf);
#ifdef SKIP_ASM
// Decodes MicroTalk speech, clearing what lies past the end of the sample; -1 once it has ended.
int SFILTER_unpackmtf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKMTFSTATE* pups = static_cast<UNPACKMTFSTATE*>(pstate);
    int silent;
    int frames;

    if (pups->curframe >= pups->totalframes) {
        return -1;
    }
    pups->curframe += framestoup;
    silent = pups->curframe - pups->totalframes;
    if (silent <= 0) {
        silent = 0;
    } else {
        framestoup -= silent;
    }
    frames = pups->bufframes;
    if (framestoup < frames) {
        frames = framestoup;
    }
    framestoup -= frames;
    pups->ft16s.sfn.filterfn(&pups->ft16s, frames,
                             reinterpret_cast<short*>(&pups->mutstate.data[MICROTALK_FRAMES - pups->bufframes]), pdst, 0);
    pdst += frames;
    pups->bufframes -= frames;
    while (framestoup > 0) {
        Snd::decodemut(&pups->mutstate);
        pups->bufframes = MICROTALK_FRAMES;
        frames = pups->bufframes;
        if (framestoup < frames) {
            frames = framestoup;
        }
        framestoup -= frames;
        pups->ft16s.sfn.filterfn(&pups->ft16s, frames, reinterpret_cast<short*>(pups->mutstate.data), pdst, 0);
        pdst += frames;
        pups->bufframes -= frames;
    }
    while (silent > 0) {
        *pdst++ = 0;
        silent--;
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtfinit);
#ifdef SKIP_ASM
void SFILTER_unpackmtfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKMTFSTATE* pups = static_cast<UNPACKMTFSTATE*>(pstate);

    Snd::initmut(static_cast<unsigned char*>(pupip->psample), &pups->mutstate);
    pups->sfn.filterfn = SFILTER_unpackmtf;
    pups->totalframes = pupip->totalframes;
    pups->bufframes = 0;
    pups->curframe = 0;
    pupip->unpackgetframe = SFILTER_unpackgetframemtf;
    pups->ft16s.sfn.pfnnext = 0;
    SFILTER_ft16init(&pups->ft16s);
}
#endif
