#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "camera/camfile.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "camera/camdirector.h"
#endif

INCLUDE_ASM("camera/camdirector", __11CamDirectorPCc);
#ifdef SKIP_ASM
CamDirector::CamDirector(const char* name)
{
    Data = static_cast<tCamDirectorData*>(find(name, kCamFile_DirectorScript));
}
#endif

INCLUDE_ASM("camera/camdirector", _GLOBAL_$I$__11CamDirectorPCc);

INCLUDE_RODATA("camera/camdirector", D_003801F0);

INCLUDE_RODATA("camera/camdirector", _vt$11CamDirector);

INCLUDE_ASM("camera/camdirector", __tf11CamDirector);

INCLUDE_ASM("camera/camdirector", _$_11CamDirector);

INCLUDE_ASM("camera/camdirector", func_0016E7C8);

INCLUDE_ASM("camera/camdirector", func_0016E7F0);

INCLUDE_ASM("camera/camdirector", func_0016E830__FPv);
