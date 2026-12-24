#ifndef PRINT_H
#define PRINT_H

// EA realcore's print library (names from SSX 3; realcore/system/cmn/printstr.cpp).

#include "stdarg.h"

// A print channel. The names are descriptive, after PRINTchannellist's.
enum PRINTCHANNEL {
    PRINT_ALL = 0,  // switches every channel
    PRINT_REAL = 1, // switches the channels with real set
    PRINT_ALERT = 2,
    PRINT_GENERAL = 3,
    PRINT_MEMORY = 4,
    PRINT_CONNECTION = 5,
    PRINT_GRAPHICS = 6,
    PRINT_FILE = 7,
    PRINT_INPUT = 8,
    PRINT_SYSTEM = 9,
    PRINT_3D = 10,
    PRINT_FONT = 11,
    PRINT_CODEC = 12,
    PRINT_MATH = 13,
    PRINT_EAGL = 14,
    PRINT_CAPTURE = 15,
    PRINT_USER_CHANNEL = 16 // the first without a name
};

#define NUMPRINTCHANNELS 64
#define NUMPRINTDEVICES 8

// One print channel. Size 0x8.
struct PRINTCHANNELINFO {
    /* 0x0 */ const char* name;
    /* 0x4 */ unsigned int enabled : 1;
    /* 0x4 */ unsigned int real : 1; // PRINT_movechannel(PRINT_REAL, ...) switches it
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

extern PRINTDEVICEINFO PRINTdevicelist[NUMPRINTDEVICES];
extern PRINTCHANNELINFO PRINTchannellist[NUMPRINTCHANNELS];
extern int PRINTinitialized; // nonzero once PRINT_init has run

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
