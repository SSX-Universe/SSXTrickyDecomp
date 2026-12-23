#include "common.h"

#ifdef SKIP_ASM
#include "realtimer.h"
#include "synctask.h"

extern int D_003BBABC; // the tick the timeout ends at (SSX 3's timertimeout)
extern int D_003BBAC0; // the tick of the last TIMER_elapsedticks call (timerlastelapsed)
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);
#ifdef SKIP_ASM
int TIMER_gettick(void)
{
    return D_003BBA8C;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_elapsedticks);
#ifdef SKIP_ASM
int TIMER_elapsedticks(void)
{
    int last = D_003BBAC0;
    int now = TIMER_gettick();
    D_003BBAC0 = now;
    return now - last;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_reset);
#ifdef SKIP_ASM
void TIMER_reset(void)
{
    D_003BBA8C = 0;
    D_003BBABC = D_003BBAC0 = D_003BBA8C;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_settimeout);
#ifdef SKIP_ASM
void TIMER_settimeout(int ticks)
{
    D_003BBABC = TIMER_gettick() + ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waittimeout);
#ifdef SKIP_ASM
void TIMER_waittimeout(void)
{
    while (!TIMER_testtimeout()) {
        SYNCTASK_run(0);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_testtimeout);
#ifdef SKIP_ASM
int TIMER_testtimeout(void)
{
    if (TIMER_gettick() - D_003BBABC > -1) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waitticks);
#ifdef SKIP_ASM
void TIMER_waitticks(int ticks)
{
    int end = TIMER_gettick() + ticks;
    while (TIMER_gettick() - end < 0) {
        SYNCTASK_run(0);
    }
}
#endif
