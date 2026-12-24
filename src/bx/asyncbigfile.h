#ifndef BX_ASYNCBIGFILE_H
#define BX_ASYNCBIGFILE_H

#include "common.h"
#include "memvars.h"

// A mounted .big archive (SSX 3's cBigFile; Tricky's also keeps the file name). Size 0x8C.
class cBigFile {
public:
    cBigFile();
    ~cBigFile();
    bool open(const char* path, int flags);
    bool close();
    // Descriptive name: clears every member.
    void reset();

    /* 0x00 */ bool Mounted;
    /* 0x04 */ char Name[0x81];
    /* 0x88 */ int Handle;
};

// Descriptive name: Clears the table of 100 big-file requests.
void clearAsyncBigFileRequests();

#endif /* BX_ASYNCBIGFILE_H */
