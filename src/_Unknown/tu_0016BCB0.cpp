#include "common.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016BCB0);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C008);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C228__FP14tAIUnknown320CiP15tAIUnknownEntry);
#ifdef SKIP_ASM
// 78.1%, see doc/problematic_functions.md
void func_0016C228(tAIUnknown320C* out, int count, tAIUnknownEntry* entries)
{
    int found = -1;
    for (int i = 0; i < count; i++) {
        tAIUnknownEntry* entry = &entries[i];
        if (entry->Unknown65 >= 0) {
            found = i;
        }
    }
    D_0032B390.func_00166550(entries[found].Unknown65);
    for (int i = 0; i < count; i++) {
        if (i != found) {
            out->Values[entries[i].Unknown38] = D_00337C58->Unknown730->Unknown1C->Boarders[i]->Slots[found].Unknown00;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C328);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C3B0__14tAIUnknown320C);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C420);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016CFD8);

void func_0016D0A8()
{
}

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D0B0);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D1F8);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D230);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D300);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D910);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D990);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D9D0);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016DA10);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016DAA8__15tCameraResource);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016DB88);

void func_0016DBE0()
{
}

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016DBE8);

INCLUDE_ASM("_Unknown/tu_0016BCB0", __tf12CamAnimation);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016DCB8);
