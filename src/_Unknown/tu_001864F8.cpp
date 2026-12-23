#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscene.h"
#include "render/ps2graphicsman.h"
#include "video/videoplayer.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "realmem.h"
#include "sound/bxaudio.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

class cVideoModule : public cGameModule {
public:
    virtual ~cVideoModule();
    virtual void unknownSlot1();
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182068();
    virtual void unknownSlot5();
    virtual int unknownSlot6();

    /* 0x04 */ int Unknown04;
    /* 0x08 */ cVideoPlayer* Player;
    /* 0x0C */ char Unknown0C[0x100];
    /* 0x10C */ int Unknown10C;
    /* 0x110 */ int Unknown110; // set once the next loading screen is up
};
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", _$_12cVideoModule);
#ifdef SKIP_ASM
cVideoModule::~cVideoModule()
{
    delete Player;
}
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", unknownSlot1__12cVideoModule);
#ifdef SKIP_ASM
void cVideoModule::unknownSlot1()
{
    Player = func_002B9FD8();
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
    D_00343050->func_0020EE58(0, 0.02f);
    if (!Player->unknownSlot4()) {
        Player->unknownSlot2();
        return;
    }
    if (Unknown110 == 1) {
        return;
    }
    if (D_0032B390.Unknown3260 & 0x3B) {
        if (D_0032B390.Unknown3704 == 1 || D_0032B390.Roster.Unknown320 == 6 || D_0032B390.Roster.Unknown320 == 1) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (D_0032B390.Unknown370C == 1) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) cRiderRankingLoad);
        } else if (D_0032B390.func_00164288() == 1) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) c1PFELoad);
        } else {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) c2PFELoad);
        }
    } else if (D_0032B390.Unknown3710 == 1) {
        cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) cFELoadFromQuit(1));
    } else if (D_0032B390.func_00164288() == 1) {
        if (D_0032B390.Roster.Unknown31C == 10) {
            cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) cTrickTutorialLoad);
        } else {
            cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) c1PTrackLoad);
        }
    } else {
        cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) c2PTrackLoad);
    }
    Unknown110 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", unknownSlot6__12cVideoModule);
#ifdef SKIP_ASM
int cVideoModule::unknownSlot6()
{
    if (!D_00337C58->Unknown724->IsRenderReady()) {
        return 0;
    }
    Player->unknownSlot3(-1);
    D_00337C58->Unknown724->DrawFrame();
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001864F8", _GLOBAL_$I$_$_12cVideoModule);

INCLUDE_ASM("_Unknown/tu_001864F8", unknownSlot3__12cVideoModule);
#ifdef SKIP_ASM
int cVideoModule::unknownSlot3()
{
    return Unknown04;
}
#endif
