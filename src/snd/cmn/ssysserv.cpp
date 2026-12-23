#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserveraddclient__FPFv_v);
#ifdef SKIP_ASM
void iSNDserveraddclient(void (*callback)(void))
{
    D_00350FB8.serverclient[D_00350FB8.numserverclients] = callback;
    D_00350FB8.numserverclients++;
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserverremoveclient__FPFv_v);
#ifdef SKIP_ASM
// 93.5%, see doc/problematic_functions.md
void iSNDserverremoveclient(void (*client)())
{
    for (int i = 0; i < D_00350FB8.numserverclients; i++) {
        if (D_00350FB8.serverclient[i] == client) {
            D_00350FB8.numserverclients--;
            for (; i < D_00350FB8.numserverclients; i++) {
                D_00350FB8.serverclient[i] = D_00350FB8.serverclient[i + 1];
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", SNDSYS_service);
#ifdef SKIP_ASM
// 78.7%, see doc/problematic_functions.md
void SNDSYS_service()
{
    if (D_00350FB8.installed) {
        for (int i = 0; i < D_00350FB8.numserverclients; i++) {
            D_00350FB8.serverclient[i]();
        }
    }
}
#endif
