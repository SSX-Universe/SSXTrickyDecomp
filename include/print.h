#ifndef PRINT_H
#define PRINT_H

// EA realcore's print library (names from SSX 3; realcore/system/cmn/printstr.cpp).

#include "stdarg.h"

// A print channel (0 all of them, 1 the ones with real set).
enum PRINTCHANNEL {};

// One print channel. Size 0x8.
struct PRINTCHANNELINFO {
    /* 0x0 */ const char* name;
    /* 0x4 */ unsigned int enabled : 1;
    /* 0x4 */ unsigned int real : 1; // PRINT_movechannel(1, ...) switches only the channels with this set
};

enum PRINTDEVICE {
    PRINT_NULL = 0,
    PRINT_CONSOLE = 1,
    PRINT_DEBUGGER = 2,
    PRINT_LOGFILE = 3,
    PRINT_USER_DEVICE = 4,
};

// Writes a string to a device.
typedef void (*PRINTFUNCTION)(PRINTCHANNEL channel, const char* text);

// One print device. Size 0xC.
struct PRINTDEVICEINFO {
    /* 0x0 */ const char* name;
    /* 0x4 */ PRINTFUNCTION func;
    /* 0x8 */ unsigned int enabled : 1;
};

extern PRINTDEVICEINFO PRINTdevicelist[8];   // the devices (SSX 3's PRINTdevicelist)
extern PRINTCHANNELINFO PRINTchannellist[64]; // the channels (PRINTchannellist)
extern int PRINTinitialized;                  // nonzero once PRINT_init has run (PRINTinitialized)

void PRINT_movedevice(PRINTDEVICE device, int state);
void PRINT_movechannel(PRINTCHANNEL channel, int state);

void PRINT_debuggerfunc(PRINTCHANNEL channel, const char* text);

extern "C" {
void PRINT_init();
void PRINT_string(int channel, const char* format, ...);
void PRINT_setdevicestate(PRINTDEVICE device, int state);
void PRINT_setchannelstate(PRINTCHANNEL channel, int state);
int printf(const char* format, ...);
int vsprintf(char* dest, const char* format, va_list args);
}

#endif /* PRINT_H */
