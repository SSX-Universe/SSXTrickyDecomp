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
    if (!Player) {
        cFE3D* fe = cAppMan::TheAppMan->FE3D;
        Player = createVideoPlayer();
        Player->unknownSlot1(FileName, CanSkip);
        fe->Video = this;
    } else {
        Player->unknownSlot2();
        if (Player->unknownSlot4()) {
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
    bool skipped = Player->unknownSlot5() != 0;
    fe->Video = 0;
    delete Player;
    Player = 0;
    if (skipped) {
        fe->Sound->playSound(kFESound_Back);
    }
    fe->StateStack.removeTop();
    if (NextScreen) {
        fe->StateStack.push(NextScreen);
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
    cFE3DSoundBase* sound = fe->Sound;
    fe->IdleFrames = 0;
    sound->resumeSound();
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", setCanSkip__15cFE3DStateVideoi);
#ifdef SKIP_ASM
void cFE3DStateVideo::setCanSkip(int canSkip)
{
    CanSkip = canSkip;
}
#endif

INCLUDE_ASM("fe/fe3dstatevideo", _GLOBAL_$I$onUpdate__15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", showPicture__15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", setNextScreen__15cFE3DStateVideoP10cFE3DState);

INCLUDE_ASM("fe/fe3dstatevideo", setFileName__15cFE3DStateVideoPCc);

INCLUDE_ASM("fe/fe3dstatevideo", _$_15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", __15cFE3DStateVideo);

INCLUDE_ASM("fe/fe3dstatevideo", getStateType__15cFE3DStateVideo);

INCLUDE_RODATA("fe/fe3dstatevideo", D_003B5000);

INCLUDE_RODATA("fe/fe3dstatevideo", D_003B5010);

INCLUDE_ASM("fe/fe3dstatevideo", __tf15cFE3DStateVideo);
