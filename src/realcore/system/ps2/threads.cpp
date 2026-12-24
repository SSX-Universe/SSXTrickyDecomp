#include "common.h"

struct tSleeper {
    /* 0x0 */ int tick; // when to wake it, or 0 for a free slot
    /* 0x4 */ int thread;
};
// Descriptive name: The threads sleeping until a tick (256 slots).
extern tSleeper gSleepers[256];

#ifdef SKIP_ASM
#include "realthread.h"
#include "eekernel.h"
#include "realmemlib.h"
#include "realtimer.h"
#include "synctask.h"

// Descriptive name: a sleeping thread (THREAD_yieldticks).

// Descriptive name: The main thread's id.
extern int gMainThreadId;   // the main thread's id
extern int D_003BBA48;   // the lock of gSleepers
// Descriptive name: The stack of the last thread that ended, until it is freed.
extern void* gEndedThreadStack; // the stack of the last thread that ended, until func_002CEE88 frees it
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CEE88);
#ifdef SKIP_ASM
// The synchronous task THREAD_exit queues: frees the ended thread's stack.
int func_002CEE88(void)
{
    REAL__MEM_free(gEndedThreadStack);
    gEndedThreadStack = 0;
    SYNCTASK_del(func_002CEE88);
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_init);
#ifdef SKIP_ASM
void THREAD_init(int)
{
    gMainThreadId = GetThreadId();
    ChangeThreadPriority(gMainThreadId, 100);
    D_003BBA48 = func_002CF468();
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_create);
#ifdef SKIP_ASM
int THREAD_create(void (*entry)(void* arg), int stackSize, int priority, int arg4, THREAD* thread)
{
    return THREAD_createparam(entry, 0, stackSize, priority, arg4, thread);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_createparam);
#ifdef SKIP_ASM
int THREAD_createparam(void (*entry)(void* arg), void* arg, int stackSize, int priority, int arg5, THREAD* thread)
{
    struct ThreadParam param;
    void* stack;
    if (stackSize == 0) {
        stackSize = 0x2000;
    }
    stack = REAL__MEM_alloc("Thread stack", stackSize, 0x10);
    param.entry = entry;
    param.gpReg = &_gp;
    param.stack = stack;
    param.stackSize = stackSize;
    param.initPriority = priority;
    thread->priority = priority;
    thread->stackSize = stackSize;
    thread->Unknown00 = 0;
    thread->Unknown0C = 0;
    thread->Unknown14 = 0;
    thread->Unknown18 = 0;
    if ((thread->id = CreateThread(&param)) == 0) {
        REAL__MEM_free(stack);
        return 0;
    }
    StartThread(thread->id, arg);
    return thread->id;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_destroy);
#ifdef SKIP_ASM
void THREAD_destroy(THREAD* thread)
{
    struct ThreadParam status;
    void* stack;
    int id;
    if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    ReferThreadStatus(id, &status);
    stack = status.stack;
    TerminateThread(id);
    REAL__MEM_free(stack);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF068);
