#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern VOXBANKHDR** D_00348DCC;
extern int D_00348DD0;
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB060);
#ifdef SKIP_ASM
void func_002BB060(void)
{
    D_00348DCC = 0;
    D_00348DD0 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB078);
#ifdef SKIP_ASM
void func_002BB078(void)
{
    D_00348DCC = 0;
    D_00348DD0 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB090);
#ifdef SKIP_ASM
int func_002BB090(int count)
{
    return count * sizeof(VOXBANKHDR*);
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB098);
#ifdef SKIP_ASM
// 74.3%, see doc/problematic_functions.md
void func_002BB098(int count, void* bankMem)
{
    VOXBANKHDR** banks = static_cast<VOXBANKHDR**>(bankMem);
    D_00348DD0 = count;
    D_00348DCC = banks;
    if (banks) {
        for (int i = 0; i < count; i++) {
            banks[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_GetBankPtr);
#ifdef SKIP_ASM
VOXBANKHDR* SPCH_GetBankPtr(int index)
{
    VOXBANKHDR* result = 0;

    if (D_00348DC8 == SN114LIB_INIT_MAGIC && D_00348DCC != 0) {
        result = D_00348DCC[index];
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB110);
#ifdef SKIP_ASM
int func_002BB110(void)
{
    int result = -1;
    int i;

    for (i = 0; i < D_00348DD0; i++) {
        if (D_00348DCC[i] == 0) {
            result = i;
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindBank);
#ifdef SKIP_ASM
int iSPCH_FindBank(unsigned short id)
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
int iSPCH_FindSubBank(unsigned short id, unsigned short subId)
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
int iSPCH_TestSubBankBounds(int index, unsigned int value)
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
void SPCH_FreeBank(int index)
{
    if (D_00348DCC != 0) {
        D_00348DCC[index] = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_AddToQueue);
#ifdef SKIP_ASM
void iSPCHBank_AddToQueue(VOXBANKHDR* slot, int value)
{
    unsigned int count = slot->count;
    int skip = 0;
    unsigned char* data;
    unsigned char* ring;
    unsigned char pos;

    if (count != 0) {
        data = slotData(slot);
        if (slot->flags & 0x80) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        pos = ring[0];
        if (pos < count) {
            ring[pos + 1] = value;
        }
        pos++;
        if (!(pos < (unsigned int)slot->count)) {
            pos = 0;
        }
        ring[0] = pos;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_GetSampleTimeInQueue);
#ifdef SKIP_ASM
int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* slot, int value)
{
    int count = slot->count;
    int result = 0;
    int skip;
    int idx;
    int i;
    unsigned char* data;
    unsigned char* ring;

    if (count > 0) {
        data = slotData(slot);
        skip = 0;
        if (slot->flags & 0x80) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        i = 0;
        idx = ring[0];
        idx--;
        ring++;
        do {
            if (idx < 0) {
                idx = count - 1;
            }
            if (ring[idx] == value) {
                result = i + 1;
                break;
            }
            i++;
            idx--;
        } while (i < count);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", func_002BB430);

INCLUDE_ASM("lib/spch/spchbank", func_002BB4F0);
