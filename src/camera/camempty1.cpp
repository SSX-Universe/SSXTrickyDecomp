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

INCLUDE_ASM("camera/camempty1", func_001790B8);

INCLUDE_RODATA("camera/camempty1", D_003840B0);
