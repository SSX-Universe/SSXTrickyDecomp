#include "common.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_00115A30", func_00115A30__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00115A30(cAI& ai)
{
    for (int i = 0; i < ai.Unknown80; i++) {
        ai.Unknown9C[i]->Unknown0->Unknown100 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00115A30", func_00115A80__12cRaceHandlerR3cAI);

INCLUDE_ASM("_Unknown/tu_00115A30", func_00115CE8);
