#ifndef SND_H
#define SND_H

// EA's sound library (SND), plain C. Prototypes are added as decompiled code needs them.
#ifdef __cplusplus
extern "C" {
#endif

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

// Unregisters a function the library calls at 100 Hz (unnamed; 0x002D09A0).
void func_002D09A0(void (*callback)(void));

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
int func_002D28A8(int stream);                              // destroy
int func_002D2948(int stream, int priority, const char* name, int offset); // queue a file
int func_002D2968(int stream);                              // purge
int func_002D2B08(int stream, SNDSTREAMSTATUS* status);
int func_002D2C10(int request, SNDREQUESTSTATUS* status);
int func_002D2D50(int request, int hold);                   // modify the hold of a request
int func_002D2E10(int stream, int volume);
int func_002D2EB8(int stream, int azimuth, int elevation);
int func_002D2F10(int stream, int pitch);                   // pitch multiplier

#ifdef __cplusplus
}
#endif

#endif /* SND_H */
