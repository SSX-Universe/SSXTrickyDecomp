#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sattrdef", SND_attrsetdef);
#ifdef SKIP_ASM
// 86.0%, see doc/problematic_functions.md
// Fills a sample attribute record with the defaults: full volume, centre pan, render mode 8, nothing else.
int SND_attrsetdef(SNDSAMPLEATTR* attr)
{
    int i;
    attr->vol = 0x7F;
    attr->pan = 0x40;
    attr->rendermode = 8;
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
// 94.0%, see doc/problematic_functions.md
// Works out a channel's effect levels on one bus from its patch and programmed levels and the bus's own.
void SNDI_calcfxlevel(int bus, int voice)
{
    CHANPUB* chan = &D_00350FB8.chan[voice];
    int level = chan->Unknown5C[bus] * chan->progfxlevel[bus];

    chan->Unknown5E[bus] = level * D_00350FB8.fxbus[bus].Unknown04 >> 14;
    if (D_00350FB8.sso.set.routemaincpufxtoiopcpu != 0) {
        chan->Unknown5F[bus] = level * D_00350FB8.fxbus[bus].Unknown06 >> 14;
    } else {
        chan->Unknown5F[bus] = level * D_00350FB8.fxbus[bus].Unknown05 >> 14;
    }
    chan->Unknown60[bus] = level * D_00350FB8.fxbus[bus].Unknown06 >> 14;
}
#endif
