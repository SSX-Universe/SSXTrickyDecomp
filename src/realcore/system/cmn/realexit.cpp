#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"
#include "eeasm.h"

#define MAXEXITFUNCTIONS 64 // descriptive name

extern void (*exitfunctions[MAXEXITFUNCTIONS])(void);
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_restore);
#ifdef SKIP_ASM
// Runs the exit functions, last one first, and forgets them.
void REAL_restore(void)
{
    int i;

    for (i = MAXEXITFUNCTIONS - 1; i >= 0; i--) {
        if (exitfunctions[i] != 0) {
            exitfunctions[i]();
        }
        exitfunctions[i] = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_exit);
#ifdef SKIP_ASM
// Stops the program, with a break: there is nothing to go back to.
void REAL_exit(void)
{
    REAL_restore();
    EE_BREAK(63, 1023);
}
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_addexit);
#ifdef SKIP_ASM
// Adds an exit function, unless it is there already.
void REAL_addexit(void (*func)(void))
{
    int i;

    for (i = 0; i < MAXEXITFUNCTIONS; i++) {
        if (exitfunctions[i] == func) {
            return;
        }
    }
    for (i = 0; i < MAXEXITFUNCTIONS; i++) {
        if (exitfunctions[i] == 0) {
            exitfunctions[i] = func;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_removeexit);
#ifdef SKIP_ASM
void REAL_removeexit(void (*func)(void))
{
    int i;

    for (i = 0; i < MAXEXITFUNCTIONS; i++) {
        if (exitfunctions[i] == func) {
            exitfunctions[i] = 0;
            break;
        }
    }
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
void (*exitfunctions[64])(void) = { 0 };
