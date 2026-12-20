#include "common.h"

#ifdef SKIP_ASM
#include "lib/spch/spchpriv.h"

extern int D_00348930[8];
extern int D_00348950[2];
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BC7A0);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_GetPhraseBank);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ClearCycleBit);
#ifdef SKIP_ASM
extern "C" void iSPCH_ClearCycleBit(VOXBANKHDR* bank, int bit)
{
    unsigned char* data = (unsigned char*)bank + (bank->count * ((bank->flags & 15) + 2) + 12);
    data += (bank->flags & 0x70) >> 3;
    data += (bit / 8 + 1);
    *data &= ~(1 << (bit % 8));
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_TestBit);
#ifdef SKIP_ASM
extern "C" int iSPCH_TestBit(unsigned char* map, int bit)
{
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BC9D8);

INCLUDE_ASM("lib/spch/spchpick", func_002BCA80);

INCLUDE_ASM("lib/spch/spchpick", func_002BCB30);

INCLUDE_ASM("lib/spch/spchpick", func_002BCCD0);

INCLUDE_ASM("lib/spch/spchpick", func_002BCD08);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_DecodeWeight);
#ifdef SKIP_ASM
extern "C" int iSPCH_DecodeWeight(unsigned char a)
{
    return (a & 0x1F) * D_00348930[a >> 5];
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BCDD8);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_RepeatEvent);

INCLUDE_ASM("lib/spch/spchpick", func_002BCF90);

INCLUDE_ASM("lib/spch/spchpick", func_002BCFD8);

INCLUDE_ASM("lib/spch/spchpick", func_002BD078);

INCLUDE_ASM("lib/spch/spchpick", func_002BD198);

INCLUDE_ASM("lib/spch/spchpick", func_002BD218);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_IterateChoice);

INCLUDE_ASM("lib/spch/spchpick", func_002BD370);

INCLUDE_ASM("lib/spch/spchpick", func_002BD430);

INCLUDE_ASM("lib/spch/spchpick", func_002BD6A8);

INCLUDE_ASM("lib/spch/spchpick", func_002BD798);

INCLUDE_ASM("lib/spch/spchpick", func_002BD928);

INCLUDE_ASM("lib/spch/spchpick", func_002BDAD0);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_InitSentenceChoice);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SaveChosenSentence);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_OneChosen);
#ifdef SKIP_ASM
extern "C" int iSPCH_OneChosen(int a)
{
    int result = 0;

    if (D_00348950[0] == a) {
        result = D_00348950[1] > 0;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BDC98);

INCLUDE_ASM("lib/spch/spchpick", func_002BDDF0);

INCLUDE_ASM("lib/spch/spchpick", func_002BDE40);

INCLUDE_ASM("lib/spch/spchpick", func_002BE140);

INCLUDE_ASM("lib/spch/spchpick", func_002BE208);
