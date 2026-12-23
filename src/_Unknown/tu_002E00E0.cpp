#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E00E0);
#ifdef SKIP_ASM
// Works out the effect send's gain from the voice's level.
void func_002E00E0(SNDMIXVOICE* psmv)
{
    int gain = psmv->Unknown0C * psmv->Unknown04;
    psmv->Unknown08 = (gain >> 15) + (gain >> 16);
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", SNDMIXI_volramp);
#ifdef SKIP_ASM
// 77.6%, see doc/problematic_functions.md
// Plays the first frames (32 at most) of a mixer voice while ramping its gains to their new values: pulls them through
// the voice's filters; if none come the gains snap to their targets and 0 is returned.
int SNDMIXI_volramp(SNDMIXVOICE* psmv, int frames)
{
    int n;
    int i;
    int j;
    int step;
    int levelstep;

    if (frames > 0x20) {
        n = 0x20;
    } else {
        n = frames;
    }
    if (psmv->filterhead->filterfn(psmv->filterhead, n, sndmix.ptempbuf[0], sndmix.ptempbuf[1], 0) <= 0) {
        psmv->Unknown0C = psmv->Unknown10;
        for (i = 0; i < sndmix.mc.Unknown5; i++) {
            psmv->drybusgainprev[i] = psmv->drybusgain[i];
        }
        return 0;
    }
    levelstep = (psmv->Unknown10 - psmv->Unknown0C) / n;
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        step = (psmv->drybusgain[i] - psmv->drybusgainprev[i]) / n;
        for (j = 0; j < n; j++) {
            psmv->drybusgainprev[i] += step;
            sndmix.mix(1, psmv->drybusgainprev[i], sndmix.ptempbuf[1] + j, sndmix.pmixbuf[i] + j);
            if (i == sndmix.mc.Unknown5 - 1) {
                psmv->Unknown0C += levelstep;
                func_002E00E0(psmv);
                if (sndmix.Unknown14 != 0) {
                    sndmix.Unknown14(psmv, 1, sndmix.ptempbuf[1] + j, j);
                }
            }
        }
        psmv->drybusgainprev[i] = psmv->drybusgain[i];
    }
    psmv->Unknown0C = psmv->Unknown10;
    return n;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_create);
#ifdef SKIP_ASM
// 86.0%, see doc/problematic_functions.md
// Allocates the mixing buffers, aligned to 64 bytes, and the voices.
void MIX_create(MIXCONFIG* pmc)
{
    int i;

    sndmix.mc = *pmc;
    func_002D0908();
    for (i = 0; i < 2; i++) {
        sndmix.punalignedtempbuf[i] = SNDMEMI_allocz(0x107E);
        sndmix.ptempbuf[i] = (short*)sndmix.punalignedtempbuf[i] + 2;
        while ((unsigned int)sndmix.ptempbuf[i] & 0x3F) {
            sndmix.ptempbuf[i]++;
        }
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        sndmix.punalignedmixbuf[i] = SNDMEMI_allocz(0x840);
        sndmix.pmixbuf[i] = (int*)sndmix.punalignedmixbuf[i];
        while ((unsigned int)sndmix.pmixbuf[i] & 0x3F) {
            sndmix.pmixbuf[i]++;
        }
    }
    if (sndmix.mc.Unknown4 != 0) {
        sndmix.smv = (SNDMIXVOICE*)SNDMEMI_allocz(sndmix.mc.Unknown4 * sizeof(SNDMIXVOICE));
        libc__unoptimized_memset(sndmix.smv, 0, sndmix.mc.Unknown4 * sizeof(SNDMIXVOICE));
    }
    func_002D0938();
    MIXI_initunpack16();
    MIXI_initunpackxa();
    MIXI_initunpackmt();
    MIX_reset();
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        libc__unoptimized_memset(sndmix.pmixbuf[i], 0, 0x800);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_destroy);
#ifdef SKIP_ASM
// 84.4%, see doc/problematic_functions.md
void MIX_destroy(void)
{
    int i;

    func_002D0908();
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
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        if (sndmix.punalignedmixbuf[i] != 0) {
            SNDMEMI_free(sndmix.punalignedmixbuf[i]);
            sndmix.punalignedmixbuf[i] = 0;
        }
    }
    SNDMIX_setmasterlowpass(2.0f);
    func_002D0938();
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_reset);
#ifdef SKIP_ASM
void MIX_reset(void)
{
    sndmix.mix = MIXI_mixscaled;
    sndmix.outputframeincr = 0x400;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_setresamplequality);
