#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"
#include "eekernel.h"
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CEE88);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CEEC0);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CEEF8);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CEF30);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF008);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF068);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yieldticks);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yield);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_iscurrent);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_getpriority);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_setpriority);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF2F8);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF318);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF358);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF3C0);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF3E8);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF408);
#ifdef SKIP_ASM
// 72.5%, see doc/problematic_functions.md
int func_002CF408(int sema)
{
    return SignalSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF428);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF448);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF468);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF4B0);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF4D0);
