#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

struct tSoundDriver {
    /* 0x000 */ char Unknown00[0x164];
    /* 0x164 */ unsigned char Unknown164;
};

extern tSoundDriver D_003531C0;
#endif

INCLUDE_ASM("snd/ps2/snddrv", func_002DA8D8);

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_vu0save);

INCLUDE_ASM("snd/ps2/snddrv", func_002DAA20);

INCLUDE_ASM("snd/ps2/snddrv", func_002DAAE0);

INCLUDE_ASM("snd/ps2/snddrv", func_002DAB88);

INCLUDE_ASM("snd/ps2/snddrv", func_002DAC38);

INCLUDE_ASM("snd/ps2/snddrv", func_002DACB0);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_getvoicerange__FiPiT1);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_outputcaps__Fv);

INCLUDE_ASM("snd/ps2/snddrv", func_002DAEE8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DB3B8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DB690);

INCLUDE_ASM("snd/ps2/snddrv", func_002DB6F0);

INCLUDE_ASM("snd/ps2/snddrv", func_002DB738);

INCLUDE_ASM("snd/ps2/snddrv", func_002DBAB8);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_init__Fv);

INCLUDE_ASM("snd/ps2/snddrv", func_002DC1F0);

void func_002DC338()
{
}

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_stop__Fi);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setpitch__Fi);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setfxlevel__Fii);

INCLUDE_ASM("snd/ps2/snddrv", func_002DC8E8);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_timemult__Fii);

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setcliplevel);

INCLUDE_ASM("snd/ps2/snddrv", func_002DCDF0);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_highpass);

INCLUDE_ASM("snd/ps2/snddrv", func_002DCF80);

INCLUDE_ASM("snd/ps2/snddrv", func_002DCFD8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD000);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD060);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD0D0);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD188);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD278);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD388);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD3F0);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD408);

INCLUDE_ASM("snd/ps2/snddrv", func_002DD560);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_asyncresolvetimbre);
#ifdef SKIP_ASM
int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* start)
{
    if (*start == 0) {
        *start = patch->sampleoffset[0];
    }
    *patch->paudioramaddr = (int)mem + (patch->sampleoffset[0] - *start);
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", func_002DD9C8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DDDC8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DDDE8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DDE08);

INCLUDE_ASM("snd/ps2/snddrv", func_002DDEB8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE088);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE108);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE258);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE368);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE3B8);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE418);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE4A8);
#ifdef SKIP_ASM
// 54.4%, see doc/problematic_functions.md
int func_002DE4A8(void)
{
    return 28 - (signed char)D_003531C0.Unknown164;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_dmatospr);

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_dmafromspr);

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_clipsegment);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE640);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE848);

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memlimits__Fii);

INCLUDE_ASM("snd/ps2/snddrv", func_002DE998);

INCLUDE_ASM("snd/ps2/snddrv", func_002DEB38);

INCLUDE_ASM("snd/ps2/snddrv", func_002DEBF8);
