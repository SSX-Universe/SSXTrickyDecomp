#include "common.h"

#ifdef SKIP_ASM
#include "gamesock_libc.h"
#include "memclass.h"
#include "memvars.h"
#include "realthread.h"
#endif

INCLUDE_ASM("mem/meminit", MEM_initadr);
#ifdef SKIP_ASM
// Makes the memory class 0, which class 1 shares.
int MEM_initadr(void* memory, int size)
{
    int result = MEMCLASS_create(0, "RAM", memory, size, 64, 128, 0, 0, 0, 0, 1, func_002CD790);
    memclass[1] = memclass[0];
    if (!gDefaultHeap) {
        gDefaultHeap = memory;
    }
    return result;
}
#endif

INCLUDE_ASM("mem/meminit", MEM_initsize);
#ifdef SKIP_ASM
// Allocates size bytes from the C library for class 0, freed at exit.
int MEM_initsize(int size)
{
    int result = 0;
    REAL_addexit(MEM_restore);
    gDefaultHeap = libc__malloc(size);
    if (gDefaultHeap) {
        result = MEM_initadr(gDefaultHeap, size);
        memclass[0]->freeadr = gDefaultHeap;
    }
    return result;
}
#endif

INCLUDE_ASM("mem/meminit", MEM_init);
#ifdef SKIP_ASM
// The default: 96 MB.
int MEM_init(void)
{
    return MEM_initsize(96 * 1024 * 1024);
}
#endif

INCLUDE_ASM("mem/meminit", MEM_restore);
#ifdef SKIP_ASM
// Removes every class, one that has two ids once, and frees the memory allocated for it.
void MEM_restore(void)
{
    int i;
    for (i = 0; i < NUMMEMCLASSES; i++) {
        for (int j = 0; j < NUMMEMCLASSES; j++) {
            if (i != j && memclass[i] == memclass[j] && memclass[i]) {
                memclass[j] = 0;
            }
        }
    }
    for (i = 0; i < NUMMEMCLASSES; i++) {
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
