#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "camera/camera.h"
#include "camera/camfile.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "main/game.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("camera/camanimation", __12CamAnimationPCc);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
CamAnimation::CamAnimation(const char* name)
{
    Animations = static_cast<tCamAnimationList*>(find(name, kCamFile_AnimationScript));
}
#endif

INCLUDE_ASM("camera/camanimation", __12CamAnimationPCcT1);
#ifdef SKIP_ASM
CamAnimation::CamAnimation(const char* name, const char* suffix)
{
    Animations = static_cast<tCamAnimationList*>(findOfNode(name, suffix, kCamFile_AnimationScript));
}
#endif

INCLUDE_ASM("camera/camanimation", start__12CamAnimationibRC8t4Vectorf);
#ifdef SKIP_ASM
void CamAnimation::start(int rider, bool isPlaced, const t4Vector& position, float angle)
{
    IsPlaced = isPlaced;
    Position = position;
    Angle = angle;
    Rider = rider;
    Index = 0;
    cBoarder* boarder = cAppMan::TheAppMan->Game->getRider(rider);
    int animation;
    if (Animations && (animation = Animations->Ids[Index]) >= 0) {
        IsPlaying = 1;
        gRaceLoadList.playSequence(boarder, animation);
    } else {
        IsPlaying = 0;
    }
}
#endif

INCLUDE_ASM("camera/camanimation", update__12CamAnimation);
#ifdef SKIP_ASM
void CamAnimation::update()
{
    cBoarder* boarder = cAppMan::TheAppMan->Game->getRider(Rider);
    if (IsPlaced) {
        t4Vector zero(0.0f, 0.0f, 0.0f, 0.0f);
        boarder->putAt(Position, zero, 1, Angle, 0.0f);
    }
    if (boarder->RiderAnim.getCurrentAnimFramePercent(kSEQR_Body) >= 1.0f) {
        Index++;
        if (Animations->Ids[Index] < 0) {
            Index = 0;
        }
        gRaceLoadList.playSequence(boarder, Animations->Ids[Index]);
    }
}
#endif

INCLUDE_ASM("camera/camanimation", isDone__12CamAnimation);
#ifdef SKIP_ASM
bool CamAnimation::isDone()
{
    cBoarder* boarder = cAppMan::TheAppMan->Game->getRider(Rider);
    if (boarder && boarder->RiderAnim.getCurrentAnimFramePercent(kSEQR_Body) < 1.0f) {
        return false;
    }
    return true;
}
#endif

void func_0016DBE0()
{
}

INCLUDE_ASM("camera/camanimation", _GLOBAL_$I$__12CamAnimationPCc);

INCLUDE_ASM("camera/camanimation", __tf12CamAnimation);

INCLUDE_ASM("camera/camanimation", _$_12CamAnimation);

INCLUDE_ASM("camera/camanimation", _$_14cOfflineObject);

INCLUDE_ASM("camera/camanimation", __tf14cOfflineObject);

INCLUDE_ASM("camera/camanimation", func_0016DD28__FPv);

