#include "common.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "camera/camera.h"

INCLUDE_ASM("_Unknown/tu_0016D990", __12CamAnimationPCc);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
CamAnimation::CamAnimation(const char* name)
{
    Animations = static_cast<tCamAnimationList*>(func_0016E518(name, 1));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", __12CamAnimationPCcT1);
#ifdef SKIP_ASM
CamAnimation::CamAnimation(const char* name, const char* suffix)
{
    Animations = static_cast<tCamAnimationList*>(func_0016E588(name, suffix, 1));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", func_0016DA10__12CamAnimationibRC8t4Vectorf);
#ifdef SKIP_ASM
void CamAnimation::func_0016DA10(int rider, bool flag, const t4Vector& position, float value)
{
    Unknown14 = flag;
    Position = position;
    Unknown30 = value;
    Rider = rider;
    Index = 0;
    cBoarder* boarder = D_00337C58->Unknown730->func_001814A8(rider);
    int animation;
    if (Animations && (animation = Animations->Ids[Index]) >= 0) {
        Unknown10 = 1;
        D_0032EDC0.func_00169BE8(boarder, animation);
    } else {
        Unknown10 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", func_0016DAA8__12CamAnimation);
#ifdef SKIP_ASM
void CamAnimation::func_0016DAA8()
{
    cBoarder* boarder = D_00337C58->Unknown730->func_001814A8(Rider);
    if (Unknown14) {
        t4Vector zero(0.0f, 0.0f, 0.0f, 0.0f);
        boarder->func_0011CAE8(Position, zero, 1, Unknown30, 0.0f);
    }
    if (boarder->Unknown46C0.func_0015FE70(0) >= 1.0f) {
        Index++;
        if (Animations->Ids[Index] < 0) {
            Index = 0;
        }
        D_0032EDC0.func_00169BE8(boarder, Animations->Ids[Index]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016D990", func_0016DB88__12CamAnimation);
#ifdef SKIP_ASM
bool CamAnimation::func_0016DB88()
{
    cBoarder* boarder = D_00337C58->Unknown730->func_001814A8(Rider);
    if (boarder && boarder->Unknown46C0.func_0015FE70(0) < 1.0f) {
        return false;
    }
    return true;
}
#endif

void func_0016DBE0()
{
}

INCLUDE_ASM("_Unknown/tu_0016D990", _GLOBAL_$I$__12CamAnimationPCc);

INCLUDE_ASM("_Unknown/tu_0016D990", __tf12CamAnimation);

INCLUDE_ASM("_Unknown/tu_0016D990", _$_12CamAnimation);

INCLUDE_ASM("_Unknown/tu_0016D990", _$_14cOfflineObject);

INCLUDE_ASM("_Unknown/tu_0016D990", __tf14cOfflineObject);

INCLUDE_ASM("_Unknown/tu_0016D990", func_0016DD28__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void func_0016DD28(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
