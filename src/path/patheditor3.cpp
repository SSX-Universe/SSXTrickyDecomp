#include "common.h"
#ifdef SKIP_ASM
// The order of the headers sets the order of their type names in .rodata.
#include "bx/appman.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "camera/camanimation.h"
#include "ui/basiccolours.h"
#endif

INCLUDE_ASM("path/patheditor3", func_00196C50);

INCLUDE_RODATA("path/patheditor3", D_0038B308);
