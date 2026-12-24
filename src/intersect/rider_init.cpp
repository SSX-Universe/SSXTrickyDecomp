#include "common.h"
#ifdef SKIP_ASM
// The file has no code of its own, only what its headers bring. Their order is retail's: the type names (0x3A3908-0x3A3F68)
// come in the reverse order of the declarations.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boardercache.h"
#include "main/memcard.h"
#include "_Unknown/tu_00201B50.h"
#include "ai/aistatehandler.h"
#include "sound/bxaudio.h"
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("intersect/rider_init", func_00235F48);
