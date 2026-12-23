#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/slib", iSNDcalcvol__Fi);
#ifdef SKIP_ASM
// 86.2%, see doc/problematic_functions.md
// A channel's volume: the patch, programmed, envelope and master volumes, then the volume LFO and the volume table.
void iSNDcalcvol(int channel)
{
    SoundChannel* chan = &D_00350FB8.chan[channel];

    chan->finalvol = chan->builtinvol * (chan->programmedVol >> 16) * (chan->envvol >> 16) * D_00350FB8.mastervol /
                     (127 * 127 * 127);
    if (chan->pvollfo != 0) {
        chan->finalvol = chan->finalvol * chan->pvollfo[chan->curvollfoentry] / 127;
    }
    if (chan->pvoltable != 0) {
        chan->finalvol = chan->pvoltable[chan->finalvol];
    }
}
#endif
