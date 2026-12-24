#include "common.h"

#include "animation/boardermodel.h"

INCLUDE_ASM("animation/mdfmembank", __11cMdfMemBank);
#ifdef SKIP_ASM
cMdfMemBank::cMdfMemBank() : Block(0) {}
#endif
