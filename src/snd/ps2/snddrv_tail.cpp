#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getmastervoice__Fi);
#ifdef SKIP_ASM
int SNDDRV_getmastervoice(int voice)
{
    CHANPUB* chan;
    voice += D_00350FB8.sso.set.voicesspu;
    voice += D_00350FB8.sso.set.voicesiopcpu;
    chan = &D_00350FB8.chan[voice];
    return chan->masterchan == -1 ? voice : chan->masterchan;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getsamplechan__Fi);
#ifdef SKIP_ASM
int SNDDRV_getsamplechan(int voice)
{
    int index = voice + D_00350FB8.sso.set.voicesspu + D_00350FB8.sso.set.voicesiopcpu;
    CHANPUB* channel;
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
#ifdef SKIP_ASM
// 84.1%, see doc/problematic_functions.md
// Starts the voices of a packet channel through the mixer. Returns 0.
int SNDPLATFORM_packetplay(int chan, int voice, int timemult, int pad2, int lowpasscutoff, int highpasscutoff,
                           SNDSAMPLEFORMAT* format, void** ptsdata)
{
    CHANPUB* channel = &D_00350FB8.chan[voice];
    int i;

    if (!(channel->rendermode & 8)) {
        if (channel->rendermode & 4) {
            for (i = 0; i < channel->numchan; i++) {
                MIX_playinit(channel->voices[i] - (D_00350FB8.sso.set.voicesspu + D_00350FB8.sso.set.voicesiopcpu),
                             format->samplerep,
                             0, 0, ptsdata[i], channel->numchan, channel->frames, -1, -1, i);
            }
            SNDPLATFORM_setpitch(channel->voices[0]);
            SNDPLATFORM_set3dpos(channel->voices[0]);
            SNDPLATFORM_setfxlevel(channel->voices[0], 0);
            SNDPLATFORM_timemult(channel->voices[0], timemult);
            SNDDRV_setcliplevel(channel->voices[0], pad2);
            SNDPLATFORM_lowpass(channel->voices[0], lowpasscutoff);
            SNDPLATFORM_highpass(channel->voices[0], highpasscutoff);
            for (i = 0; i < channel->numchan; i++) {
                MIX_play(channel->voices[i] - (D_00350FB8.sso.set.voicesspu + D_00350FB8.sso.set.voicesiopcpu));
            }
        }
    }
    return 0;
}
#endif
