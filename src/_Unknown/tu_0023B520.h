#ifndef UNKNOWN_TU_0023B520_H
#define UNKNOWN_TU_0023B520_H

#include "common.h"

extern "C" {
// Synchronous wrappers of the file library (SSX 3's FILESYS_existssync, FILESYS_addbigsync and FILESYS_delbigsync):
// whether the file exists, mount a big file, unmount it.
int func_002C9018(const char* path, int priority);
int func_002C8F50(const char* path, int flags, int priority, int* handle);
int func_002C8FC0(int handle, int priority);
}
// The flags the file library allocates with (SSX 3's mb_default).
extern int D_003BB978;

// A mounted .big archive (SSX 3's cBigFile; Tricky's also keeps the file name). Named by its constructor's address.
// Size 0x8C.
class cUnknown23BB70 {
public:
    cUnknown23BB70();
    ~cUnknown23BB70();
    bool func_0023BC28(const char* path, int flags); // mounts it (SSX 3's open)
    bool func_0023BCC0(); // SSX 3's close

    void func_0023BBE8(); // clears every member

    /* 0x00 */ bool Mounted;
    /* 0x04 */ char Name[0x81];
    /* 0x88 */ int Handle;
};

// Named by its type info; its vtable has only the destructor.
class SphereTreeBufCache {
public:
    virtual ~SphereTreeBufCache();
};

#endif /* UNKNOWN_TU_0023B520_H */
