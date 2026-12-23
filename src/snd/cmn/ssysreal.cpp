#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd_internal.h"
#include "synctask.h"

extern int D_00350764; // whether SNDREAL_systemtask is added yet (SSX 3's systaskadded)
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDSYS_inited);
#ifdef SKIP_ASM
int SNDSYS_inited(void)
{
    return D_00350FB8.installed;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDREAL_systemtask__Fii);
#ifdef SKIP_ASM
// The task SNDSYS_vectortoreal gives SYNCTASK_add: runs the sound system's server clients.
int SNDREAL_systemtask(int, int)
{
    SNDSYS_service();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDREAL_abortmsg__FPc);
#ifdef SKIP_ASM
void SNDREAL_abortmsg(char*)
{
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDSYS_vectortoreal);
#ifdef SKIP_ASM
int SNDSYS_vectortoreal()
{
    D_00350FB8.sso.vec.abortmsg = SNDREAL_abortmsg;
    if (D_00350764 == 0) {
        SYNCTASK_add(reinterpret_cast<int (*)()>(SNDREAL_systemtask), 0, 1);
        D_00350764 = 1;
    }
    return 0;
}
#endif
