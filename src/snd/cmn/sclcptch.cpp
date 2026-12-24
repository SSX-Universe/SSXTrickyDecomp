#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sclcptch", iSNDdetunetolinear__Fi);
#ifdef SKIP_ASM
// Turns a detune in cents, 1200 to the octave, into a pitch in 4.12 fixed point.
int iSNDdetunetolinear(int detune)
{
    int pitch = 0x1000; // 1.0
    int step;

    while (detune >= 1200) {
        detune -= 1200;
        pitch <<= 1;
    }
    while (detune <= -1200) {
        detune += 1200;
        pitch >>= 1;
    }
    step = (detune * 0x369D) >> 16; // 256 steps to 1200 cents
    if (step <= -256) {
        step = -255;
    }
    if (step < 0) {
        pitch = (pitch * (sndcents[step + 256] + 256)) >> 9;
    } else {
        pitch = (pitch * (sndcents[step] + 256)) >> 8;
    }
    return pitch;
}
#endif

INCLUDE_ASM("snd/cmn/sclcptch", iSNDcalcpitch__Fi);
#ifdef SKIP_ASM
// Works out a channel's pitch: the detune (the initial detune plus the pitch bend and the pitch LFO, each scaled by
// its range) becomes a linear pitch once and is cached in detunepitch; finalpitch is that times progpitch.
void iSNDcalcpitch(int key)
{
    CHANPUB* chan = &sndgs.chan[key];

    if (chan->detunepitch == 0) {
        int detune = chan->initialdetune;

        if (chan->bendrange != 0) {
            signed char bend;

            if (chan->pbendtable != 0) {
                bend = chan->pbendtable[chan->pitchbend];
            } else {
                bend = chan->pitchbend;
            }
            detune += ((bend - 64) * chan->bendrange) >> 6;
        }
        if (chan->ppitchlfo != 0) {
            detune += ((chan->ppitchlfo[chan->curpitchlfoentry] - 64) * chan->pitchlfodepth) >> 6;
        }
        chan->detunepitch = iSNDdetunetolinear(detune);
    }
    chan->finalpitch = (chan->detunepitch * chan->progpitch) >> 12;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The fractional semitone steps iSNDdetunetolinear scales by.
unsigned char sndcents[256] = {
    0, 1, 2, 2, 3, 4, 4, 5, 6, 7, 7, 8, 9, 9, 10, 11,
    12, 12, 13, 14, 14, 15, 16, 17, 17, 18, 19, 20, 20, 21, 22, 23,
    23, 24, 25, 26, 26, 27, 28, 29, 30, 30, 31, 32, 33, 33, 34, 35,
    36, 37, 37, 38, 39, 40, 41, 41, 42, 43, 44, 45, 45, 46, 47, 48,
    49, 50, 50, 51, 52, 53, 54, 55, 55, 56, 57, 58, 59, 60, 61, 61,
    62, 63, 64, 65, 66, 67, 67, 68, 69, 70, 71, 72, 73, 74, 75, 75,
    76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 86, 87, 88, 89, 90,
    91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106,
    107, 108, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 119, 120, 121, 122,
    123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138,
    139, 140, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 154, 155, 156,
    157, 158, 159, 160, 161, 163, 164, 165, 166, 167, 168, 169, 171, 172, 173, 174,
    175, 176, 178, 179, 180, 181, 182, 183, 185, 186, 187, 188, 189, 191, 192, 193,
    194, 196, 197, 198, 199, 200, 202, 203, 204, 205, 207, 208, 209, 210, 212, 213,
    214, 216, 217, 218, 219, 221, 222, 223, 225, 226, 227, 229, 230, 231, 232, 234,
    235, 236, 238, 239, 240, 242, 243, 245, 246, 247, 249, 250, 251, 253, 254, 255
};
