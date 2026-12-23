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

extern unsigned int* D_003CDD14;
extern unsigned int* D_003CDD18;
extern unsigned int* D_003CDD1C;
extern unsigned int* D_003CDD20;

void debug_printf(const char* format, ...);

INCLUDE_ASM("bx/ps2main", callWithFpuSaved__FiPvT1);
#ifdef SKIP_ASM
// Eight FPU registers to or from save[i] to save[i + 7], through $2.
#define FPR_SAVE8(i, r0, r1, r2, r3, r4, r5, r6, r7)                                                                \
    asm volatile("mfc1 $2, $f" #r0 "\n\tsw $2, %0\n\tmfc1 $2, $f" #r1 "\n\tsw $2, %1\n\t"                           \
                 "mfc1 $2, $f" #r2 "\n\tsw $2, %2\n\tmfc1 $2, $f" #r3 "\n\tsw $2, %3\n\t"                           \
                 "mfc1 $2, $f" #r4 "\n\tsw $2, %4\n\tmfc1 $2, $f" #r5 "\n\tsw $2, %5\n\t"                           \
                 "mfc1 $2, $f" #r6 "\n\tsw $2, %6\n\tmfc1 $2, $f" #r7 "\n\tsw $2, %7"                               \
                 : "=m"(save[i]), "=m"(save[i + 1]), "=m"(save[i + 2]), "=m"(save[i + 3]), "=m"(save[i + 4]),       \
                   "=m"(save[i + 5]), "=m"(save[i + 6]), "=m"(save[i + 7])                                          \
                 :                                                                                                  \
                 : "$2")
#define FPR_LOAD8(i, r0, r1, r2, r3, r4, r5, r6, r7)                                                                \
    asm volatile("lw $2, %0\n\tmtc1 $2, $f" #r0 "\n\tlw $2, %1\n\tmtc1 $2, $f" #r1 "\n\t"                           \
                 "lw $2, %2\n\tmtc1 $2, $f" #r2 "\n\tlw $2, %3\n\tmtc1 $2, $f" #r3 "\n\t"                           \
                 "lw $2, %4\n\tmtc1 $2, $f" #r4 "\n\tlw $2, %5\n\tmtc1 $2, $f" #r5 "\n\t"                           \
                 "lw $2, %6\n\tmtc1 $2, $f" #r6 "\n\tlw $2, %7\n\tmtc1 $2, $f" #r7                                  \
                 :                                                                                                  \
                 : "m"(save[i]), "m"(save[i + 1]), "m"(save[i + 2]), "m"(save[i + 3]), "m"(save[i + 4]),            \
                   "m"(save[i + 5]), "m"(save[i + 6]), "m"(save[i + 7])                                             \
                 : "$2")

// The interrupt handler that the execution manager installs: calls arg with the cause, keeping the FPU registers (the
// form is the SSX 3 decomp's; see doc/evidence/handwritten_asm.tsv for the hand-written part).
int callWithFpuSaved(int cause, void* arg, void* addr)
{
    int save[32];
    FPR_SAVE8(0, 0, 1, 2, 3, 4, 5, 6, 7);
    FPR_SAVE8(8, 8, 9, 10, 11, 12, 13, 14, 15);
    FPR_SAVE8(16, 16, 17, 18, 19, 20, 21, 22, 23);
    FPR_SAVE8(24, 24, 25, 26, 27, 28, 29, 30, 31);
    reinterpret_cast<void (*)(int)>(reinterpret_cast<unsigned int>(arg))(cause);
    FPR_LOAD8(0, 0, 1, 2, 3, 4, 5, 6, 7);
    FPR_LOAD8(8, 8, 9, 10, 11, 12, 13, 14, 15);
    FPR_LOAD8(16, 16, 17, 18, 19, 20, 21, 22, 23);
    FPR_LOAD8(24, 24, 25, 26, 27, 28, 29, 30, 31);
    EE_SYNC();
    EE_EI();
    return 1;
}
#undef FPR_SAVE8
#undef FPR_LOAD8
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

INCLUDE_ASM("bx/ps2main", func_00182680__FPUiT0T0);
#ifdef SKIP_ASM
// Fills the space before the heap and the stack below this frame with a marker, for func_00182728 to measure.
void func_00182680(unsigned int* preHeapEnd, unsigned int* preHeapStart, unsigned int* stackBase)
{
    unsigned int here[4];
    D_003CDD14 = preHeapEnd;
    D_003CDD18 = preHeapStart;
    D_003CDD1C = stackBase;
    D_003CDD20 = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned int>(here) | 0xFFFF);
    for (unsigned int* p = preHeapStart; p < preHeapEnd; p++) {
        *p = 0xDEAFC0ED;
    }
    for (unsigned int* q = stackBase; q < here - 0x100; q++) {
        *q = 0xDEAFC0ED;
    }
}
#endif

INCLUDE_ASM("bx/ps2main", func_00182728__Fv);
#ifdef SKIP_ASM
// Reports how much of both was used.
void func_00182728()
{
    if (!D_003CDD14) {
        return;
    }
    unsigned int* p = D_003CDD14 - 1;
    for (; p >= D_003CDD18; p--) {
        if (*p != 0xDEAFC0ED) {
            break;
        }
    }
    debug_printf("Pre heap space used: %d\n", p - D_003CDD18);
    p = D_003CDD1C;
    while (*p == 0xDEAFC0ED) {
        p++;
    }
    debug_printf("Post heap space used: %d\n", D_003CDD20 - p);
}
#endif

INCLUDE_ASM("bx/ps2main", bxInit__Fv);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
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
    func_00182680(reinterpret_cast<unsigned int*>(heapStart), static_cast<unsigned int*>(mallocHeap),
                  reinterpret_cast<unsigned int*>(heapEnd));
    REAL__inittimer(0x3C);
    D_00349D40.MediaMode = 2;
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

INCLUDE_ASM("bx/ps2main", __tf16cPS2ExecutionMan);

INCLUDE_ASM("bx/ps2main", _$_13cExecutionMan);
#ifdef SKIP_ASM
cExecutionMan::~cExecutionMan()
{
}
#endif

INCLUDE_ASM("bx/ps2main", __tf13cExecutionMan);

INCLUDE_ASM("bx/ps2main", func_00182CC8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00182CC8(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
