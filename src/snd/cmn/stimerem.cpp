#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/stimerem", SNDtimeremaining);
#ifdef SKIP_ASM
// The longest time any channel of a sound still has to play, in 100ths of a second, or -7 when none can say.
int SNDtimeremaining(int handle)
{
    int result = -7;
    int voice = SNDVOICEI_get(handle);
    int key;

    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &sndgs.chan[key];
            int frame = chan->sustainend > 0 ? -7 : SNDPLATFORM_getcurframe(key);

            if (frame >= 0) {
                int time = static_cast<int>(chan->frames - frame) * 100 / chan->samplerate;

                if (chan->finalpitch > 16) {
                    time = ((time << 12) / chan->finalpitch << 12) / chan->timemult;
                } else {
                    time = 0x7FFFFFFF;
                }
                if (result < time) {
                    result = time;
                }
            }
        }
    }
    return result;
}
#endif
