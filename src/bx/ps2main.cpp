#include "common.h"
#include "bx/ps2main.h"
#include "eekernel.h"
#include <string.h>
#include "realmem.h"

INCLUDE_ASM("bx/ps2main", _$_16cPS2ExecutionMan);
#ifdef SKIP_ASM
cPS2ExecutionMan::~cPS2ExecutionMan()
{
}
#endif

INCLUDE_ASM("bx/ps2main", init__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::init()
{
    MainThreadId = GetThreadId();
    ThreadParam status;
    libc__unoptimized_memset(&status, 0, sizeof(status));
    ReferThreadStatus(MainThreadId, &status);
    MainThreadPriority = status.currentPriority;

    SemaParam haltParam;
    libc__unoptimized_memset(&haltParam, 0, sizeof(haltParam));
    HaltSema = CreateSema(&haltParam);
    Waiting = 0;

    SemaParam sema;
    libc__unoptimized_memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x400;
    TimerSema = CreateSema(&sema);
    ThreadParam thread;
    libc__unoptimized_memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = _timerThreadFunc;
    thread.stack = TimerStack;
    thread.stackSize = sizeof(TimerStack);
    thread.initPriority = MainThreadPriority - 1;
    thread.currentPriority = MainThreadPriority - 1;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    TimerThreadId = CreateThread(&thread);
    StartThread(TimerThreadId, this);

    DisableIntc(3);
    IntcHandlerId = AddIntcHandler2(3, callWithFpuSaved, 0, reinterpret_cast<void*>(reinterpret_cast<unsigned int>(_timerFunction)));
    EnableIntc(3);
}
#endif

INCLUDE_ASM("bx/ps2main", purge__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::purge()
{
    DisableIntc(3);
    RemoveIntcHandler(3, IntcHandlerId);
    EnableIntc(3);
    TerminateThread(TimerThreadId);
    DeleteThread(TimerThreadId);
    DeleteSema(TimerSema);
    DeleteSema(HaltSema);
}
#endif

INCLUDE_ASM("bx/ps2main", _timerFunction__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::_timerFunction()
{
    iSignalSema(static_cast<cPS2ExecutionMan*>(D_00337C58->ExecutionMan)->TimerSema);
}
#endif

INCLUDE_ASM("bx/ps2main", _timerThreadFunc__16cPS2ExecutionManPv);
#ifdef SKIP_ASM
void cPS2ExecutionMan::_timerThreadFunc(void* arg)
{
    cPS2ExecutionMan* self = static_cast<cPS2ExecutionMan*>(arg);
    for (;;) {
        WaitSema(self->TimerSema);
        D_00337C58->OnVBlankEnd();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", wait__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::wait()
{
    Waiting = 1;
    WaitSema(HaltSema);
    Waiting = 0;
    while (PollSema(HaltSema) == HaltSema) {
    }
}
#endif

INCLUDE_ASM("bx/ps2main", wakeup__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::wakeup()
{
    if (Waiting) {
        SignalSema(HaltSema);
    }
}
#endif

INCLUDE_ASM("bx/ps2main", func_00182680);

INCLUDE_ASM("bx/ps2main", func_00182728);

INCLUDE_ASM("bx/ps2main", bxInit__Fv);

INCLUDE_ASM("bx/ps2main", bxInitExecution__Fv);
#ifdef SKIP_ASM
cExecutionMan* bxInitExecution()
{
    bxInit();
    return new ("PS2ExecutionMan", 0) cPS2ExecutionMan;
}
#endif

INCLUDE_ASM("bx/ps2main", cPS2ExecutionMan___rtti_init);

INCLUDE_ASM("bx/ps2main", _$_13cExecutionMan);
#ifdef SKIP_ASM
cExecutionMan::~cExecutionMan()
{
}
#endif

INCLUDE_ASM("bx/ps2main", cExecutionMan___rtti_init);
