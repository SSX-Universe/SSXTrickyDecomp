#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/spktctoh", SNDPKTPLAYI_voicetopackethandle__Fi);
#ifdef SKIP_ASM
// Returns the packet player channel whose sound is the given voice, -1 if none.
int SNDPKTPLAYI_voicetopackethandle(int voice)
{
    for (int i = 0; i < sndgs.sso.set.maxstreams; i++) {
        if (sndpps[i] != 0 && SNDVOICEI_get(sndpps[i]->shandle) == voice) {
            return i;
        }
    }
    return -1;
}
#endif
