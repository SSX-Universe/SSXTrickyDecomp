#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"
#include "eekernel.h"
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_002CEE88);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_init);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_create);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_createparam);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_destroy);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF068);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yieldticks);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yield);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_iscurrent);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_getpriority);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_setpriority);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_testexit);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_waitexit);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_exit);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF3C0);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF3E8);

INCLUDE_ASM("realcore/system/ps2/threads", func_002CF408);
#ifdef SKIP_ASM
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
