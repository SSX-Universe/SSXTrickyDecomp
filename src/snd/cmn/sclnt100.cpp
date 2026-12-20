#include "common.h"

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_add100hzclient);
#ifdef SKIP_ASM
#include "snd_internal.h"

void SNDSYS_add100hzclient(void (*callback)(void))
{
    if (D_00350FB8.installed) {
        D_00350FB8.serverclient100hz[D_00350FB8.numserverclients100hz] = callback;
        D_00350FB8.numserverclients100hz++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sclnt100", func_002D09A0);
