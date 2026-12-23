#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"
#endif

INCLUDE_ASM("lib/spch/spchrslv", func_002BAC78);
#ifdef SKIP_ASM
// 93.8%, see doc/problematic_functions.md
int func_002BAC78(VoxDat* bank, int key)
{
    int b8, b9;
    int result = 0;
    int i;

    if (bank->Format == 0x803) {
        func_002BC738(bank, &b8, &b9);
        for (i = 0; i < 8; i++) {
            if (D_00348E08[i].bank && D_00348E08[i].bank->b9 == b9 && D_00348E08[i].bank->b8 == b8) {
                return result;
            }
        }
        for (i = 0; i < 8; i++) {
            if (D_00348E08[i].bank == 0) {
                D_00348E08[i].bank = bank;
                D_00348E08[i].value = key;
                result = 1;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", func_002BAD70);
#ifdef SKIP_ASM
int func_002BAD70(VoxDat* bank, unsigned int key)
{
    int result = 0;
    if (key < 8) {
        result = func_002BAC78(bank, key);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", func_002BADA0);
#ifdef SKIP_ASM
int func_002BADA0(VoxDat* bank)
{
    return func_002BAD70(bank, 0);
}
#endif
