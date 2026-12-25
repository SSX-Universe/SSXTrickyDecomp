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

struct SNDPLAYOPTS;
int SNDBANK_play(int bank, int patch, struct SNDPLAYOPTS* opts); // plays a bank sound; its handle

// SND stream calls.
int SNDbankinuse(int bank); // whether the bank is in use
void* _MEM_allocz(const char* name, int size, int flags); // allocates a named block
int SNDbankadd(int* handle, void* bankfile); // adds a bank: one of these two, or -6 without the memory for it
// Our names: what of the bank's data has to stay in main memory, its header or all of it.
#define SNDBANKADD_KEEPHEADER 7
#define SNDBANKADD_KEEPALL 8
int SNDbankheadersize(int handle);
int SNDbankheadercopy(void* dest, int bank); // moves a bank's header
int SNDSTRM_overhead(int requests, int packets); // the memory a stream needs
int SNDSTRM_autovol(int stream, int fadetime, int volume); // fades to a volume
int SNDautovol(int handle, int fadetime, int volume);
int SNDpitchmult(int handle, int pitch);
int SNDstop(int handle);
int SNDtimeremaining(int handle); // in 100ths of a second
int SNDbankremove(int bank); // unloads a bank, or all of them for -1
int SNDSTRM_create(struct SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size);
int SNDBANK_patchinfo(int bank, int patch, void* format, void* info, unsigned int* samples); // a patch's sample info
int SNDMIDI_play(struct SNDPLAYOPTS* opts, const char* song, int bank, int drumbank); // plays a MIDI file

// The game's side of PathFinder (sound/musicsys): queues a file on a player, or plays a bank sound on it.
int pathxSND_play(int index, int priority, const char* name, unsigned int key, signed char volume, signed char patch,
                  signed char purge);

float fmodf(float x, float y); // fmodf

#ifdef __cplusplus
}
#endif

#endif /* SND2_H */
