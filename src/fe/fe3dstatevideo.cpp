#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "video/videoplayer.h"
#include "bx/appman.h"
#include "ui/uilistops.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dstatevideo.h"
#include "string.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("fe/fe3dstatevideo", onUpdate__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::onUpdate()
{
    if (!Unknown154) {
        cFE3D* fe = cAppMan::TheAppMan->FE3D;
        Unknown154 = createVideoPlayer();
        Unknown154->unknownSlot1(Unknown54, Unknown158);
        fe->Video = this;
    } else {
        Unknown154->unknownSlot2();
        if (Unknown154->unknownSlot4()) {
            onDestroyScreen();
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", onCreateScreen__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::onCreateScreen()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", onDestroyScreen__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::onDestroyScreen()
{
    cFE3D* fe = cAppMan::TheAppMan->FE3D;
    bool ended = Unknown154->unknownSlot5() != 0;
    fe->Video = 0;
    delete Unknown154;
    Unknown154 = 0;
    if (ended) {
        fe->Sound->playSound(6);
    }
    fe->StateStack.removeTop();
    if (Unknown15C) {
        fe->StateStack.push(reinterpret_cast<cFE3DState*>(Unknown15C));
    }
    delete this;
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", onGainFocus__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Sound->pauseSound();
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", onLoseFocus__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::onLoseFocus(cFE3DState* other)
{
    cFE3D* fe = cAppMan::TheAppMan->FE3D;
    cFE3DSoundBase* scene = fe->Sound;
    fe->UnknownF4 = 0;
    scene->resumeSound();
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", func_002ABA70__15cFE3DStateVideoi);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_002ABA70(int value)
{
    Unknown158 = value;
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", _GLOBAL_$I$onUpdate__15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", unknownSlot27__15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", func_002ABB50__15cFE3DStateVideoP10cFE3DState);

INCLUDE_ASM("fe/fe3dstatevideo", setFileName__15cFE3DStateVideoPCc);

INCLUDE_ASM("fe/fe3dstatevideo", _$_15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", __15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", getStateType__15cFE3DStateVideo);

INCLUDE_RODATA("fe/fe3dstatevideo", D_003B5000);

INCLUDE_RODATA("fe/fe3dstatevideo", D_003B5010);

INCLUDE_ASM("fe/fe3dstatevideo", __tf15cFE3DStateVideo);
