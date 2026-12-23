#ifndef REALTHREAD_H
#define REALTHREAD_H

extern "C" {
int func_002CF468(void);
int func_002CF4B0(int sema);
int func_002CF4D0(int sema);
int func_002CF550(int sema);
void func_002CF598(void (*callback)(void));
void func_002CF608(void (*callback)(void));
void REAL_addexit(void (*func)(void));
void REAL_removeexit(void (*func)(void));
int func_002CF408(int sema);

// EA realcore threads (names from SSX 3).
struct THREAD {
    /* 0x00 */ int Unknown00[4];
    /* 0x10 */ int id; // the kernel's thread id
};
// Gives up the processor for ms milliseconds, or with 0 just lets other threads of the same priority run.
void THREAD_yield(int ms);
void THREAD_yieldticks(int ticks);
// Whether the calling thread is thread: null means the main thread, (THREAD*)-1 any thread.
int THREAD_iscurrent(THREAD* thread);
}

// Runs every synchronous task that is due (SSX 3's SYNCTASK_run).
int func_002CED00(int arg);

#endif
