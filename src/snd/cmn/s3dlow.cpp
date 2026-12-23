#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/s3dlow", SND3dpos);
#ifdef SKIP_ASM
// Moves a sound: every channel gets the azimuth, added to its own, and the elevation, at most a quarter turn.
int SND3dpos(int handle, int azimuth, int elevation)
{
    int voice;
    int key;

    if (elevation > 0x3FFF) {
        elevation = 0x3FFF;
    } else if (elevation < -0x4000) {
        elevation = -0x4000;
    }
    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &D_00350FB8.chan[key];

            chan->elevation = elevation;
            chan->azimuth = chan->builtinazimuth + azimuth;
            SNDPLATFORM_set3dpos(key);
        }
    }
    return voice;
}
#endif
