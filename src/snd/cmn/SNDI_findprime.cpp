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
        if (square != value) {
            if (value < square) {
                return root - 2;
            }
        } else {
            return root - 1;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/SNDI_findprime", SNDI_findprime__Fii);
#ifdef SKIP_ASM
// 93.7%, see doc/problematic_functions.md
int SNDI_findprime(int rate, int time)
{
    int value = time * rate / 1000;
    if (value < 3) {
        value = 3;
    }
    for (;;) {
        int limit = SNDI_cheapsqrt(value) + 1;
        int i = 2;
        while (i <= limit) {
            if (value % i == 0) {
                value++;
                break;
            }
            if (i == limit) {
                return value;
            }
            i++;
        }
    }
}
#endif
