#include "common.h"

#ifdef SKIP_ASM
#include "string.h"
#include "synctask.h"
#include "realtimer.h"

// One slot of the synchronous task table. Size 0x10.
struct SYNCTASK {
    /* 0x0 */ int (*func)(void);
    /* 0x4 */ int interval;
    /* 0x8 */ int due;     // the tick to run at
    /* 0xC */ int running; // set during the call, so a task can call SYNCTASK_run
};

extern SYNCTASK D_00403A00[16]; // the task table (SSX 3's systemtasksubs)
extern int D_003BBA3C;          // set once the table is cleared
extern int D_003BBA40;          // how many SYNCTASK_add calls are in progress (reentry)
extern int D_003BBA44;          // the tick of the last SYNCTASK_run (lastsystemtask)
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_init);
#ifdef SKIP_ASM
// Partial (99.2%, SN compiler): matches if string.h declares MEM_fill void.
void SYNCTASK_init(void)
{
    MEM_fill(D_00403A00, 0, sizeof(D_00403A00));
    D_003BBA3C = 1;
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
    skip = D_003BBA40++;
    for (i = 0; i < 16; i++) {
        if (D_00403A00[i].func == func) {
            slot = i;
        } else if (D_00403A00[i].func == 0 && slot == -1) {
            if (skip != 0) {
                skip--;
            } else {
                slot = i;
            }
        }
    }
    if (slot != -1) {
        D_00403A00[slot].func = func;
        D_00403A00[slot].interval = interval;
        D_00403A00[slot].due = D_003BBA90 + delay;
        D_00403A00[slot].running = 0;
    }
    D_003BBA40--;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_del);
#ifdef SKIP_ASM
void SYNCTASK_del(int (*func)(void))
{
    int i;

    for (i = 0; i < 16 && D_00403A00[i].func != func; i++) {
    }
    if (i < 16 && D_00403A00[i].func == func) {
        D_00403A00[i].func = 0;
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
    if (D_003BBA44 != D_003BBA90) {
        D_003BBA44 = D_003BBA90;
        for (i = 0; i < 16; i++) {
            func = D_00403A00[i].func;
            if (func != 0 && D_003BBA90 >= D_00403A00[i].due && D_00403A00[i].running == 0) {
                D_00403A00[i].running = 1;
                result |= ((int (*)(int, int))func)(arg, D_003BBA90 - D_00403A00[i].due);
                D_00403A00[i].due = D_003BBA90 + D_00403A00[i].interval;
                D_00403A00[i].running = 0;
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
