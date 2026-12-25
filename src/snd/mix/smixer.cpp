#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/mix/smixer", MIXI_calcwetgain);
#ifdef SKIP_ASM
// Works out the gain of a voice's effect send: its volume times its effect level, both 1.15 fixed point.
void MIXI_calcwetgain(SNDMIXVOICE* psmv)
{
    int gain = psmv->volprev * psmv->fxlevel;
    psmv->wetbusgain = (gain >> 15) + (gain >> 16);
}
#endif

INCLUDE_ASM("snd/mix/smixer", SNDMIXI_volramp);
#ifdef SKIP_ASM
// Plays the first frames (32 at most) of a mixer voice while ramping its gains to their new values: pulls them through
// the voice's filters; if none come the gains snap to their targets and 0 is returned.
int SNDMIXI_volramp(SNDMIXVOICE* psmv, int frames)
{
    int count;
    int i;
    int j;
    int step;
    int volstep;

    if (frames > 32) {
        count = 32;
    } else {
        count = frames;
    }
    if (psmv->filterhead->filterfn(psmv->filterhead, count, sndmix.ptempbuf[0], sndmix.ptempbuf[1], 0) <= 0) {
        psmv->volprev = psmv->vol;
        for (i = 0; i < sndmix.mc.numoutputs; i++) {
            psmv->drybusgainprev[i] = psmv->drybusgain[i];
        }
        return 0;
    }
    volstep = (psmv->vol - psmv->volprev) / count;
    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        step = (psmv->drybusgain[i] - psmv->drybusgainprev[i]) / count;
        for (j = 0; j < count; j++) {
            psmv->drybusgainprev[i] += step;
            sndmix.mix(1, psmv->drybusgainprev[i], sndmix.ptempbuf[1] + j, sndmix.pmixbuf[i] + j);
            if (i == sndmix.mc.numoutputs - 1) {
                psmv->volprev += volstep;
                MIXI_calcwetgain(psmv);
                if (sndmix.fxsend != 0) {
                    sndmix.fxsend(psmv, 1, sndmix.ptempbuf[1] + j, j);
                }
            }
        }
        psmv->drybusgainprev[i] = psmv->drybusgain[i];
    }
    psmv->volprev = psmv->vol;
    return count;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_create);
#ifdef SKIP_ASM
// Allocates the mixing buffers, aligned to 64 bytes, and the voices. The two work buffers hold four slices, the most
// that the highest pitch reads for one.
void MIX_create(MIXCONFIG* pmc)
{
    int i;

    sndmix.mc = *pmc;
    SNDSYS_entercritical();
    for (i = 0; i < 2; i++) {
        sndmix.punalignedtempbuf[i] = SNDMEMI_allocz((4 * MIX_MAXFRAMES + 63) * sizeof(short));
        sndmix.ptempbuf[i] = static_cast<short*>(sndmix.punalignedtempbuf[i]) + 2;
        while (reinterpret_cast<unsigned int>(sndmix.ptempbuf[i]) & 0x3F) {
            sndmix.ptempbuf[i]++;
        }
    }
    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        sndmix.punalignedmixbuf[i] = SNDMEMI_allocz((MIX_MAXFRAMES + 16) * sizeof(int));
        sndmix.pmixbuf[i] = static_cast<int*>(sndmix.punalignedmixbuf[i]);
        while (reinterpret_cast<unsigned int>(sndmix.pmixbuf[i]) & 0x3F) {
            sndmix.pmixbuf[i]++;
        }
    }
    if (sndmix.mc.numvoices != 0) {
        sndmix.smv = static_cast<SNDMIXVOICE*>(SNDMEMI_allocz(sndmix.mc.numvoices * sizeof(SNDMIXVOICE)));
        memset(sndmix.smv, 0, sndmix.mc.numvoices * sizeof(SNDMIXVOICE));
    }
    SNDSYS_leavecritical();
    MIXI_initunpack16();
    MIXI_initunpackxa();
    MIXI_initunpackmt();
    MIX_reset();
    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        memset(sndmix.pmixbuf[i], 0, MIX_MAXFRAMES * sizeof(int));
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_destroy);
#ifdef SKIP_ASM
void MIX_destroy(void)
{
    int i;

    SNDSYS_entercritical();
    if (sndmix.smv != 0) {
        SNDMEMI_free(sndmix.smv);
        sndmix.smv = 0;
    }
    for (i = 0; i < 2; i++) {
        if (sndmix.punalignedtempbuf[i] != 0) {
            SNDMEMI_free(sndmix.punalignedtempbuf[i]);
            sndmix.punalignedtempbuf[i] = 0;
        }
    }
    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        if (sndmix.punalignedmixbuf[i] != 0) {
            SNDMEMI_free(sndmix.punalignedmixbuf[i]);
            sndmix.punalignedmixbuf[i] = 0;
        }
    }
    SNDMIX_setmasterlowpass(2.0f);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_reset);
