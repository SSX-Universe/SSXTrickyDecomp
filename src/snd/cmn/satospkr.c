#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_curvelevel);
#ifdef SKIP_ASM
// Curves a 0 to 127 level: near twice the level when low, 127 at the top.
int SNDI_curvelevel(int level)
{
    return level + (level - level * level / 127);
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_precalcaztospkrvol);
#ifdef SKIP_ASM
// Fills sndspeakervolumes: the two speakers around an azimuth share it by how close each one is.
void SNDI_precalcaztospkrvol(void)
{
    int az;

    for (az = 0; az < 256; az++) {
        int angle = az << 8;
        unsigned short* cfg;
        int i;
        int before;
        int after;
        int total;

        if (sndgs.sso.set.outputchannels == 1) {
            sndspeakervolumes[az][0] = 127;
        } else {
            for (i = 0; i < sndgs.sso.set.outputchannels; i++) {
                sndspeakervolumes[az][i] = 0;
            }
            cfg = sndgs.sso.set.virtualspkrcfg3d[sndgs.sso.set.outputchannels - 1];
            if (angle <= cfg[0]) {
                after = cfg[0] - angle;
                before = angle - (cfg[sndgs.sso.set.outputchannels - 1] - AZIMUTH(360));
                total = after + before;
                sndspeakervolumes[az][0] = SNDI_curvelevel(before * 127 / total);
                sndspeakervolumes[az][sndgs.sso.set.outputchannels - 1] = SNDI_curvelevel(after * 127 / total);
            } else if (angle >= cfg[sndgs.sso.set.outputchannels - 1]) {
                before = angle - cfg[sndgs.sso.set.outputchannels - 1];
                after = cfg[0] - (angle - AZIMUTH(360));
                total = after + before;
                sndspeakervolumes[az][0] = SNDI_curvelevel(before * 127 / total);
                sndspeakervolumes[az][sndgs.sso.set.outputchannels - 1] = SNDI_curvelevel(after * 127 / total);
            } else {
                for (i = 0; i < sndgs.sso.set.outputchannels; i++) {
                    if (angle >= cfg[i] && angle <= cfg[i + 1]) {
                        after = angle - cfg[i];
                        before = cfg[i + 1] - angle;
                        total = after + before;
                        sndspeakervolumes[az][i] = SNDI_curvelevel(before * 127 / total);
                        sndspeakervolumes[az][i + 1] = SNDI_curvelevel(after * 127 / total);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_aztospkrvol);
#ifdef SKIP_ASM
// Each speaker's volume for an azimuth, scaled from 0 to 127 to 16 bits.
void SNDI_aztospkrvol(int azimuth, short* volumes)
{
    int step = (azimuth & 0xFFFF) >> 8;
    int i;

    for (i = 0; i < sndgs.sso.set.outputchannels; i++) {
        volumes[i] = sndspeakervolumes[step][i] * 258;
    }
}
#endif

// Each speaker's volume by azimuth.
signed char sndspeakervolumes[256][6] = { { 0 } };
