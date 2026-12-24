#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "object/objunknown346488.h"
#include "sound/icepick/worldsound.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_001166F0", updateWorldSounds__8cBoarder);
#ifdef SKIP_ASM
// Starts the sounds of the world near each view, once for all riders.
void cBoarder::updateWorldSounds()
{
    if (Unknown460 != 0) {
        return;
    }
    cWorldSound* sound = gCourseData.WorldSound;
    int count = cAppMan::TheAppMan->Unknown730->Unknown298;
    for (int i = 0; i < count; i++) {
        t4Vector position;
        reinterpret_cast<t3Vector&>(position) =
            reinterpret_cast<const t3Vector&>(cAppMan::TheAppMan->Unknown730->func_00181D40(i)->View.Position);
        sound->TriggerWorldAudio(position, i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001166F0", _GLOBAL_$I$updateWorldSounds__8cBoarder);
