#ifndef BX_ASYNCBIGFILE_H
#define BX_ASYNCBIGFILE_H

#include "realmemlib.h"
#include "common.h"
#include "memvars.h"

// A .big archive, mounted so that its files can be opened by name (SSX 3's name; Tricky's keeps the file name too).
// Size 0x8C.
class cBigFile {
public:
    cBigFile();
    ~cBigFile();
    bool open(const char* path, int memFlags); // mounts it
    bool close();

    // Descriptive name: clears every member.
    void reset();

    /* 0x00 */ bool Mounted;
    /* 0x04 */ char Name[0x81];
    /* 0x88 */ int Handle;
};

// Descriptive name: clears the table of requests.
void clearAsyncBigFileRequests();

#endif /* BX_ASYNCBIGFILE_H */
