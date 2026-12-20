#include "common.h"

#ifdef SKIP_ASM
#include "lib/spch/spchpriv.h"

struct VoxInGame {
    unsigned short id;
    int value;
};

extern VoxInGame D_003494B0[8];
extern int D_00348DE0[5];
extern int D_00348DF8[3];
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_InitInGame);
#ifdef SKIP_ASM
extern "C" void iSPCH_InitInGame(void)
{
    for (long i = 0; i < 8; i++) {
        D_003494B0[(int)i].id = 0xFFFF;
        D_003494B0[(int)i].value = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_GetSampleDataRate);
#ifdef SKIP_ASM
extern "C" int SPCH_GetSampleDataRate(int width, int height, unsigned int mode)
{
    int size = (width * height) / 8;

    switch (mode) {
    case 0:
        break;
    case 1:
        size = size / 10;
        break;
    case 2:
        size = size * 2 / 7;
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitRuleCallbacks);
#ifdef SKIP_ASM
extern "C" void SPCH_InitRuleCallbacks(int a, int b)
{
    if (D_00348DC8 == SN114LIB_INIT_MAGIC) {
        D_00348DE0[1] = a;
        D_00348DE0[2] = b;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAEB8);
#ifdef SKIP_ASM
extern "C" void func_002BAEB8(void)
{
    D_00348DF8[0] = 0;
    D_00348DF8[1] = 0;
    D_00348DF8[2] = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAED0);
#ifdef SKIP_ASM
extern "C" void func_002BAED0(void)
{
    D_00348DE0[0] = 0;
    D_00348DE0[1] = 0;
    D_00348DE0[2] = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAEE8);
#ifdef SKIP_ASM
extern "C" void func_002BAEE8(int callback)
{
    if (D_00348DC8 == SN114LIB_INIT_MAGIC) {
        D_00348DE0[4] = callback;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAF10);
#ifdef SKIP_ASM
extern "C" void func_002BAF10(int callback)
{
    if (D_00348DC8 == SN114LIB_INIT_MAGIC) {
        D_00348DE0[3] = callback;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAF38);

INCLUDE_ASM("lib/spch/spchinit", func_002BB018);
