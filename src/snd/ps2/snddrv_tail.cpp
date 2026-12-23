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

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetoverhead__Fv);
#ifdef SKIP_ASM
int SNDPLATFORM_packetoverhead()
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplaycreate__FiPv);
#ifdef SKIP_ASM
int SNDPLATFORM_packetplaycreate(int handle, void* mem)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplaydestroy__Fi);
#ifdef SKIP_ASM
int SNDPLATFORM_packetplaydestroy(int handle)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplay__FiiiiiiP15SNDSAMPLEFORMATPPv);
