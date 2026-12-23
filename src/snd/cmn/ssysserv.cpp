#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserveraddclient__FPFv_v);
#ifdef SKIP_ASM
void iSNDserveraddclient(void (*callback)(void))
{
    sndgs.serverclient[sndgs.numserverclients] = callback;
    sndgs.numserverclients++;
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserverremoveclient__FPFv_v);
#ifdef SKIP_ASM
void iSNDserverremoveclient(void (*client)())
{
    for (int i = 0; i < sndgs.numserverclients; i++) {
        if (sndgs.serverclient[i] == client) {
            sndgs.numserverclients--;
            for (; i < sndgs.numserverclients; i++) {
                sndgs.serverclient[i] = sndgs.serverclient[i + 1];
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", SNDSYS_service);
#ifdef SKIP_ASM
void SNDSYS_service()
{
    if (sndgs.installed) {
        for (int i = 0; i < sndgs.numserverclients; i++) {
            sndgs.serverclient[i]();
        }
    }
}
#endif
