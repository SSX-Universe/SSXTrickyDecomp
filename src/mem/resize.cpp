#include "common.h"

#ifdef SKIP_ASM
#include "realmem.h"

struct tMemBlock {
    /* 0x00 */ unsigned short Unknown00;
    /* 0x02 */ unsigned short Type;
    /* 0x04 */ int Size;
    /* 0x08 */ char Unknown08[8];
};

struct tMemClass {
    /* 0x00 */ char Unknown00[0x30];
    /* 0x30 */ int InfoSize;
};

extern tMemClass* D_0034EFF8[];
#endif

INCLUDE_ASM("mem/resize", MEM_tailsize);
#ifdef SKIP_ASM
int MEM_tailsize(int type)
{
    return D_0034EFF8[type & 15]->InfoSize;
}
#endif

INCLUDE_ASM("mem/resize", func_002CD9B0);
#ifdef SKIP_ASM
int func_002CD9B0(void* data)
{
    return (static_cast<tMemBlock*>(data) - 1)->Size;
}
#endif

INCLUDE_ASM("mem/resize", func_002CD9B8);

INCLUDE_ASM("mem/resize", func_002CDA10);
#ifdef SKIP_ASM
int func_002CDA10(void* data)
{
    return (static_cast<tMemBlock*>(data) - 1)->Type;
}
#endif

INCLUDE_ASM("mem/resize", _MEM_resize);
