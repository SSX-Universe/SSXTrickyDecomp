#include "common.h"
#include "sound/monitor.h"
#include "sound/controller.h"

INCLUDE_ASM("sound/controller", __11cControllerii14eSOUNDDEF_MODE);

INCLUDE_ASM("sound/controller", _$_11cController);
#ifdef SKIP_ASM
cController::~cController()
{
}
#endif

INCLUDE_ASM("sound/controller", Update__20cBankMonitorInstanceP11cControllerf);
#ifdef SKIP_ASM
void cBankMonitorInstance::Update(cController* Monitor, float Time)
{
    if (IsFree()) {
        return;
    }
    if (Time > 0.0f) {
        if (mCallback != 0) {
            (Monitor->*mCallback)(this, Time);
        }
        Update3D(Monitor, Time);
    }
}
#endif

INCLUDE_ASM("sound/controller", BANKMONITOR_Update__11cControllerf);
#ifdef SKIP_ASM
// Updates every bank monitor instance; time stands still for them while the monitor is paused.
void cController::BANKMONITOR_Update(float Time)
{
    if (mPaused) {
        Time = 0.0f;
    }
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Update(this, Time);
    }
}
#endif

INCLUDE_ASM("sound/controller", Update__16cMonitorInstanceP11cController);
#ifdef SKIP_ASM
void cMonitorInstance::Update(cController* ControlPtr)
{
    if (mEnabled == 0) {
        return;
    }
    mCountdown -= 10;
    if (mCountdown < 5) {
        if ((ControlPtr->*mCallback)(this) != 0) {
            Reset();
            return;
        }
        mCountdown += mCountReset;
    }
}
#endif

INCLUDE_ASM("sound/controller", MONITOR_Update__11cController);
#ifdef SKIP_ASM
// Unless monitoring is paused, runs the monitor's own update and then every callback slot on this controller.
void cController::MONITOR_Update()
{
    if (!cMonitor::mPaused) {
        cMonitor::MONITOR_Update();
        for (int i = 0; i < 48; i++) {
            mMonitorInstance[i].Update(this);
        }
    }
}
#endif

INCLUDE_ASM("sound/controller", func_0021EB70__11cControllerf);

INCLUDE_ASM("sound/controller", func_0021EBD8);

INCLUDE_ASM("sound/controller", __tf11cController);
