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
#ifdef SKIP_ASM
// Works out how far apart the riders are, and in which direction.
// 99.0%, see doc/problematic_functions.md
void cRaceHandler::func_00115A80(cAI& ai)
{
    for (int i = 0; i < ai.Unknown88; i++) {
        cBoarder* rider = ai.Boarders[i];
        t4Vector position = rider->Unknown470.boundCenter;
        for (int j = i + 1; j < ai.Unknown88; j++) {
            cBoarder* other = ai.Boarders[j];
            t4Vector otherPosition = other->Unknown470.boundCenter;
            t4Vector between;
            between = position - otherPosition;
            float distance = EA::Math::fSqrt(between.Vector.X * between.Vector.X + between.Vector.Y * between.Vector.Y);
            rider->Slots[j].Unknown00 = distance;
            other->Slots[i].Unknown00 = distance;
            float angle = EA::Math::fATan2(between.Vector.Y, between.Vector.X);
            rider->Slots[j].Unknown04 = minradian(angle + 3.1415927f);
            other->Slots[i].Unknown04 = angle;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00115A30", func_00115CE8);
