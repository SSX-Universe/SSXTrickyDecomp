#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"

extern int D_00337774;
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175450);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175A08);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175BA0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175C70);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175CB0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175DE0__12cAIUnknownA0PCci);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175E50__12cAIUnknownA0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175E88);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175EB8__12cAIUnknownA0i);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175F50);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176720);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176850);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176F38);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177020);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177078);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177640);

INCLUDE_ASM("_Unknown/tu_00175450", func_001776D0__12cAIUnknownA0i);
#ifdef SKIP_ASM
// 74.2%, see doc/problematic_functions.md
void cAIUnknownA0::func_001776D0(int mode)
{
    if (mode != Mode) {
        Unknown008 = 1;
        Unknown004 = 1;
        Mode = mode;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_001776F0__12cAIUnknownA0i);
#ifdef SKIP_ASM
void cAIUnknownA0::func_001776F0(int value)
{
    if (!Unknown034 && !D_00337774) {
        if (value == 1 && Mode != 3) {
            PreviousMode = Mode;
            Unknown020 = 0;
            func_001776D0(3);
        } else if (value == 0 && Mode == 3) {
            func_001776D0(PreviousMode);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177758);

INCLUDE_ASM("_Unknown/tu_00175450", func_001777D0);

INCLUDE_ASM("_Unknown/tu_00175450", func_001779B8);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177C50);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177C60);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177D48);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177D98);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DA0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DA8);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DB0__12cAIUnknownA0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DD0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DD8);
