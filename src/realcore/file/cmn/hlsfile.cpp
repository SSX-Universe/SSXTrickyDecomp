#include "common.h"
#include "filesys_internal.h"

#ifdef SKIP_ASM
// The parameters of a synchronous load (SSX 3's name). Only the members the code here uses are known.
struct FILEREQUEST {
    /* 0x0 */ const char* name;
    /* 0x4 */ void* location;
    /* 0x8 */ int parm;
};

// The parameters of a load of several files (SSX 3's name).
struct FILELISTREQUEST {
    /* 0x0 */ int count;
    /* 0x4 */ const char** names;
    /* 0x8 */ void** results;
    /* 0xC */ int memFlags;
};
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_exists);

INCLUDE_ASM("realcore/file/cmn/hlsfile", filesizeatom);
#ifdef SKIP_ASM
// FILE_size's atom: the size of the request's file, 0 when it doesn't open.
int filesizeatom(int priority, void* data)
{
    FILEREQUEST* req = (FILEREQUEST*)data;
    int handle;
    int size;
    int pri;

    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        pri = priority - 1;
        size = FILESYS_sizesync(handle, pri);
        FILESYS_closesync(handle, pri);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_size);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C7F18);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C7F60);

INCLUDE_ASM("realcore/file/cmn/hlsfile", REAL__loadfileadr_);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C8068);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C80B8);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C8178);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C81E8);

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatatom__FiPv);
#ifdef SKIP_ASM
// Reads a file into the request's location, at most parm bytes (no limit when parm isn't positive); returns the
// number of bytes read.
int loadfileatatom(int priority, void* data)
{
    FILEREQUEST* req = (FILEREQUEST*)data;
    int handle;
    int size = req->parm;

    if (size <= 0) {
        size = 0x7FFFFFFF;
    }
    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        int pri = priority - 1;
        size = FILESYS_readsync(handle, 0, req->location, size, pri);
        FILESYS_closesync(handle, pri);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C82F0);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C8348);

INCLUDE_ASM("realcore/file/cmn/hlsfile", scatterloadatom);
#ifdef SKIP_ASM
// Loads each file of a list request; returns 0 when any of them fails.
int scatterloadatom(int priority, void* data)
{
    FILELISTREQUEST* req = static_cast<FILELISTREQUEST*>(data);
    int ok = 1;

    for (int i = 0; i < req->count; i++) {
        req->results[i] = func_002C8068(req->names[i], req->memFlags);
        if (req->results[i] == 0) {
            ok = 0;
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C8430);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C84A0);

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadbigheaderatom);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheader);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002C86B8);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_save);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_savez);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_unpacksizez);
#ifdef SKIP_ASM
// A packed file's unpacked size, read from its header; 0 if it doesn't load.
int FILE_unpacksizez(const char* name)
{
    char header[0x80];
    int size;
    if (func_002C8348(name, header, sizeof(header))) {
        size = REAL__unpacksize(header);
    } else {
        size = 0;
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_unpacksize);
#ifdef SKIP_ASM
// The unpacked size of a (possibly packed) file, from its first 0x80 bytes.
int FILE_unpacksize(const char* name) {
    char header[0x80];

    func_002C8348(name, header, 0x80);
    return REAL__unpacksize(header);
}
#endif
