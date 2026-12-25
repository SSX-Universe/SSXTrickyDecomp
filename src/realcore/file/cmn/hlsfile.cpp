#include "common.h"
#include "filevars.h"
#include "filesys_internal.h"
#include "string.h"

#ifdef SKIP_ASM
#include "filesys_state.h"

// The parameters of a synchronous load. Size 0x10.
struct FILEREQUEST {
    /* 0x0 */ const char* name;
    /* 0x4 */ void* location;
    /* 0x8 */ int parm;      // the memory flags, the size or the limit
    /* 0xC */ int abortflag; // 0 for the z functions
};

// The parameters of a load of several files.
struct FILELISTREQUEST {
    /* 0x00 */ int count;
    /* 0x04 */ const char** names;
    /* 0x08 */ void** results;
    /* 0x0C */ int memFlags;
    /* 0x10 */ int abortflag; // 0 for the z functions
};
int sync_priority = 100; // the priority the synchronous calls queue their operations with

#define BIGHEADERREAD 0xA90 // how much of a big file loadbigheaderatom reads first; descriptive name
#define SAVEBLOCKSIZE 0x1000 // descriptive name

int loadfileatom(int priority, void* request);
int loadfilesizeatom(int priority, void* request);
int loadfileatatom(int priority, void* request);
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_exists);
#ifdef SKIP_ASM
int FILE_exists(const char* name)
{
    return FILESYS_existssync(name, sync_priority);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", filesizeatom);
#ifdef SKIP_ASM
// FILE_size's atom: the size of the request's file, 0 when it doesn't open.
int filesizeatom(int priority, void* request)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(request);
    int handle;
    int size;
    int pri;

    if (FILESYS_opensync(req->name, FILEMODE_READ, priority, &handle)) {
        pri = priority - 1;
        size = FILESYS_sizesync(handle, pri);
        FILESYS_closesync(handle, pri);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_size);
#ifdef SKIP_ASM
int FILE_size(const char* name)
{
    FILEREQUEST req;
    req.name = name;
    req.abortflag = 1;
    return FILESYS_atomic(filesizeatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_sizez);
#ifdef SKIP_ASM
int FILE_sizez(const char* name)
{
    FILEREQUEST req;
    req.name = name;
    req.abortflag = 0;
    return FILESYS_atomic(filesizeatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatom__FiPv);
#ifdef SKIP_ASM
// Loads a whole file into a buffer from the allocator.
int loadfileatom(int priority, void* request)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(request);
    int handle;
    int size;
    void* buffer;
    int pri;

    if (!FILESYS_opensync(req->name, FILEMODE_READ, priority, &handle)) {
        return 0;
    }
    pri = priority - 1;
    size = FILESYS_sizesync(handle, pri);
    buffer = gFileAlloc(req->name, size, req->parm);
    if (buffer == 0) {
        FILESYS_closesync(handle, pri);
        return 0;
    }
    FILESYS_readsync(handle, 0, buffer, size, pri);
    FILESYS_closesync(handle, pri);
    return reinterpret_cast<int>(buffer);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", REAL__loadfileadr_);
#ifdef SKIP_ASM
void* REAL__loadfileadr_(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 1;
    return reinterpret_cast<void*>(FILESYS_atomic(loadfileatom, returnZero(name), sync_priority, &req));
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadz);
#ifdef SKIP_ASM
void* FILE_loadz(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 0;
    return reinterpret_cast<void*>(FILESYS_atomic(loadfileatom, returnZero(name), sync_priority, &req));
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfilesizeatom__FiPv);
#ifdef SKIP_ASM
// loadfileatom, also storing the file's size in the request's parm.
int loadfilesizeatom(int priority, void* request)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(request);
    int handle;
    int size;
    void* buffer;
    int pri;

    if (!FILESYS_opensync(req->name, FILEMODE_READ, priority, &handle)) {
        return 0;
    }
    pri = priority - 1;
    size = FILESYS_sizesync(handle, pri);
    buffer = gFileAlloc(req->name, size, req->parm);
    if (buffer == 0) {
        FILESYS_closesync(handle, pri);
        return 0;
    }
    FILESYS_readsync(handle, 0, buffer, size, pri);
    FILESYS_closesync(handle, pri);
    req->parm = size;
    return reinterpret_cast<int>(buffer);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadsize);
#ifdef SKIP_ASM
void* FILE_loadsize(const char* name, int* size, int memFlags)
{
    FILEREQUEST req;
    void* buffer;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 1;
    buffer = reinterpret_cast<void*>(FILESYS_atomic(loadfilesizeatom, returnZero(name), sync_priority, &req));
    if (size != 0) {
        *size = req.parm;
    }
    return buffer;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadsizez);
#ifdef SKIP_ASM
void* FILE_loadsizez(const char* name, int* size, int memFlags)
{
    FILEREQUEST req;
    void* buffer;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 0;
    buffer = reinterpret_cast<void*>(FILESYS_atomic(loadfilesizeatom, returnZero(name), sync_priority, &req));
    if (size != 0) {
        *size = req.parm;
    }
    return buffer;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatatom__FiPv);
#ifdef SKIP_ASM
// Reads a file into the request's location, at most parm bytes (no limit when parm isn't positive); returns the
// number of bytes read.
int loadfileatatom(int priority, void* request)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(request);
    int handle;
    int size = req->parm;

    if (size <= 0) {
        size = 0x7FFFFFFF;
    }
    if (FILESYS_opensync(req->name, FILEMODE_READ, priority, &handle)) {
        int pri = priority - 1;
        size = FILESYS_readsync(handle, 0, req->location, size, pri);
        FILESYS_closesync(handle, pri);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadat);
#ifdef SKIP_ASM
int FILE_loadat(const char* name, void* address, int maxsize)
{
    FILEREQUEST req;
    req.name = name;
    req.location = address;
    req.parm = maxsize;
    req.abortflag = 1;
    return FILESYS_atomic(loadfileatatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadatz);
#ifdef SKIP_ASM
int FILE_loadatz(const char* name, void* address, int maxsize)
{
    FILEREQUEST req;
    req.name = name;
    req.location = address;
    req.parm = maxsize;
    req.abortflag = 0;
    return FILESYS_atomic(loadfileatatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", scatterloadatom);
#ifdef SKIP_ASM
// Loads each file of a list request; returns 0 when any of them fails.
int scatterloadatom(int priority, void* request)
{
    FILELISTREQUEST* req = static_cast<FILELISTREQUEST*>(request);
    int ok = 1;

    for (int i = 0; i < req->count; i++) {
        req->results[i] = FILE_loadz(req->names[i], req->memFlags);
        if (req->results[i] == 0) {
            ok = 0;
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterload);
#ifdef SKIP_ASM
int FILE_scatterload(int count, const char** names, void** results, int memFlags)
{
    FILELISTREQUEST req;
    if (count <= 0) {
        return 0;
    }
    req.count = count;
    req.names = names;
    req.results = results;
    req.memFlags = memFlags;
    req.abortflag = 1;
    return FILESYS_atomic(scatterloadatom, returnZero(names[0]), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterloadz);
#ifdef SKIP_ASM
int FILE_scatterloadz(int count, const char** names, void** results, int memFlags)
{
    FILELISTREQUEST req;
    if (count <= 0) {
        return 0;
    }
    req.count = count;
    req.names = names;
    req.results = results;
    req.memFlags = memFlags;
    req.abortflag = 0;
    return FILESYS_atomic(scatterloadatom, returnZero(names[0]), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadbigheaderatom);
#ifdef SKIP_ASM
// FILE_loadbigheader's atom: loads a big file's header into a buffer from the allocation hook, reading
// BIGHEADERREAD bytes first and the rest when the header is larger.
int loadbigheaderatom(int priority, void* request)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(request);
    int handle;
    char* header;
    unsigned int size;
    char* full;

    if (FILESYS_opensync(req->name, FILEMODE_READ, priority, &handle)) {
        header = static_cast<char*>(gFileAlloc(req->name, BIGHEADERREAD, req->parm));
        if (header != 0) {
            FILESYS_readsync(handle, 0, header, BIGHEADERREAD, priority - 1);
            if (!BIG_typeofheader(header)) {
                gFileFree(header);
                FILESYS_closesync(handle, priority - 1);
                return 0;
            }
            size = BIG_sizeofheader(header);
            if (size > BIGHEADERREAD) {
                full = static_cast<char*>(gFileAlloc(req->name, size, req->parm));
                if (full == 0) {
                    gFileFree(header);
                    FILESYS_closesync(handle, priority - 1);
                    return 0;
                }
                MEM_copy(full, header, BIGHEADERREAD);
                gFileFree(header);
                header = full;
                FILESYS_readsync(handle, BIGHEADERREAD, header + BIGHEADERREAD, size - BIGHEADERREAD, priority - 1);
            }
            FILESYS_closesync(handle, priority - 1);
            return reinterpret_cast<int>(header);
        }
        FILESYS_closesync(handle, priority - 1);
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheader);
#ifdef SKIP_ASM
void* FILE_loadbigheader(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 1;
    return reinterpret_cast<void*>(FILESYS_atomic(loadbigheaderatom, returnZero(name), sync_priority, &req));
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheaderz);
#ifdef SKIP_ASM
void* FILE_loadbigheaderz(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 0;
    return reinterpret_cast<void*>(FILESYS_atomic(loadbigheaderatom, returnZero(name), sync_priority, &req));
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_save);
#ifdef SKIP_ASM
int FILE_save(const char* path, const char* data, int size)
{
    char name[FILE_MAXNAME];
    int file;
    name[0] = 0;
    if (libc__strncmp(path, REAL_filedevice, libc__strlen(REAL_filedevice))) {
        libc__strcpy_newlib_(name, REAL_filedevice);
    }
    libc__strcat(name, path);
    file = sceOpen(name, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (file >= 0) {
        do {
            if (size > SAVEBLOCKSIZE) {
                sceWrite(file, data, SAVEBLOCKSIZE);
                size -= SAVEBLOCKSIZE;
                data += SAVEBLOCKSIZE;
            } else {
                sceWrite(file, data, size);
                size = 0;
            }
        } while (size > 0);
        sceClose(file);
    }
    return file >= 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_savez);
#ifdef SKIP_ASM
int FILE_savez(const char* path, const char* data, int size)
{
    char name[FILE_MAXNAME];
    int file;
    name[0] = 0;
    if (libc__strncmp(path, REAL_filedevice, libc__strlen(REAL_filedevice))) {
        libc__strcpy_newlib_(name, REAL_filedevice);
    }
    libc__strcat(name, path);
    file = sceOpen(name, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (file >= 0) {
        do {
            if (size > SAVEBLOCKSIZE) {
                if (sceWrite(file, data, SAVEBLOCKSIZE) < 0) {
                    return 0;
                }
                size -= SAVEBLOCKSIZE;
                data += SAVEBLOCKSIZE;
            } else {
                if (sceWrite(file, data, size) < 0) {
                    return 0;
                }
                size = 0;
            }
        } while (size > 0);
        if (sceClose(file) < 0) {
            return 0;
        }
    }
    return file >= 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_unpacksizez);
#ifdef SKIP_ASM
// A packed file's unpacked size, read from its header; 0 if it doesn't load.
int FILE_unpacksizez(const char* name)
{
    char header[0x80];
    int size;
    if (FILE_loadatz(name, header, sizeof(header))) {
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

    FILE_loadatz(name, header, 0x80);
    return REAL__unpacksize(header);
}
#endif
