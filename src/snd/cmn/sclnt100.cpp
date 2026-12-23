#include "common.h"

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_add100hzclient);
#ifdef SKIP_ASM
#include "snd.h"
#include "snd_internal.h"

void SNDSYS_add100hzclient(void (*callback)(void))
{
    if (D_00350FB8.installed) {
        D_00350FB8.serverclient100hz[D_00350FB8.numserverclients100hz] = callback;
        D_00350FB8.numserverclients100hz++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_remove100hzclient);
#ifdef SKIP_ASM
void SNDSYS_remove100hzclient(void (*client)(void))
{
    int i;
    if (D_00350FB8.installed) {
        SNDSYS_entercritical();
        for (i = 0; i < D_00350FB8.numserverclients100hz; i++) {
            if (D_00350FB8.serverclient100hz[i] == client) {
                D_00350FB8.numserverclients100hz--;
                for (; i < D_00350FB8.numserverclients100hz; i++) {
                    D_00350FB8.serverclient100hz[i] = D_00350FB8.serverclient100hz[i + 1];
                }
                break;
            }
        }
        SNDSYS_leavecritical();
    }
}
#endif
