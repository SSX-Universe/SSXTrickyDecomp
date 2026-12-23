#ifndef SOUND_MONITOR_H
#define SOUND_MONITOR_H

// The inline functions of cMonitor have out-of-line copies in sound/monitor (#pragma implementation in the .cpp).
#pragma interface

#include "common.h"
#include "sound/sndplayopts.h"

class cController;
class cMonitorInstance;
// A callback of a monitor slot: a member of the full sound system, called with the slot (cController's base
// cMusicSys sits at offset 0, so music callbacks need no adjustment).
typedef int (cController::*tMonitorCallback)(cMonitorInstance*);

// One periodic callback slot of cMonitor. Size 0x2C. The names are SSX 3's.
class cMonitorInstance {
public:
    cMonitorInstance();
    ~cMonitorInstance();
    // Sets the slot up to run the callback after delayMs.
    void Create(int delayMs, tMonitorCallback callback, void* ptr, int data1, int data2, int data3, int data4);
    bool IsFree();
    void Reset(); // disables the slot and clears its countdown
    void CountReset(int count);
    void Enable();
    void Disable();
    // Whether callback is the one this slot calls. Descriptive name; written in place it does not match.
    int Calls(tMonitorCallback callback) { return callback == mCallback; }
    // Counts the slot down and runs its callback on controller when it reaches zero (SSX 3's name and signature).
    void Update(cController* ControlPtr);

    /* 0x00 */ int mEnabled;
    /* 0x04 */ int mCountReset;
    /* 0x08 */ int mCountdown;
    /* 0x0C */ tMonitorCallback mCallback;
    /* 0x14 */ int mCounter;
    /* 0x18 */ void* mPtr;
    /* 0x1C */ int mData1;
    /* 0x20 */ int mData2;
    /* 0x24 */ int mData3;
    /* 0x28 */ int mData4;
};

// Tracks the sounds started through it. Only the members used by decompiled code are declared.
class cMonitor : public cSndPlayOpts {
public:
    cMonitor(eSOUNDDEF_MODE audioMode);
    ~cMonitor();
    virtual void MONITOR_Update(); // the vtable's one new slot
    // SSX 3's names.
    void MONITOR_Pause() { mPaused = 1; }
    void MONITOR_Resume() { mPaused = 0; }
    int MONITOR_Paused() { return mPaused; }
    int MONITOR_Counter() { return mCounter; }
    // Seconds since the last call (the counter runs at 100 Hz).
    // 83.3%, see doc/problematic_functions.md
    float MONITOR_Delta()
    {
        int counter = mCounter;
        int last = mLastCounter;
        mLastCounter = counter;
        return (counter - last) / 100.0f;
    }
    int MONITOR_GetFreeInstance(int nth); // the index of the nth free callback slot, or -1
    // Starts a callback that runs after time (ms) and each time it asks for; returns its slot, or -1.
    int MONITOR_Create(int time, tMonitorCallback callback, void* ptr, int a, int b, int c, int d);
    void MONITOR_Destroy(int slot); // resets one slot
    void MONITOR_DestroyAll(); // resets every slot
    void MONITOR_DestroyAll(tMonitorCallback callback); // frees every slot that would call callback

    // The three counters are volatile in the PSP build's debug info too (cMonitor, at 0x8C, 0x90 and 0x94 there): the
    // 100 Hz callback changes them from another thread.
    /* 0x80 */ volatile int mCounter;
    /* 0x84 */ volatile int mLastCounter;
    /* 0x88 */ volatile int mReEntryCheck;
    /* 0x8C */ int mPaused;
    /* 0x90 */ cMonitorInstance mMonitorInstance[48];
};

// The monitor the 100 Hz callback drives; set by the constructor, cleared by the destructor.
extern cMonitor* D_00343128;

// The 100 Hz callback that drives D_00343128.
void MONITOR_Callback();

#endif /* SOUND_MONITOR_H */
