#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxrestore);
#ifdef SKIP_ASM
// 96.8%, see doc/problematic_functions.md
// Sets an effect bus up: stores the effect's three settings, resets it in the driver, then sets the levels that the
// flags select (all without any). An effect of 0 turns the bus off.
int SNDI_fxrestore(int flags, int value, int first, int second, int third)
{
    SNDFXBUS* bus = &D_00350FB8.fxbus[flags & ~0xF8];
    int result;

    if ((flags & 0xF8) == 0) {
        flags |= 0xF8;
    }
    if (first == 0) {
        value = 0;
    }
    bus->Unknown00 = first;
    bus->Unknown08 = second;
    bus->Unknown0C = third;
    SNDDRV_resetfx(flags);
    if (D_00350FB8.installed) {
        SNDSYS_entercritical();
    }
    result = SNDI_fxbuslevel(flags, value);
    if (D_00350FB8.installed) {
        SNDSYS_leavecritical();
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxbuslevel);
#ifdef SKIP_ASM
// Sets the levels of an effect bus that the flags 0x10, 0x20 and 0x40 select (all of them without any), and applies
// them to every channel.
int SNDI_fxbuslevel(int flags, int value)
{
    int bus = flags & ~0xF8;
    int result;
    int i;

    if ((flags & 0xF8) == 0) {
        flags |= 0xF8;
    }
    if (flags & 0x10) {
        D_00350FB8.fxbus[bus].Unknown05 = value;
    }
    if (flags & 0x20) {
        D_00350FB8.fxbus[bus].Unknown06 = value;
    }
    if (flags & 0x40) {
        D_00350FB8.fxbus[bus].Unknown04 = value;
    }
    result = func_002DD3F0(flags, value);
    if (result < 0) {
        return result;
    }
    if (D_00350FB8.installed) {
        SNDSYS_entercritical();
        for (i = 0; i < D_00350FB8.voicestotal; i++) {
            CHANPUB* chan = &D_00350FB8.chan[i];

            SNDfxlevel(chan->handle, bus, chan->progfxlevel[bus]);
        }
        SNDSYS_leavecritical();
    }
    return 0;
}
#endif
