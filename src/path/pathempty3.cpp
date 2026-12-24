#include "common.h"
#ifdef SKIP_ASM
// The order of the headers is the one that retail's .rodata shows.
#include "bx/appman.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "camera/camanimation.h"
#include "ui/basiccolours.h"
#endif

INCLUDE_ASM("path/pathempty3", func_00196C50);

INCLUDE_RODATA("path/pathempty3", D_0038B308);