#ifdef SKIP_ASM
void MIX_setresamplequality(int quality)
{
    sndmix.resamplequality = quality;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_playinit);
#ifdef SKIP_ASM
// 80.1%, see doc/problematic_functions.md
// Sets up a mixer voice for playback: clears the voice's filters, picks the decoder from the sample format and the play
// type, allocates and initialises it and links it into the filter chain.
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
    psmv->Unknown50 = 0;
    upip.bits16 = 1;
    upip.unpackgetframe = 0;
    if (samplerep == 8) {
        upindex = 3;
    } else if (samplerep == 7) {
        upindex = 3;
    } else if (samplerep == 9) {
        upip.bits16 = 0;
    } else if (samplerep == 10) {
        upindex = 6;
    } else if (samplerep == 4) {
        upindex = 9;
    } else if (samplerep == 14) {
        upindex = 12;
    } else if (samplerep == 15) {
        upindex = 15;
    } else if (samplerep == 16) {
        upindex = 18;
    } else if (samplerep == 64) {
        upindex = 21;
    }
    if (playtype == 1) {
        if (sustainend > 0) {
            upindex++;
        }
    } else if (playtype == 0) {
        upindex += 2;
    }
    if (sndmix.filterunpackinit[upindex] != 0) {
        psmv->pups = (SFILTERNODE*)SNDMEMI_allocz(sndmix.filterunpacksize[upindex]);
        upip.psample = psample;
        upip.numchan = numchan;
        upip.totalframes = totalframes;
        upip.sustainstart = sustainstart;
        upip.sustainend = sustainend;
        upip.voice = voice;
        upip.cpu = D_00350FB8.Unknown1DF;
        psmv->pups->restorefn = 0;
        psmv->pups->priority = 0xF0;
        psmv->pups->requester = requester;
        sndmix.filterunpackinit[upindex](psmv->pups, &upip);
        psmv->unpackgetframe = upip.unpackgetframe;
        SFILTER_add(&psmv->filterhead, psmv->pups);
    }
    psmv->status = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_play);
#ifdef SKIP_ASM
// 87.5%, see doc/problematic_functions.md
// Starts a voice at its target levels.
void MIX_play(int voice)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    int i;

    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        psmv->drybusgainprev[i] = psmv->drybusgain[i];
    }
    psmv->Unknown0C = psmv->Unknown10;
    psmv->gainchanged = 0;
    func_002E00E0(psmv);
    psmv->status = 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIXI_stop);
#ifdef SKIP_ASM
// 75.7%, see doc/problematic_functions.md
void MIXI_stop(int voice)
{
    MIX_stop(voice);
    sndmix.mc.Unknown8(voice);
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_stop);
#ifdef SKIP_ASM
// 91.0%, see doc/problematic_functions.md
// Ramps a voice down to silence, then frees its filters (running each one's restore function first) and marks the voice
// unused.
void MIX_stop(int voice)
{
    short gains[6];
    SNDMIXVOICE* psmv;
    SFILTERNODE* psfn;

    libc__unoptimized_memset(gains, 0, sizeof(gains));
    psmv = &sndmix.smv[voice];
    func_002E0980(voice, 0, gains);
    SNDMIXI_volramp(psmv, 0x200);
    do {
        if (psmv->filterhead->restorefn != 0) {
            psmv->filterhead->restorefn(psmv->filterhead);
        }
        psfn = psmv->filterhead->pfnnext;
        SNDMEMI_free(psmv->filterhead);
        psmv->filterhead = psfn;
    } while (psfn != 0);
    psmv->status = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0980);
#ifdef SKIP_ASM
// Sets the level a voice ramps to, and with it its gain on each output.
void func_002E0980(int voice, int level, short* gains)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];
    int i;

    psmv->gainchanged = 1;
    psmv->Unknown10 = level;
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        psmv->drybusgain[i] = gains[i] * level >> 15;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_audioslice);
#ifdef SKIP_ASM
// 89.7%, see doc/problematic_functions.md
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

    for (voice = 0; voice < sndmix.mc.Unknown4; voice++) {
        psmv = &sndmix.smv[voice];
        if (psmv->status == 2) {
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
                    for (i = 0; i < sndmix.mc.Unknown5; i++) {
                        if (psmv->drybusgainprev[i] != 0) {
                            sndmix.mix(framesmixed, psmv->drybusgainprev[i], sndmix.ptempbuf[1],
                                       sndmix.pmixbuf[i] + framesramped);
                        }
                    }
                    if (sndmix.Unknown14 != 0) {
                        sndmix.Unknown14(psmv, framesmixed, sndmix.ptempbuf[1], framesramped);
                    }
                }
            }
        }
    }
    if (sndmix.fxadd != 0) {
        sndmix.fxadd(frames);
    }
    for (i = 0; i < sndmix.mc.Unknown5; i++) {
        func_002E3B2C(frames, sndmix.pmixbuf[i], poutput[i]);
        libc__unoptimized_memset(sndmix.pmixbuf[i], 0, frames * 4);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0C10);
