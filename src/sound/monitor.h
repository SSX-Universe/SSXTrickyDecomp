#ifndef SOUND_MONITOR_H
#define SOUND_MONITOR_H

#include "common.h"
#include "sound/sndplayopts.h"

class cController;
class cMonitorInstance;
// A callback of a monitor slot: a member of the full sound system, called with the slot (cController's base
// cMusicSys sits at offset 0, so music callbacks need no adjustment).
typedef int (cController::*tMonitorCallback)(cMonitorInstance*);

// One periodic callback slot of cMonitor. Size 0x2C. Only what decompiled code uses is declared.
class cMonitorInstance {
public:
    ~cMonitorInstance();

    /* 0x00 */ char Unknown00[0x2C];
};

// Tracks the sounds started through it. Only the members used by decompiled code are declared.
class cMonitor : public cSndPlayOpts {
public:
    cMonitor(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cMonitor();
    virtual void MONITOR_Update(); // the vtable's one new slot
    // Starts a callback that runs after time (ms) and each time it asks for (SSX 3's name and argument layout).
    void MONITOR_Create(int time, tMonitorCallback callback, void* ptr, int a, int b, int c, int d);
    void MONITOR_DestroyAll(tMonitorCallback callback); // frees every slot that would call callback

    /* 0x80 */ volatile int mCounter;
    /* 0x84 */ volatile int Unknown84;
    /* 0x88 */ volatile int Unknown88;
    /* 0x8C */ int mPaused;
    /* 0x90 */ cMonitorInstance mMonitorInstance[48];
};

// The monitor the 100 Hz callback drives; set by the constructor, cleared by the destructor.
extern cMonitor* D_00343128;

// The 100 Hz callback that drives D_00343128.
void MONITOR_Callback();

#endif /* SOUND_MONITOR_H */
