#include "common.h"

#ifdef SKIP_ASM
#include "eeasm.h"
#include "eekernel.h"
#include "realthread.h"
#include "realtimer.h"

extern void (*D_00350688[8])(void);

// EE timer 1.
#define T1_COUNT (*reinterpret_cast<volatile int*>(0x10000800))
#define T1_MODE (*reinterpret_cast<volatile int*>(0x10000810))
#define T1_COMP (*reinterpret_cast<volatile int*>(0x10000820))

extern int D_003BBAB4;            // AddIntcHandler's id (SSX 3's hTimerId)
extern unsigned short D_003BBAB8; // timer 1's compare step (uSecTime)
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

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF7E0);
#ifdef SKIP_ASM
// Saves the 32 float registers, 8 bytes each. For the timer interrupt, which may use them.
void func_002CF7E0(unsigned long* registers)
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
INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF8E8);
#ifdef SKIP_ASM
// Loads the float registers func_002CF7E0 saved. They are not listed as clobbers: GCC would save them around the asm.
void func_002CF8E8(unsigned long* registers)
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

// The unit's .data, at the end of the file (doc/data_sections.md).
void (*D_00350688[8])(void) = { 0 };
// Nothing refers to these.
int D_003506A8[8] = { 0 };
