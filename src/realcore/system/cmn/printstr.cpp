#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"

enum PRINTDEVICE {
    PRINT_NULL = 0,
    PRINT_CONSOLE = 1,
    PRINT_DEBUGGER = 2,
    PRINT_LOGFILE = 3,
    PRINT_USER_DEVICE = 4,
};

// descriptive name
struct tPrintDevice {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ unsigned int enabled : 1;
};

extern tPrintDevice D_00350700[];
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_movedevice__F11PRINTDEVICEi);
#ifdef SKIP_ASM
void PRINT_movedevice(PRINTDEVICE device, int state)
{
    D_00350700[device].enabled = state;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE3F0);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE4C0);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE5D0);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE5E8);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setdevicestate);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE748);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE798);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE800);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE848);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE890);

INCLUDE_ASM("realcore/system/cmn/printstr", func_002CE8E0);
