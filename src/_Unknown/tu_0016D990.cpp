#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "camera/camera.h"

INCLUDE_ASM("_Unknown/tu_0016D990", __12CamAnimationPCc);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
CamAnimation::CamAnimation(const char* name)
{
    Animations = static_cast<tCamAnimationList*>(find(name, 1));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", __12CamAnimationPCcT1);
#ifdef SKIP_ASM
CamAnimation::CamAnimation(const char* name, const char* suffix)
{
    Animations = static_cast<tCamAnimationList*>(findOfNode(name, suffix, 1));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", start__12CamAnimationibRC8t4Vectorf);
#ifdef SKIP_ASM
void CamAnimation::start(int rider, bool flag, const t4Vector& position, float value)
{
    Unknown14 = flag;
    Position = position;
    Unknown30 = value;
    Rider = rider;
    Index = 0;
    cBoarder* boarder = cAppMan::TheAppMan->Unknown730->getRider(rider);
    int animation;
    if (Animations && (animation = Animations->Ids[Index]) >= 0) {
        Unknown10 = 1;
        gRaceLoadList.playSequence(boarder, animation);
    } else {
        Unknown10 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", update__12CamAnimation);
#ifdef SKIP_ASM
void CamAnimation::update()
{
    cBoarder* boarder = cAppMan::TheAppMan->Unknown730->getRider(Rider);
    if (Unknown14) {
        t4Vector zero(0.0f, 0.0f, 0.0f, 0.0f);
        boarder->putAt(Position, zero, 1, Unknown30, 0.0f);
    }
    if (boarder->Unknown46C0.getCurrentAnimFramePercent(0) >= 1.0f) {
        Index++;
        if (Animations->Ids[Index] < 0) {
            Index = 0;
        }
        gRaceLoadList.playSequence(boarder, Animations->Ids[Index]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", isDone__12CamAnimation);
#ifdef SKIP_ASM
bool CamAnimation::isDone()
{
    cBoarder* boarder = cAppMan::TheAppMan->Unknown730->getRider(Rider);
    if (boarder && boarder->Unknown46C0.getCurrentAnimFramePercent(0) < 1.0f) {
        return false;
    }
    return true;
}
#endif

void func_0016DBE0()
{
}

INCLUDE_ASM("_Unknown/tu_0016D990", _GLOBAL_$I$__12CamAnimationPCc);

INCLUDE_RODATA("_Unknown/tu_0016D990", D_0037EE60);

INCLUDE_RODATA("_Unknown/tu_0016D990", D_0037EE70);

INCLUDE_ASM("_Unknown/tu_0016D990", __tf12CamAnimation);

INCLUDE_ASM("_Unknown/tu_0016D990", _$_12CamAnimation);

INCLUDE_ASM("_Unknown/tu_0016D990", _$_14cOfflineObject);

INCLUDE_ASM("_Unknown/tu_0016D990", __tf14cOfflineObject);

INCLUDE_ASM("_Unknown/tu_0016D990", func_0016DD28__FPv);

INCLUDE_RODATA("_Unknown/tu_0016D990", _vt$14cOfflineObject);

