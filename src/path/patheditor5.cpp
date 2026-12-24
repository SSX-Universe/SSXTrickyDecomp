#include "common.h"
#ifdef SKIP_ASM
// The order of the headers sets the order of their type names in .rodata.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "ui/basiccolours.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("path/patheditor5", func_00196D88);

INCLUDE_RODATA("path/patheditor5", D_0038BAA0);
