#ifndef REALTIMER_H
#define REALTIMER_H

// EA realcore's timer (plain C; names from SSX 3).
#ifdef __cplusplus
extern "C" {
#endif
// Start and stop timer 1; tmrint is its interrupt handler.
int REAL__inittimer(int hz);
void TIMER_restore(void);
int tmrint(int cause);
// Save and load the FPU registers (32 doublewords), around the handler's client calls.
void func_002CF7E0(unsigned long* registers);
void func_002CF8E8(unsigned long* registers);

// The tick count the timer interrupt advances.
int TIMER_gettick(void);
// Ticks since the last call.
int TIMER_elapsedticks(void);
// Waits the given number of ticks, running the synchronous tasks meanwhile.
void TIMER_waitticks(int ticks);
// Descriptive names: TIMER_reset, TIMER_settimeout, TIMER_waittimeout, TIMER_testtimeout (SSX 3 leaves them unnamed).
// Clears the tick count, the last-call tick and the timeout.
void TIMER_reset(void);
// A timeout: start it, wait for it (running the synchronous tasks), test whether it has ended.
void TIMER_settimeout(int ticks);
void TIMER_waittimeout(void);
int TIMER_testtimeout(void);

// The two tick counts (SSX 3: ticks, libticks). Volatile, as in SSX 3: tmrint advances them in the timer interrupt, and
// the asm of TIMER_reset and SYNCTASK_run reads them again straight after an earlier access.
extern volatile int D_003BBA8C;
extern volatile int D_003BBA90;
extern int D_003BBA9C; // the tick rate (TIMERhz)
#ifdef __cplusplus
}
#endif

#endif /* REALTIMER_H */
