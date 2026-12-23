#include "common.h"
#include "sound/bxaudio.h"
#include "ai/animbank.h"
#include "ui/overlayman.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "ai/player.h"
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
        Boarders[i]->resetEffects();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00112848", updateModelLoad__3cAI);
#ifdef SKIP_ASM
// Loads the riders' models one after the other, and shows the loading overlay meanwhile.
void cAI::updateModelLoad()
{
    if (Unknown4F8 == 0) {
        return;
    }
    bool idle = true;
    bool busy = false;
    if (Unknown4FC == -2) {
        Unknown4FC = 0;
        tUnknown201A98 flags;
        flags.func_00201A98();
        Unknown500 = Unknown124.startLoad(Boarders[Unknown4FC], 1, flags);
    }
    if (Unknown500 >= 0) {
        busy = true;
        if (!Unknown124.isLoaded(Unknown500)) {
            idle = false;
        } else if (Unknown4FC >= 0) {
            Unknown124.finishLoad(Unknown500);
            Unknown124.cancel(Unknown500);
            Unknown4FC++;
            if (Unknown4FC < Unknown88) {
                idle = false;
                tUnknown201A98 flags;
                flags.func_00201A98();
                Unknown500 = Unknown124.startLoad(Boarders[Unknown4FC], 1, flags);
            } else {
                Unknown4FC = -1;
                Unknown500 = -1;
            }
        }
    }
    int animations = D_003211A8.isLoaded();
    bool sounds = D_00343050->IsScriptLineReady();
    if (animations != 0 && idle && sounds) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(8, -1);
        if (busy && Unknown500 >= 0) {
            Unknown124.isLoaded(Unknown500);
            Unknown124.finishLoad(Unknown500);
            Unknown124.cancel(Unknown500);
            Unknown500 = -1;
        }
        Unknown4F8 = 0;
    } else {
        cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(8, -1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00112848", isBeginner__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
int cPreRaceHandler::isBeginner(cAI& ai)
{
    for (int i = 0; i < ai.Unknown7C; i++) {
        if (D_0032B390.getRank(ai.Unknown8C[i]->Unknown464->Unknown65) >= 8) {
            return 1;
        }
    }
    return 0;
}
#endif
