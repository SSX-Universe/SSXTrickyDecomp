#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_constrain__FPUiPi);
#ifdef SKIP_ASM
void SNDMEMI_constrain(unsigned int* addr, int* size)
{
    if (D_00350FB8.mm->endaddr < *addr + *size) {
        *size = D_00350FB8.mm->endaddr - *addr;
    }
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_init__FPvi);
#ifdef SKIP_ASM
void SNDMEMI_init(void* heap, int size)
{
    D_00350FB8.mm = static_cast<SNDMEMSTATE*>(heap);
    D_00350FB8.mm->heapsize = size;
    D_00350FB8.mm->r = reinterpret_cast<SNDMEMREC*>(static_cast<char*>(heap) + size - sizeof(SNDMEMREC));
    D_00350FB8.mm->pheap = static_cast<char*>(heap) + sizeof(SNDMEMSTATE);
    D_00350FB8.mm->pheap += 15;
    D_00350FB8.mm->pheap = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(D_00350FB8.mm->pheap) & ~15);
    size -= 15;
    D_00350FB8.mm->endaddr = size - sizeof(SNDMEMSTATE) - sizeof(SNDMEMREC);
    D_00350FB8.mm->lowmark = size;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_percentused);
#ifdef SKIP_ASM
int SNDMEMI_percentused(void)
{
    return (D_00350FB8.mm->heapsize - D_00350FB8.mm->lowmark) * 100 / D_00350FB8.mm->heapsize;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_allocz__Fi);
#ifdef SKIP_ASM
// 89.8%, see doc/problematic_functions.md
// Takes the lowest gap that is big enough, below the first allocation or between two, else the space above the last one.
// 0 when there is none.
void* SNDMEMI_allocz(int size)
{
    SNDMEMREC* rec;
    SNDMEMREC* prev;
    char* result;
    int space;
    unsigned int addr;
    int left;
    int i = 0;
    int j;
    int found = 0;

    size += 15;
    size &= ~15;
    if (D_00350FB8.mm->nummallocs == 0) {
        addr = 0;
        space = D_00350FB8.mm->endaddr;
        SNDMEMI_constrain(&addr, &space);
        if (space < size) {
            return 0;
        }
    } else {
        for (i = 0; i > D_00350FB8.mm->nummallocs; i--) {
            rec = &D_00350FB8.mm->r[i];
            if (i == 0) {
                addr = 0;
                space = rec->addr - addr;
            } else {
                prev = &D_00350FB8.mm->r[i + 1];
                addr = prev->addr + prev->size;
                space = rec->addr - addr;
            }
            SNDMEMI_constrain(&addr, &space);
            if (space >= size) {
                for (j = D_00350FB8.mm->nummallocs; j < i; j++) {
                    D_00350FB8.mm->r[j] = D_00350FB8.mm->r[j + 1];
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            prev = &D_00350FB8.mm->r[i + 1];
            addr = prev->addr + prev->size;
            space = D_00350FB8.mm->endaddr - addr;
            SNDMEMI_constrain(&addr, &space);
            if (space < size) {
                return 0;
            }
        }
    }
    rec = &D_00350FB8.mm->r[i];
    rec->addr = addr;
    rec->size = size;
    D_00350FB8.mm->nummallocs--;
    D_00350FB8.mm->endaddr -= sizeof(SNDMEMREC);
    result = D_00350FB8.mm->pheap + addr;
    left = D_00350FB8.mm->endaddr - (addr + size);
    if (left < D_00350FB8.mm->lowmark) {
        D_00350FB8.mm->lowmark = left;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_free__FPv);
#ifdef SKIP_ASM
void SNDMEMI_free(void* handle)
{
    unsigned int addr = static_cast<char*>(handle) - D_00350FB8.mm->pheap;

    for (int i = 0; i > D_00350FB8.mm->nummallocs; i--) {
        SNDMEMREC* rec = D_00350FB8.mm->r + i;
        if (rec->addr == addr) {
            D_00350FB8.mm->nummallocs++;
            D_00350FB8.mm->endaddr += sizeof(SNDMEMREC);
            for (; i > D_00350FB8.mm->nummallocs; i--) {
                D_00350FB8.mm->r[i] = D_00350FB8.mm->r[i - 1];
            }
            return;
        }
    }
}
#endif
