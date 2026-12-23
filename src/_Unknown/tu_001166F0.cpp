#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "sound/icepick/worldsound.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

extern cWorldSound* D_00346F58;

INCLUDE_ASM("_Unknown/tu_001166F0", func_001166F0__8cBoarder);
#ifdef SKIP_ASM
// Starts the sounds of the world near each view, once for all riders.
void cBoarder::func_001166F0()
{
    if (Unknown460 != 0) {
        return;
    }
    cWorldSound* sound = D_00346F58;
    int count = D_00337C58->Unknown730->Unknown298;
    for (int i = 0; i < count; i++) {
        t4Vector position;
        const cAIUnknownView* view = &D_00337C58->Unknown730->Views[i].View;
        reinterpret_cast<t3Vector&>(position) = reinterpret_cast<const t3Vector&>(view->Position);
        sound->TriggerWorldAudio(position, i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001166F0", _GLOBAL_$I$func_001166F0__8cBoarder);
