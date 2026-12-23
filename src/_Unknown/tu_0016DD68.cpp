#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "camera/camera.h"
#endif

INCLUDE_ASM("_Unknown/tu_0016DD68", __9CamCameraPCc);
#ifdef SKIP_ASM
CamCamera::CamCamera(const char* name)
{
    Data = static_cast<tCamDataPair*>(func_0016E518(name, 0));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DD68", func_0016DDA8__9CamCamera);
#ifdef SKIP_ASM
tCamData* CamCamera::func_0016DDA8()
{
    Data->Unknown11C = &Data->Unknown000;
    return Data;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DD68", func_0016DDB8__9CamCamera);
#ifdef SKIP_ASM
tCamLook* CamCamera::func_0016DDB8()
{
    tCamLook* look = &Data->Unknown120;
    look->Unknown44 = &look->Unknown00;
    return look;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DD68", func_0016DDD0__9CamCamera);
#ifdef SKIP_ASM
void CamCamera::func_0016DDD0()
{
    Data->func_001703B8();
    Data->Unknown120.func_001730D8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016DD68", _GLOBAL_$I$__9CamCameraPCc);

INCLUDE_RODATA("_Unknown/tu_0016DD68", D_0037F548);

INCLUDE_RODATA("_Unknown/tu_0016DD68", _vt$9CamCamera);

INCLUDE_ASM("_Unknown/tu_0016DD68", __tf9CamCamera);

INCLUDE_ASM("_Unknown/tu_0016DD68", _$_9CamCamera);

INCLUDE_ASM("_Unknown/tu_0016DD68", func_0016DED8);

INCLUDE_ASM("_Unknown/tu_0016DD68", func_0016DF00);

#ifdef SKIP_ASM
#include "bx/bxutil.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_0016DD68", func_0016DF40__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void func_0016DF40(void* block)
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
