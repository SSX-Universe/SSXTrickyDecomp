#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarder.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "object/objunknown346488.h"
#include "sound/icepick/worldsound.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("ai/boardersound", updateWorldSounds__8cBoarder);
#ifdef SKIP_ASM
// Starts the sounds of the world near each view, once for all riders.
void cBoarder::updateWorldSounds()
{
    if (AIIndex != 0) {
        return;
    }
    cWorldSound* sound = gCourseData.WorldSound;
    int count = cAppMan::TheAppMan->Game->NumViews;
    for (int i = 0; i < count; i++) {
        t4Vector position;
        reinterpret_cast<t3Vector&>(position) =
            reinterpret_cast<const t3Vector&>(cAppMan::TheAppMan->Game->getView(i)->View.Position);
        sound->TriggerWorldAudio(position, i);
    }
}
#endif

INCLUDE_ASM("ai/boardersound", _GLOBAL_$I$updateWorldSounds__8cBoarder);
