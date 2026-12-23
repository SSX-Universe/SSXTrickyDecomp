#ifndef SND2_H
#define SND2_H

#include "realtimer.h"
#include "synctask.h"

// More calls into EA's sound library (SND) and its PATH music player, plain C. Unnamed: the library's own symbols
// are not known (see snd.h).
#ifdef __cplusplus
extern "C" {
#endif

// Start-up calls: a 100 Hz callback, and the C library's printf (0x002FB578), which goes in the PATH library's
// print-hook slot.
void SNDSYS_add100hzclient(void (*callback)(void));
int printf(const char* format, ...);

int func_002D1718(int handle, int value, void* out); // plays a bank sound (unnamed)

// SND stream calls.
int func_002D14D0(int bank); // whether the bank is in use
void* func_002CCF98(const char* name, int size, int flags); // allocates a named block
int func_002D0F98(int* out, void* data);
int SNDbankheadersize(int handle);
void func_002D1448(void* block, int handle);
int SNDSTRM_overhead(int requests, int packets); // the memory a stream needs
int SNDSTRM_autovol(int stream, int fadetime, int volume); // fades to a volume
int SNDautovol(int handle, int fadetime, int volume);
int SNDpitchmult(int handle, int pitch);
int SNDstop(int handle);
int SNDtimeremaining(int handle); // in 100ths of a second
int func_002D1200(int stream);
int SNDSTRM_create(struct SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size);
int SNDBANK_patchinfo(int bank, int patch, void* format, void* info, unsigned int* samples); // a patch's sample info
int SNDMIDI_play(struct SNDPLAYOPTS* opts, const char* data, int bank, int drumbank); // plays a MIDI file

// The game's side of PathFinder (sound/musicsys): queues a file on a player, or plays a bank sound on it.
int pathxSND_play(int index, int priority, const char* name, unsigned int key, signed char volume, signed char patch,
                  signed char purge);

float fmodf(float x, float y); // fmodf

#ifdef __cplusplus
}
#endif

#endif /* SND2_H */