#ifdef SKIP_ASM
void MIX_reset(void)
{
    sndmix.mix = MIXI_mixscaled;
    sndmix.outputframeincr = 0x400;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_setresamplequality);
#ifdef SKIP_ASM
void MIX_setresamplequality(int quality)
{
    sndmix.resamplequality = quality;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_playinit);
#ifdef SKIP_ASM
// Sets up a mixer voice for playback: clears the voice's filters, picks the decoder from the sample format and the play
// type (0: the packet player's packets, 1: a sample in memory), allocates and initialises it and links it into the filter
// chain. A format without a decoder leaves the chain empty.
void MIX_playinit(int voice, int samplerep, int playtype, void* psample, void* ptsdata, int numchan, int totalframes,
                  int sustainstart, int sustainend, int requester)
{
    UNPACKINITPARAMS upip;
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    int upindex = 0;

    psmv->filterhead = 0;
    psmv->pups = 0;
    psmv->prss = 0;
    psmv->plps = 0;
    psmv->phps = 0;
    psmv->ptss = 0;
    upip.bits16 = 1;
    upip.unpackgetframe = 0;
    if (samplerep == SAMPLEREP_16BIT) {
        upindex = UNPACK_16BIT;
    } else if (samplerep == 7) {
        upindex = UNPACK_16BIT;
    } else if (samplerep == SAMPLEREP_8BIT) {
        upip.bits16 = 0;
    } else if (samplerep == SAMPLEREP_XA) {
        upindex = UNPACK_XA;
    } else if (samplerep == SAMPLEREP_MICROTALK) {
        upindex = UNPACK_MICROTALK;
    } else if (samplerep == 14) { // no decoder is registered for this one and those below
        upindex = 12;
    } else if (samplerep == SAMPLEREP_MPEG) {
        upindex = 15;
    } else if (samplerep == 16) {
        upindex = 18;
    } else if (samplerep == 64) {
        upindex = 21;
    }
    if (playtype == 1) {
        if (sustainend > 0) {
            upindex += UNPACK_LOOPED;
        }
    } else if (playtype == 0) {
        upindex += UNPACK_PACKETS;
    }
    if (sndmix.filterunpackinit[upindex] != 0) {
        psmv->pups = static_cast<SFILTERNODE*>(SNDMEMI_allocz(sndmix.filterunpacksize[upindex]));
        upip.psample = psample;
        upip.numchan = numchan;
        upip.totalframes = totalframes;
        upip.sustainstart = sustainstart;
        upip.sustainend = sustainend;
        upip.voice = voice;
        upip.cpu = sndgs.cputypes;
        psmv->pups->restorefn = 0;
        psmv->pups->priority = FILTERPRIORITY_UNPACK;
        psmv->pups->requester = requester;
        sndmix.filterunpackinit[upindex](psmv->pups, &upip);
        psmv->unpackgetframe = upip.unpackgetframe;
        SFILTER_add(&psmv->filterhead, psmv->pups);
    }
    psmv->status = MIXVOICE_READY;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_play);
