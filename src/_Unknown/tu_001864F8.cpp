#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscene.h"
#include "render/ps2graphicsman.h"
#include "video/videoplayer.h"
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

INCLUDE_ASM("_Unknown/tu_001864F8", func_00186620);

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
