#include "common.h"
#include "bx/ps2main.h"
#include "eekernel.h"
#include <string.h>
#include "realmem.h"
#include "bx/bxutil.h"
#include "cdvd_internal.h"
#include "eeasm.h"
#include "filesys_internal.h"
#include "gamesock_libc.h"
#include "realthread.h"
#include "realtimer.h"

// Descriptive name: The end of the marked memory before the heap.
extern unsigned int* gPreHeapEnd;
// Descriptive name: The start of the marked memory before the heap.
extern unsigned int* gPreHeapStart;
// Descriptive name: The start of the marked memory after the heap.
extern unsigned int* gPostHeapStart;
// Descriptive name: The end of the marked memory after the heap.
extern unsigned int* gPostHeapEnd;

void debug_printf(const char* format, ...);

INCLUDE_ASM("bx/ps2main", callWithFpuSaved__FiPvT1);
#ifdef SKIP_ASM
// One FPU register to or from an operand, through $2, and the operands for eight of them.
#define FPR_SAVE(reg, operand) "mfc1 $2, $f" #reg "\n\tsw $2, %" #operand "\n\t"
#define FPR_LOAD(reg, operand) "lw $2, %" #operand "\n\tmtc1 $2, $f" #reg "\n\t"
#define FPR_SLOTS(c, i)                                                                                             \
    c(save[i]), c(save[i + 1]), c(save[i + 2]), c(save[i + 3]), c(save[i + 4]), c(save[i + 5]), c(save[i + 6]),     \
        c(save[i + 7])

// The interrupt handler that the execution manager installs: calls arg with the cause, keeping the FPU registers (the
// form is the SSX 3 decomp's; see doc/evidence/handwritten_asm.tsv for the hand-written part).
int callWithFpuSaved(int cause, void* arg, void* addr)
{
    int save[32];
    asm volatile(FPR_SAVE(0, 0) FPR_SAVE(1, 1) FPR_SAVE(2, 2) FPR_SAVE(3, 3)
                 FPR_SAVE(4, 4) FPR_SAVE(5, 5) FPR_SAVE(6, 6) FPR_SAVE(7, 7)
                 : FPR_SLOTS("=m", 0) : : "$2");
    asm volatile(FPR_SAVE(8, 0) FPR_SAVE(9, 1) FPR_SAVE(10, 2) FPR_SAVE(11, 3)
                 FPR_SAVE(12, 4) FPR_SAVE(13, 5) FPR_SAVE(14, 6) FPR_SAVE(15, 7)
                 : FPR_SLOTS("=m", 8) : : "$2");
    asm volatile(FPR_SAVE(16, 0) FPR_SAVE(17, 1) FPR_SAVE(18, 2) FPR_SAVE(19, 3)
                 FPR_SAVE(20, 4) FPR_SAVE(21, 5) FPR_SAVE(22, 6) FPR_SAVE(23, 7)
                 : FPR_SLOTS("=m", 16) : : "$2");
    asm volatile(FPR_SAVE(24, 0) FPR_SAVE(25, 1) FPR_SAVE(26, 2) FPR_SAVE(27, 3)
                 FPR_SAVE(28, 4) FPR_SAVE(29, 5) FPR_SAVE(30, 6) FPR_SAVE(31, 7)
                 : FPR_SLOTS("=m", 24) : : "$2");
    reinterpret_cast<void (*)(int)>(reinterpret_cast<unsigned int>(arg))(cause);
    asm volatile(FPR_LOAD(0, 0) FPR_LOAD(1, 1) FPR_LOAD(2, 2) FPR_LOAD(3, 3)
                 FPR_LOAD(4, 4) FPR_LOAD(5, 5) FPR_LOAD(6, 6) FPR_LOAD(7, 7)
                 : : FPR_SLOTS("m", 0) : "$2");
    asm volatile(FPR_LOAD(8, 0) FPR_LOAD(9, 1) FPR_LOAD(10, 2) FPR_LOAD(11, 3)
                 FPR_LOAD(12, 4) FPR_LOAD(13, 5) FPR_LOAD(14, 6) FPR_LOAD(15, 7)
                 : : FPR_SLOTS("m", 8) : "$2");
    asm volatile(FPR_LOAD(16, 0) FPR_LOAD(17, 1) FPR_LOAD(18, 2) FPR_LOAD(19, 3)
                 FPR_LOAD(20, 4) FPR_LOAD(21, 5) FPR_LOAD(22, 6) FPR_LOAD(23, 7)
                 : : FPR_SLOTS("m", 16) : "$2");
    asm volatile(FPR_LOAD(24, 0) FPR_LOAD(25, 1) FPR_LOAD(26, 2) FPR_LOAD(27, 3)
                 FPR_LOAD(28, 4) FPR_LOAD(29, 5) FPR_LOAD(30, 6) FPR_LOAD(31, 7)
                 : : FPR_SLOTS("m", 24) : "$2");
    EE_SYNC();
    EE_EI();
    return 1;
}
#undef FPR_SAVE
#undef FPR_LOAD
#undef FPR_SLOTS
#endif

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
    memset(&status, 0, sizeof(status));
    ReferThreadStatus(MainThreadId, &status);
    MainThreadPriority = status.currentPriority;

    SemaParam haltParam;
    memset(&haltParam, 0, sizeof(haltParam));
    HaltSema = CreateSema(&haltParam);
    Waiting = 0;

    SemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x400;
    TimerSema = CreateSema(&sema);
    ThreadParam thread;
    memset(&thread, 0, sizeof(thread));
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
    iSignalSema(static_cast<cPS2ExecutionMan*>(cAppMan::TheAppMan->ExecutionMan)->TimerSema);
}
#endif

