#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#endif

INCLUDE_ASM("ai/motion/staticmotion", resolve__13cStaticMotion);
#ifdef SKIP_ASM
void cStaticMotion::resolve()
{
}
#endif
