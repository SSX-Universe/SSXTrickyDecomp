#include "common.h"
#ifdef SKIP_ASM
// The order of the headers is the one that retail's .rodata shows.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("camera/camempty3", func_001791B8);

INCLUDE_RODATA("camera/camempty3", D_00384D90);
