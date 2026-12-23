#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/SNDI_findprime", SNDI_cheapsqrt__Fi);
#ifdef SKIP_ASM
int SNDI_cheapsqrt(int value)
{
    int root = 0;
    int square;
    for (;;) {
        square = root * root;
        root++;
        if (square == value) {
            return root - 1;
        }
        if (value < square) {
            return root - 2;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/SNDI_findprime", func_002E4C08);
