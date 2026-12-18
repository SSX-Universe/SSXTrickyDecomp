#include "common.h"
#include "snd.h"
#include "sound/monitor.h"

INCLUDE_ASM("sound/monitor", _$_8cMonitor);
#ifdef SKIP_ASM
// 87%, see doc/problematic_functions.md
cMonitor::~cMonitor()
{
    func_002D09A0(MONITOR_Callback);
    D_00343128 = 0;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Update__8cMonitor);
#ifdef SKIP_ASM
// Counts the 100 Hz ticks while not paused.
void cMonitor::MONITOR_Update()
{
    if (!mPaused) {
        mCounter++;
    }
}
#endif
