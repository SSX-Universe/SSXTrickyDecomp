#include "common.h"
#ifdef SKIP_ASM
// The order of the headers is the one that retail's .rodata shows.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "ui/basiccolours.h"
#endif

INCLUDE_ASM("path/patheditor4", func_00196CB8);

INCLUDE_RODATA("path/patheditor4", D_0038B3D8);
