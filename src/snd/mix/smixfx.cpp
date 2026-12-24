#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/mix/smixfx", func_002E0C10);
#ifdef SKIP_ASM
// Clears the effect send.
void func_002E0C10(void)
{
    sndfx.idle = 2000;
    memset(sndfx.bus[0], 0, sizeof(sndfx.bus[0]));
}
#endif

INCLUDE_ASM("snd/mix/smixfx", func_002E0C40);
#ifdef SKIP_ASM
// Adds a voice's frames to the effect send.
void func_002E0C40(SNDMIXVOICE* psmv, int frames, short* psrc, int offset)
{
    if (psmv->Unknown08 != 0) {
        sndmix.mix(frames, psmv->Unknown08, psrc, &sndfx.bus[0][offset]);
        sndfx.idle = 0;
    }
}
#endif

INCLUDE_ASM("snd/mix/smixfx", func_002E0C90);
#ifdef SKIP_ASM
// Runs the effect send through the delay lines and adds the result to the outputs; after 2000 slices without input it
// does nothing.
void func_002E0C90(int frames)
{
    int stage;
    int i;
    int line;
    int left;
    int n;
    int* psrc;
    int* pdst;
    SNDFXDELAY* pdelay;

    if (sndmix.Unknown1C != 0) {
        SNDI_memcpy(sndmix.Unknown1C, sndfx.bus[0], frames * 4);
        memset(sndfx.bus[0], 0, frames * 4);
        return;
    }
    line = 0;
    sndfx.idle++;
    pdst = sndfx.bus[0];
    psrc = sndfx.bus[0];
    if (sndfx.idle >= 2000) {
        return;
    }
    for (stage = 0; stage < 3; stage++) {
        for (i = 0; i < sndfxnumdelays[stage]; line++, i++) {
            if (stage == 1) {
                if (i == 0) {
                    pdst = sndfx.bus[1];
                } else if (i == 1) {
                    psrc = sndfx.bus[1];
                }
            } else if (stage == 2) {
                if (i == 0) {
                    psrc = sndfx.bus[0];
                    pdst = sndfx.bus[2];
                } else if (i == 1) {
                    psrc = sndfx.bus[2];
                }
            }
            pdelay = &sndfxdelaylines[line];
            left = frames;
            while (left > 0) {
                if (pdelay->Unknown00 <= 0) {
                    pdelay->Unknown00 = pdelay->size;
                }
                if (pdelay->Unknown04 <= 0) {
                    pdelay->Unknown04 = pdelay->size;
                }
                n = left;
                if (pdelay->Unknown00 < n) {
                    n = pdelay->Unknown00;
                }
                if (pdelay->Unknown04 < n) {
                    n = pdelay->Unknown04;
                }
                func_002E4F98(pdelay, n, psrc + (frames - left), pdst + (frames - left));
                left -= n;
                pdelay->Unknown00 -= n;
                pdelay->Unknown04 -= n;
            }
        }
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        if (i == 5) {
            continue;
        }
        if ((i & 1) && sndfxnumdelays[1] != 0) {
            if (sndmix.mc.Unknown4 != 0) {
                func_002E4F18(frames, sndfx.bus[2], sndmix.pmixbuf[i]);
            } else {
                SNDI_memcpy(sndmix.pmixbuf[i], sndfx.bus[2], frames * 4);
            }
        } else if (sndfxnumdelays[2] != 0) {
            if (sndmix.mc.Unknown4 != 0) {
                func_002E4F18(frames, sndfx.bus[1], sndmix.pmixbuf[i]);
            } else {
                SNDI_memcpy(sndmix.pmixbuf[i], sndfx.bus[1], frames * 4);
            }
        } else {
            if (sndmix.mc.Unknown4 != 0) {
                func_002E4F18(frames, sndfx.bus[0], sndmix.pmixbuf[i]);
            } else {
                SNDI_memcpy(sndmix.pmixbuf[i], sndfx.bus[0], frames * 4);
            }
        }
    }
    memset(sndfx.bus[0], 0, frames * 4);
}
#endif

INCLUDE_ASM("snd/mix/smixfx", MIX_setfxdest);
#ifdef SKIP_ASM
// Has the effect send copied to a buffer in place of running the delay lines.
void MIX_setfxdest(int* pbuf)
{
    sndmix.Unknown1C = pbuf;
}
#endif

INCLUDE_ASM("snd/mix/smixfx", func_002E1000);
#ifdef SKIP_ASM
// Sets the effect send's level of a voice.
void func_002E1000(int voice, int level)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    psmv->Unknown04 = level;
    func_002E00E0(psmv);
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sndmix.h"

SNDFXSTATE sndfx __attribute__((aligned(64))) = { { { 0 } } };
// Nothing refers to these: the rest of the piece.
int D_0035A6C8[14] = { 0 };
