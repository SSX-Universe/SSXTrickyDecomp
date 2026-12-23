#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/srelease", SNDrelease);
#ifdef SKIP_ASM
// 91.1%, see doc/problematic_functions.md
// Releases a sound: moves each of its voices into the release part of its volume envelope (a voice with no release
// segment is stopped). Returns the voice found, negative when the sound is gone.
int SNDrelease(int handle)
{
    int key;
    int voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key) != 0) {
            SoundChannel* channel = &D_00350FB8.chan[key];
            signed char next = channel->releaseenvelope;
            if (next < 0) {
                SNDPLATFORM_stop(key);
            } else if (channel->curenvelope < next) {
                int duration;
                channel->curenvelope = (unsigned char)channel->releaseenvelope;
                duration = channel->paenvelope[next].duration;
                channel->envduration = duration;
                channel->envpertick = ((channel->paenvelope[next].targetvol << 16) - channel->envvol) / duration;
            }
        }
    }
    return voice;
}
#endif
