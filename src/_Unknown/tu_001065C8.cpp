#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_001065C8", func_001065C8__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::func_001065C8()
{
    return cFinishLineControlState::Unknown08 > 1 && Unknown0C > 0xF0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001065C8", func_001065F0__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::func_001065F0()
{
    return cFinishLineControlState::Unknown08 == 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_001065C8", gainFocus__18cFinishLineControli);
#ifdef SKIP_ASM
void cFinishLineControl::gainFocus(int previous)
{
    if (~Velocity > 277.77777f) {
        cFinishLineControlState::Unknown08 = 0;
    } else {
        cFinishLineControlState::Unknown08 = 1;
    }
    Unknown0C = 0;
}
#endif
