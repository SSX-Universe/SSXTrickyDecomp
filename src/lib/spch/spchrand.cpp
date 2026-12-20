#include "common.h"

#ifdef SKIP_ASM
extern unsigned int D_00349528[6];
#endif

INCLUDE_ASM("lib/spch/spchrand", iSPCH_EACrandom);
#ifdef SKIP_ASM
extern "C" unsigned int iSPCH_EACrandom(void)
{
    unsigned int x = D_00349528[5] + D_00349528[4];
    unsigned int c = 0;

    if (x < D_00349528[5] || x < D_00349528[4]) {
        c = 1;
    }
    D_00349528[4] = x;
    x = x + D_00349528[3] + c;
    c = x < D_00349528[3];
    D_00349528[3] = x;
    x = x + D_00349528[2] + c;
    c = x < D_00349528[2];
    D_00349528[2] = x;
    x = x + D_00349528[1] + c;
    c = x < D_00349528[1];
    D_00349528[1] = x;
    x = x + D_00349528[0] + c;
    D_00349528[0] = x;
    if (++D_00349528[5] == 0 && ++D_00349528[4] == 0 && ++D_00349528[3] == 0 && ++D_00349528[2] == 0 &&
        ++D_00349528[1] == 0) {
        D_00349528[0] = x + 1;
        x = D_00349528[0];
    }
    return x;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE768);

INCLUDE_ASM("lib/spch/spchrand", func_002BE7D8);

INCLUDE_ASM("lib/spch/spchrand", func_002BE880);

INCLUDE_ASM("lib/spch/spchrand", func_002BE8C8);

INCLUDE_ASM("lib/spch/spchrand", func_002BE908);
