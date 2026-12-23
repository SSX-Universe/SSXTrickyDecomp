#include "common.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016BCB0__14tAIUnknown320C);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C008);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C228__FP14tAIUnknown320CiP15tAIUnknownEntry);
#ifdef SKIP_ASM
// 94.3%, see doc/problematic_functions.md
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
            out->Values[entries[i].Unknown38] = D_00337C58->Unknown730->Unknown1C->Boarders[i]->Slots[found].Unknown10;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C328__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016C328()
{
    int index = D_0032B390.func_00166550(Slot->Id);
    for (int i = 0; i < 12; i++) {
        if (Values[i] >= 0) {
            D_0032B390.Slots[index].Unknown18->Values[i].Unknown04 = Values[i];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C3B0__14tAIUnknown320C);
#ifdef SKIP_ASM
int tAIUnknown320C::func_0016C3B0()
{
    if (Roster->Unknown320 == 4) {
        if (func_0016D0B0()) {
            Unknown14++;
            func_0016D300();
            return 4;
        }
    } else {
        func_0016D0A8();
    }
    Unknown14 = 0;
    return 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016C420);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016CFD8);

void tAIUnknown320C::func_0016D0A8()
{
}

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D0B0__14tAIUnknown320C);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D1F8__14tAIUnknown320Ci);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016D1F8(int amount)
{
    tAIUnknownSlotExtra* extra = Slot->Unknown18;
    for (int i = 0; i < 12; i++) {
        extra->Values[i].Unknown00 += amount;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D230);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D300__14tAIUnknown320C);

INCLUDE_ASM("_Unknown/tu_0016BCB0", func_0016D910);
