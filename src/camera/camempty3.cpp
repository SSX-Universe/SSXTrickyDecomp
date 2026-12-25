#include "common.h"
#ifdef SKIP_ASM
// Order matters for the match.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("camera/camempty3", func_001791B8);

INCLUDE_RODATA("camera/camempty3", D_00384D90);
