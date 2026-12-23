#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"

extern void (*D_00350688[8])(void);
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF550);

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF598);
#ifdef SKIP_ASM
// 77.3%, see doc/problematic_functions.md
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
// 78.1%, see doc/problematic_functions.md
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

INCLUDE_ASM("realcore/system/ps2/inittmr", TIMER_restore);

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF7E0);

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF8E8);

INCLUDE_ASM("realcore/system/ps2/inittmr", func_002CF9F0);
