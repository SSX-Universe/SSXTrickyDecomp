#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "camera/camdirector.h"
#endif

INCLUDE_ASM("_Unknown/tu_0016E6B0", __11CamDirectorPCc);
#ifdef SKIP_ASM
CamDirector::CamDirector(const char* name)
{
    Data = static_cast<tCamDirectorData*>(find(name, 2));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E6B0", _GLOBAL_$I$__11CamDirectorPCc);

INCLUDE_RODATA("_Unknown/tu_0016E6B0", D_003801F0);

INCLUDE_RODATA("_Unknown/tu_0016E6B0", _vt$11CamDirector);

INCLUDE_ASM("_Unknown/tu_0016E6B0", __tf11CamDirector);

INCLUDE_ASM("_Unknown/tu_0016E6B0", _$_11CamDirector);

INCLUDE_ASM("_Unknown/tu_0016E6B0", func_0016E7C8);

INCLUDE_ASM("_Unknown/tu_0016E6B0", func_0016E7F0);

INCLUDE_ASM("_Unknown/tu_0016E6B0", func_0016E830__FPv);
