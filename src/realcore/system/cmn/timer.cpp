#include "common.h"

#ifdef SKIP_ASM
#include "realtimer.h"
#include "synctask.h"

// Descriptive name: SSX 3 (descriptive): timertimeout at 0x00450DE8.
extern int timertimeout; // the tick the timeout ends at (SSX 3's timertimeout)
// Descriptive name: SSX 3 (descriptive): timerlastelapsed at 0x00450DEC.
extern int timerlastelapsed; // the tick of the last TIMER_elapsedticks call (timerlastelapsed)
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);
#ifdef SKIP_ASM
int TIMER_gettick(void)
{
    return ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_elapsedticks);
#ifdef SKIP_ASM
int TIMER_elapsedticks(void)
{
    int last = timerlastelapsed;
    int now = TIMER_gettick();
    timerlastelapsed = now;
    return now - last;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_reset);
#ifdef SKIP_ASM
void TIMER_reset(void)
{
    ticks = 0;
    timertimeout = timerlastelapsed = ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_settimeout);
#ifdef SKIP_ASM
void TIMER_settimeout(int ticks)
{
    timertimeout = TIMER_gettick() + ticks;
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
    if (TIMER_gettick() - timertimeout > -1) {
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
