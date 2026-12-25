#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "ai/asyncbigfile.h"
#include "bx/asyncbigfile.h"
#include "math/vector.h"
#include "math/vu0micro.h"

// Descriptive names: how far a request is.
enum tBigFileStatus {
    kBigFile_Free = 0, // the place in the list isn't used
    kBigFile_Waiting = 1,
    kBigFile_Loading = 2,
    kBigFile_Loaded = 3
};

// Descriptive name: how many files can be asked for at a time.
enum { MAX_BIG_FILE_REQUESTS = 100 };

// Descriptive name: a file that a cAsyncBigFile loads.
struct tBigFileRequest {
    /* 0x00 */ cAsyncBigFile* Owner;
    /* 0x04 */ void (*Callback)(int, void*);
    /* 0x08 */ int CallbackData;
    /* 0x0C */ int Status;
    /* 0x10 */ int MemFlags;
    /* 0x14 */ int Size;
    /* 0x18 */ int Handle;
    /* 0x1C */ char* Data;
    /* 0x20 */ char* Buffer; // the unpacked data
    /* 0x24 */ char Path[0x34];
    /* 0x58 */ int RefCount;
};

// Descriptive name: the lock around the requests.
extern int gBigFileMutex;
// Descriptive name: how many cAsyncBigFiles share the lock.
extern int gBigFileUsers;
// Descriptive name: the requests of all archives.
extern tBigFileRequest gBigFileRequests[MAX_BIG_FILE_REQUESTS];

#ifdef SKIP_ASM
#include "asyncfile.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realthread.h"
#include "string.h"

void onFileLoaded(int handle);
// Descriptive name: marks the request with this handle as loaded, stores its data and calls its callback.
void finishBigFileRequest(int handle, void* data, int size);
#endif

INCLUDE_ASM("bx/asyncbigfile", __8cBigFile);
#ifdef SKIP_ASM
cBigFile::cBigFile()
{
    reset();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_8cBigFile);
