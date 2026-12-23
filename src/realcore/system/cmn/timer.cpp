#include "common.h"

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_elapsedticks);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_reset);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_settimeout);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waittimeout);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_testtimeout);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waitticks);
