#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"

extern void (*D_0034F4F8[64])(void);
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", func_002CE950);

INCLUDE_ASM("realcore/system/cmn/realexit", func_002CE9B0);

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_addexit);
#ifdef SKIP_ASM
// 82.0%, see doc/problematic_functions.md
void REAL_addexit(void (*func)(void))
{
    int i;

    for (i = 0; i < 64; i++) {
        if (D_0034F4F8[i] == func) {
            return;
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_0034F4F8[i] == 0) {
            D_0034F4F8[i] = func;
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

    for (i = 0; i < 64; i++) {
        if (D_0034F4F8[i] == func) {
            D_0034F4F8[i] = 0;
            break;
        }
    }
}
#endif
