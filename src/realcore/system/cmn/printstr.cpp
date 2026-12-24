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
// Switches a channel on or off, or with PRINT_ALL and PRINT_REAL many of them.
void PRINT_movechannel(PRINTCHANNEL channel, int state)
{
    int i;
    if (channel == PRINT_ALL) {
        for (i = 0; i < NUMPRINTCHANNELS; i++) {
            PRINTchannellist[i].enabled = state != 0;
        }
    } else if (channel == PRINT_REAL) {
        for (i = 0; i < NUMPRINTCHANNELS; i++) {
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
// Sets up the tables once: every channel and device off, the user's devices and channels cleared, then the alert
// channel and the debugger on.
void PRINT_init()
{
    int i;
    if (PRINTinitialized == 0) {
        PRINTinitialized = 1;
        for (i = 0; i < NUMPRINTDEVICES; i++) {
            PRINTdevicelist[i].enabled = 0;
        }
        for (i = 0; i < NUMPRINTCHANNELS; i++) {
            PRINTchannellist[i].enabled = 0;
        }
        for (i = PRINT_USER_DEVICE; i < NUMPRINTDEVICES; i++) {
            PRINTdevicelist[i].name = 0;
            PRINTdevicelist[i].func = 0;
        }
        for (i = PRINT_USER_CHANNEL; i < NUMPRINTCHANNELS; i++) {
            PRINTchannellist[i].name = 0;
            PRINTchannellist[i].real = 0;
        }
        PRINT_setchannelstate(PRINT_ALERT, 1);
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
    char text[2048];
    va_list args;
    int i;
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    if (PRINTchannellist[channel].enabled) {
        va_start(args, format);
        vsprintf(text, format, args);
        for (i = 0; i < NUMPRINTDEVICES; i++) {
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
// The channels, 16 of them named.
PRINTCHANNELINFO PRINTchannellist[NUMPRINTCHANNELS] = {
    { "all", 1, 1 },
    { "real", 0, 1 },
    { "alert", 1, 1 },
    { "general", 0, 1 },
    { "memory", 0, 1 },
    { "connection", 0, 1 },
    { "graphics", 0, 1 },
    { "file", 0, 1 },
    { "input", 0, 1 },
    { "system", 0, 1 },
    { "3d", 0, 1 },
    { "font", 0, 1 },
    { "codec", 0, 1 },
    { "math", 0, 1 },
    { "eagl", 0, 1 },
    { "capture", 0, 1 }
};

#ifdef SKIP_ASM
int PRINTinitialized = 0;
#endif
