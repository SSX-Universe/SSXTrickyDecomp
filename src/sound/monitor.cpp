#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "monitor.h"
#endif
#include "realmem.h"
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

INCLUDE_ASM("sound/monitor", MONITOR_GetFreeInstance__8cMonitori);
#ifdef SKIP_ASM
int cMonitor::MONITOR_GetFreeInstance(int nth)
{
    for (int i = 0; i < 48; i++) {
        if (mMonitorInstance[i].IsFree()) {
            if (--nth == 0) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Create__8cMonitoriPM11cControllerFP11cControllerP16cMonitorInstance_iPviiii);
#ifdef SKIP_ASM
// Posts the callback in a free slot. Nested calls take successive free slots.
int cMonitor::MONITOR_Create(int time, tMonitorCallback callback, void* ptr, int a, int b, int c, int d)
{
    int slot = MONITOR_GetFreeInstance(++mReEntryCheck);
    if (slot >= 0) {
        mMonitorInstance[slot].Create(time, callback, ptr, a, b, c, d);
    }
    mReEntryCheck--;
    return slot;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Destroy__8cMonitori);
#ifdef SKIP_ASM
void cMonitor::MONITOR_Destroy(int slot)
{
    mMonitorInstance[slot].Reset();
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitor);
#ifdef SKIP_ASM
void cMonitor::MONITOR_DestroyAll()
{
    for (int i = 0; i < 48; i++) {
        mMonitorInstance[i].Reset();
    }
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerP16cMonitorInstance_i);
#ifdef SKIP_ASM
// Resets every slot that calls callback.
void cMonitor::MONITOR_DestroyAll(tMonitorCallback callback)
{
    for (int i = 0; i < 48; i++) {
        if (mMonitorInstance[i].Calls(callback)) {
            mMonitorInstance[i].Reset();
        }
    }
}
#endif

// The copies of the header's inline functions.
INCLUDE_ASM("sound/monitor", MONITOR_Delta__8cMonitor);

INCLUDE_ASM("sound/monitor", MONITOR_Counter__8cMonitor);

INCLUDE_ASM("sound/monitor", MONITOR_Paused__8cMonitor);

INCLUDE_ASM("sound/monitor", MONITOR_Resume__8cMonitor);

INCLUDE_ASM("sound/monitor", MONITOR_Pause__8cMonitor);

INCLUDE_ASM("sound/monitor", __tf8cMonitor);

INCLUDE_ASM("sound/monitor", func_00222F48__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00222F48(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
