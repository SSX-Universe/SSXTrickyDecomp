#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getmastervoice__Fi);
#ifdef SKIP_ASM
int SNDDRV_getmastervoice(int voice)
{
    SoundChannel* chan;
    voice += D_00350FB8.voicesspu;
    voice += D_00350FB8.voicesiopcpu;
    chan = &D_00350FB8.chan[voice];
    return chan->masterchan == -1 ? voice : chan->masterchan;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getsamplechan__Fi);
#ifdef SKIP_ASM
int SNDDRV_getsamplechan(int voice)
{
    int index = voice + D_00350FB8.voicesspu + D_00350FB8.voicesiopcpu;
    SoundChannel* channel;
    int master;
    short* member;
    int slot;

    channel = &D_00350FB8.chan[index];
    master = channel->masterchan;
    if (master == -1) {
        return 0;
    }
    member = &D_00350FB8.chan[master].voices[1];
    for (slot = 1; slot < 6; slot++, member++) {
        if (*member == index) {
            return slot;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", func_002E52D0);
#ifdef SKIP_ASM
int func_002E52D0(void)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", func_002E52D8);
#ifdef SKIP_ASM
int func_002E52D8(void)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", func_002E52E0);
#ifdef SKIP_ASM
int func_002E52E0(void)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", func_002E52E8);
