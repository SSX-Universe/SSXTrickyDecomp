#ifndef ASYNCFILE_H
#define ASYNCFILE_H

#include "realmemlib.h"

// Asynchronous loads of whole files (realcore/file/cmn/hlafile; SSX 3's header of this name).
void ASYNCFILE_setcallback(int handle, void (*callback)(int));
int ASYNCFILE_load(const char* name, int memtype);
// Descriptive names: what ASYNCFILE_getstatus answers.
enum {
    kAsyncFile_Loading = 0,
    kAsyncFile_Done = 1,
    kAsyncFile_NoRequest = -1 // the handle belongs to no load
};
int ASYNCFILE_getstatus(int handle);
int ASYNCFILE_cancel(int handle);
int ASYNCFILE_release(int handle, void** out, int* size);

#endif /* ASYNCFILE_H */
