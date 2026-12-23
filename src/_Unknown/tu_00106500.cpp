#include "common.h"
#include "ai/boarderhandler.h"

INCLUDE_ASM("_Unknown/tu_00106500", gainFocus__18cLessonWaitControli);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
void cLessonWaitControl::gainFocus(int previous)
{
    Unknown46C0.func_0015FCF8(0x1FF, 0, 5);
    cLessonWaitControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00106500", update__18cLessonWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cLessonWaitControl::update(const tControlCmd& cmd)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00106500", _GLOBAL_$I$gainFocus__18cLessonWaitControli);
