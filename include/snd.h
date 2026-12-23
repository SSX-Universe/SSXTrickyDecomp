#ifndef SND_H
#define SND_H

#include "sndsysopts.h"

// EA's sound library (SND), plain C. Prototypes are added as decompiled code needs them.
#ifdef __cplusplus
extern "C" {
#endif

// The library's per-voice play options (names from the PSP debug info). Size 0x18.
struct SNDPLAYOPTS {
    /* 0x00 */ signed char vol;
    /* 0x01 */ signed char bend;
    /* 0x02 */ signed char keynum;
    /* 0x03 */ signed char velocity;
    /* 0x04 */ signed char drylevel;
    /* 0x05 */ signed char fxlevel0;
    /* 0x06 */ char pad[2];
    /* 0x08 */ unsigned short azimuth;
    /* 0x0A */ short elevation;
    /* 0x0C */ unsigned short pitchmult;
    /* 0x0E */ unsigned short timemult;
    /* 0x10 */ unsigned short tempomult;
    /* 0x12 */ unsigned short pad2;
    /* 0x14 */ unsigned short lowpasscutoff;
    /* 0x16 */ unsigned short highpasscutoff;
};

int func_002D4A60(SNDPLAYOPTS* opts);

// A stream request's state (SSX 3's PSP layout). Only the members used by decompiled code are named.
struct SNDREQUESTSTATUS {
    /* 0x0 */ int state;
    /* 0x4 */ int currenttime;
    /* 0x8 */ int timetoend;
    /* 0xC */ int timebuffered;
};

// A stream's status, filled by the library's stream status call (unnamed; 0x002D2B08).
struct SNDSTREAMSTATUS {
    /* 0x0 */ int outstandingrequests; // zero while there is no current request
    /* 0x4 */ int currentrequest;
    /* 0x8 */ int timebuffered;
};

void func_002CFEB0(struct SNDSYSOPTS* options); // fills options with the library's current settings
void func_002D0080(struct SNDSYSOPTS* options); // applies options
void SNDSYS_linkdtsencoder(void);                       // links in the DTS encoder
void func_00225FA0(void);                       // the library's callback (game code, unnamed)

// Unregisters a function the library calls at 100 Hz (unnamed; 0x002D09A0).
void func_002D09A0(void (*callback)(void));

// Sets the library's master volume (unnamed; 0x002D2F90, SSX 3's SNDmastervol is the likely match).
void func_002D2F90(int volume);

// Sound memory calls (unnamed).
int func_002D0AA0(int* address);          // returns the size of the largest free block and stores its address
void func_002D0A80(int low, int high);     // limits the loadable range; -1 leaves a bound alone
void func_002D0430(void);                  // restores the library's own settings

void func_002D0548(void);                  // sets up the library's vectors
int func_002D0260(void* heap, int size, int flags); // starts the library on a heap

void func_002D4228(void); // MIDI setup (unnamed)
void func_002D42C8(void); // MIDI teardown (unnamed)

// Stream calls (unnamed). Every one of them but the first two is made inside a critical section.
void func_002D0908(void); // enter the critical section
void func_002D0938(void); // leave it
int func_002D3338(int handle);                              // whether the sound is over (SSX 3's SNDover)
int func_002D28A8(int stream);                              // destroy
int func_002D2948(int stream, int priority, const char* name, int offset); // queue a file
int func_002D2968(int stream);                              // purge
int func_002D2B08(int stream, SNDSTREAMSTATUS* status);
int func_002D2C10(int request, SNDREQUESTSTATUS* status);
int func_002D2D50(int request, int hold);                   // modify the hold of a request
int func_002D2E10(int stream, int volume);
int SNDSTRM_setazimuth(int stream, int azimuth, int elevation);
int func_002D2F10(int stream, int pitch);                   // pitch multiplier

#ifdef __cplusplus
}
#endif

#endif /* SND_H */