#ifdef SKIP_ASM
// Starts a voice, at the volume and gains set for it without a ramp.
void MIX_play(int voice)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    int i;

    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        psmv->drybusgainprev[i] = psmv->drybusgain[i];
    }
    psmv->volprev = psmv->vol;
    psmv->gainchanged = 0;
    MIXI_calcwetgain(psmv);
    psmv->status = MIXVOICE_PLAYING;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIXI_stop);
#ifdef SKIP_ASM
void MIXI_stop(int voice)
{
    MIX_stop(voice);
    sndmix.mc.voicestopped(voice);
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_stop);
#ifdef SKIP_ASM
// Ramps a voice down to silence, then frees its filters (running each one's restore function first) and marks the voice
// unused.
void MIX_stop(int voice)
{
    short gains[6];
    SNDMIXVOICE* psmv;
    SFILTERNODE* psfn;

    memset(gains, 0, sizeof(gains));
    psmv = &sndmix.smv[voice];
    MIX_setvol(voice, 0, gains);
    SNDMIXI_volramp(psmv, MIX_MAXFRAMES);
    do {
        if (psmv->filterhead->restorefn != 0) {
            psmv->filterhead->restorefn(psmv->filterhead);
        }
        psfn = psmv->filterhead->pfnnext;
        SNDMEMI_free(psmv->filterhead);
        psmv->filterhead = psfn;
    } while (psfn != 0);
    psmv->status = MIXVOICE_FREE;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_setvol);
#ifdef SKIP_ASM
// Sets the volume a voice ramps to, and with it its gain on each output.
void MIX_setvol(int voice, int vol, short* gains)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    int i;

    psmv->gainchanged = 1;
    psmv->vol = vol;
    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        psmv->drybusgain[i] = gains[i] * vol >> 15;
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_audioslice);
#ifdef SKIP_ASM
// Mixes one slice of the software mixer into the output buffers: mixes every playing voice into the outputs and the
// effect send, runs the effect and converts each output to 16 bits, clearing its mix buffer for the next slice.
void MIX_audioslice(short** poutput, int frames)
{
    SNDMIXVOICE* psmv;
    int i;
    int voice;
    int framesramped;
    int framestomix;
    int framesmixed;

    for (voice = 0; voice < sndmix.mc.numvoices; voice++) {
        psmv = &sndmix.smv[voice];
        if (psmv->status == MIXVOICE_PLAYING) {
            if (psmv->gainchanged != 0) {
                framesramped = SNDMIXI_volramp(psmv, frames);
                psmv->gainchanged = 0;
                framestomix = frames - framesramped;
            } else {
                framesramped = 0;
                framestomix = frames;
            }
            if (framestomix != 0) {
                framesmixed = psmv->filterhead->filterfn(psmv->filterhead, framestomix, sndmix.ptempbuf[0],
                                                         sndmix.ptempbuf[1], 0);
                if (framesmixed < 0) {
                    MIXI_stop(voice);
                } else if (framesmixed != 0) {
                    for (i = 0; i < sndmix.mc.numoutputs; i++) {
                        if (psmv->drybusgainprev[i] != 0) {
                            sndmix.mix(framesmixed, psmv->drybusgainprev[i], sndmix.ptempbuf[1],
                                       sndmix.pmixbuf[i] + framesramped);
                        }
                    }
                    if (sndmix.fxsend != 0) {
                        sndmix.fxsend(psmv, framesmixed, sndmix.ptempbuf[1], framesramped);
                    }
                }
            }
        }
    }
    if (sndmix.fxadd != 0) {
        sndmix.fxadd(frames);
    }
    for (i = 0; i < sndmix.mc.numoutputs; i++) {
        MIXI_convertmixto16(frames, sndmix.pmixbuf[i], poutput[i]);
        memset(sndmix.pmixbuf[i], 0, frames * sizeof(int));
    }
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sndmix.h"

SNDMIXSTATE sndmix = { { 0 } };
