#include "common.h"

INCLUDE_ASM("fe/flagindex", getFlagIndex__Fi);
#ifdef SKIP_ASM
// Descriptive name: returns the number of a flag, counted from 1, if the value is that flag.
#define RETURN_IF_FLAG(value, number) \
    if (value == 1 << (number - 1)) { \
        return number;                \
    }

// Descriptive name: Turns a value with one flag set into the flag's number, counted from 1. No flag gives 0.
int getFlagIndex(int flag)
{
    if (flag == 0) {
        return 0;
    }
    RETURN_IF_FLAG(flag, 1);
    RETURN_IF_FLAG(flag, 2);
    RETURN_IF_FLAG(flag, 3);
    RETURN_IF_FLAG(flag, 4);
    RETURN_IF_FLAG(flag, 5);
    RETURN_IF_FLAG(flag, 6);
    RETURN_IF_FLAG(flag, 7);
    RETURN_IF_FLAG(flag, 8);
    RETURN_IF_FLAG(flag, 9);
    RETURN_IF_FLAG(flag, 10);
    RETURN_IF_FLAG(flag, 11);
    RETURN_IF_FLAG(flag, 12);
    RETURN_IF_FLAG(flag, 13);
    RETURN_IF_FLAG(flag, 14);
    RETURN_IF_FLAG(flag, 15);
    return flag == 0x8000 ? 16 : 0;
}
#undef RETURN_IF_FLAG
#endif
