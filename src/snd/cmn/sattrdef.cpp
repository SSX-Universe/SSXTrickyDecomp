#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sattrdef", SND_attrsetdef);
#ifdef SKIP_ASM
// Fills a sample attribute record with the defaults: full volume, centre pan, played by the SPU, nothing else.
int SND_attrsetdef(SNDSAMPLEATTR* attr)
{
    int i;

    attr->vol = 127;
    attr->pan = 64;
    attr->rendermode = RENDERMODE_SPU;
    attr->priority = 0;
    attr->detune = 0;
    attr->fxlevel0 = 0;
    attr->bendrange = 0;
    attr->platformver = 0;
    for (i = 0; i < 4; i++) {
        attr->puserdata[i] = 0;
        attr->userdatasize[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        attr->azimuth[i] = 0;
        attr->ptsdata[i] = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sattrdef", SNDI_calcfxlevel);
#ifdef SKIP_ASM
// Works out a channel's effect levels on one bus from its patch and programmed levels and the bus's own. When the IOP
// runs the mixer's effect, the mixer's voices get its level.
void SNDI_calcfxlevel(int bus, int voice)
{
    CHANPUB* chan = &sndgs.chan[voice];
    int level = chan->builtinfxlevel[bus] * chan->progfxlevel[bus];

    chan->spufxlevel[bus] = level * sndgs.fxbus[bus].spulevel >> 14;
    if (sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
        chan->maincpufxlevel[bus] = level * sndgs.fxbus[bus].iopcpulevel >> 14;
    } else {
        chan->maincpufxlevel[bus] = level * sndgs.fxbus[bus].maincpulevel >> 14;
    }
    chan->iopcpufxlevel[bus] = level * sndgs.fxbus[bus].iopcpulevel >> 14;
}
#endif
