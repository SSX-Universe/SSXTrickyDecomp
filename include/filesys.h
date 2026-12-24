#ifndef FILESYS_H
#define FILESYS_H

#include "realmemlib.h"

// The file library (plain C), under the executable's symbol names. Prototypes are added as decompiled code
// needs them.
#ifdef __cplusplus
extern "C" {
int FILESYS_completeop(int op);
int REAL__unpack_wrapper_(const void* packed, void* dest);
int REAL__unpacksize_wrapper_(const void* packed);
#endif
int fi_cmphash(const void* a, const void* b);

// The mode of an open that only reads. Descriptive name.
#define FILEMODE_READ 1

int FILESYS_overhead(int handles, int names, int ops);
int FILESYS_opstatus(int op);
int FILESYS_operror(int op);
void* FILESYS_opuserdata(int op);

// Forwards to FILE_loadpackatz.
int FILE_loadpackat(const char* path, void* dest, int size);
// Whether the file exists (unnamed; 0x002C7E38).
int FILE_exists(const char* path);
// Loads a whole file into memory and returns the block (REAL's loadfileadr; 0x002C8018, the second argument is the
// allocation flags).
void* REAL__loadfileadr_(const char* path, int memFlags);
// Reads the header of a sound file ("big file") into memory allocated with flags (unnamed; 0x002C8668).
void* FILE_loadbigheader(const char* path, int memFlags);
// Finds an entry of a big file by name or, with a null name, by index; stores its offset (unnamed; 0x002CC010).
int BIG_locateentry(void* header, const char* name, int index, int* offset, int* size);

#ifdef __cplusplus
}
#endif

#endif /* FILESYS_H */
