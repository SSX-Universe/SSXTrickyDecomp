#include "common.h"

INCLUDE_ASM("_Unknown/tu_002714C0", getFlagIndex__Fi);
#ifdef SKIP_ASM
// The number of a flag: 0 for no flag, then one more than its bit.
// Descriptive name: Turns a value with one flag set into the flag's number, counted from 1.
int getFlagIndex(int flag)
{
    if (flag == 0) {
        return 0;
    }
    if (flag == 0x1) {
        return 1;
    }
    if (flag == 0x2) {
        return 2;
    }
    if (flag == 0x4) {
        return 3;
    }
    if (flag == 0x8) {
        return 4;
    }
    if (flag == 0x10) {
        return 5;
    }
    if (flag == 0x20) {
        return 6;
    }
    if (flag == 0x40) {
        return 7;
    }
    if (flag == 0x80) {
        return 8;
    }
    if (flag == 0x100) {
        return 9;
    }
    if (flag == 0x200) {
        return 10;
    }
    if (flag == 0x400) {
        return 11;
    }
    if (flag == 0x800) {
        return 12;
    }
    if (flag == 0x1000) {
        return 13;
    }
    if (flag == 0x2000) {
        return 14;
    }
    if (flag == 0x4000) {
        return 15;
    }
    return flag == 0x8000 ? 16 : 0;
}
#endif
