#include "common.h"

#ifdef SKIP_ASM
#include "gamesock_libc.h"
#include "memclass.h"
#include "realthread.h"

// The memory of class 0 (or the first given to func_002CD798).
// Descriptive name: The memory block that the default heap was made from.
extern void* gDefaultHeap;
#endif

INCLUDE_ASM("_Unknown/tu_002CD798", func_002CD798);
#ifdef SKIP_ASM
// Makes the memory class 0, which class 1 shares.
int func_002CD798(void* memory, int size)
{
    int result = MEMCLASS_create(0, "RAM", memory, size, 0x40, 0x80, 0, 0, 0, 0, 1, func_002CD790);
    memclass[1] = memclass[0];
    if (!gDefaultHeap) {
        gDefaultHeap = memory;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002CD798", func_002CD820);
#ifdef SKIP_ASM
// Allocates size bytes from the C library for class 0, freed at exit.
int func_002CD820(int size)
{
    int result = 0;
    REAL_addexit(func_002CD8B0);
    gDefaultHeap = libc__malloc(size);
    if (gDefaultHeap) {
        result = func_002CD798(gDefaultHeap, size);
        memclass[0]->freeadr = gDefaultHeap;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002CD798", func_002CD890);
#ifdef SKIP_ASM
int func_002CD890(void)
{
    return func_002CD820(0x6000000);
}
#endif

INCLUDE_ASM("_Unknown/tu_002CD798", func_002CD8B0);
#ifdef SKIP_ASM
// Removes every class, one that has two ids once, and frees the memory allocated for it.
void func_002CD8B0(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            if (i != j && memclass[i] == memclass[j] && memclass[i]) {
                memclass[j] = 0;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (memclass[i]) {
            void* memory = memclass[i]->freeadr;
            MEMCLASS_remove(i);
            if (memory) {
                libc__free(memory);
            }
        }
    }
    gDefaultHeap = 0;
}
#endif
