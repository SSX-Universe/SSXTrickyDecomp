#include "common.h"

#ifdef SKIP_ASM
#include "lib/spch/spchpriv.h"

extern VOXBANKHDR** D_00348DCC;
extern int D_00348DD0;
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB060);
#ifdef SKIP_ASM
extern "C" void func_002BB060(void)
{
    D_00348DCC = 0;
    D_00348DD0 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB078);
#ifdef SKIP_ASM
extern "C" void func_002BB078(void)
{
    D_00348DCC = 0;
    D_00348DD0 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB090);
#ifdef SKIP_ASM
extern "C" int func_002BB090(int count)
{
    return count * sizeof(VOXBANKHDR*);
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB098);

INCLUDE_ASM("lib/spch/spchbank", SPCH_GetBankPtr);
#ifdef SKIP_ASM
extern "C" VOXBANKHDR* SPCH_GetBankPtr(int index)
{
    VOXBANKHDR* result = 0;

    if (D_00348DC8 == SN114LIB_INIT_MAGIC && D_00348DCC != 0) {
        result = D_00348DCC[index];
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB110);

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindBank);
#ifdef SKIP_ASM
extern "C" int iSPCH_FindBank(unsigned short id)
{
    short i;

    if (D_00348DCC != 0) {
        for (i = 0; i < D_00348DD0; i++) {
            if (D_00348DCC[i] != 0 && D_00348DCC[i]->id == id) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindSubBank);
#ifdef SKIP_ASM
extern "C" int iSPCH_FindSubBank(unsigned short id, unsigned short subId)
{
    short i;

    if (D_00348DCC != 0) {
        for (i = 0; i < D_00348DD0; i++) {
            if (D_00348DCC[i] != 0 && D_00348DCC[i]->id == id && D_00348DCC[i]->subId == subId) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_TestSubBankBounds);
#ifdef SKIP_ASM
extern "C" int iSPCH_TestSubBankBounds(int index, unsigned int value)
{
    int result = 0;

    if (D_00348DCC != 0 && index >= 0) {
        VOXBANKHDR* slot = D_00348DCC[index];
        if (slot->limit != 0xFFFF) {
            result = value < slot->limit;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_FreeBank);
#ifdef SKIP_ASM
extern "C" void SPCH_FreeBank(int index)
{
    if (D_00348DCC != 0) {
        D_00348DCC[index] = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_AddToQueue);

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_GetSampleTimeInQueue);

INCLUDE_ASM("lib/spch/spchbank", func_002BB430);

INCLUDE_ASM("lib/spch/spchbank", func_002BB4F0);
