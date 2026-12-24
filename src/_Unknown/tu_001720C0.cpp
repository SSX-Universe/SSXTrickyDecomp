#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"

int stageAreaToWorld(int which, t4Vector* position, float* angle);
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __8CamScenePCc);
#ifdef SKIP_ASM
CamScene::CamScene(const char* name)
{
    Data = static_cast<tCamSceneData*>(find(name, 5));
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getActorPosition__8CamSceneiP8t4VectorPf);
#ifdef SKIP_ASM
// Where one of the scene's riders stands. angle goes in as his own, and is turned with the stage area.
int CamScene::getActorPosition(int index, t4Vector* position, float* angle)
{
    position->x() = Data->Actors[index].Position.Vector.X;
    position->y() = Data->Actors[index].Position.Vector.Y;
    position->z() = Data->Actors[index].Position.Vector.Z;
    position->w() = 1.0f;
    return stageAreaToWorld(Data->Actors[index].Unknown1C, position, angle);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _GLOBAL_$I$__8CamScenePCc);

INCLUDE_RODATA("_Unknown/tu_001720C0", D_00382170);

INCLUDE_RODATA("_Unknown/tu_001720C0", _vt$8CamScene);

INCLUDE_ASM("_Unknown/tu_001720C0", __tf8CamScene);

INCLUDE_ASM("_Unknown/tu_001720C0", _$_8CamScene);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172240);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172268);

INCLUDE_RODATA("_Unknown/tu_001720C0", D_00382DE0);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001722A8);
