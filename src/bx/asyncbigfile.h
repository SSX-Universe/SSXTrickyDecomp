#ifndef BX_ASYNCBIGFILE_H
#define BX_ASYNCBIGFILE_H

#include "common.h"
#include "memvars.h"

// A mounted .big archive (SSX 3's cBigFile; Tricky's also keeps the file name). Named by its constructor's address.
// Size 0x8C.
class cUnknown23BB70 {
public:
    cUnknown23BB70();
    ~cUnknown23BB70();
    bool open(const char* path, int flags); // mounts it (SSX 3's open)
    bool close(); // SSX 3's close

    // Descriptive name: Clears the archive's handle, name and mounted flag.
    void reset(); // clears every member

    /* 0x00 */ bool Mounted;
    /* 0x04 */ char Name[0x81];
    /* 0x88 */ int Handle;
};

// Descriptive name: Clears the table of 100 big-file requests.
void clearAsyncBigFileRequests();

#endif /* BX_ASYNCBIGFILE_H */
