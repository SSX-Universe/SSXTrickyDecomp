#ifndef SND_H
#define SND_H

#include "sndsysopts.h"

// EA's sound library (SND), plain C. Prototypes are added as decompiled code needs them.
#ifdef __cplusplus
extern "C" {
#endif

// The library's negative results. The names are descriptive.
#define SNDERR_NOMEMORY -6
#define SNDERR_BADPARAM -8  // a handle, number or address that isn't valid (any more)
#define SNDERR_NONEFREE -9  // every channel, bank, stream or sequence is taken
#define SNDERR_QUEUEFULL -13
#define SNDERR_BANKLOCKED -18

// The library's per-voice play options (names from the PSP debug info). Size 0x18.
typedef struct SNDPLAYOPTS {
    /* 0x00 */ signed char vol;
    /* 0x01 */ signed char bend;
    /* 0x02 */ signed char fxlevel0; // Tricky's order of these bytes isn't the PSP's: see SNDI_midiparsenoteon
    /* 0x03 */ signed char keynum;
    /* 0x04 */ signed char velocity;
    /* 0x05 */ char Unknown05[3]; // nothing uses it
    /* 0x08 */ unsigned short azimuth;
    /* 0x0A */ short elevation;
    /* 0x0C */ unsigned short pitchmult; // these three are 4.12 fixed point
    /* 0x0E */ unsigned short timemult;
    /* 0x10 */ unsigned short tempomult;
    /* 0x12 */ unsigned short pad2; // SNDDRV_setcliplevel gets it
    /* 0x14 */ unsigned short lowpasscutoff;
    /* 0x16 */ unsigned short highpasscutoff;
} SNDPLAYOPTS;

int SNDplaysetdef(SNDPLAYOPTS* opts);

// SNDREQUESTSTATUS::state. Descriptive names.
#define REQUESTSTATE_WAITING 0 // none of it has been read yet
#define REQUESTSTATE_QUEUED 1
#define REQUESTSTATE_PLAYING 2
#define REQUESTSTATE_FINISHED 3

// A stream request's state and times in milliseconds (the PSP version's names).
typedef struct SNDREQUESTSTATUS {
    /* 0x0 */ int state;
    /* 0x4 */ int currenttime;
    /* 0x8 */ int timetoend;
    /* 0xC */ int timebuffered;
} SNDREQUESTSTATUS;

// A stream's status (SNDSTRM_status).
typedef struct SNDSTREAMSTATUS {
    /* 0x0 */ int outstandingrequests; // zero while there is no current request
    /* 0x4 */ int currentrequest;
    /* 0x8 */ int timebuffered;
} SNDSTREAMSTATUS;

int SNDSYS_getopts(struct SNDSYSOPTS* options); // fills options with the library's current settings
int SNDSYS_setopts(struct SNDSYSOPTS* options); // applies options
void SNDSYS_linkdtsencoder(void);                       // links in the DTS encoder
int func_00225FA0(void);                        // a callback of the library (game code, unnamed); returns 0

// Unregisters a function the library calls at 100 Hz.
void SNDSYS_remove100hzclient(void (*callback)(void));

// Sets the library's master volume.
int SNDmastervol(int volume);

// Sound memory calls.
int SNDmemlargest(int* address);     // returns the size of the largest free block and stores its address
int SNDmemlimits(int low, int high); // limits the loadable range; -1 leaves a bound alone
int SNDSYS_restore(void);            // shuts the library down; returns the most of its heap that was used, in percent

int SNDSYS_vectortoreal(void); // sets up the library's vectors

int SNDmidiinit(void);    // MIDI setup
int SNDmidirestore(void); // MIDI teardown

// Stream and voice calls. The game makes them inside the critical section.
void SNDSYS_entercritical(void); // enter the critical section
void SNDSYS_leavecritical(void); // leave it
int SNDover(int handle); // whether the sound is over
int SNDSTRM_destroy(int stream);
int SNDSTRM_queuefile(int stream, int holdtime, const char* name, int offset);
int SNDSTRM_purge(int stream);
int SNDSTRM_status(int stream, SNDSTREAMSTATUS* status);
int SNDSTRM_requeststatus(int request, SNDREQUESTSTATUS* status);
int SNDSTRM_modifyhold(int request, int holdtime);
int SNDSTRM_vol(int stream, int volume);
int SNDSTRM_setazimuth(int stream, int azimuth, int elevation);
int SNDSTRM_pitchmult(int stream, int pitch);
int SNDSTRM_setgreedylevel(int stream, int level);
// Queues a request that the file stream already has.
int SNDSTRM_queuerequestid(int stream, int holdtime, int id);
// Creates a stream that takes its data from a file stream's tap.
int SNDSTRM_createtap(int tap, SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size);
int SNDSTRM_overheadtap(int requests, int packets); // what a stream needs without a file stream
int SNDvol(int handle, int volume);
int SND3dpos(int handle, int azimuth, int elevation);
void SNDstopall(void);
int SNDmidistopall(void);
int SNDseqstop(int handle); // stops a MIDI sequence; 0, or -1 when it is not playing
int SNDseqpause(int handle);
int SNDseqresume(int handle);
int SNDseqstatus(int handle);
int SNDseqvol(int handle, int volume);
int SNDseqautovol(int handle, int fadetime, int volume);
int SNDMIDI_pitchmult(int handle, int pitch);
int SNDMIDI_azimuth(int handle, int azimuth);

#ifdef __cplusplus
}

int SNDSYSI_init(void* heap, int size, int flags); // starts the library on a heap
#endif

#endif /* SND_H */
