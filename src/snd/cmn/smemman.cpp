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

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_free__FPv);
