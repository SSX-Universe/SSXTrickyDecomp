#ifndef BX_PS2MAIN_H
#define BX_PS2MAIN_H

#include "bx/appman.h"

// The CD drive's clock. The fields are BCD.
struct sceCdCLOCK {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
};

extern "C" {
void func_00309088(int mode); // sceSifInitRpc
int sceCdInit(int mode);
int func_002E9660(int media); // sets the media mode
int sceCdReadClock(sceCdCLOCK* clock);
int ps2sdk__sceSifRebootIop(const char* image);
int ps2sdk__sceSifSyncIop();
int ps2sdk__sceSifLoadModule(const char* path, int argc, const char* argv);
int sceFsReset();
int func_002F10C8();         // starts the memory card library
int func_002E7078(int mode); // starts the pad library
void* EndOfHeap();
// Starts the library's threads (SSX 3's name). include/realthread.h declares it without an argument, which fits its body;
// bxInit passes a 0.
void THREAD_init(int unused);
int func_002CD798(void* start, int size); // gives the library its heap
void REAL__inittimer(int hz);
}

// Mark the space before the heap and below the stack, and report how much of it was used.
void func_00182680(unsigned int* preHeapEnd, unsigned int* preHeapStart, unsigned int* stackBase);
void func_00182728();
// Boot-time set-up: the IOP and its modules, the random numbers, the heap, the timer and the file system.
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
