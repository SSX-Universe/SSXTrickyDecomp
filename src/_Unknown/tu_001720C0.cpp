#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "camera/camera.h"
#include "ui/overlaycolours.h"

int func_001777D0(int which, t4Vector* position, float* angle);
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __8CamScenePCc);
#ifdef SKIP_ASM
CamScene::CamScene(const char* name)
{
    Data = static_cast<tCamSceneData*>(func_0016E518(name, 5));
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172100__8CamSceneiP8t4VectorPf);
#ifdef SKIP_ASM
// 89.2%, see doc/problematic_functions.md
// Where one of the scene's riders stands. angle goes in as his own, and is turned with the stage area.
int CamScene::func_00172100(int index, t4Vector* position, float* angle)
{
    const tCamSceneData* data = Data;
    position->Vector.X = data->Actors[index].Position.Vector.X;
    int area = data->Actors[index].Unknown1C; // the stage area, read before position is filled in (63.4% without the name)
    position->Vector.W = 1.0f;
    position->Vector.Y = data->Actors[index].Position.Vector.Y;
    position->Vector.Z = data->Actors[index].Position.Vector.Z;
    return func_001777D0(area, position, angle);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _GLOBAL_$I$__8CamScenePCc);

INCLUDE_ASM("_Unknown/tu_001720C0", __tf8CamScene);

INCLUDE_ASM("_Unknown/tu_001720C0", _$_8CamScene);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172240);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172268);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001722A8);
