#include "common.h"
#ifdef SKIP_ASM
// The order of the headers sets the order of their type names in .rodata.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/basiccolours.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("path/patheditor1", func_00196B18);

INCLUDE_RODATA("path/patheditor1", D_0038AC58);
