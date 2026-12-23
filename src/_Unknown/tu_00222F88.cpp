#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/tu_00222F88", func_00222F88__FPce);
#ifdef SKIP_ASM
// A print that is compiled out.
void func_00222F88(char* format, ...)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00222F88", func_00222FB0__Fv);
#ifdef SKIP_ASM
int func_00222FB0()
{
    unsigned int slot;
    for (slot = 0; slot < 24; slot++) {
        if (D_00343158[slot].Handle < 0) {
            break;
        }
    }
    return slot;
}
#endif
