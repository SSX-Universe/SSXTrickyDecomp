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
cVideoModule::cVideoModule(const char* path, int canSkip)
{
    Player = 0;
    libc__strcpy_newlib_(Path, path);
    CanSkip = canSkip;
    LoadStarted = 0;
    Running = 0;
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

INCLUDE_ASM("video/videomodule", loseFocus__12cVideoModule);
#ifdef SKIP_ASM
int cVideoModule::loseFocus()
{
    if (Player && !Player->isFinished()) {
        return 0;
    }
    Running = 0;
    return 1;
}
#endif

INCLUDE_ASM("video/videomodule", gainFocus__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::gainFocus()
{
    Player->play(Path, CanSkip);
    Running = 1;
}
#endif

INCLUDE_RODATA("video/videomodule", D_00388548);

INCLUDE_ASM("video/videomodule", update__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::update()
{
    gpBXAudio->UpdateAudio(0, 0.02f);
    if (!Player->isFinished()) {
        Player->readInput();
        return;
    }
    if (LoadStarted == 1) {
        return;
    }
    // The film is over: load what comes next, the menus or a course.
    if (gGameData.NextScreen & (NEXT_INTRO | NEXT_FRONT_END | NEXT_UNKNOWN_8 | NEXT_RIDER_SETUP | NEXT_VIDEO)) {
        if (gGameData.HasQuit == 1 || gGameData.Roster.Mode == kGameModeLesson ||
            gGameData.Roster.Mode == kGameModePracticeFreeride) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) cFELoadFromQuit(0));
        } else if (gGameData.HasNewRank == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) cRiderRankingLoad);
        } else if (gGameData.countPlayers() == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) c1PFELoad);
        } else {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) c2PFELoad);
        }
    } else if (gGameData.IsReplayLoaded == 1) {
        cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) cFELoadFromQuit(1));
    } else if (gGameData.countPlayers() == 1) {
        if (gGameData.Roster.Course == kVenueTrickTutorial) {
            cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) cTrickTutorialLoad);
        } else {
            cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) c1PTrackLoad);
        }
    } else {
        cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) c2PTrackLoad);
    }
    LoadStarted = 1;
}
#endif

INCLUDE_ASM("video/videomodule", render__12cVideoModule);
#ifdef SKIP_ASM
int cVideoModule::render()
{
    if (!cAppMan::TheAppMan->GraphicsMan->IsRenderReady()) {
        return 0;
    }
    Player->showNextPicture(-1);
    cAppMan::TheAppMan->GraphicsMan->DrawFrame();
    return 1;
}
#endif

INCLUDE_ASM("video/videomodule", _GLOBAL_$I$__12cVideoModulePCci);

INCLUDE_ASM("video/videomodule", isRunning__12cVideoModule);

INCLUDE_RODATA("video/videomodule", _vt$12cVideoModule);

INCLUDE_ASM("video/videomodule", __tf12cVideoModule);

INCLUDE_ASM("video/videomodule", func_00186B00);

INCLUDE_ASM("video/videomodule", func_00186B28);

INCLUDE_ASM("video/videomodule", func_00186B68__FPv);

INCLUDE_ASM("video/videomodule", func_00186BA8__Fv);
