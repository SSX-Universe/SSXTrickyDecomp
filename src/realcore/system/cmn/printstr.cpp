#include "common.h"

#include "print.h"

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_movedevice__F11PRINTDEVICEi);
#ifdef SKIP_ASM
void PRINT_movedevice(PRINTDEVICE device, int state)
{
    PRINTdevicelist[device].enabled = state;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_movechannel__F12PRINTCHANNELi);
#ifdef SKIP_ASM
// Switches a channel on or off. Channel 0 means every channel; channel 1 means every channel with real set.
void PRINT_movechannel(PRINTCHANNEL channel, int state)
{
    int i;
    if (channel == 0) {
        for (i = 0; i < 64; i++) {
            PRINTchannellist[i].enabled = state != 0;
        }
    } else if (channel == 1) {
        for (i = 0; i < 64; i++) {
            if (PRINTchannellist[i].real) {
                PRINTchannellist[i].enabled = state != 0;
            }
        }
    } else {
        PRINTchannellist[channel].enabled = state != 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_init);
#ifdef SKIP_ASM
// Sets up the tables once: every channel and device off, devices 4-7 and channels 16-63 cleared, then channel 2 and
// device 2 on.
void PRINT_init()
{
    int i;
    if (PRINTinitialized == 0) {
        PRINTinitialized = 1;
        for (i = 0; i < 8; i++) {
            PRINTdevicelist[i].enabled = 0;
        }
        for (i = 0; i < 64; i++) {
            PRINTchannellist[i].enabled = 0;
        }
        for (i = 4; i < 8; i++) {
            PRINTdevicelist[i].name = 0;
            PRINTdevicelist[i].func = 0;
        }
        for (i = 16; i < 64; i++) {
            PRINTchannellist[i].name = 0;
            PRINTchannellist[i].real = 0;
        }
        PRINT_setchannelstate(static_cast<PRINTCHANNEL>(2), 1);
        PRINT_setdevicestate(PRINT_DEBUGGER, 1);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_restore__Fv);
#ifdef SKIP_ASM
// Marks the tables as not set up, so the next print sets them up again.
void PRINT_restore()
{
    if (PRINTinitialized != 0) {
        PRINTinitialized = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_string);
#ifdef SKIP_ASM
// Formats the text and hands it to every enabled device, if the channel is on.
void PRINT_string(int channel, const char* format, ...)
{
    char text[0x800];
    va_list args;
    int i;
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    if (PRINTchannellist[channel].enabled) {
        va_start(args, format);
        vsprintf(text, format, args);
        for (i = 0; i < 8; i++) {
            if (PRINTdevicelist[i].enabled) {
                PRINTFUNCTION func = PRINTdevicelist[i].func;
                if (func != 0) {
                    func(static_cast<PRINTCHANNEL>(channel), text);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setdevicestate);
#ifdef SKIP_ASM
void PRINT_setdevicestate(PRINTDEVICE device, int state)
{
    if (PRINTdevicelist[device].func != 0) {
        if (PRINTinitialized == 0) {
            PRINT_init();
        }
        PRINT_movedevice(device, state);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_getdevicestate__F11PRINTDEVICE);
#ifdef SKIP_ASM
// Whether a device is on.
int PRINT_getdevicestate(PRINTDEVICE device)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    return PRINTdevicelist[device].enabled;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setdevicename__F11PRINTDEVICEPCcPF12PRINTCHANNELPCc_v);
#ifdef SKIP_ASM
// Installs a device's output function.
void PRINT_setdevicename(PRINTDEVICE device, const char* name, PRINTFUNCTION func)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    PRINTdevicelist[device].name = name;
    PRINTdevicelist[device].func = func;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setchannelstate);
#ifdef SKIP_ASM
void PRINT_setchannelstate(PRINTCHANNEL channel, int state)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    PRINT_movechannel(channel, state);
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_getchannelstate__F12PRINTCHANNEL);
#ifdef SKIP_ASM
// Whether a channel is on.
int PRINT_getchannelstate(PRINTCHANNEL channel)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    return PRINTchannellist[channel].enabled;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setchannelname__F12PRINTCHANNELPCc);
#ifdef SKIP_ASM
void PRINT_setchannelname(PRINTCHANNEL channel, const char* name)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    PRINTchannellist[channel].name = name;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_todevice__F11PRINTDEVICE12PRINTCHANNELPCc);
#ifdef SKIP_ASM
// Passes a string to a print device's function.
void PRINT_todevice(PRINTDEVICE device, PRINTCHANNEL channel, const char* string)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    PRINTFUNCTION func = PRINTdevicelist[device].func;
    if (func != 0) {
        func(channel, string);
    }
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
extern const char D_003BB9C8[];
extern const char D_003BB9D0[];
extern const char D_003BB9D8[];
extern const char D_003BB9E0[];
extern const char D_003BB9E8[];
extern const char D_003B90F0[];
extern const char D_003B9100[];
extern const char D_003BB9F0[];
extern const char D_003BB9F8[];
extern const char D_003BBA00[];
extern const char D_003BBA08[];
extern const char D_003BBA10[];
extern const char D_003BBA18[];
extern const char D_003BBA20[];
extern const char D_003BBA28[];
extern const char D_003BBA30[];
// The channels (SSX 3's PRINTchannellist), 16 of them named.
PRINTCHANNELINFO PRINTchannellist[64] = {
    { D_003BB9C8, 1, 1 },
    { D_003BB9D0, 0, 1 },
    { D_003BB9D8, 1, 1 },
    { D_003BB9E0, 0, 1 },
    { D_003BB9E8, 0, 1 },
    { D_003B90F0, 0, 1 },
    { D_003B9100, 0, 1 },
    { D_003BB9F0, 0, 1 },
    { D_003BB9F8, 0, 1 },
    { D_003BBA00, 0, 1 },
    { D_003BBA08, 0, 1 },
    { D_003BBA10, 0, 1 },
    { D_003BBA18, 0, 1 },
    { D_003BBA20, 0, 1 },
    { D_003BBA28, 0, 1 },
    { D_003BBA30, 0, 1 }
};