#ifdef SKIP_ASM
// Runs in the timer interrupt. Wakes the first thread whose sleep is over (a free slot counts as one, so thread 0 is
// woken for it) and stops being a timer callback once no slot before that one is waiting.
void func_002CF068(void)
{
    int waiting = 0;
    tSleeper* sleeper = gSleepers;
    int i;
    for (i = 0; i < 256; i++, sleeper++) {
        if (libticks >= sleeper->tick) {
            iWakeupThread(sleeper->thread);
            sleeper->thread = 0;
            sleeper->tick = 0;
            break;
        }
        if (sleeper->tick > 0) {
            waiting = 1;
        }
    }
    if (waiting == 0) {
        func_002CF608(func_002CF068);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yieldticks);
#ifdef SKIP_ASM
void THREAD_yieldticks(int ticks)
{
    tSleeper* sleeper = gSleepers;
    int i;
    if (ticks > 0) {
        func_002CF4D0(D_003BBA48);
        for (i = 0; i < 256; i++, sleeper++) {
            if (sleeper->tick == 0) {
                sleeper->tick = TIMER_gettick() + ticks;
                sleeper->thread = GetThreadId();
                break;
            }
        }
        func_002CF598(func_002CF068);
        func_002CF550(D_003BBA48);
        SleepThread();
    } else {
        RotateThreadReadyQueue(128);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yield);
#ifdef SKIP_ASM
// Any time of a tick or more sleeps for just one tick.
void THREAD_yield(int ms)
{
    int ticks;
    if (ms != 0) {
        ticks = ms * TIMERhz / 1000;
        if (ticks > 1) {
            ticks = 1;
        }
        THREAD_yieldticks(ticks);
    } else {
        RotateThreadReadyQueue(128);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_iscurrent);
#ifdef SKIP_ASM
int THREAD_iscurrent(THREAD* thread)
{
    int id;

    id = GetThreadId();
    if (thread == 0) {
        return id == gMainThreadId;
    }
    if (thread == reinterpret_cast<THREAD*>(-1)) {
        return 1;
    }
    return id == thread->id;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_getpriority);
#ifdef SKIP_ASM
int THREAD_getpriority(THREAD* thread)
{
    struct ThreadParam status;
    int id;

    if (thread == 0) {
        id = gMainThreadId;
    } else if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    ReferThreadStatus(id, &status);
    return status.currentPriority;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_setpriority);
#ifdef SKIP_ASM
int THREAD_setpriority(THREAD* thread, int priority)
{
    int id;

    if (thread == 0) {
        id = gMainThreadId;
    } else if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    return ChangeThreadPriority(id, priority);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_testexit);
#ifdef SKIP_ASM
int THREAD_testexit(THREAD* thread)
{
    struct ThreadParam status;
    return ReferThreadStatus(thread->id, &status);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_waitexit);
#ifdef SKIP_ASM
int THREAD_waitexit(THREAD* thread)
{
    struct ThreadParam status;
    while (ReferThreadStatus(thread->id, &status) != 0) {
    }
    return 1;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_exit);
#ifdef SKIP_ASM
void THREAD_exit(void)
{
    struct ThreadParam status;
    ReferThreadStatus(GetThreadId(), &status);
    while (gEndedThreadStack != 0) {
        func_002CEE88();
    }
    gEndedThreadStack = status.stack;
    SYNCTASK_add(func_002CEE88, 0, 0);
    ExitDeleteThread();
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF3C0);
#ifdef SKIP_ASM
int func_002CF3C0(void)
{
    struct SemaParam param;
    param.initCount = 0;
    param.maxCount = 1;
    return CreateSema(&param);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF3E8);
#ifdef SKIP_ASM
int func_002CF3E8(int sema)
{
    return DeleteSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF408);
#ifdef SKIP_ASM
int func_002CF408(int sema)
{
    return SignalSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF428);
#ifdef SKIP_ASM
int func_002CF428(int sema)
{
    return WaitSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF448);
#ifdef SKIP_ASM
int func_002CF448(int sema)
{
    return PollSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF468);
#ifdef SKIP_ASM
// Creates a semaphore for use as a mutex.
int func_002CF468(void)
{
    struct SemaParam param;
    int sema;
    param.maxCount = 1;
    param.initCount = 1;
    sema = CreateSema(&param);
    gSemaOwners[sema].count = 0;
    gSemaOwners[sema].owner = 0;
    return sema;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF4B0);
#ifdef SKIP_ASM
int func_002CF4B0(int sema)
{
    return DeleteSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF4D0);
#ifdef SKIP_ASM
// Takes the mutex; the owning thread may take it again (the lock counts).
void func_002CF4D0(int sema)
{
    if (gSemaOwners[sema].owner == GetThreadId()) {
        gSemaOwners[sema].count++;
    } else {
        WaitSema(sema);
        gSemaOwners[sema].owner = GetThreadId();
        gSemaOwners[sema].count++;
    }
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
tSleeper gSleepers[256] = { { 0, 0 } };

#include "realthread.h"

tSemaLock gSemaOwners[256] = { { 0, 0 } };
