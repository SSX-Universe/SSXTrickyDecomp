#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtpf);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
// Decodes MicroTalk speech from the packet player, fetching the next packet when the current one runs out. Without a
// packet the rest is cleared once anything played. Returns the frames produced since the last report.
int SFILTER_unpackmtpf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKMTPFSTATE* pups = (UNPACKMTPFSTATE*)pstate;
    int continuation;
    unsigned char* psample;
    int frames;

    if (pups->prevframesunpacked != 0) {
        SNDPKTPLAYI_freeframes(pups->packetinstancehandle, pups->samplechan, pups->prevframesunpacked);
        pups->prevframesunpacked = 0;
    }
    while (framestoup > 0) {
        if (pups->curframe >= pups->totalframes) {
            psample = (unsigned char*)SNDPKTPLAYI_get(pups->packetinstancehandle, pups->samplechan, &pups->totalframes,
                                                      &continuation);
            pups->psample = psample;
            pups->curframe = 0;
            if (psample == 0) {
                if (pups->prevframesunpacked != 0) {
                    libc__unoptimized_memset(pdst, 0, framestoup * 2);
                }
                pups->totalframes = 0;
                return pups->prevframesunpacked;
            }
            if (psample[0] != 0) {
                pups->bufframes = 0;
                Snd::initmut(psample + 1, &pups->mutstate);
            } else {
                pups->mutstate.shiftreg = psample[1];
                pups->mutstate.bitcount = 8;
                pups->mutstate.dataptr = psample + 2;
            }
        }
        if (pups->bufframes == 0) {
            Snd::decodemut(&pups->mutstate);
            pups->bufframes = 432;
        }
        frames = pups->totalframes - pups->curframe;
        if (framestoup < frames) {
            frames = framestoup;
        }
        if (pups->bufframes < frames) {
            frames = pups->bufframes;
        }
        pups->ft16s.sfn.filterfn(&pups->ft16s, frames, (short*)&pups->mutstate.data[432 - pups->bufframes], pdst, 0);
        framestoup -= frames;
        pdst += frames;
        pups->curframe += frames;
        pups->bufframes -= frames;
        pups->prevframesunpacked += frames;
    }
    return pups->prevframesunpacked;
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtpfinit);
#ifdef SKIP_ASM
// 66.7%, see doc/problematic_functions.md
void SFILTER_unpackmtpfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKMTPFSTATE* pups = (UNPACKMTPFSTATE*)pstate;

    pups->sfn.filterfn = SFILTER_unpackmtpf;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->psample = 0;
    pups->totalframes = 0;
    pups->curframe = 0;
    pups->bufframes = 0;
    pups->prevframesunpacked = 0;
    pups->ft16s.sfn.pfnnext = 0;
    SFILTER_ft16init(&pups->ft16s);
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackfgetframe);
#ifdef SKIP_ASM
int SFILTER_unpackfgetframe(void* state)
{
    return static_cast<UNPACKFSTATE*>(state)->curframe;
}
#endif
