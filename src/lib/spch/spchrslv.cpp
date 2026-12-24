#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"
#endif

INCLUDE_ASM("lib/spch/spchrslv", iSPCH_BindData);
#ifdef SKIP_ASM
int iSPCH_BindData(VoxDat* bank, int key)
{
    int b8, b9;
    int result = 0;
    int i;

    if (bank->Format == 0x803) {
        SPCH_GetEventDatInfo(bank, &b8, &b9);
        for (i = 0; i < 8; i++) {
            if (gEventDats[i].bank && gEventDats[i].bank->b9 == b9 && gEventDats[i].bank->b8 == b8) {
                return result;
            }
        }
        for (i = 0; i < 8; i++) {
            if (gEventDats[i].bank == 0) {
                gEventDats[i].bank = bank;
                gEventDats[i].value = key;
                result = 1;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", SPCH_AddEventDB);
#ifdef SKIP_ASM
int SPCH_AddEventDB(VoxDat* bank, unsigned int key)
{
    int result = 0;
    if (key < 8) {
        result = iSPCH_BindData(bank, key);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", SPCH_ResolveData);
#ifdef SKIP_ASM
int SPCH_ResolveData(VoxDat* bank)
{
    return SPCH_AddEventDB(bank, 0);
}
#endif
