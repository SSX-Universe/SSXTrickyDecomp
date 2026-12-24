#include "common.h"
#include "ai/ai.h"
#include "ai/computer.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
static tRGB Magenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names; nothing in the file uses these four
static tRGB Purple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB Blue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB Navy = tRGB(0.0f, 0.0f, 0.5f);
#endif

INCLUDE_ASM("_Unknown/tu_00115A30", clearTargets__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::clearTargets(cAI& ai)
{
    for (int i = 0; i < ai.NumberOfComputersAllocated; i++) {
        ai.Computers[i]->Unknown100 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00115A30", func_00115A80__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
// Works out how far apart the riders are, and in which direction.
void cRaceHandler::func_00115A80(cAI& ai)
{
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        cBoarder* rider = ai.Boarders[i];
        t4Vector position = rider->Unknown470.boundCen;
        for (int j = i + 1; j < ai.NumberOfRidersAllocated; j++) {
            cBoarder* other = ai.Boarders[j];
            t4Vector otherPosition = other->Unknown470.boundCen;
            t4Vector between;
            between = position - otherPosition;
            float distance = EA::Math::fSqrt(between.Vector.X * between.Vector.X + between.Vector.Y * between.Vector.Y);
            rider->Slots[j].XYDist = distance;
            other->Slots[i].XYDist = distance;
            float angle = EA::Math::fATan2(between.Vector.Y, between.Vector.X);
            rider->Slots[j].Theta = minradian(angle + 3.1415927f);
            other->Slots[i].Theta = angle;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00115A30", _GLOBAL_$I$clearTargets__15cEndRaceHandlerR3cAI);
