#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "tu_002AB860.h"
#include "_Unknown/tu_002AB860.h"
#include "fe/fe3dscene.h"
#include "string.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", onUpdate__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::onUpdate()
{
    if (!Unknown154) {
        cFE3D* fe = cAppMan::TheAppMan->Unknown734;
        Unknown154 = createVideoPlayer();
        Unknown154->unknownSlot1(Unknown54, Unknown158);
        fe->UnknownF8 = this;
    } else {
        Unknown154->unknownSlot2();
        if (Unknown154->unknownSlot4()) {
            onDestroyScreen();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", onCreateScreen__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::onCreateScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", onDestroyScreen__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::onDestroyScreen()
{
    cFE3D* fe = cAppMan::TheAppMan->Unknown734;
    bool ended = Unknown154->unknownSlot5() != 0;
    fe->UnknownF8 = 0;
    delete Unknown154;
    Unknown154 = 0;
    if (ended) {
        fe->UnknownA4->func_00271478(6);
    }
    fe->UnknownA8.removeTop();
    if (Unknown15C) {
        fe->UnknownA8.push(reinterpret_cast<cFE3DState*>(Unknown15C));
    }
    delete this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", onGainFocus__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002713C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", onLoseFocus__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::onLoseFocus(cFE3DState* other)
{
    cFE3D* fe = cAppMan::TheAppMan->Unknown734;
    cFE3DSoundBase* scene = fe->UnknownA4;
    fe->UnknownF4 = 0;
    scene->func_002713B8();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABA70__15cFE3DStateVideoi);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_002ABA70(int value)
{
    Unknown158 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", _GLOBAL_$I$onUpdate__15cFE3DStateVideo);

INCLUDE_ASM("_Unknown/tu_002AB860", unknownSlot27__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::unknownSlot27()
{
    Unknown154->unknownSlot3(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABB50__15cFE3DStateVideoP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002AB860", setFileName__15cFE3DStateVideoPCc);
#ifdef SKIP_ASM
void cFE3DStateVideo::setFileName(const char* value)
{
    libc__strcpy_newlib_(Unknown54, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", _$_15cFE3DStateVideo);
#ifdef SKIP_ASM
cFE3DStateVideo::~cFE3DStateVideo()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", __15cFE3DStateVideo);

INCLUDE_ASM("_Unknown/tu_002AB860", getStateType__15cFE3DStateVideo);
#ifdef SKIP_ASM
int cFE3DStateVideo::getStateType()
{
    return 12;
}
#endif

INCLUDE_RODATA("_Unknown/tu_002AB860", D_003B5000);

INCLUDE_RODATA("_Unknown/tu_002AB860", D_003B5010);

INCLUDE_ASM("_Unknown/tu_002AB860", __tf15cFE3DStateVideo);
