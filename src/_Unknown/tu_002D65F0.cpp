#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("_Unknown/tu_002D65F0", func_002D65F0);
#ifdef SKIP_ASM
// Curves a 0 to 127 level: near twice the level when low, 127 at the top.
int func_002D65F0(int level)
{
    return level + (level - level * level / 127);
}
#endif

INCLUDE_ASM("_Unknown/tu_002D65F0", func_002D6618);
#ifdef SKIP_ASM
// 80.9%, see doc/problematic_functions.md
// Fills D_00351398: the two speakers around an azimuth share it by how close each one is.
void func_002D6618(void)
{
    for (int az = 0; az < 256; az++) {
        int angle = az << 8;
        int i;
        int before;
        int after;
        int total;

        if (D_00350FB8.sso.set.outputchannels == 1) {
            D_00351398[az][0] = 127;
        } else {
            for (i = 0; i < D_00350FB8.sso.set.outputchannels; i++) {
                D_00351398[az][i] = 0;
            }
            unsigned short* cfg = D_00350FB8.sso.set.virtualspkrcfg3d[D_00350FB8.sso.set.outputchannels - 1];
            if (angle <= cfg[0]) {
                after = cfg[0] - angle;
                before = angle + 0x10000 - cfg[D_00350FB8.sso.set.outputchannels - 1];
                total = after + before;
                D_00351398[az][0] = func_002D65F0(before * 127 / total);
                D_00351398[az][D_00350FB8.sso.set.outputchannels - 1] = func_002D65F0(after * 127 / total);
            } else if (angle >= cfg[D_00350FB8.sso.set.outputchannels - 1]) {
                before = angle - cfg[D_00350FB8.sso.set.outputchannels - 1];
                after = cfg[0] + 0x10000 - angle;
                total = after + before;
                D_00351398[az][0] = func_002D65F0(before * 127 / total);
                D_00351398[az][D_00350FB8.sso.set.outputchannels - 1] = func_002D65F0(after * 127 / total);
            } else {
                for (i = 0; i < D_00350FB8.sso.set.outputchannels; i++) {
                    if (angle >= cfg[i] && angle <= cfg[i + 1]) {
                        before = angle - cfg[i];
                        after = cfg[i + 1] - angle;
                        total = before + after;
                        D_00351398[az][i] = func_002D65F0(after * 127 / total);
                        D_00351398[az][i + 1] = func_002D65F0(before * 127 / total);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002D65F0", func_002D68A8);
#ifdef SKIP_ASM
// Each speaker's volume for an azimuth, scaled to 16 bits.
void func_002D68A8(int azimuth, short* volumes)
{
    int step = (azimuth & 0xFFFF) >> 8;

    for (int i = 0; i < D_00350FB8.sso.set.outputchannels; i++) {
        volumes[i] = D_00351398[step][i] * 0x102;
    }
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// Each speaker's volume by azimuth.
signed char D_00351398[256][6] = { { 0 } };
