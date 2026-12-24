#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "camera/camfile.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("camera/camcamera", __9CamCameraPCc);
#ifdef SKIP_ASM
CamCamera::CamCamera(const char* name)
{
    Data = static_cast<tCamDataPair*>(find(name, kCamFile_Camera));
}
#endif

INCLUDE_ASM("camera/camcamera", getPosition__9CamCamera);
#ifdef SKIP_ASM
tCamData* CamCamera::getPosition()
{
    Data->Values = &Data->OwnValues;
    return Data;
}
#endif

INCLUDE_ASM("camera/camcamera", getLook__9CamCamera);
#ifdef SKIP_ASM
tCamLook* CamCamera::getLook()
{
    tCamLook* look = &Data->Look;
    look->Values = &look->OwnValues;
    return look;
}
#endif

INCLUDE_ASM("camera/camcamera", func_0016DDD0__9CamCamera);
#ifdef SKIP_ASM
void CamCamera::func_0016DDD0()
{
    Data->func_001703B8();
    Data->Look.func_001730D8();
}
#endif

INCLUDE_ASM("camera/camcamera", _GLOBAL_$I$__9CamCameraPCc);

INCLUDE_RODATA("camera/camcamera", D_0037F548);

INCLUDE_RODATA("camera/camcamera", _vt$9CamCamera);

INCLUDE_ASM("camera/camcamera", __tf9CamCamera);

INCLUDE_ASM("camera/camcamera", _$_9CamCamera);

INCLUDE_ASM("camera/camcamera", func_0016DED8);

INCLUDE_ASM("camera/camcamera", func_0016DF00);

INCLUDE_ASM("camera/camcamera", func_0016DF40__FPv);
