#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"

extern void (*D_00350688[8])(void);
#include "eekernel.h"
#include "eeasm.h"
#include "realtimer.h"

// EE timer 1.
#define T1_COUNT (*reinterpret_cast<volatile int*>(0x10000800))
#define T1_MODE (*reinterpret_cast<volatile int*>(0x10000810))
#define T1_COMP (*reinterpret_cast<volatile int*>(0x10000820))

extern int D_003BBAB4;            // AddIntcHandler's id (SSX 3's hTimerId)
extern unsigned short D_003BBAB8; // timer 1's compare step (uSecTime)

// The lock count of a semaphore used as a mutex, by semaphore id (func_002CF468).
struct tSemaLock {
    /* 0x0 */ int owner; // the thread that has it
    /* 0x4 */ int count;
};
extern tSemaLock D_0034FDF8[];
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF550);
#ifdef SKIP_ASM
// Releases one lock of a mutex func_002CF468 made; the last one signals the semaphore.
void func_002CF550(int sema)
{
    if (--D_0034FDF8[sema].count == 0) {
        D_0034FDF8[sema].owner = 0;
        SignalSema(sema);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF598);
#ifdef SKIP_ASM
void func_002CF598(void (*callback)(void))
{
    int i;
    for (i = 0; i < 8; i++) {
        if (D_00350688[i] == callback) {
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (!D_00350688[i]) {
            D_00350688[i] = callback;
            return;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF608);
#ifdef SKIP_ASM
void func_002CF608(void (*callback)(void))
{
    for (int i = 0; i < 8; i++) {
        if (D_00350688[i] == callback) {
            D_00350688[i] = 0;
            return;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", REAL__inittimer);
#ifdef SKIP_ASM
// Partial (96.0%, SN compiler): only the order and one register of AddIntcHandler's arguments differ.
// Starts timer 1 interrupting hz times a second (0 means 100) and returns the rate it got.
int REAL__inittimer(int hz)
{
    int clock;
    if (D_003BBAB4 == 0) {
        hz = hz ? hz : 100;
        if (hz < 3150) {
            if (hz < 196) {
                D_003BBAB8 = (0x8CA00 + hz / 2) / hz;
                D_003BBA9C = 0x8CA00 / D_003BBAB8;
                clock = 2;
            } else {
                D_003BBAB8 = (0x8CA000 + hz / 2) / hz;
                D_003BBA9C = 0x8CA000 / D_003BBAB8;
                clock = 1;
            }
        } else {
            D_003BBAB8 = (0x8CA0000 + hz / 2) / hz;
            D_003BBA9C = 0x8CA0000 / D_003BBAB8;
            clock = 0;
        }
        T1_COUNT = 0;
        T1_COMP = D_003BBAB8;
        T1_MODE = clock | 0x180;
        D_003BBAB4 = AddIntcHandler(10, tmrint, 0);
        EnableIntc(10);
        REAL_addexit(TIMER_restore);
    }
    return D_003BBA9C;
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", TIMER_restore);
#ifdef SKIP_ASM
void TIMER_restore(void)
{
    if (D_003BBAB4 != 0) {
        T1_MODE = 0;
        DisableIntc(10);
        RemoveIntcHandler(10, D_003BBAB4);
        D_003BBAB4 = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF7E0);

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF8E8);

INCLUDE_ASM("realcore/system/ps2/inittmr", tmrint);
#ifdef SKIP_ASM
// Timer 1's interrupt handler: moves the compare value on, advances the tick counts and calls the timer clients with
// the FPU registers saved.
int tmrint(int cause)
{
    unsigned long registers[32];
    int i;
    func_002CF7E0(registers);
    T1_COMP = D_003BBAB8 + T1_COMP - T1_COUNT;
    T1_COUNT = 0;
    T1_MODE |= 0x400;
    D_003BBA8C++;
    D_003BBA90++;
    for (i = 0; i < 8; i++) {
        if (D_00350688[i] != 0) {
            D_00350688[i]();
        }
    }
    func_002CF8E8(registers);
    EE_SYNC();
    EE_EI();
    return 0;
}
#endif
