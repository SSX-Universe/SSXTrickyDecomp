#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/mix/suppf", SFILTER_unpackpf);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
// Reads 16-bit PCM from the packet player. First reports the frames played since the last call, then fills the output a
// packet at a time. Without a packet the rest is cleared once anything played. Returns the frames produced since the
// report.
int SFILTER_unpackpf(void* pstate, int framestoup, short* psrc, short* pdst, int requester)
{
    UNPACKPFSTATE* pups = (UNPACKPFSTATE*)pstate;
    int totalframes;
    int continuation;
    int maxframes;

    if (pups->prevframesunpacked != 0) {
        SNDPKTPLAYI_freeframes(pups->packetinstancehandle, pups->samplechan, pups->prevframesunpacked);
        pups->prevframesunpacked = 0;
    }
    while (framestoup > 0) {
        if (pups->curframe >= pups->totalframes) {
            pups->psample = (short*)SNDPKTPLAYI_get(pups->packetinstancehandle, pups->samplechan, &totalframes,
                                                    &continuation);
            if (pups->psample == 0) {
                if (pups->prevframesunpacked != 0) {
                    libc__unoptimized_memset(pdst, 0, framestoup * 2);
                }
                return pups->prevframesunpacked;
            }
            pups->curframe = 0;
            pups->totalframes = totalframes;
        }
        maxframes = pups->totalframes - pups->curframe;
        if (framestoup < maxframes) {
            maxframes = framestoup;
        }
        if (pups->bits16 != 0) {
            func_002DECAC(pdst, pups->psample + pups->curframe, maxframes * 2);
        }
        pdst += maxframes;
        framestoup -= maxframes;
        pups->curframe += maxframes;
        pups->prevframesunpacked += maxframes;
    }
    return pups->prevframesunpacked;
}
#endif

INCLUDE_ASM("snd/mix/suppf", SFILTER_unpackpfinit);
#ifdef SKIP_ASM
// 68.7%, see doc/problematic_functions.md
void SFILTER_unpackpfinit(void* pstate, UNPACKINITPARAMS* pupip)
{
    UNPACKPFSTATE* pups = (UNPACKPFSTATE*)pstate;

    pups->sfn.filterfn = SFILTER_unpackpf;
    pups->packetinstancehandle = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(pupip->voice));
    pups->samplechan = SNDDRV_getsamplechan(pupip->voice);
    pups->totalframes = -1;
    pups->psample = 0;
    pups->curframe = 0;
    pups->bits16 = pupip->bits16;
    pups->prevframesunpacked = 0;
}
#endif
