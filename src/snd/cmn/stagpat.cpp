#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_findfreekey__Fv);
#ifdef SKIP_ASM
// Steps D_00351390 to a nonzero patch key that no playing channel has and returns it.
int SNDBANKI_findfreekey()
{
    D_00351390++;
    if (D_00351390 == 0) {
        D_00351390++;
    }
    for (int i = 0; i < D_00350FB8.voicestotal; i++) {
        CHANPUB* chan = &D_00350FB8.chan[i];
        if (chan->status != 0 && chan->patchkey == D_00351390) {
            return SNDBANKI_findfreekey();
        }
    }
    return D_00351390;
}
#endif

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_playtimbre__FiiPvP11SNDPLAYOPTSP15SNDIPATCHHEADERiii);
#ifdef SKIP_ASM
// Sets a channel up for one timbre and starts it, trying each render mode of the patch until one plays.
// Returns the handle, or -9.
int SNDBANKI_playtimbre(int bhandle, int patnum, void* bank, SNDPLAYOPTS* options, SNDIPATCHHEADER* patch,
                        int keynum, int velocity, int detune)
{
    int first;
    int end;
    int handle = -9;
    int index = 0;
    int vol = options->vol;
    int bend = options->bend;
    int fxlevel = options->fxlevel0;
    int i;
    int done = 0; // nothing sets it; the PSP debug build has the same flag and loop

    while (!done) {
        int rendermode = SNDI_validrendermode(&index, patch);
        if (rendermode == 0) {
            break;
        }
        SNDPLATFORM_getvoicerange(rendermode, &first, &end);
        int voice = SNDVOICEI_alloc(patch->numchan, patch->priority, &handle, first, end);
        if (voice >= 0) {
            CHANPUB* chan = &D_00350FB8.chan[voice];
            int pan = patch->pan;
            if (patch->randpan != 0) {
                pan += randrange(patch->randpan);
                if (pan < 0) {
                    pan = 0;
                } else if (pan > 127) {
                    pan = 127;
                }
            }
            chan->builtinazimuth = SNDI_pantoazimuth(pan);
            chan->initialdetune = patch->detune;
            chan->initialdetune -= (patch->basekey - keynum) * 100;
            if (detune != 0) {
                chan->initialdetune += detune;
            }
            if (patch->randdetune != 0) {
                chan->initialdetune += randrange(patch->randdetune);
            }
            chan->pvoltable = patch->pvoltable;
            chan->pbendtable = patch->pbendtable;
            chan->programmedVol = vol << 16;
            chan->fadePer100Hz = 0;
            int level = patch->vol;
            if (patch->randvol != 0) {
                level += randrange(patch->randvol);
            }
            if (level > 127) {
                level = 127;
            }
            if (level < 0) {
                level = 0;
            }
            chan->builtinvol = level * velocity / 127;
            chan->bendrange = patch->bendrange * 100;
            chan->pitchbend = bend;
            chan->paenvelope = patch->penvelope;
            chan->envvol = patch->initialenvvol << 16;
            chan->curenvelope = 0;
            chan->numenvelopes = patch->numenvelopes;
            chan->releaseenvelope = patch->releaseenvelope;
            chan->envduration = chan->paenvelope->duration;
            if (chan->envduration < 0) {
                chan->envduration = 0x7FFFFFFF;
            }
            chan->envpertick = ((chan->paenvelope->targetvol << 16) - chan->envvol) / chan->envduration;
            chan->pvollfo = patch->plfovol;
            chan->ppitchlfo = patch->plfopitch;
            chan->vollfolength = patch->lfovollength;
            chan->pitchlfolength = patch->lfopitchlength;
            chan->pitchlfodepth = patch->lfopitchdepth;
            if (patch->lfovolrand != 0) {
                chan->curvollfoentry = iSNDrandom() % patch->lfovolrand;
            } else {
                chan->curvollfoentry = 0;
            }
            if (patch->lfopitchrand != 0) {
                chan->curpitchlfoentry = iSNDrandom() % patch->lfopitchlength;
            } else {
                chan->curpitchlfoentry = 0;
            }
            chan->timemult = options->timemult;
            chan->progpitch = options->pitchmult;
            chan->detunepitch = 0;
            iSNDcalcpitch(voice);
            chan->Unknown5C[0] = patch->fxlevel0;
            chan->progfxlevel[0] = fxlevel;
            SNDI_calcfxlevel(0, voice);
            iSNDcalcvol(voice);
            chan->bhandle = bhandle;
            chan->patnum = patnum;
            chan->azimuth = chan->builtinazimuth + options->azimuth;
            chan->elevation = options->elevation;
            chan->sustainend = patch->sustainend;
            chan->frames = patch->totalframes;
            chan->samplerate = patch->samplerate;
            chan->samplerep = patch->samplerep;
            chan->numchan = patch->numchan;
            chan->rendermode = rendermode;
            for (i = 0; i < patch->numchan; i++) {
                chan->azimuthOffsets[i] = patch->azimuth[i];
            }
            if (SNDPLATFORM_playtimbre(patch, bank, voice, options->timemult, options->pad2, options->lowpasscutoff,
                                       options->highpasscutoff) >= 0) {
                return handle;
            }
            for (i = 0; i < patch->numchan; i++) {
                SNDVOICEI_free(D_00350FB8.chan[voice].voices[i]);
            }
            handle = -9;
        }
    }
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_playpatch__FPvP11TAGGEDPATCHiiP11SNDPLAYOPTS);
#ifdef SKIP_ASM
// 98.7%, see doc/problematic_functions.md
// Plays every timbre of a patch that takes the key and velocity. The ones still playing share a patch key,
// the last being the master. Returns the last handle, or a negative error.
int SNDBANKI_playpatch(void* bank, TAGGEDPATCH* patch, int bhandle, int patnum, SNDPLAYOPTS* options)
{
    SNDIPATCHHEADER header;
    int handles[12];
    int count = 0;
    CHANPUB* chan = 0;
    int result = -9;
    int randomized = 0;
    int detune = 0;
    int i;
    int more;
    int voice;

    if (patch == 0) {
        return -8;
    }
    if (bank == 0) {
        bank = patch;
    }
    patch++; // from here on the cursor over the timbres
    int keynum = options->keynum;
    int velocity = options->velocity;
    int patchkey = SNDBANKI_findfreekey();
    do {
        more = SNDI_parsetimbre(reinterpret_cast<void**>(&patch), &header);
        if (!randomized) {
            if (header.masterranddetune != 0) {
                detune = randrange(header.masterranddetune);
            }
            randomized = 1;
        }
        if (velocity >= header.velmin && velocity <= header.velmax && keynum >= header.keymin &&
            keynum <= header.keymax) {
            result = SNDBANKI_playtimbre(bhandle, patnum, bank, options, &header, keynum, velocity, detune);
            if (result < 0) {
                break;
            }
            handles[count++] = result;
            SNDBANKI_userdatacallback(&header, 1);
        }
    } while (more);
    if (result >= 0) {
        int played = count;
        count = 0;
        for (i = 0; i < played; i++) {
            if (!SNDover(handles[i])) {
                handles[count++] = handles[i];
            }
        }
        if (count != 0) {
            if (count == 1) {
                voice = SNDVOICEI_get(handles[0]);
                if (voice >= 0) {
                    chan = &D_00350FB8.chan[voice];
                    chan->patchkey = 0;
                    chan->ismaster = 0;
                }
            } else {
                for (i = 0; i < count; i++) {
                    voice = SNDVOICEI_get(handles[i]);
                    if (voice >= 0) {
                        chan = &D_00350FB8.chan[voice];
                        chan->patchkey = patchkey;
                        chan->ismaster = 0;
                    }
                }
                chan->ismaster = 1;
            }
            return result;
        }
    }
    for (i = 0; i < count; i++) {
        SNDstop(handles[i]);
    }
    return result;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
unsigned char D_00351390 = 0;
