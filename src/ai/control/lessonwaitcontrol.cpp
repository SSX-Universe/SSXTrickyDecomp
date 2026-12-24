#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "main/lessonman.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("ai/control/lessonwaitcontrol", gainFocus__18cLessonWaitControli);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
void cLessonWaitControl::gainFocus(int previous)
{
    RiderAnim.play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
    cLessonWaitControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("ai/control/lessonwaitcontrol", update__18cLessonWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cLessonWaitControl::update(const tControlCmd& cmd)
{
}
#endif

INCLUDE_ASM("ai/control/lessonwaitcontrol", _GLOBAL_$I$gainFocus__18cLessonWaitControli);
