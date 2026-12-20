#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

struct SampleRequest {
    int unk0;
    int unk4;
    int unk8;
    unsigned char unkC;
    unsigned char unkD;
    unsigned char unkE;
    unsigned char unkF;
};

extern unsigned int (*D_00348E00)(void);
#endif

INCLUDE_ASM("lib/spch/spchsamp", iSPCH_InitSampleRequest);
#ifdef SKIP_ASM
void iSPCH_InitSampleRequest(SampleRequest* obj)
{
    obj->unk4 = -1;
    obj->unk0 = 0;
    obj->unk8 = 0;
    obj->unkC = 0xFF;
    obj->unkD = 0xFF;
    obj->unkE = 0xFF;
    obj->unkF = 0xFF;
}
#endif

INCLUDE_ASM("lib/spch/spchsamp", func_002BEA48);

INCLUDE_ASM("lib/spch/spchsamp", func_002BEBB0);
#ifdef SKIP_ASM
unsigned int func_002BEBB0(void)
{
    unsigned int result = 0;

    if (D_00348E00 != 0) {
        result = D_00348E00();
    }
    return result;
}
#endif
