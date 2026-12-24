#ifndef REALTHREAD_H
#define REALTHREAD_H

#include "synctask.h"

// Descriptive name: the lock count of a semaphore used as a mutex.
struct tSemaLock {
    /* 0x0 */ int owner; // the thread that has it
    /* 0x4 */ int count;
};
// Descriptive name: The owner thread and lock count of each semaphore.
extern tSemaLock gSemaOwners[256]; // by semaphore id; the kernel has 256

extern "C" {
// Descriptive name: creates a semaphore for use as a mutex.
int createThreadLock(void);
// Descriptive name: deletes the semaphore of a mutex.
int deleteThreadLock(int sema);
// Descriptive name: takes a mutex; its owner may take it again.
void takeThreadLock(int sema);
// Descriptive name: releases one lock of a mutex.
void releaseThreadLock(int sema);
// Descriptive name: adds a function that the timer interrupt calls.
void addTimerCallback(void (*callback)(void));
// Descriptive name: removes a function that the timer interrupt calls.
void removeTimerCallback(void (*callback)(void));
// Runs the exit functions, last one first, and forgets them. REAL_exit then stops the program with a break.
void REAL_restore(void);
void REAL_exit(void);
void REAL_addexit(void (*func)(void));
void REAL_removeexit(void (*func)(void));
// Descriptive name: signals a semaphore.
int signalSemaphore(int sema);

// EA realcore threads (names from SSX 3, whose THREAD is smaller). Size 0x1C.
struct THREAD {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int stackSize;
    /* 0x08 */ int priority;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int id; // the kernel's thread id
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
};
// Records the calling thread as the main thread, at priority 100. The argument is unused; it's known from bxInit,
// which passes 0.
void THREAD_init(int);
// Descriptive name: THREAD_create (SSX 3 leaves it unnamed).
// Creates and starts a thread running entry, with a null argument or with arg. A stackSize of 0 means 0x2000 bytes.
// Returns the kernel's thread id, or 0 if it wasn't created.
int THREAD_create(void (*entry)(void* arg), int stackSize, int priority, int arg4, THREAD* thread);
int THREAD_createparam(void (*entry)(void* arg), void* arg, int stackSize, int priority, int arg5, THREAD* thread);
// Terminates a thread and frees its stack; (THREAD*)-1 means the calling thread.
void THREAD_destroy(THREAD* thread);
// Null means the main thread, (THREAD*)-1 the calling thread.
int THREAD_getpriority(THREAD* thread);
int THREAD_setpriority(THREAD* thread, int priority);
// The kernel's status call for the thread.
int THREAD_testexit(THREAD* thread);
// Waits until that call returns 0; returns 1.
int THREAD_waitexit(THREAD* thread);
// Descriptive name: THREAD_exit (SSX 3 leaves it unnamed).
// Ends the calling thread. A synchronous task (freeEndedStack) frees its stack.
void THREAD_exit(void);
// Descriptive name: frees the stack of the thread that ended.
int freeEndedStack(void);
// The timer callback that wakes the threads whose sleep is over.
// Descriptive name: wakes the threads whose sleep is over.
void wakeSleepers(void);
// A semaphore that starts at 0, and calls that pass on to the kernel's.
// Descriptive name: creates a semaphore that starts at 0.
int createSemaphore(void);
// Descriptive name: deletes a semaphore.
int deleteSemaphore(int sema);
// Descriptive name: waits for a semaphore.
int waitSemaphore(int sema);
// Descriptive name: polls a semaphore.
int pollSemaphore(int sema);
// Gives up the processor for ms milliseconds, or with 0 just lets other threads of the same priority run.
void THREAD_yield(int ms);
void THREAD_yieldticks(int ticks);
// Whether the calling thread is thread: null means the main thread, (THREAD*)-1 any thread.
int THREAD_iscurrent(THREAD* thread);
}

#endif
