#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#endif

INCLUDE_ASM("snd/cmn/splysdef", func_002D4A60);
#ifdef SKIP_ASM
int func_002D4A60(SNDPLAYOPTS* opts)
{
    opts->velocity = 60;
    opts->pitchmult = 0x1000;
    opts->timemult = 0x1000;
    opts->pad2 = 0;
    opts->tempomult = 0x1000;
    opts->lowpasscutoff = 0xFFFF;
    opts->highpasscutoff = 0;
    opts->drylevel = 127;
    opts->vol = 127;
    opts->bend = 64;
    opts->keynum = 127;
    opts->azimuth = 0;
    opts->elevation = 0;
    return 0;
}
#endif
