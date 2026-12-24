#include "common.h"

#ifdef SKIP_ASM
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxrestore);
#ifdef SKIP_ASM
// Sets an effect bus up: stores the effect's type and parameters, resets it in the driver, then sets the levels that the
// flags select (all without any). FXTYPE_NONE turns the bus off.
int SNDI_fxrestore(int flags, int value, int type, int param1, int param2)
{
    SNDFXBUS* bus = &sndgs.fxbus[flags & ~FXFLAG_ALL];
    int result;

    if ((flags & FXFLAG_ALL) == 0) {
        flags |= FXFLAG_ALL;
    }
    if (type == FXTYPE_NONE) {
        value = 0;
    }
    bus->type = type;
    bus->param1 = param1;
    bus->param2 = param2;
    SNDDRV_resetfx(flags);
    if (sndgs.installed) {
        SNDSYS_entercritical();
    }
    result = SNDI_fxbuslevel(flags, value);
    if (sndgs.installed) {
        SNDSYS_leavecritical();
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxbuslevel);
#ifdef SKIP_ASM
// Sets the levels of an effect bus that the flags select (all of them without any), and applies them to every channel.
int SNDI_fxbuslevel(int flags, int value)
{
    int bus = flags & ~FXFLAG_ALL;
    int result;
    int i;

    if ((flags & FXFLAG_ALL) == 0) {
        flags |= FXFLAG_ALL;
    }
    if (flags & FXFLAG_MAINCPU) {
        sndgs.fxbus[bus].maincpulevel = value;
    }
    if (flags & FXFLAG_IOPCPU) {
        sndgs.fxbus[bus].iopcpulevel = value;
    }
    if (flags & FXFLAG_SPU) {
        sndgs.fxbus[bus].spulevel = value;
    }
    result = SNDDRV_setfxbuslevel(flags, value);
    if (result < 0) {
        return result;
    }
    if (sndgs.installed) {
        SNDSYS_entercritical();
        for (i = 0; i < sndgs.voicestotal; i++) {
            CHANPUB* chan = &sndgs.chan[i];

            SNDfxlevel(chan->handle, bus, chan->progfxlevel[bus]);
        }
        SNDSYS_leavecritical();
    }
    return 0;
}
#endif
