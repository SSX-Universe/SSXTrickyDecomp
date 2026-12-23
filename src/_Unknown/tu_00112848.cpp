#include "common.h"
#include "ai/ai.h"
#include "main/gamedata.h"

INCLUDE_ASM("_Unknown/tu_00112848", func_00112848__3cAI);
#ifdef SKIP_ASM
int cAI::func_00112848()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown31C == 7) {
        return 0;
    }
    int mode = roster->Unknown320;
    return mode == 2 || mode == 7 || mode == 4 || mode == 3 || mode == 5 || mode == 0 || mode == 9;
}
#endif

INCLUDE_ASM("_Unknown/tu_00112848", func_001128B8__3cAI);
#ifdef SKIP_ASM
void cAI::func_001128B8()
{
    for (int i = 0; i < Unknown88; i++) {
        Boarders[i]->func_0011A7A8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00112848", func_00112920__3cAI);

INCLUDE_ASM("_Unknown/tu_00112848", func_00112AF0__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
int cPreRaceHandler::func_00112AF0(cAI& ai)
{
    for (int i = 0; i < ai.Unknown7C; i++) {
        if (D_0032B390.func_00164840(ai.Unknown8C[i]->Unknown0->Unknown464->Unknown65) >= 8) {
            return 1;
        }
    }
    return 0;
}
#endif
