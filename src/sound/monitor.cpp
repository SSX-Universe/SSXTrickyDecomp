#include "common.h"
#include "snd.h"
#include "sound/monitor.h"

INCLUDE_ASM("sound/monitor", _$_8cMonitor);
#ifdef SKIP_ASM
cMonitor::~cMonitor()
{
    SNDSYS_remove100hzclient(MONITOR_Callback);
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

INCLUDE_ASM("sound/monitor", func_00222C50);

INCLUDE_ASM("sound/monitor", MONITOR_Create__8cMonitoriPM11cControllerFP11cControllerP16cMonitorInstance_iPviiii);

INCLUDE_ASM("sound/monitor", func_00222D98);

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitor);

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerP16cMonitorInstance_i);

INCLUDE_ASM("sound/monitor", func_00222E98);

INCLUDE_ASM("sound/monitor", func_00222EC8);

INCLUDE_ASM("sound/monitor", func_00222ED8);

INCLUDE_ASM("sound/monitor", func_00222EE0);

INCLUDE_ASM("sound/monitor", func_00222EE8);

INCLUDE_ASM("sound/monitor", __tf8cMonitor);

INCLUDE_ASM("sound/monitor", func_00222F48);
