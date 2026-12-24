#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd.h"
#include "snd_internal.h"
#include "string.h"

// Descriptive name: the slices without input after which the effect has died away and stops running.
#define FX_IDLESLICES 2000
#endif

INCLUDE_ASM("snd/mix/smixfx", MIXI_clearfx);
#ifdef SKIP_ASM
// Clears the effect send.
void MIXI_clearfx(void)
{
    sndfx.idle = FX_IDLESLICES;
    memset(sndfx.bus[0], 0, sizeof(sndfx.bus[0]));
}
#endif

INCLUDE_ASM("snd/mix/smixfx", MIXI_fxsend);
#ifdef SKIP_ASM
// Adds a voice's frames to the effect send.
void MIXI_fxsend(SNDMIXVOICE* psmv, int frames, short* psrc, int offset)
{
    if (psmv->wetbusgain != 0) {
        sndmix.mix(frames, psmv->wetbusgain, psrc, &sndfx.bus[0][offset]);
        sndfx.idle = 0;
    }
}
#endif

INCLUDE_ASM("snd/mix/smixfx", MIXI_fxadd);
#ifdef SKIP_ASM
// Runs the effect send through the delay lines and adds the result to the outputs, until no voice has sent anything for
// FX_IDLESLICES slices. The delay lines of stage 0 work on the send in place, one after the other. Those of stage 1 turn
// it into the effect of the even outputs, those of stage 2 into that of the odd ones.
void MIXI_fxadd(int frames)
{
    int stage;
    int i;
    int line;
    int left;
    int n;
    int* psrc;
    int* pdst;
    SNDFXDELAY* pdelay;

    if (sndmix.pfxdest != 0) {
        SNDI_memcpy(sndmix.pfxdest, sndfx.bus[0], frames * sizeof(int));
        memset(sndfx.bus[0], 0, frames * sizeof(int));
        return;
    }
    line = 0;
    sndfx.idle++;
    pdst = sndfx.bus[0];
    psrc = sndfx.bus[0];
    if (sndfx.idle >= FX_IDLESLICES) {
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
                if (pdelay->writepos <= 0) {
                    pdelay->writepos = pdelay->size;
                }
                if (pdelay->readpos <= 0) {
                    pdelay->readpos = pdelay->size;
                }
                n = left;
                if (pdelay->writepos < n) {
                    n = pdelay->writepos;
                }
                if (pdelay->readpos < n) {
                    n = pdelay->readpos;
                }
                MIXI_rundelay(pdelay, n, psrc + (frames - left), pdst + (frames - left));
                left -= n;
                pdelay->writepos -= n;
                pdelay->readpos -= n;
            }
        }
    }
    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        if (i == 5) {
            continue;
        }
        if ((i & 1) && sndfxnumdelays[1] != 0) {
            if (sndmix.mc.numvoices != 0) {
                MIXI_addbuffer(frames, sndfx.bus[2], sndmix.pmixbuf[i]);
            } else {
                SNDI_memcpy(sndmix.pmixbuf[i], sndfx.bus[2], frames * sizeof(int));
            }
        } else if (sndfxnumdelays[2] != 0) {
            if (sndmix.mc.numvoices != 0) {
                MIXI_addbuffer(frames, sndfx.bus[1], sndmix.pmixbuf[i]);
            } else {
                SNDI_memcpy(sndmix.pmixbuf[i], sndfx.bus[1], frames * sizeof(int));
            }
        } else {
            if (sndmix.mc.numvoices != 0) {
                MIXI_addbuffer(frames, sndfx.bus[0], sndmix.pmixbuf[i]);
            } else {
                SNDI_memcpy(sndmix.pmixbuf[i], sndfx.bus[0], frames * sizeof(int));
            }
        }
    }
    memset(sndfx.bus[0], 0, frames * sizeof(int));
}
#endif

INCLUDE_ASM("snd/mix/smixfx", MIX_setfxdest);
#ifdef SKIP_ASM
// Has the effect send copied to a buffer in place of running the delay lines.
void MIX_setfxdest(int* pbuf)
{
    sndmix.pfxdest = pbuf;
}
#endif

INCLUDE_ASM("snd/mix/smixfx", MIX_setfxlevel);
#ifdef SKIP_ASM
// Sets how much of a voice goes to the effect.
void MIX_setfxlevel(int voice, int level)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    psmv->fxlevel = level;
    MIXI_calcwetgain(psmv);
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sndmix.h"

SNDFXSTATE sndfx __attribute__((aligned(64))) = { { { 0 } } };
// Nothing refers to these: the rest of the piece.
int D_0035A6C8[14] = { 0 };
