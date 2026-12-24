#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscene.h"
#include "render/ps2graphicsman.h"
#include "video/videomodule.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "realmem.h"
#include "sound/bxaudio.h"
#include "string.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", __12cVideoModulePCci);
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

INCLUDE_ASM("_Unknown/tu_001864F8", _$_12cVideoModule);
#ifdef SKIP_ASM
cVideoModule::~cVideoModule()
{
    delete Player;
}
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", Init__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::Init()
{
    Player = createVideoPlayer();
}
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", unknownSlot2__12cVideoModule);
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

INCLUDE_ASM("_Unknown/tu_001864F8", func_00182068__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::func_00182068()
{
    Player->unknownSlot1(Unknown0C, Unknown10C);
    Unknown04 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", unknownSlot5__12cVideoModule);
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
    if (D_0032B390.Unknown3260 & 0x3B) {
        if (D_0032B390.Unknown3704 == 1 || D_0032B390.Roster.Unknown320 == 6 || D_0032B390.Roster.Unknown320 == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (D_0032B390.Unknown370C == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cRiderRankingLoad);
        } else if (D_0032B390.countPlayers() == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c1PFELoad);
        } else {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c2PFELoad);
        }
    } else if (D_0032B390.Unknown3710 == 1) {
        cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) cFELoadFromQuit(1));
    } else if (D_0032B390.countPlayers() == 1) {
        if (D_0032B390.Roster.Unknown31C == 10) {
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

INCLUDE_ASM("_Unknown/tu_001864F8", unknownSlot6__12cVideoModule);
#ifdef SKIP_ASM
int cVideoModule::unknownSlot6()
{
    if (!cAppMan::TheAppMan->Unknown724->IsRenderReady()) {
        return 0;
    }
    Player->unknownSlot3(-1);
    cAppMan::TheAppMan->Unknown724->DrawFrame();
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", _GLOBAL_$I$__12cVideoModulePCci);

INCLUDE_ASM("_Unknown/tu_001864F8", unknownSlot3__12cVideoModule);

INCLUDE_RODATA("_Unknown/tu_001864F8", _vt$12cVideoModule);

INCLUDE_ASM("_Unknown/tu_001864F8", __tf12cVideoModule);

INCLUDE_ASM("_Unknown/tu_001864F8", func_00186B00);

INCLUDE_ASM("_Unknown/tu_001864F8", func_00186B28);

INCLUDE_ASM("_Unknown/tu_001864F8", func_00186B68__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00186B68(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
