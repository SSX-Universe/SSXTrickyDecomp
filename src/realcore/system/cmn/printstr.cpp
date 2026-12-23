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

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_movechannel__F12PRINTCHANNELi);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_init);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_restore__Fv);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_string);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setdevicestate);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_getdevicestate__F11PRINTDEVICE);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setdevicename__F11PRINTDEVICEPCcPF12PRINTCHANNELPCc_v);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setchannelstate);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_getchannelstate__F12PRINTCHANNEL);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setchannelname__F12PRINTCHANNELPCc);

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_todevice__F11PRINTDEVICE12PRINTCHANNELPCc);
