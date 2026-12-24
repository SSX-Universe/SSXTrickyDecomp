#include "common.h"
#ifdef SKIP_ASM
// The order of the headers is the one that retail's .rodata shows.
#include "bx/appman.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "util/courseresolve.h"
#include "main/game.h"
#include "intersect/tree.h"
#include "ai/boardercache.h"
#include "ui/basiccolours.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("path/patheditor6", func_00196E58);

INCLUDE_RODATA("path/patheditor6", D_0038C100);