#ifdef SKIP_ASM
cBigFile::~cBigFile()
{
    close();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", reset__8cBigFile);
#ifdef SKIP_ASM
void cBigFile::reset()
{
    Handle = -1;
    MEM_fill(Name, 0, sizeof(Name));
    Mounted = false;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", open__8cBigFilePCci);
#ifdef SKIP_ASM
// Mounts the archive if it exists, with the file library's memory memFlags set for the call.
bool cBigFile::open(const char* path, int memFlags)
{
    libc__strcpy_newlib_(Name, path);
    int oldFlags = mb_default;
    mb_default = memFlags;
    Mounted = FILESYS_existssync(Name, 100) != 0;
    if (Mounted) {
        Mounted = FILESYS_addbigsync(Name, memFlags, 100, &Handle) != 0;
    }
    mb_default = oldFlags;
    return Mounted;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", close__8cBigFile);
#ifdef SKIP_ASM
bool cBigFile::close()
{
    bool closed = false;
    if (Mounted) {
        closed = FILESYS_delbigsync(Handle, 100) != 0;
    }
    reset();
    return closed;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", __13cAsyncBigFile);
#ifdef SKIP_ASM
cAsyncBigFile::cAsyncBigFile() : IsOpen(1), ArchiveHandle(0), OneAtATime(false)
{
    if (gBigFileUsers == 0) {
        gBigFileMutex = createThreadLock();
    }
    gBigFileUsers++;
    IsLoading = 0;
    OneAtATime = true;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_13cAsyncBigFile);
#ifdef SKIP_ASM
cAsyncBigFile::~cAsyncBigFile()
{
    if (IsOpen) {
        close();
    }
    if (--gBigFileUsers == 0) {
        deleteThreadLock(gBigFileMutex);
        gBigFileMutex = 0;
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", clearAsyncBigFileRequests__Fv);
#ifdef SKIP_ASM
void clearAsyncBigFileRequests()
{
    memset(gBigFileRequests, 0, sizeof(gBigFileRequests));
}
#endif

INCLUDE_ASM("bx/asyncbigfile", onArchiveOpened__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void onArchiveOpened(int operation, int status, cAsyncBigFile* file)
{
    file->IsOpen = 1;
    file->ArchiveHandle = FILESYS_completeop(operation);
    file->startPendingLoads();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", onArchiveClosed__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void onArchiveClosed(int operation, int status, cAsyncBigFile* file)
{
    file->IsOpen = 0;
    FILESYS_completeop(operation);
}
#endif

void cAsyncBigFile::open(const char* path, int memFlags)
{
}

void cAsyncBigFile::openAsync(const char* path, int memFlags)
{
}

void cAsyncBigFile::close()
{
}

void cAsyncBigFile::closeAsync()
{
}

INCLUDE_ASM("bx/asyncbigfile", onFileLoaded__Fi);
#ifdef SKIP_ASM
void onFileLoaded(int handle)
{
    takeThreadLock(gBigFileMutex);
    void* data = 0;
    int size = 0;
    ASYNCFILE_release(handle, &data, &size);
    finishBigFileRequest(handle, data, size);
    releaseThreadLock(gBigFileMutex);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", finishBigFileRequest__FiPvi);
#ifdef SKIP_ASM
// Handle is cleared twice, as in the original.
void finishBigFileRequest(int handle, void* data, int size)
{
    for (int i = 0; i < MAX_BIG_FILE_REQUESTS; i++) {
        if (gBigFileRequests[i].Status == kBigFile_Loading && gBigFileRequests[i].Handle == handle) {
            gBigFileRequests[i].Handle = 0;
            gBigFileRequests[i].Status = kBigFile_Loaded;
            gBigFileRequests[i].Size = size;
            gBigFileRequests[i].Data = static_cast<char*>(data);
            gBigFileRequests[i].Handle = 0;
            void (*callback)(int, void*) = gBigFileRequests[i].Callback;
            if (callback) {
                callback(gBigFileRequests[i].CallbackData, data);
            }
            cAsyncBigFile* owner = gBigFileRequests[i].Owner;
            if (owner->OneAtATime) {
                owner->IsLoading = 0;
                owner->startPendingLoads();
            }
        }
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", startLoad__13cAsyncBigFilePCci);
#ifdef SKIP_ASM
int cAsyncBigFile::startLoad(const char* path, int memFlags)
{
    int handle = ASYNCFILE_load(path, memFlags);
    ASYNCFILE_setcallback(handle, onFileLoaded);
    return handle;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", cancelLoad__13cAsyncBigFileP15tBigFileRequest);
#ifdef SKIP_ASM
void cAsyncBigFile::cancelLoad(tBigFileRequest* request)
{
    ASYNCFILE_cancel(request->Handle);
    ASYNCFILE_release(request->Handle, 0, 0);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", startPendingLoads__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::startPendingLoads()
{
    if (OneAtATime && IsLoading) {
        return;
    }
    if (!IsOpen) {
        return;
    }
    for (int i = 0; i < MAX_BIG_FILE_REQUESTS; i++) {
        if (gBigFileRequests[i].Status == kBigFile_Waiting && gBigFileRequests[i].Owner == this) {
            gBigFileRequests[i].Handle = 0;
            gBigFileRequests[i].Status = kBigFile_Loading;
            gBigFileRequests[i].Handle = startLoad(gBigFileRequests[i].Path, gBigFileRequests[i].MemFlags);
            if (gBigFileRequests[i].Status == kBigFile_Loaded) {
                return;
            }
            if (OneAtATime) {
                IsLoading = 1;
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getArchivePath__13cAsyncBigFilePcPCc);
#ifdef SKIP_ASM
void cAsyncBigFile::getArchivePath(char* dest, const char* path)
{
    if (*path != '|') {
        __builtin_strcpy(dest, "|");
        libc__strcat(dest, path);
    } else {
        libc__strcpy_newlib_(dest, path);
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getNumPending__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::getNumPending()
{
    int count = 0;
    for (int i = 0; i < MAX_BIG_FILE_REQUESTS; i++) {
        if (gBigFileRequests[i].Status != kBigFile_Free && gBigFileRequests[i].Status != kBigFile_Loaded) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", requestFile__13cAsyncBigFilePCciii);
#ifdef SKIP_ASM
// Queues a file, or adds a reference to the request already holding it. Returns the request's index.
int cAsyncBigFile::requestFile(const char* path, int memFlags, int callback, int callbackData)
{
    char name[0x80];
    getArchivePath(name, path);
    for (int i = 0; i < MAX_BIG_FILE_REQUESTS; i++) {
        if (gBigFileRequests[i].Status != kBigFile_Free && libc__strcmp(name, gBigFileRequests[i].Path) == 0) {
            gBigFileRequests[i].RefCount++;
            return i;
        }
    }
    int index = -1;
    for (int i = 0; i < MAX_BIG_FILE_REQUESTS; i++) {
        if (gBigFileRequests[i].Status == kBigFile_Free) {
            index = i;
            gBigFileRequests[i].Callback = reinterpret_cast<void (*)(int, void*)>(callback);
            gBigFileRequests[i].Owner = this;
            gBigFileRequests[i].Size = 0;
            gBigFileRequests[i].MemFlags = memFlags;
            gBigFileRequests[i].CallbackData = callbackData;
            gBigFileRequests[i].Status = kBigFile_Waiting;
            gBigFileRequests[i].Handle = 0;
            gBigFileRequests[i].Buffer = 0;
            gBigFileRequests[i].RefCount = 1;
            libc__strcpy_newlib_(gBigFileRequests[i].Path, name);
            break;
        }
    }
    startPendingLoads();
    return index;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", isLoaded__13cAsyncBigFilei);
#ifdef SKIP_ASM
bool cAsyncBigFile::isLoaded(int index)
{
    return gBigFileRequests[index].Status == kBigFile_Loaded;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getFile__13cAsyncBigFileii);
#ifdef SKIP_ASM
// The request's data, unpacked into a new buffer the first time.
char* cAsyncBigFile::getFile(int index, int memFlags)
{
    if (!gBigFileRequests[index].Buffer) {
        char* buffer;
        int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        if (size) {
            buffer = new ("ABigFileUnpack", memFlags) char[size];
            REAL__unpack_wrapper_(gBigFileRequests[index].Data, buffer);
        } else {
            size = MEM_size(gBigFileRequests[index].Data);
            buffer = new ("ABigFileUnpack", memFlags) char[size];
            MEM_copy(buffer, gBigFileRequests[index].Data, size);
        }
        REAL__MEM_free(gBigFileRequests[index].Data);
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = buffer;
    }
    return gBigFileRequests[index].Buffer;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", takeFile__13cAsyncBigFileiiPCc);
#ifdef SKIP_ASM
// The same, handing the buffer over to the caller.
char* cAsyncBigFile::takeFile(int index, int memFlags, const char* name)
{
    char* buffer;
    int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
    if (size) {
        buffer = new (name, memFlags) char[size];
        REAL__unpack_wrapper_(gBigFileRequests[index].Data, buffer);
    } else {
        size = MEM_size(gBigFileRequests[index].Data);
        buffer = new (name, memFlags) char[size];
        MEM_copy(buffer, gBigFileRequests[index].Data, size);
    }
    REAL__MEM_free(gBigFileRequests[index].Data);
    gBigFileRequests[index].Data = 0;
    gBigFileRequests[index].Buffer = 0;
    return buffer;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getFileSize__13cAsyncBigFilei);
#ifdef SKIP_ASM
int cAsyncBigFile::getFileSize(int index)
{
    int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
    if (size == 0) {
        size = MEM_size(gBigFileRequests[index].Data);
    }
    return size;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", readFile__13cAsyncBigFileiPv);
#ifdef SKIP_ASM
// Unpacks or copies the request's data into dest and frees it.
void cAsyncBigFile::readFile(int index, void* dest)
{
    if (REAL__unpacksize_wrapper_(gBigFileRequests[index].Data)) {
        REAL__unpack_wrapper_(gBigFileRequests[index].Data, dest);
    } else {
        MEM_copy(dest, gBigFileRequests[index].Data, MEM_size(gBigFileRequests[index].Data));
    }
    REAL__MEM_free(gBigFileRequests[index].Data);
    gBigFileRequests[index].Data = 0;
    gBigFileRequests[index].Buffer = 0;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", releaseFile__13cAsyncBigFilei);
#ifdef SKIP_ASM
// Drops a reference; the last one cancels the request and frees its data.
void cAsyncBigFile::releaseFile(int index)
{
    if (--gBigFileRequests[index].RefCount <= 0) {
        takeThreadLock(gBigFileMutex);
        if (gBigFileRequests[index].Status == kBigFile_Loading) {
            cancelLoad(&gBigFileRequests[index]);
        }
        if (gBigFileRequests[index].Data) {
            REAL__MEM_free(gBigFileRequests[index].Data);
        }
        if (gBigFileRequests[index].Buffer) {
            delete[] gBigFileRequests[index].Buffer;
        }
        MEM_fill(&gBigFileRequests[index], 0, sizeof(tBigFileRequest));
        IsLoading = 0;
        releaseThreadLock(gBigFileMutex);
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", __14cMemoryBigFile);
#ifdef SKIP_ASM
cMemoryBigFile::cMemoryBigFile()
{
    Data = 0;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_14cMemoryBigFile);
#ifdef SKIP_ASM
cMemoryBigFile::~cMemoryBigFile()
{
    IsOpen = 0;
    close();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getArchivePath__14cMemoryBigFilePcPCc);
#ifdef SKIP_ASM
void cMemoryBigFile::getArchivePath(char* dest, const char* path)
{
    if (*path == '|') {
        libc__strcpy_newlib_(dest, path + 1);
    } else {
        libc__strcpy_newlib_(dest, path);
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", open__14cMemoryBigFilePCci);
#ifdef SKIP_ASM
void cMemoryBigFile::open(const char* path, int memFlags)
{
    Data = REAL__loadfileadr_(path, memFlags);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", close__14cMemoryBigFile);
#ifdef SKIP_ASM
void cMemoryBigFile::close()
{
    if (Data) {
        REAL__MEM_free(Data);
        Data = 0;
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", releaseFile__14cMemoryBigFilei);
#ifdef SKIP_ASM
void cMemoryBigFile::releaseFile(int index)
{
    if (--gBigFileRequests[index].RefCount <= 0) {
        if (gBigFileRequests[index].Buffer) {
            delete[] gBigFileRequests[index].Buffer;
            gBigFileRequests[index].Buffer = 0;
        }
        MEM_fill(&gBigFileRequests[index], 0, sizeof(tBigFileRequest));
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", startPendingLoads__14cMemoryBigFile);
#ifdef SKIP_ASM
void cMemoryBigFile::startPendingLoads()
{
}
#endif

INCLUDE_ASM("bx/asyncbigfile", isLoaded__14cMemoryBigFilei);
#ifdef SKIP_ASM
bool cMemoryBigFile::isLoaded(int index)
{
    return true;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getFile__14cMemoryBigFileii);
#ifdef SKIP_ASM
char* cMemoryBigFile::getFile(int index, int memFlags)
{
    if (!gBigFileRequests[index].Buffer) {
        char* buffer;
        int size = 0;
        int offset = 0;
        BIG_locateentry(Data, gBigFileRequests[index].Path, 0, &offset, &size);
        gBigFileRequests[index].Data = offset + static_cast<char*>(Data);
        int unpackedSize = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        if (unpackedSize) {
            buffer = new ("ABigFileUnpack", memFlags) char[unpackedSize];
            REAL__unpack_wrapper_(gBigFileRequests[index].Data, buffer);
        } else {
            buffer = new ("ABigFileUnpack", memFlags) char[size];
            MEM_copy(buffer, gBigFileRequests[index].Data, size);
        }
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = buffer;
    }
    return gBigFileRequests[index].Buffer;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", takeFile__14cMemoryBigFileiiPCc);
#ifdef SKIP_ASM
char* cMemoryBigFile::takeFile(int index, int memFlags, const char* name)
{
    char* buffer = 0;
    if (!gBigFileRequests[index].Buffer) {
        int size = 0;
        int offset = 0;
        BIG_locateentry(Data, gBigFileRequests[index].Path, 0, &offset, &size);
        gBigFileRequests[index].Data = offset + static_cast<char*>(Data);
        int unpackedSize = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        if (unpackedSize) {
            buffer = new ("ABigFileUnpack", memFlags) char[unpackedSize];
            REAL__unpack_wrapper_(gBigFileRequests[index].Data, buffer);
        } else {
            buffer = new ("ABigFileUnpack", memFlags) char[size];
            MEM_copy(buffer, gBigFileRequests[index].Data, size);
        }
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = 0;
    }
    return buffer;
}
#endif

INCLUDE_RODATA("bx/asyncbigfile", D_003A4108);

INCLUDE_RODATA("bx/asyncbigfile", D_003A4110);

INCLUDE_RODATA("bx/asyncbigfile", _vt$14cMemoryBigFile);

INCLUDE_RODATA("bx/asyncbigfile", _vt$13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", __tf14cMemoryBigFile);

INCLUDE_ASM("bx/asyncbigfile", setOneAtATime__13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", clearOneAtATime__13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", isOneAtATime__13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", setIsLoading__13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", clearIsLoading__13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", getIsLoading__13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", isOpen__13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", __tf13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", func_0023D0C8__FPv);

INCLUDE_ASM("bx/asyncbigfile", func_0023D108__FPv);

// These stay after the functions: the static initialiser is named after the first global of the file.
int gBigFileMutex = 0;
int gBigFileUsers = 0;
tBigFileRequest gBigFileRequests[MAX_BIG_FILE_REQUESTS] = { { 0 } };
