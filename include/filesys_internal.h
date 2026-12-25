#ifndef FILESYS_INTERNAL_H
#define FILESYS_INTERNAL_H

#include "realmemlib.h"
#include "synctask.h"

// The file library's own view of its calls (plain C). filesys.h has the few the game uses. Names from SSX 3.

#include "filesys.h"

extern "C" {
// The most that is read with one operation; a longer read is cut up. Descriptive name.
#define FILEBLOCKSIZE 0x8000

// Queues an open; returns the operation's handle (0 on failure). userdata goes to the operation's callback.
int FILESYS_open(const char* name, int mode, int priority, void* userdata);
// Queue a read or write of size bytes at offset; return the operation's handle.
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_close(int handle, int priority, void* userdata);
int FILESYS_size(int handle, int priority, void* userdata);
int FILESYS_exists(const char* name, int priority, void* userdata);
int FILESYS_null(int handle, int priority, void* userdata);
int FILESYS_addbig(const char* name, int memFlags, int priority, void* userdata);
int FILESYS_delbig(int handle, int priority, void* userdata);
// Waits for an operation to finish.
int FILESYS_waitop(int op);
// Cancels a queued or running operation.
void FILESYS_cancelop(int op);
// Changes the priority of a queued operation.
void FILESYS_priorityop(int op, int priority);
// Sets the function called when an operation finishes: callback(op, result, userdata).
void FILESYS_callbackop(int op, void (*callback)(int, int, void*));

// The waiting forms: FILESYS_opensync, _readsync, _writesync, _closesync, _sizesync, _addbigsync, _delbigsync and
// _existssync in SSX 3.
int FILESYS_opensync(const char* name, int mode, int priority, int* handle);
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority);
int FILESYS_writesync(int handle, int offset, void* data, int size, int priority);
int FILESYS_closesync(int handle, int priority);
int FILESYS_sizesync(int handle, int priority);
int func_002C8EF8(int arg0, int arg1, int arg2);
int FILESYS_addbigsync(const char* name, int memFlags, int priority, int* handle);
int FILESYS_delbigsync(int handle, int priority);
int FILESYS_existssync(const char* name, int priority);
int func_002C9070(int arg0, int arg1);
// Does nothing and returns 0; the two calls above pass it their arguments.
int returnZero(...);

int FILESYS_init(int handles, int names, int ops);
// Finds a file without queueing an operation and stores its size in length. Returns 1 if it was found.
int FILESYS_bypassqueuefileinfo(const char* fileName, int flags, int* length);
// Sets the priority limit of the operations that may start.
void FILESYS_setminpriority(int priority);
// Sets the file library's allocator and its free. Descriptive name.
void FILESYS_setmemcallbacks(void* (*allocate)(const char* name, int size, int flags), int (*release)(void* block));
void FILESYS_setcurrentpath(const char* path);
void FILESYS_getcurrentpath(char* dest);
// Finishes the running operation with this success flag and starts the next.
void iFILESYS_CommandCompleteCallback(int success);

// The unpacked size of packed data, from its header.
int REAL__unpacksize(const void* packed);
int REAL__unpack(const void* packed, void* dest);
// Load a whole file into memory from the file library's allocator. The z forms leave the request's abortflag 0.
void* FILE_loadz(const char* name, int memFlags);
void* FILE_loadsize(const char* name, int* size, int memFlags);
void* FILE_loadsizez(const char* name, int* size, int memFlags);
// Load a file to address, maxsize bytes at most.
int FILE_loadat(const char* name, void* address, int maxsize);
int FILE_loadatz(const char* name, void* address, int maxsize);
// Load count files, storing their addresses in results.
int FILE_scatterload(int count, const char** names, void** results, int memFlags);
int FILE_scatterloadz(int count, const char** names, void** results, int memFlags);
void* FILE_loadbigheaderz(const char* name, int memFlags);
int loadbigheaderatom(int priority, void* request);
int FILE_size(const char* name);
int FILE_sizez(const char* name);
// Write a whole file; return whether it worked.
int FILE_save(const char* path, const char* data, int size);
int FILE_savez(const char* path, const char* data, int size);
// Runs func(priority, data) as one uninterrupted file operation and returns its result.
int FILESYS_atomic(int (*atom)(int priority, void* request), int unused, int priority, void* request);
void ASYNCFILE_init(int requests, int memtype);
void ASYNCFILE_restore(void);
int ASYNCFILE_loadat(const char* name, void* address, int maxsize);
void* FILE_loadpack(const char* name, int memFlags);
void* FILE_loadpackz(const char* name, int memFlags);
int FILE_loadpackatz(const char* name, void* buffer, int size);
int FILE_unpacksize(const char* name);
int FILE_unpacksizez(const char* name);
int filesizeatom(int priority, void* request);
int scatterloadatom(int priority, void* request);

int BIG_typeofheader(const void* archive);
int BIG_sizeofheader(const void* archive);
char* BIG_locateentryz(const void* archive, const char* name, int index, int* offset, int* size);
int BIG_locateoffset(const void* archive, const char* name);
void* BIG_pointer(const void* archive, int index);
void* BIG_locate(const void* archive, const char* name);
void* BIG_locatez(const void* archive, const char* name);
void BIG_locatemany(const void* archive, char* names, void** addresses);
int BIG_count(const void* archive);
char* BIG_name(const void* archive, int index, char* buffer);

// Descriptive names: the same as FILESYS_setcurrentpath and FILESYS_getcurrentpath.
void FILEDEV_setcurrentpath(const char* path);
void FILEDEV_getcurrentpath(char* dest);
int CDVD_findfile(const char* name, unsigned int mode, int* index);
int CDVD_getentry(int index, char* name, int* size);
int CDVD_readstep(int fd, void* data, int offset, int size);

// sceOpen's flags and sceLseek's whence.
#define SCE_RDONLY 0x1
#define SCE_WRONLY 0x2
#define SCE_RDWR 0x3
#define SCE_APPEND 0x100
#define SCE_CREAT 0x200
#define SCE_TRUNC 0x400
#define SCE_SEEK_SET 0
#define SCE_SEEK_END 2
int sceOpen(const char* name, int flags, ...);
int sceLseek(int fd, int offset, int whence);
int sceClose(int fd);
int sceRead(int fd, void* data, int size);
int sceWrite(int fd, const void* data, int size);
}

// The file device layer (filedev.cpp): the disc and the host.
void FILEDEV_init(int handles, int names);
void FILEDEV_resolvename(const char* path, char* out, int* kind);
int FILEDEV_open(const char* path, unsigned int mode, int* handle);
int FILEDEV_close(int handle);
int FILEDEV_readreq(int fd, void* data, int offset, int size);
int FILEDEV_write(int fd, void* data, int offset, int size);
int FILEDEV_getsize(int handle);

#endif /* FILESYS_INTERNAL_H */