#ifdef SKIP_ASM
// 50.2%, see doc/problematic_functions.md
// Clears the effect send.
void func_002E0C10(void)
{
    D_00358EC0.idle = 2000;
    libc__unoptimized_memset(D_00358EC0.bus[0], 0, sizeof(D_00358EC0.bus[0]));
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0C40);
#ifdef SKIP_ASM
// 83.0%, see doc/problematic_functions.md
// Adds a voice's frames to the effect send.
void func_002E0C40(SNDMIXVOICE* psmv, int frames, short* psrc, int offset)
{
    if (psmv->Unknown08 != 0) {
        sndmix.mix(frames, psmv->Unknown08, psrc, &D_00358EC0.bus[0][offset]);
        D_00358EC0.idle = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0C90);
#ifdef SKIP_ASM
// 38.2%, see doc/problematic_functions.md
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
        func_002DECAC(sndmix.Unknown1C, D_00358EC0.bus[0], frames * 4);
        libc__unoptimized_memset(D_00358EC0.bus[0], 0, frames * 4);
        return;
    }
    line = 0;
    pdst = D_00358EC0.bus[0];
    psrc = D_00358EC0.bus[0];
    if (++D_00358EC0.idle >= 2000) {
        return;
    }
    for (stage = 0; stage < 3; stage++) {
        for (i = 0; i < D_0035AD28[stage]; i++, line++) {
            if (stage == 1) {
                if (i == 0) {
                    pdst = D_00358EC0.bus[1];
                } else if (i == 1) {
                    psrc = D_00358EC0.bus[1];
                }
            } else if (stage == 2) {
                if (i == 0) {
                    psrc = D_00358EC0.bus[0];
                    pdst = D_00358EC0.bus[2];
                } else if (i == 1) {
                    psrc = D_00358EC0.bus[2];
                }
            }
            pdelay = &D_0035AB98[line];
            left = frames;
            while (left > 0) {
                if (pdelay->Unknown00 <= 0) {
                    pdelay->Unknown00 = pdelay->size;
                }
                if (pdelay->Unknown04 <= 0) {
                    pdelay->Unknown04 = pdelay->size;
                }
                n = pdelay->Unknown00;
                if (n >= left) {
                    n = left;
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
        if ((i & 1) && D_0035AD28[1] != 0) {
            if (sndmix.mc.Unknown4 != 0) {
                func_002E4F18(frames, D_00358EC0.bus[2], sndmix.pmixbuf[i]);
            } else {
                func_002DECAC(sndmix.pmixbuf[i], D_00358EC0.bus[2], frames * 4);
            }
        } else if (D_0035AD28[2] != 0) {
            if (sndmix.mc.Unknown4 != 0) {
                func_002E4F18(frames, D_00358EC0.bus[1], sndmix.pmixbuf[i]);
            } else {
                func_002DECAC(sndmix.pmixbuf[i], D_00358EC0.bus[1], frames * 4);
            }
        } else {
            if (sndmix.mc.Unknown4 != 0) {
                func_002E4F18(frames, D_00358EC0.bus[0], sndmix.pmixbuf[i]);
            } else {
                func_002DECAC(sndmix.pmixbuf[i], D_00358EC0.bus[0], frames * 4);
            }
        }
    }
    libc__unoptimized_memset(D_00358EC0.bus[0], 0, frames * 4);
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_setfxdest);
#ifdef SKIP_ASM
// Has the effect send copied to a buffer in place of running the delay lines.
void MIX_setfxdest(int* pbuf)
{
    sndmix.Unknown1C = pbuf;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E1000);
#ifdef SKIP_ASM
// 53.3%, see doc/problematic_functions.md
// Sets the effect send's level of a voice.
void func_002E1000(int voice, int level)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    psmv->Unknown04 = level;
    func_002E00E0(psmv);
}
#endif
