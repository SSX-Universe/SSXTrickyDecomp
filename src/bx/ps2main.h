#ifndef BX_PS2MAIN_H
#define BX_PS2MAIN_H

#include "bx/appman.h"

// Mark the space before the heap and below the stack, and report how much of it was used.
void func_00182680(unsigned int* preHeapEnd, unsigned int* preHeapStart, unsigned int* stackBase);
void func_00182728();
// Sets up the engine (still asm).
void bxInit();
// Sets up the engine and creates the execution manager.
cExecutionMan* bxInitExecution();

// The interrupt handler that calls its argument with the FPU registers saved (still asm).
int callWithFpuSaved(int cause, void* arg, void* addr);

// The PS2 execution manager. It runs a timer thread, signalled from an interrupt handler on every vblank.  Size 0x4030.
class cPS2ExecutionMan : public cExecutionMan {
public:
    virtual ~cPS2ExecutionMan();
    virtual void init();
    virtual void purge();
    // Sleeps the main thread until wakeup().
    virtual void wait();
    virtual void wakeup();
    // The interrupt handler's callback: signals the timer thread.
    static void _timerFunction();
    // The timer thread: runs the application's end-of-vblank work once per signal.
    static void _timerThreadFunc(void* arg);

    /* 0x0000 */ // (vtable pointer)
    /* 0x0004 */ int MainThreadId;
    /* 0x0008 */ int MainThreadPriority;
    /* 0x000C */ int HaltSema;
    /* 0x0010 */ int Waiting;
    /* 0x0014 */ char Unknown14[0xC];
    /* 0x0020 */ char TimerStack[0x4000];
    /* 0x4020 */ int TimerThreadId;
    /* 0x4024 */ int TimerSema;
    /* 0x4028 */ int IntcHandlerId;
    /* 0x402C */ char Unknown402C[4];
};

#endif /* BX_PS2MAIN_H */
