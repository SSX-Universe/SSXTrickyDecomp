#ifndef EEKERNEL_H
#define EEKERNEL_H

// The EE kernel's thread, semaphore and interrupt calls (Sony's libkernel), under the names the executable's
// symbols give them (plain C).
#ifdef __cplusplus
extern "C" {
#endif

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
struct ThreadParam {
    int status;
    void (*entry)(void* arg);
    void* stack;
    int stackSize;
    void* gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
// The linker's $gp value, for ThreadParam.gpReg.
extern int _gp;
int CreateSema(struct SemaParam* param);
int DeleteSema(int sema);
int SignalSema(int sema);
int iSignalSema(int sema);
int WaitSema(int sema);
int PollSema(int sema);
int CreateThread(struct ThreadParam* param);
int DeleteThread(int thread);
int StartThread(int thread, void* arg);
int TerminateThread(int thread);
int GetThreadId(void);
int ChangeThreadPriority(int thread, int priority);
int RotateThreadReadyQueue(int priority);
int SleepThread(void);
int iWakeupThread(int thread);
void ExitDeleteThread(void);
int ReferThreadStatus(int thread, struct ThreadParam* status);
int AddIntcHandler(int cause, int (*handler)(int cause), int next);
int AddIntcHandler2(int cause, int (*handler)(int cause, void* arg, void* addr), int next, void* arg);
int RemoveIntcHandler(int cause, int id);
int DisableIntc(int cause);
int EnableIntc(int cause);
void FlushCache(int mode);

#ifdef __cplusplus
}
#endif

#endif /* EEKERNEL_H */
