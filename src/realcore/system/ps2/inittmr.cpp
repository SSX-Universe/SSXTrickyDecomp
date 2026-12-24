#include "common.h"

#define MAXTIMERSUBS 8 // descriptive name

#ifdef SKIP_ASM
#include "eeasm.h"
#include "eekernel.h"
#include "realthread.h"
#include "realtimer.h"

extern void (*tmrsub[MAXTIMERSUBS])(void);

// EE timer 1. Its mode register: the clock, and bits to count (CUE), to interrupt when the count is T1_COMP (CMPE), and
// that say it did (EQUF).
#define T1_COUNT (*reinterpret_cast<volatile int*>(0x10000800))
#define T1_MODE (*reinterpret_cast<volatile int*>(0x10000810))
#define T1_COMP (*reinterpret_cast<volatile int*>(0x10000820))
#define TIMER_BUSCLOCK 0
#define TIMER_BUSCLOCK16 1  // a 16th of it
#define TIMER_BUSCLOCK256 2 // a 256th
#define TIMER_CUE 0x80
#define TIMER_CMPE 0x100
#define TIMER_EQUF 0x400
#define BUSCLOCK 147456000 // Hz
#define INTC_TIMER1 10

int hTimerId = 0;            // AddIntcHandler's id
unsigned short uSecTime = 0; // timer 1's compare step
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", releaseThreadLock);
#ifdef SKIP_ASM
// Releases one lock of a mutex createThreadLock made; the last one signals the semaphore.
void releaseThreadLock(int sema)
{
    if (--gSemaOwners[sema].count == 0) {
        gSemaOwners[sema].owner = 0;
        SignalSema(sema);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", addTimerCallback);
#ifdef SKIP_ASM
void addTimerCallback(void (*callback)(void))
{
    int i;
    for (i = 0; i < MAXTIMERSUBS; i++) {
        if (tmrsub[i] == callback) {
            return;
        }
    }
    for (i = 0; i < MAXTIMERSUBS; i++) {
        if (!tmrsub[i]) {
            tmrsub[i] = callback;
            return;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", removeTimerCallback);
#ifdef SKIP_ASM
void removeTimerCallback(void (*callback)(void))
{
    for (int i = 0; i < MAXTIMERSUBS; i++) {
        if (tmrsub[i] == callback) {
            tmrsub[i] = 0;
            return;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", REAL__inittimer);
#ifdef SKIP_ASM
// Starts timer 1 interrupting hz times a second (0 means 100) and returns the rate it got. The count has 16 bits, so a
// low rate needs a slower clock.
int REAL__inittimer(int hz)
{
    int clock;

    if (hTimerId != 0) {
        return TIMERhz;
    }
    if (hz == 0) {
        hz = 100;
    }
    if (hz < 3150) {
        if (hz < 196) {
            uSecTime = (BUSCLOCK / 256 + hz / 2) / hz;
            TIMERhz = BUSCLOCK / 256 / uSecTime;
            clock = TIMER_BUSCLOCK256;
        } else {
            uSecTime = (BUSCLOCK / 16 + hz / 2) / hz;
            TIMERhz = BUSCLOCK / 16 / uSecTime;
            clock = TIMER_BUSCLOCK16;
        }
    } else {
        uSecTime = (BUSCLOCK + hz / 2) / hz;
        TIMERhz = BUSCLOCK / uSecTime;
        clock = TIMER_BUSCLOCK;
    }
    T1_COUNT = 0;
    T1_COMP = uSecTime;
    T1_MODE = clock | TIMER_CMPE | TIMER_CUE;
    hTimerId = AddIntcHandler(INTC_TIMER1, tmrint, 0);
    EnableIntc(INTC_TIMER1);
    REAL_addexit(TIMER_restore);
    return TIMERhz;
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", TIMER_restore);
#ifdef SKIP_ASM
void TIMER_restore(void)
{
    if (hTimerId != 0) {
        T1_MODE = 0;
        DisableIntc(INTC_TIMER1);
        RemoveIntcHandler(INTC_TIMER1, hTimerId);
        hTimerId = 0;
    }
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("realcore/system/ps2/inittmr", savefloatregs);
#ifdef SKIP_ASM
// Saves the 32 float registers, 8 bytes each. For the timer interrupt, which may use them.
void savefloatregs(unsigned long* registers)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "mfc1 $2, $f0\n"
                     "sd $2, 0x0(%0)\n"
                     "mfc1 $2, $f1\n"
                     "sd $2, 0x8(%0)\n"
                     "mfc1 $2, $f2\n"
                     "sd $2, 0x10(%0)\n"
                     "mfc1 $2, $f3\n"
                     "sd $2, 0x18(%0)\n"
                     "mfc1 $2, $f4\n"
                     "sd $2, 0x20(%0)\n"
                     "mfc1 $2, $f5\n"
                     "sd $2, 0x28(%0)\n"
                     "mfc1 $2, $f6\n"
                     "sd $2, 0x30(%0)\n"
                     "mfc1 $2, $f7\n"
                     "sd $2, 0x38(%0)\n"
                     "mfc1 $2, $f8\n"
                     "sd $2, 0x40(%0)\n"
                     "mfc1 $2, $f9\n"
                     "sd $2, 0x48(%0)\n"
                     "mfc1 $2, $f10\n"
                     "sd $2, 0x50(%0)\n"
                     "mfc1 $2, $f11\n"
                     "sd $2, 0x58(%0)\n"
                     "mfc1 $2, $f12\n"
                     "sd $2, 0x60(%0)\n"
                     "mfc1 $2, $f13\n"
                     "sd $2, 0x68(%0)\n"
                     "mfc1 $2, $f14\n"
                     "sd $2, 0x70(%0)\n"
                     "mfc1 $2, $f15\n"
                     "sd $2, 0x78(%0)\n"
                     "mfc1 $2, $f16\n"
                     "sd $2, 0x80(%0)\n"
                     "mfc1 $2, $f17\n"
                     "sd $2, 0x88(%0)\n"
                     "mfc1 $2, $f18\n"
                     "sd $2, 0x90(%0)\n"
                     "mfc1 $2, $f19\n"
                     "sd $2, 0x98(%0)\n"
                     "mfc1 $2, $f20\n"
                     "sd $2, 0xA0(%0)\n"
                     "mfc1 $2, $f21\n"
                     "sd $2, 0xA8(%0)\n"
                     "mfc1 $2, $f22\n"
                     "sd $2, 0xB0(%0)\n"
                     "mfc1 $2, $f23\n"
                     "sd $2, 0xB8(%0)\n"
                     "mfc1 $2, $f24\n"
                     "sd $2, 0xC0(%0)\n"
                     "mfc1 $2, $f25\n"
                     "sd $2, 0xC8(%0)\n"
                     "mfc1 $2, $f26\n"
                     "sd $2, 0xD0(%0)\n"
                     "mfc1 $2, $f27\n"
                     "sd $2, 0xD8(%0)\n"
                     "mfc1 $2, $f28\n"
                     "sd $2, 0xE0(%0)\n"
                     "mfc1 $2, $f29\n"
                     "sd $2, 0xE8(%0)\n"
                     "mfc1 $2, $f30\n"
                     "sd $2, 0xF0(%0)\n"
                     "mfc1 $2, $f31\n"
                     "sd $2, 0xF8(%0)\n"
                     ".set pop\n"
                     :
                     : "r"(registers)
                     : "$2", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("realcore/system/ps2/inittmr", loadfloatregs);
#ifdef SKIP_ASM
// Loads the float registers savefloatregs saved. They are not listed as clobbers: GCC would save them around the asm.
void loadfloatregs(unsigned long* registers)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "ld $2, 0x0(%0)\n"
                     "mtc1 $2, $f0\n"
                     "ld $2, 0x8(%0)\n"
                     "mtc1 $2, $f1\n"
                     "ld $2, 0x10(%0)\n"
                     "mtc1 $2, $f2\n"
                     "ld $2, 0x18(%0)\n"
                     "mtc1 $2, $f3\n"
                     "ld $2, 0x20(%0)\n"
                     "mtc1 $2, $f4\n"
                     "ld $2, 0x28(%0)\n"
                     "mtc1 $2, $f5\n"
                     "ld $2, 0x30(%0)\n"
                     "mtc1 $2, $f6\n"
                     "ld $2, 0x38(%0)\n"
                     "mtc1 $2, $f7\n"
                     "ld $2, 0x40(%0)\n"
                     "mtc1 $2, $f8\n"
                     "ld $2, 0x48(%0)\n"
                     "mtc1 $2, $f9\n"
                     "ld $2, 0x50(%0)\n"
                     "mtc1 $2, $f10\n"
                     "ld $2, 0x58(%0)\n"
                     "mtc1 $2, $f11\n"
                     "ld $2, 0x60(%0)\n"
                     "mtc1 $2, $f12\n"
                     "ld $2, 0x68(%0)\n"
                     "mtc1 $2, $f13\n"
                     "ld $2, 0x70(%0)\n"
                     "mtc1 $2, $f14\n"
                     "ld $2, 0x78(%0)\n"
                     "mtc1 $2, $f15\n"
                     "ld $2, 0x80(%0)\n"
                     "mtc1 $2, $f16\n"
                     "ld $2, 0x88(%0)\n"
                     "mtc1 $2, $f17\n"
                     "ld $2, 0x90(%0)\n"
                     "mtc1 $2, $f18\n"
                     "ld $2, 0x98(%0)\n"
                     "mtc1 $2, $f19\n"
                     "ld $2, 0xA0(%0)\n"
                     "mtc1 $2, $f20\n"
                     "ld $2, 0xA8(%0)\n"
                     "mtc1 $2, $f21\n"
                     "ld $2, 0xB0(%0)\n"
                     "mtc1 $2, $f22\n"
                     "ld $2, 0xB8(%0)\n"
                     "mtc1 $2, $f23\n"
                     "ld $2, 0xC0(%0)\n"
                     "mtc1 $2, $f24\n"
                     "ld $2, 0xC8(%0)\n"
                     "mtc1 $2, $f25\n"
                     "ld $2, 0xD0(%0)\n"
                     "mtc1 $2, $f26\n"
                     "ld $2, 0xD8(%0)\n"
                     "mtc1 $2, $f27\n"
                     "ld $2, 0xE0(%0)\n"
                     "mtc1 $2, $f28\n"
                     "ld $2, 0xE8(%0)\n"
                     "mtc1 $2, $f29\n"
                     "ld $2, 0xF0(%0)\n"
                     "mtc1 $2, $f30\n"
                     "ld $2, 0xF8(%0)\n"
                     "mtc1 $2, $f31\n"
                     ".set pop\n"
                     :
                     : "r"(registers)
                     : "$2", "memory");
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", tmrint);
#ifdef SKIP_ASM
// Timer 1's interrupt handler: moves the compare value on, advances the tick counts and calls the timer clients with
// the FPU registers saved.
int tmrint(int cause)
{
    unsigned long registers[32];
    int i;
    savefloatregs(registers);
    T1_COMP = uSecTime + T1_COMP - T1_COUNT;
    T1_COUNT = 0;
    T1_MODE |= TIMER_EQUF;
    ticks++;
    libticks++;
    for (i = 0; i < MAXTIMERSUBS; i++) {
        if (tmrsub[i] != 0) {
            tmrsub[i]();
        }
    }
    loadfloatregs(registers);
    EE_SYNC();
    EE_EI();
    return 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
void (*tmrsub[MAXTIMERSUBS])(void) = { 0 };
// Nothing refers to these.
int D_003506A8[8] = { 0 };
