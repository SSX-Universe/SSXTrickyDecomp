#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "bx/ps2main.h"
#include "eekernel.h"
#include <string.h>
#include "realmem.h"
#include "bx/bxutil.h"
#include "cdvd_internal.h"
#include "eeasm.h"
#include "eeregs.h"
#include "filesys_internal.h"
#include "gamesock_libc.h"
#include "realthread.h"
#include "realtimer.h"

// The memory that markFreeMemory marked, before the heap and after it. Descriptive names.
static unsigned int* gPreHeapEnd;
static unsigned int* gPreHeapStart;
static unsigned int* gPostHeapStart;
static unsigned int* gPostHeapEnd;

#ifdef SKIP_ASM
// What unused memory is filled with. Descriptive names.
#define MARK_UNUSED 0xDEAFC0ED // before the heap and below the stack
#define MARK_HEAP 0xDEAFC0DE
#endif

INCLUDE_ASM("bx/ps2main", callWithFpuSaved__FiPvT1);
#ifdef SKIP_ASM
// One FPU register to or from an operand, through $2, and the operands for eight of them.
#define FPR_SAVE(reg, operand) "mfc1 $2, $f" #reg "\n\tsw $2, %" #operand "\n\t"
#define FPR_LOAD(reg, operand) "lw $2, %" #operand "\n\tmtc1 $2, $f" #reg "\n\t"
#define FPR_SLOTS(c, i)                                                                                             \
    c(save[i]), c(save[i + 1]), c(save[i + 2]), c(save[i + 3]), c(save[i + 4]), c(save[i + 5]), c(save[i + 6]),     \
        c(save[i + 7])

// The interrupt handler that the execution manager installs: calls function with the cause, keeping the FPU registers.
int callWithFpuSaved(int cause, void* function, void* addr)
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
    reinterpret_cast<void (*)(int)>(reinterpret_cast<unsigned int>(function))(cause);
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

    SemaParam timerParam;
    memset(&timerParam, 0, sizeof(timerParam));
    timerParam.maxCount = 1024;
    TimerSema = CreateSema(&timerParam);

    // The timer thread has the better priority, so that it interrupts the main thread.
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

    DisableIntc(INTC_VBLANK_END);
    IntcHandlerId = AddIntcHandler2(INTC_VBLANK_END, callWithFpuSaved, 0,
                                    reinterpret_cast<void*>(reinterpret_cast<unsigned int>(_timerFunction)));
    EnableIntc(INTC_VBLANK_END);
}
#endif

INCLUDE_ASM("bx/ps2main", purge__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::purge()
{
    DisableIntc(INTC_VBLANK_END);
    RemoveIntcHandler(INTC_VBLANK_END, IntcHandlerId);
    EnableIntc(INTC_VBLANK_END);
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
void cPS2ExecutionMan::_timerThreadFunc(void* executionMan)
{
    cPS2ExecutionMan* self = static_cast<cPS2ExecutionMan*>(executionMan);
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
void markFreeMemory(unsigned int* preHeapEnd, unsigned int* preHeapStart, unsigned int* stackBase)
{
    unsigned int here[4];
    gPreHeapEnd = preHeapEnd;
    gPreHeapStart = preHeapStart;
    gPostHeapStart = stackBase;
    gPostHeapEnd = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned int>(here) | 0xFFFF);
    for (unsigned int* word = preHeapStart; word < preHeapEnd; word++) {
        *word = MARK_UNUSED;
    }
    // Up to a little below the stack as it is now.
    for (unsigned int* word = stackBase; word < here - 0x100; word++) {
        *word = MARK_UNUSED;
    }
}
#endif

INCLUDE_ASM("bx/ps2main", reportUsedMemory__Fv);
#ifdef SKIP_ASM
void reportUsedMemory()
{
    if (!gPreHeapEnd) {
        return;
    }
    unsigned int* word = gPreHeapEnd - 1;
    for (; word >= gPreHeapStart; word--) {
        if (*word != MARK_UNUSED) {
            break;
        }
    }
    debug_printf("Pre heap space used: %d\n", word - gPreHeapStart);
    word = gPostHeapStart;
    while (*word == MARK_UNUSED) {
        word++;
    }
    debug_printf("Post heap space used: %d\n", gPostHeapEnd - word);
}
#endif

INCLUDE_ASM("bx/ps2main", bxInit__Fv);
#ifdef SKIP_ASM
void bxInit()
{
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(CD_MEDIA_DVD);

    // Restart the I/O processor with the game's own system image. That ends the connections, so they are made again.
    debug_printf("Rebooting IOP: IOPRP224.IMG\n");
    while (!ps2sdk__sceSifRebootIop("cdrom0:\\DATA\\MODULES\\IOPRP224.IMG;1")) {
    }
    while (!ps2sdk__sceSifSyncIop()) {
    }
    debug_printf("Done rebooting IOP.\n");
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(CD_MEDIA_DVD);
    sceFsReset();

    // The drivers of the pads, the sound and the memory cards.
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
    sceMcInit();
    scePadInit(0);


    // The time seeds the random numbers.
    sceCdCLOCK clock;
    sceCdReadClock(&clock);
    BXsrand(reinterpret_cast<unsigned int*>(&clock)[0] ^ (reinterpret_cast<unsigned int*>(&clock)[1] << 3));
    // The clock counts in decimal digits of four bits each.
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
    unsigned int* heapStart = reinterpret_cast<unsigned int*>(((reinterpret_cast<int>(mallocHeap) + 63) & -64) + 0x800);
    int heapSize = reinterpret_cast<int>(EndOfHeap()) - reinterpret_cast<int>(heapStart);
    unsigned int* heapEnd = reinterpret_cast<unsigned int*>(reinterpret_cast<int>(heapStart) + heapSize);
    debug_printf("Memory start/size: %p/%d\n", heapStart, heapSize);
    for (unsigned int* word = heapStart; word < heapEnd; word++) {
        *word = MARK_HEAP;
    }
    MEM_initadr(heapStart, heapSize);
    markFreeMemory(heapStart, static_cast<unsigned int*>(mallocHeap), heapEnd);

    REAL__inittimer(60);
    cdoptions.MediaMode = CD_MEDIA_DVD;
    FILESYS_init(48, 500, 32);
    ASYNCFILE_init(16, 0);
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

INCLUDE_RODATA("bx/ps2main", _vt$13cExecutionMan);

