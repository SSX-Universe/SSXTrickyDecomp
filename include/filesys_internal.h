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
// Changes the priority of a queued operation.
void FILESYS_priorityop(int op, int priority);
// Sets the function called when an operation finishes: callback(op, result, userdata).
void FILESYS_callbackop(int op, void (*callback)(int, int, void*));

// The waiting forms: FILESYS_opensync, _readsync, _writesync, _closesync, _sizesync, _addbigsync, _delbigsync and
// _existssync in SSX 3.
int func_002C8D98(const char* name, int mode, int priority, int* handle);
int func_002C8E08(int handle, int offset, void* data, int size, int priority);
int FILESYS_writesync(int handle, int offset, void* data, int size, int priority);
int func_002C8E48(int handle, int priority);
int FILESYS_sizesync(int handle, int priority);
int func_002C8EF8(int arg0, int arg1, int arg2);
int FILESYS_addbigsync(const char* name, int arg1, int arg2, int* handle);
int FILESYS_delbigsync(int handle, int priority);
int FILESYS_existssync(const char* name, int priority);
int func_002C9070(int arg0, int arg1);
// Does nothing and returns 0; the two calls above pass it their arguments.
int func_002CEBB0(...);
}

#endif /* FILESYS_INTERNAL_H */
