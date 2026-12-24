#include "common.h"

#ifdef SKIP_ASM
#include "string.h"
#include "synctask.h"
#include "realtimer.h"

#define MAXSYSTEMTASKS 16 // descriptive name

// One slot of the synchronous task table. Size 0x10.
struct SYNCTASK {
    /* 0x0 */ int (*func)(void);
    /* 0x4 */ int interval;
    /* 0x8 */ int due;     // the tick to run at
    /* 0xC */ int running; // set during the call, so a task can call SYNCTASK_run
};

static SYNCTASK systemtasksubs[MAXSYSTEMTASKS];
// Descriptive name: set once the task table is cleared.
int gSystemTasksReady = 0;
int reentry = 0;        // how many SYNCTASK_add calls are in progress
int lastsystemtask = 0; // the tick of the last SYNCTASK_run
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_init);
#ifdef SKIP_ASM
void SYNCTASK_init(void)
{
    MEM_fill(systemtasksubs, 0, sizeof(systemtasksubs));
    gSystemTasksReady = 1;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_add);
#ifdef SKIP_ASM
void SYNCTASK_add(int (*func)(void), int interval, int delay)
{
    int skip;
    int slot = -1;
    int i;
    // A nested call skips one free slot per level, so it doesn't take the slot the outer call is filling.
    skip = reentry++;
    for (i = 0; i < MAXSYSTEMTASKS; i++) {
        if (systemtasksubs[i].func == func) {
            slot = i;
        } else if (systemtasksubs[i].func == 0 && slot == -1) {
            if (skip != 0) {
                skip--;
            } else {
                slot = i;
            }
        }
    }
    if (slot != -1) {
        systemtasksubs[slot].func = func;
        systemtasksubs[slot].interval = interval;
        systemtasksubs[slot].due = libticks + delay;
        systemtasksubs[slot].running = 0;
    }
    reentry--;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_del);
#ifdef SKIP_ASM
void SYNCTASK_del(int (*func)(void))
{
    int i;

    for (i = 0; i < MAXSYSTEMTASKS && systemtasksubs[i].func != func; i++) {
    }
    if (i < MAXSYSTEMTASKS && systemtasksubs[i].func == func) {
        systemtasksubs[i].func = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_run);
#ifdef SKIP_ASM
int SYNCTASK_run(int arg)
{
    int result = 0;
    int i;
    int (*func)(void);
    if (lastsystemtask != libticks) {
        lastsystemtask = libticks;
        for (i = 0; i < MAXSYSTEMTASKS; i++) {
            func = systemtasksubs[i].func;
            if (func != 0 && libticks >= systemtasksubs[i].due && systemtasksubs[i].running == 0) {
                systemtasksubs[i].running = 1;
                result |= reinterpret_cast<int (*)(int, int)>(func)(arg, libticks - systemtasksubs[i].due);
                systemtasksubs[i].due = libticks + systemtasksubs[i].interval;
                systemtasksubs[i].running = 0;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_runticks);
#ifdef SKIP_ASM
int SYNCTASK_runticks(int ticks)
{
    int result = 0;
    int end = TIMER_gettick() + ticks;
    while (TIMER_gettick() < end && !result) {
        result = SYNCTASK_run(0);
    }
    return result;
}
#endif
