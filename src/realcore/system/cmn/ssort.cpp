#include "common.h"

#ifdef SKIP_ASM
#include "print.h"
#include "sort.h"
#include "string.h"
extern int inctable[14]; // SORT_shell's gaps, 1 to 797161, and 0x7FFFFFFF
#endif

INCLUDE_ASM("realcore/system/cmn/ssort", SORT_radix);
#ifdef SKIP_ASM
// Sorts count values by their low 16 bits, highest first, in two passes of a byte each. temp has room for count values.
void SORT_radix(int count, int* values, int* temp)
{
    int counts[512]; // of the low byte, then of the high byte
    int* next[256];
    int* p;
    int i;
    int value;
    MEM_fill(counts, 0, sizeof(counts));
    for (i = count - 1; i >= 0; i--) {
        value = values[i];
        counts[value & 0xFF]++;
        counts[256 + (static_cast<unsigned int>(value) << 16 >> 24)]++;
    }
    p = temp;
    for (i = 255; i >= 0; i--) {
        next[i] = p;
        p += counts[i];
    }
    for (i = 0; i < count; i++) {
        value = values[i];
        *next[value & 0xFF]++ = value;
    }
    p = values;
    for (i = 255; i >= 0; i--) {
        next[i] = p;
        p += counts[256 + i];
    }
    for (i = 0; i < count; i++) {
        value = temp[i];
        *next[static_cast<unsigned int>(value) << 16 >> 24]++ = value;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/ssort", SORT_shell);
#ifdef SKIP_ASM
// Sorts keys in descending order and moves order's values along with them (a shell sort).
void SORT_shell(int count, int* keys, int* order)
{
    int k;
    int h;
    int i;
    for (k = 1; inctable[k] < count; k++) {
    }
    do {
        k--;
        h = inctable[k];
        for (i = h; i < count; i++) {
            int key = keys[i];
            int value = order[i];
            int j = i - h;
            do {
                if (keys[j] >= key) {
                    break;
                }
                keys[j + h] = keys[j];
                order[j + h] = order[j];
                j -= h;
            } while (j >= 0);
            keys[j + h] = key;
            order[j + h] = value;
        }
    } while (h > 1);
}
#endif

INCLUDE_ASM("realcore/system/cmn/ssort", PRINT_debuggerfunc__F12PRINTCHANNELPCc);
#ifdef SKIP_ASM
// The debugger print device's output function.
void PRINT_debuggerfunc(PRINTCHANNEL, const char* text)
{
    printf(text);
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// SORT_shell's gaps.
int inctable[14] = {
    1, 4, 13, 40, 121, 364, 1093, 3280, 9841, 29524, 88573, 265720, 797161, 0x7FFFFFFF
};

#include "print.h"

// The print devices: two without an output function, and the debugger with the one above.
PRINTDEVICEINFO PRINTdevicelist[NUMPRINTDEVICES] = {
    { "", 0, 0 },
    { "", 0, 0 },
    { "debugger", PRINT_debuggerfunc, 0 },
};
