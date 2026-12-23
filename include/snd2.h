#ifndef SND2_H
#define SND2_H

// More calls into EA's sound library (SND) and its PATH music player, plain C. Unnamed: the library's own symbols
// are not known (see snd.h).
#ifdef __cplusplus
extern "C" {
#endif

// PATH player calls: the first argument is a stream's player handle.
int func_002C1130(int handle);
int func_002C1168(int handle);       // returns the handle's slot in the player table
int func_002C1190(int handle, int* out);
int func_002C1288(int handle, int arg);
int func_002C15C8(int handle, short value, int flag);
void func_002C1A38(int handle);      // destroys the player

// PATH library start-up calls (unnamed): registers a callback the library timer calls (arguments 5 and 100 are what
// the one caller passes), and a 100 Hz callback. The C library's printf (0x002FB578) goes in the library's print-hook slot.
void func_002CEBE8(int (*callback)(void), int a, int b);
void SNDSYS_add100hzclient(void (*callback)(void));
int printf(const char* format, ...);

int func_002D1718(int handle, int value, void* out); // plays a bank sound (unnamed)

// SND stream calls.
int func_002D14D0(int bank); // whether the bank is in use
int func_002CFAC0(void); // the library clock
extern int D_003BBA9C; // its tick rate
void SYNCTASK_del(int (*callback)(void)); // unregisters a callback of the library timer
void* func_002CCF98(const char* name, int size, int flags); // allocates a named block
int func_002D0F98(int* out, void* data);
int SNDbankheadersize(int handle);
void func_002D1448(void* block, int handle);
int func_002D2AC0(int requests, int priority); // the memory a stream needs
int func_002D2E50(int stream, int value, int flags); // autovolume: fade to value
int func_002D3048(int stream, int value, int flags);
int SNDpitchmult(int stream, int pitch);
int func_002D3260(int stream);
int func_002D3358(int stream);
int func_002D1200(int stream);
int func_002D2888(void* opts, int requests, int priority, void* buffer, int size); // creates a stream
int func_002D1570(int bank, int patch, void* format, void* info, unsigned int* samples); // a patch's sample info
int func_002D4440(void* opts, const char* data, int bank, int arg); // plays a MIDI file

// PATH player set-up calls.
void func_002C0B08(void* data); // prepares a loaded path file
int func_002C0CB0(int a, int b, const char* name, int c, void* opts, int d, int e, void* buffer, int size);

// The REAL file library's whole-file and big-file calls.
void* func_002C8068(const char* name, int flags);                     // loads a file into a new block
int func_002C82F0(const char* name, void* buffer, int size);          // loads a file into buffer
void* func_002CC0D8(void* bigFile, const char* name);                 // finds an entry's data
int func_002CC1B0(void* bigFile);                                     // the number of entries
char* func_002CBDC0(void* bigFile, int a, int index, int* offset, int b); // an entry's name and offset

float fmodf(float x, float y); // fmodf

#ifdef __cplusplus
}
#endif

#endif /* SND2_H */