INCLUDE_ASM("bx/ps2main", _timerThreadFunc__16cPS2ExecutionManPv);
#ifdef SKIP_ASM
void cPS2ExecutionMan::_timerThreadFunc(void* arg)
{
    cPS2ExecutionMan* self = static_cast<cPS2ExecutionMan*>(arg);
    for (;;) {
        WaitSema(self->TimerSema);
        cAppMan::TheAppMan->OnVBlankEnd();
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

INCLUDE_ASM("bx/ps2main", markFreeMemory__FPUiT0T0);
#ifdef SKIP_ASM
// Fills the space before the heap and the stack below this frame with a marker, for reportUsedMemory to measure.
void markFreeMemory(unsigned int* preHeapEnd, unsigned int* preHeapStart, unsigned int* stackBase)
{
    unsigned int here[4];
    gPreHeapEnd = preHeapEnd;
    gPreHeapStart = preHeapStart;
    gPostHeapStart = stackBase;
    gPostHeapEnd = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned int>(here) | 0xFFFF);
    for (unsigned int* p = preHeapStart; p < preHeapEnd; p++) {
        *p = 0xDEAFC0ED;
    }
    for (unsigned int* q = stackBase; q < here - 0x100; q++) {
        *q = 0xDEAFC0ED;
    }
}
#endif

INCLUDE_ASM("bx/ps2main", reportUsedMemory__Fv);
#ifdef SKIP_ASM
// Reports how much of both was used.
void reportUsedMemory()
{
    if (!gPreHeapEnd) {
        return;
    }
    unsigned int* p = gPreHeapEnd - 1;
    for (; p >= gPreHeapStart; p--) {
        if (*p != 0xDEAFC0ED) {
            break;
        }
    }
    debug_printf("Pre heap space used: %d\n", p - gPreHeapStart);
    p = gPostHeapStart;
    while (*p == 0xDEAFC0ED) {
        p++;
    }
    debug_printf("Post heap space used: %d\n", gPostHeapEnd - p);
}
#endif

INCLUDE_ASM("bx/ps2main", bxInit__Fv);
#ifdef SKIP_ASM
void bxInit()
{
    func_00309088(0);
    sceCdInit(0);
    func_002E9660(2);
    debug_printf("Rebooting IOP: IOPRP224.IMG\n");
    while (!ps2sdk__sceSifRebootIop("cdrom0:\\DATA\\MODULES\\IOPRP224.IMG;1")) {
    }
    while (!ps2sdk__sceSifSyncIop()) {
    }
    debug_printf("Done rebooting IOP.\n");
    func_00309088(0);
    sceCdInit(0);
    func_002E9660(2);
    sceFsReset();
    debug_printf("Loading SIO2MAN.IRX\n");
    while (ps2sdk__sceSifLoadModule("cdrom0:\\DATA\\MODULES\\SIO2MAN.IRX;1", 0, 0) < 0) {
    }
    debug_printf("Loading PADMAN.IRX\n");
    while (ps2sdk__sceSifLoadModule("cdrom0:\\DATA\\MODULES\\PADMAN.IRX;1", 0, 0) < 0) {
    }
    debug_printf("Loading LIBSD.IRX\n");
    while (ps2sdk__sceSifLoadModule("cdrom0:\\DATA\\MODULES\\LIBSD.IRX;1", 0, 0) < 0) {
    }
    debug_printf("Loading SNDDRV.IRX\n");
    while (ps2sdk__sceSifLoadModule("cdrom0:\\DATA\\MODULES\\SNDDRV.IRX;1", 0, 0) < 0) {
    }
    debug_printf("Loading MCMAN.IRX\n");
    while (ps2sdk__sceSifLoadModule("cdrom0:\\DATA\\MODULES\\MCMAN.IRX;1", 0, 0) < 0) {
    }
    debug_printf("Loading MCSERV.IRX\n");
    while (ps2sdk__sceSifLoadModule("cdrom0:\\DATA\\MODULES\\MCSERV.IRX;1", 0, 0) < 0) {
    }
    func_002F10C8();
    func_002E7078(0);

    sceCdCLOCK clock;
    sceCdReadClock(&clock);
    BXsrand(reinterpret_cast<unsigned int*>(&clock)[0] ^ (reinterpret_cast<unsigned int*>(&clock)[1] << 3));
    debug_printf("Execution time: %02d/%02d/%02d %02d:%02d:%02d\n",
                 (clock.day & 0xF) + (clock.day >> 4) * 10,
                 (clock.month & 0xF) + (clock.month >> 4) * 10,
                 (clock.year & 0xF) + (clock.year >> 4) * 10,
                 (clock.hour & 0xF) + (clock.hour >> 4) * 10,
                 (clock.minute & 0xF) + (clock.minute >> 4) * 10,
                 (clock.second & 0xF) + (clock.second >> 4) * 10);
    THREAD_init(0);

    // The heap starts 0x800 bytes above where malloc's own begins.
    void* mallocHeap = libc__malloc(0x400);
    libc__free(mallocHeap);
    int heapStart = ((reinterpret_cast<int>(mallocHeap) + 0x3F) & -0x40) + 0x800;
    int heapSize = reinterpret_cast<int>(EndOfHeap()) - heapStart;
    int heapEnd = heapStart + heapSize;
    debug_printf("Memory start/size: %p/%d\n", heapStart, heapSize);
    for (unsigned int* p = reinterpret_cast<unsigned int*>(heapStart); p < reinterpret_cast<unsigned int*>(heapEnd); p++) {
        *p = 0xDEAFC0DE;
    }
    func_002CD798(reinterpret_cast<void*>(heapStart), heapSize);
    markFreeMemory(reinterpret_cast<unsigned int*>(heapStart), static_cast<unsigned int*>(mallocHeap),
                  reinterpret_cast<unsigned int*>(heapEnd));
    REAL__inittimer(0x3C);
    cdoptions.MediaMode = 2;
    FILESYS_init(0x30, 0x1F4, 0x20);
    ASYNCFILE_init(0x10, 0);
    FILESYS_setcurrentpath("cd:");
}
#endif

INCLUDE_ASM("bx/ps2main", bxInitExecution__Fv);
#ifdef SKIP_ASM
cExecutionMan* bxInitExecution()
{
    bxInit();
    return new ("PS2ExecutionMan", 0) cPS2ExecutionMan;
}
#endif

INCLUDE_RODATA("bx/ps2main", _vt$16cPS2ExecutionMan);

INCLUDE_ASM("bx/ps2main", __tf16cPS2ExecutionMan);

INCLUDE_ASM("bx/ps2main", _$_13cExecutionMan);

INCLUDE_ASM("bx/ps2main", __tf13cExecutionMan);

INCLUDE_ASM("bx/ps2main", func_00182CC8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00182CC8(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("bx/ps2main", _vt$13cExecutionMan);

