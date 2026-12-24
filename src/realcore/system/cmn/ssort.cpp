#include "common.h"

#ifdef SKIP_ASM
#include "print.h"
#include "sort.h"
#include "string.h"
extern int inctable[14]; // SORT_shell's gaps, 1 to 797161, and 0x7FFFFFFF (SSX 3's inctable)

#endif

INCLUDE_ASM("realcore/system/cmn/ssort", func_002CFC00);
#ifdef SKIP_ASM
// Sorts count values by their low 16 bits, highest first, in two passes of a byte each. temp has room for count values.
void func_002CFC00(int count, int* values, int* temp)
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
// SORT_shell's gaps (SSX 3's inctable).
int inctable[14] = {
    0x1, 0x4, 0xD, 0x28, 0x79, 0x16C, 0x445,
    0xCD0, 0x2671, 0x7354, 0x159FD, 0x40DF8, 0xC29E9, 0x7FFFFFFF
};

#include "print.h"

// The device names, in pieces of .sdata and .rodata that no file has yet.
extern const char D_003BBAC8[];
extern const char D_003B9120[];

// The print devices: two without an output function, and the debugger with the one above.
PRINTDEVICEINFO PRINTdevicelist[8] = {
    { D_003BBAC8, 0, 0 },
    { D_003BBAC8, 0, 0 },
    { D_003B9120, PRINT_debuggerfunc, 0 },
};
