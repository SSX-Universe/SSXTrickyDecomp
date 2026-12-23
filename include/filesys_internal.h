#ifndef FILESYS_INTERNAL_H
#define FILESYS_INTERNAL_H

// The file library's own view of its calls (plain C). filesys.h has the few the game uses. Names from SSX 3; the
// functions other units already call by address keep their func_ names here.

#include "filesys.h"

extern "C" {
// Queues an open; returns the operation's handle (0 on failure). userdata goes to the operation's callback.
int FILESYS_open(const char* name, int mode, int priority, void* userdata);
// Queue a read or write of size bytes at offset; return the operation's handle.
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_close(int handle, int priority, void* userdata);
int FILESYS_size(int handle, int priority, void* userdata);
int FILESYS_exists(const char* name, int priority, void* userdata);
int FILESYS_null(int handle, int priority, void* userdata);
int FILESYS_addbig(const char* name, int arg1, int arg2, void* userdata);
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
int FILESYS_addbigsync(const char* name, int arg1, int arg2, int* handle);
int FILESYS_delbigsync(int handle, int priority);
int FILESYS_existssync(const char* name, int priority);
int func_002C9070(int arg0, int arg1);
// Does nothing and returns 0; the two calls above pass it their arguments.
int func_002CEBB0(...);

void FILESYS_setcurrentpath(const char* path);
void FILESYS_getcurrentpath(char* dest);
// Finishes the running operation with this success flag and starts the next.
void iFILESYS_CommandCompleteCallback(int success);

// The unpacked size of packed data, from its header.
int REAL__unpacksize(const void* data);
// FILE_loadz and FILE_loadatz in SSX 3: load a file, unpacking it if it is packed.
void* func_002C8068(const char* name, int memFlags);
int func_002C8348(const char* name, void* address, int maxsize);
void* FILE_loadpack(const char* name, int memFlags);
void* FILE_loadpackz(const char* name, int memFlags);
int FILE_loadpackatz(const char* name, void* buffer, int size);
int FILE_unpacksize(const char* name);
int FILE_unpacksizez(const char* name);
int filesizeatom(int priority, void* data);
int scatterloadatom(int priority, void* data);

int BIG_typeofheader(const void* data);
int BIG_sizeofheader(const void* data);
char* BIG_locateentryz(const void* data, const char* name, int index, int* offset, int* size);
int BIG_locateoffset(const void* data, const char* name);
void* BIG_locate(const void* data, const char* name);
void BIG_locatemany(const void* data, char* names, void** addresses);
int BIG_count(const void* data);
char* BIG_name(const void* data, int index, char* buffer);

void func_002CC328(const char* path);
void func_002CC348(char* dest);
// Turns a file name into a device path and its device (SSX 3's FILEDEV_resolvename).
void func_002CC368(const char* path, char* out, int* device);
int func_002CC600(int fd, void* data, int offset, int size);
int func_002CC7A0(int handle);
int func_002C9CC0(const char* name, unsigned int mode, int* index); // SSX 3's CDVD_findfile
int CDVD_getentry(int index, char* name, int* first);
int CDVD_readstep(int fd, void* data, int offset, int size);

char* func_002FCE78(const char* text, int ch); // strchr
int sceOpen(const char* name, int flags, ...);
int sceLseek(int fd, int offset, int whence);
int sceWrite(int fd, const void* data, int size);
}

#endif /* FILESYS_INTERNAL_H */
