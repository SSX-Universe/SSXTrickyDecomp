#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sclcptch", iSNDdetunetolinear__Fi);
#ifdef SKIP_ASM
// 76.1%, see doc/problematic_functions.md
int iSNDdetunetolinear(int detune)
{
    int pitch = 0x1000;
    int step;

    while (detune >= 1200) {
        detune -= 1200;
        pitch <<= 1;
    }
    while (detune <= -1200) {
        detune += 1200;
        pitch >>= 1;
    }
    step = (detune * 0x369D) >> 16;
    if (step <= -0x100) {
        step = -0xFF;
    }
    if (step < 0) {
        pitch = (pitch * (D_00351288[step + 0x100] + 0x100)) >> 9;
    } else {
        pitch = (pitch * (D_00351288[step] + 0x100)) >> 8;
    }
    return pitch;
}
#endif

INCLUDE_ASM("snd/cmn/sclcptch", iSNDcalcpitch__Fi);
#ifdef SKIP_ASM
// 93.0%, see doc/problematic_functions.md
// Works out a channel's pitch: the detune (the initial detune plus the pitch bend and the pitch LFO, each scaled by
// its range) becomes a linear pitch once and is cached in detunepitch; finalpitch is that times progpitch.
void iSNDcalcpitch(int key)
{
    SoundChannel* chan = &D_00350FB8.chan[key];

    if (chan->detunepitch == 0) {
        int detune = chan->initialdetune;

        if (chan->bendrange != 0) {
            signed char bend;

            if (chan->pbendtable != 0) {
                bend = chan->pbendtable[chan->pitchbend];
            } else {
                bend = chan->pitchbend;
            }
            detune += ((bend - 0x40) * chan->bendrange) >> 6;
        }
        if (chan->ppitchlfo != 0) {
            detune += ((chan->ppitchlfo[chan->curpitchlfoentry] - 0x40) * chan->pitchlfodepth) >> 6;
        }
        chan->detunepitch = iSNDdetunetolinear(detune);
    }
    chan->finalpitch = (chan->detunepitch * chan->progpitch) >> 12;
}
#endif
