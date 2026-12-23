// The first half of SSX 3's sound/monitor.
#include "common.h"
#include "snd2.h"
#include "sound/monitor.h"

INCLUDE_ASM("_Unknown/tu_00222998", __16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::cMonitorInstance()
{
    mEnabled = 0;
    mCountReset = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", _$_16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::~cMonitorInstance()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", Create__16cMonitorInstanceiPM11cControllerFP11cControllerP16cMonitorInstance_iPviiii);
#ifdef SKIP_ASM
void cMonitorInstance::Create(int delayMs, tMonitorCallback callback, void* ptr, int data1, int data2, int data3,
                              int data4)
{
    Reset();
    CountReset(delayMs);
    mCallback = callback;
    mPtr = ptr;
    mData1 = data1;
    mData2 = data2;
    mData3 = data3;
    mData4 = data4;
    Enable();
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", IsFree__16cMonitorInstance);
#ifdef SKIP_ASM
// A slot with no count to reload is free.
bool cMonitorInstance::IsFree()
{
    return mCountReset == -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", Reset__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Reset()
{
    Disable();
    CountReset(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", CountReset__16cMonitorInstancei);
#ifdef SKIP_ASM
void cMonitorInstance::CountReset(int count)
{
    mCountReset = count;
    mCountdown = count;
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", Enable__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Enable()
{
    mEnabled = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", Disable__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Disable()
{
    mEnabled = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", MONITOR_Callback__Fv);
#ifdef SKIP_ASM
void MONITOR_Callback()
{
    D_00343128->MONITOR_Update();
}
#endif

INCLUDE_ASM("_Unknown/tu_00222998", __8cMonitor14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cMonitor::cMonitor(eSOUNDDEF_MODE audioMode)
    : cSndPlayOpts(audioMode), mCounter(0), mLastCounter(0), mReEntryCheck(0)
{
    D_00343128 = this;
    SNDSYS_add100hzclient(MONITOR_Callback);
}
#endif
