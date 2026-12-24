#include "common.h"
#ifdef SKIP_ASM
// The file has no code of its own, only what its headers bring. The order of the headers
// sets the order of their type names in .rodata.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boardercache.h"
#include "main/memcard.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "sound/bxaudio.h"
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("intersect/rider_init", func_00235F48);
