#include "common.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_00105BC0", func_00105BC0__18cSitAndWaitControli);
#ifdef SKIP_ASM
void cSitAndWaitControl::func_00105BC0(int arg)
{
    cAIUnknown730* game = D_00337C58->Unknown730;
    if (game->Unknown1C->CurrentAIState == 4) {
        if (Unknown38 >= 0) {
            (game->Views + Unknown38)->Unknown10->func_00175DE0("RaceStarted2", 0);
        }
        Unknown46C0.func_0015FCF8(0x1FE, 0, 5);
        func_0011F610(6);
        func_0011F608(0x12);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00105BC0", func_00105C60__20cGetupFromSitControli);

INCLUDE_ASM("_Unknown/tu_00105BC0", func_00105D80__17cGate2BaseControli);
#ifdef SKIP_ASM
void cGate2BaseControl::func_00105D80(int previous)
{
    if (Unknown38 >= 0) {
        (D_00337C58->Unknown730->Views + Unknown38)->Unknown10->func_00175DE0("RaceStarted", 0);
    }
}
#endif
