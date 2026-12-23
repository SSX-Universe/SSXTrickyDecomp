#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/spktctoh", SNDPKTPLAYI_voicetopackethandle__Fi);
#ifdef SKIP_ASM
// 84.2%, see doc/problematic_functions.md
// Returns the packet player channel whose sound is the given voice, -1 if none.
int SNDPKTPLAYI_voicetopackethandle(int voice)
{
    for (int i = 0; i < D_00350FB8.sso.set.maxstreams; i++) {
        if (D_00358C38[i] != 0 && SNDVOICEI_get(D_00358C38[i]->shandle) == voice) {
            return i;
        }
    }
    return -1;
}
#endif
