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

INCLUDE_ASM("camera/camempty2", func_00179138);

INCLUDE_RODATA("camera/camempty2", D_00384720);
