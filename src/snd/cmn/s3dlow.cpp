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

    if (elevation > AZIMUTH(90) - 1) {
        elevation = AZIMUTH(90) - 1;
    } else if (elevation < AZIMUTH(-90)) {
        elevation = AZIMUTH(-90);
    }
    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &sndgs.chan[key];

            chan->elevation = elevation;
            chan->azimuth = chan->builtinazimuth + azimuth;
            SNDPLATFORM_set3dpos(key);
        }
    }
    return voice;
}
#endif
