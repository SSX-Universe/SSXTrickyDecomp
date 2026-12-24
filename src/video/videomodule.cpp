#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "render/graphicsman.h"
#include "video/videomodule.h"
#include "video/videoplayer.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "realmem.h"
#include "sound/bxaudio.h"
#include "string.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("video/videomodule", __12cVideoModulePCci);
#ifdef SKIP_ASM
cVideoModule::cVideoModule(const char* name, int value)
{
    Player = 0;
    libc__strcpy_newlib_(Unknown0C, name);
    Unknown10C = value;
    Unknown110 = 0;
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("video/videomodule", _$_12cVideoModule);
#ifdef SKIP_ASM
cVideoModule::~cVideoModule()
{
    delete Player;
}
#endif

INCLUDE_ASM("video/videomodule", Init__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::Init()
{
    Player = createVideoPlayer();
}
#endif

INCLUDE_ASM("video/videomodule", unknownSlot2__12cVideoModule);
#ifdef SKIP_ASM
int cVideoModule::unknownSlot2()
{
    if (Player && !Player->unknownSlot4()) {
        return 0;
    }
    Unknown04 = 0;
    return 1;
}
#endif

INCLUDE_ASM("video/videomodule", gainFocus__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::gainFocus()
{
    Player->unknownSlot1(Unknown0C, Unknown10C);
    Unknown04 = 1;
}
#endif

INCLUDE_RODATA("video/videomodule", D_00388548);

INCLUDE_ASM("video/videomodule", unknownSlot5__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::unknownSlot5()
{
    gpBXAudio->func_0020EE58(0, 0.02f);
    if (!Player->unknownSlot4()) {
        Player->unknownSlot2();
        return;
    }
    if (Unknown110 == 1) {
        return;
    }
    if (gGameData.Unknown3260 & 0x3B) {
        if (gGameData.Unknown3704 == 1 || gGameData.Roster.Mode == kGameModeLesson ||
            gGameData.Roster.Mode == kGameModePracticeFreeride) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (gGameData.Unknown370C == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cRiderRankingLoad);
        } else if (gGameData.countPlayers() == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c1PFELoad);
        } else {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c2PFELoad);
        }
    } else if (gGameData.Unknown3710 == 1) {
        cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) cFELoadFromQuit(1));
    } else if (gGameData.countPlayers() == 1) {
        if (gGameData.Roster.Course == kVenueTrickTutorial) {
            cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) cTrickTutorialLoad);
        } else {
            cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) c1PTrackLoad);
        }
    } else {
        cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) c2PTrackLoad);
    }
    Unknown110 = 1;
}
#endif

INCLUDE_ASM("video/videomodule", unknownSlot6__12cVideoModule);
#ifdef SKIP_ASM
int cVideoModule::unknownSlot6()
{
    if (!cAppMan::TheAppMan->GraphicsMan->IsRenderReady()) {
        return 0;
    }
    Player->unknownSlot3(-1);
    cAppMan::TheAppMan->GraphicsMan->DrawFrame();
    return 1;
}
#endif

INCLUDE_ASM("video/videomodule", _GLOBAL_$I$__12cVideoModulePCci);

INCLUDE_ASM("video/videomodule", unknownSlot3__12cVideoModule);

INCLUDE_RODATA("video/videomodule", _vt$12cVideoModule);

INCLUDE_ASM("video/videomodule", __tf12cVideoModule);

INCLUDE_ASM("video/videomodule", func_00186B00);

INCLUDE_ASM("video/videomodule", func_00186B28);

INCLUDE_ASM("video/videomodule", func_00186B68__FPv);

INCLUDE_ASM("video/videomodule", func_00186BA8__Fv);
