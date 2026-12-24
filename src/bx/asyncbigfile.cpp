#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "ai/asyncbigfile.h"
#include "bx/asyncbigfile.h"
#include "math/vector.h"
#include "math/vu0micro.h"
class cAsyncBigFile;
// descriptive name
struct tBigFileRequest {
    /* 0x00 */ cAsyncBigFile* Owner;
    /* 0x04 */ void (*Callback)(int, void*);
    /* 0x08 */ int CallbackData;
    /* 0x0C */ int Status;
    /* 0x10 */ int Flags;
    /* 0x14 */ int Size;
    /* 0x18 */ int Handle;
    /* 0x1C */ char* Data;
    /* 0x20 */ char* Buffer; // the unpacked data
    /* 0x24 */ char Path[0x34];
    /* 0x58 */ int RefCount;
};

// Descriptive name: The mutex around the asynchronous big file requests.
extern int gBigFileMutex;
// Descriptive name: How many asynchronous big file objects share the mutex.
extern int gBigFileUsers;
// Descriptive name: The 100 asynchronous big file requests.
extern tBigFileRequest gBigFileRequests[100];

#ifdef SKIP_ASM
#include "main/loadmodules.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realthread.h"
#include "string.h"

void func_0023BEB0(int handle);
// Descriptive name: Marks the request with this handle as loaded, stores its data and calls its callback.
void finishBigFileRequest(int handle, void* data, int result);
#endif

INCLUDE_ASM("bx/asyncbigfile", __14cUnknown23BB70);
#ifdef SKIP_ASM
cUnknown23BB70::cUnknown23BB70()
{
    reset();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_14cUnknown23BB70);
#ifdef SKIP_ASM
cUnknown23BB70::~cUnknown23BB70()
{
    close();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", reset__14cUnknown23BB70);
#ifdef SKIP_ASM
void cUnknown23BB70::reset()
{
    Handle = -1;
    MEM_fill(Name, 0, sizeof(Name));
    Mounted = false;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", open__14cUnknown23BB70PCci);
#ifdef SKIP_ASM
// Mounts the archive if it exists, with the file library's memory flags set for the call.
bool cUnknown23BB70::open(const char* path, int flags)
{
    libc__strcpy_newlib_(Name, path);
    int oldFlags = mb_default;
    mb_default = flags;
    Mounted = FILESYS_existssync(Name, 100) != 0;
    if (Mounted) {
        Mounted = FILESYS_addbigsync(Name, flags, 100, &Handle) != 0;
    }
    mb_default = oldFlags;
    return Mounted;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", close__14cUnknown23BB70);
#ifdef SKIP_ASM
bool cUnknown23BB70::close()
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
cAsyncBigFile::cAsyncBigFile() : Unknown00(1), Unknown04(0), Unknown0C(false)
{
    if (gBigFileUsers == 0) {
        gBigFileMutex = func_002CF468();
    }
    gBigFileUsers++;
    Unknown08 = 0;
    Unknown0C = true;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_13cAsyncBigFile);
#ifdef SKIP_ASM
cAsyncBigFile::~cAsyncBigFile()
{
    if (Unknown00) {
        func_0023BEA0();
    }
    if (--gBigFileUsers == 0) {
        func_002CF4B0(gBigFileMutex);
        gBigFileMutex = 0;
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", clearAsyncBigFileRequests__Fv);
#ifdef SKIP_ASM
// Descriptive name: Clears the table of 100 big-file requests.
void clearAsyncBigFileRequests()
{
    memset(gBigFileRequests, 0, sizeof(gBigFileRequests));
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023BE40__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void func_0023BE40(int operation, int status, cAsyncBigFile* file)
{
    file->Unknown00 = 1;
    file->Unknown04 = FILESYS_completeop(operation);
    file->startPendingLoads();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023BE88__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void func_0023BE88(int operation, int status, cAsyncBigFile* file)
{
    file->Unknown00 = 0;
    FILESYS_completeop(operation);
}
#endif

void cAsyncBigFile::func_0023BE90(const char* path, int flags)
{
}

void cAsyncBigFile::func_0023BE98(const char* path, int flags)
{
}

void cAsyncBigFile::func_0023BEA0()
{
}

void cAsyncBigFile::func_0023BEA8()
{
}

INCLUDE_ASM("bx/asyncbigfile", func_0023BEB0__Fi);
#ifdef SKIP_ASM
void func_0023BEB0(int handle)
{
    func_002CF4D0(gBigFileMutex);
    void* data = 0;
    int size = 0;
    ASYNCFILE_release(handle, &data, &size);
    finishBigFileRequest(handle, data, size);
    func_002CF550(gBigFileMutex);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", finishBigFileRequest__FiPvi);
#ifdef SKIP_ASM
// Finishes the request that was loading through handle.
// Retail clears Handle twice too, before and after the other members.
void finishBigFileRequest(int handle, void* data, int size)
{
    for (int i = 0; i < 100; i++) {
        if (gBigFileRequests[i].Status == 2 && gBigFileRequests[i].Handle == handle) {
            gBigFileRequests[i].Handle = 0;
            gBigFileRequests[i].Status = 3;
            gBigFileRequests[i].Size = size;
            gBigFileRequests[i].Data = static_cast<char*>(data);
            gBigFileRequests[i].Handle = 0;
            void (*callback)(int, void*) = gBigFileRequests[i].Callback;
            if (callback) {
                callback(gBigFileRequests[i].CallbackData, data);
            }
            cAsyncBigFile* owner = gBigFileRequests[i].Owner;
            if (owner->Unknown0C) {
                owner->Unknown08 = 0;
                owner->startPendingLoads();
            }
        }
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", startLoad__13cAsyncBigFilePCci);
#ifdef SKIP_ASM
int cAsyncBigFile::startLoad(const char* path, int flags)
{
    int handle = ASYNCFILE_load(path, flags);
    ASYNCFILE_setcallback(handle, func_0023BEB0);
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
    if (Unknown0C && Unknown08) {
        return;
    }
    if (!Unknown00) {
        return;
    }
    for (int i = 0; i < 100; i++) {
        if (gBigFileRequests[i].Status == 1 && gBigFileRequests[i].Owner == this) {
            gBigFileRequests[i].Handle = 0;
            gBigFileRequests[i].Status = 2;
            gBigFileRequests[i].Handle = startLoad(gBigFileRequests[i].Path, gBigFileRequests[i].Flags);
            if (gBigFileRequests[i].Status == 3) {
                return;
            }
            if (Unknown0C) {
                Unknown08 = 1;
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
    for (int i = 0; i < 100; i++) {
        if (gBigFileRequests[i].Status != 0 && gBigFileRequests[i].Status != 3) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", requestFile__13cAsyncBigFilePCciii);
#ifdef SKIP_ASM
// Queues a file, or adds a reference to the request already holding it. Returns the request's index.
// 99.9%, see doc/problematic_functions.md
int cAsyncBigFile::requestFile(const char* path, int flags, int callback, int callbackData)
{
    char name[0x80];
    getArchivePath(name, path);
    for (int i = 0; i < 100; i++) {
        if (gBigFileRequests[i].Status != 0 && libc__strcmp(name, gBigFileRequests[i].Path) == 0) {
            gBigFileRequests[i].RefCount++;
            return i;
        }
    }
    int index = -1;
    for (int i = 0; i < 100; i++) {
        if (gBigFileRequests[i].Status == 0) {
            index = i;
            gBigFileRequests[i].Callback = reinterpret_cast<void (*)(int, void*)>(callback);
            gBigFileRequests[i].Owner = this;
            gBigFileRequests[i].Size = 0;
            gBigFileRequests[i].Flags = flags;
            gBigFileRequests[i].CallbackData = callbackData;
            gBigFileRequests[i].Status = 1;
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
    return gBigFileRequests[index].Status == 3;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getFile__13cAsyncBigFileii);
#ifdef SKIP_ASM
// The request's data, unpacked into a new buffer the first time.
char* cAsyncBigFile::getFile(int index, int flags)
{
    if (!gBigFileRequests[index].Buffer) {
        char* data;
        int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        if (size) {
            data = new ("ABigFileUnpack", flags) char[size];
            REAL__unpack_wrapper_(gBigFileRequests[index].Data, data);
        } else {
            size = func_002CD9B0(gBigFileRequests[index].Data);
            data = new ("ABigFileUnpack", flags) char[size];
            MEM_copy(data, gBigFileRequests[index].Data, size);
        }
        REAL__MEM_free(gBigFileRequests[index].Data);
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = data;
    }
    return gBigFileRequests[index].Buffer;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", takeFile__13cAsyncBigFileiiPCc);
#ifdef SKIP_ASM
// The same, handing the buffer over to the caller.
char* cAsyncBigFile::takeFile(int index, int flags, const char* name)
{
    char* data;
    int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
    if (size) {
        data = new (name, flags) char[size];
        REAL__unpack_wrapper_(gBigFileRequests[index].Data, data);
    } else {
        size = func_002CD9B0(gBigFileRequests[index].Data);
        data = new (name, flags) char[size];
        MEM_copy(data, gBigFileRequests[index].Data, size);
    }
    REAL__MEM_free(gBigFileRequests[index].Data);
    gBigFileRequests[index].Data = 0;
    gBigFileRequests[index].Buffer = 0;
    return data;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getFileSize__13cAsyncBigFilei);
#ifdef SKIP_ASM
int cAsyncBigFile::getFileSize(int index)
{
    int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
    if (size == 0) {
        size = func_002CD9B0(gBigFileRequests[index].Data);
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
        MEM_copy(dest, gBigFileRequests[index].Data, func_002CD9B0(gBigFileRequests[index].Data));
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
        func_002CF4D0(gBigFileMutex);
        if (gBigFileRequests[index].Status == 2) {
            cancelLoad(&gBigFileRequests[index]);
        }
        if (gBigFileRequests[index].Data) {
            REAL__MEM_free(gBigFileRequests[index].Data);
        }
        if (gBigFileRequests[index].Buffer) {
            delete[] gBigFileRequests[index].Buffer;
        }
        MEM_fill(&gBigFileRequests[index], 0, sizeof(tBigFileRequest));
        Unknown08 = 0;
        func_002CF550(gBigFileMutex);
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
    Unknown00 = 0;
    func_0023BEA0();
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

INCLUDE_ASM("bx/asyncbigfile", func_0023BE90__14cMemoryBigFilePCci);
#ifdef SKIP_ASM
void cMemoryBigFile::func_0023BE90(const char* path, int flags)
{
    Data = REAL__loadfileadr_(path, flags);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023BEA0__14cMemoryBigFile);
#ifdef SKIP_ASM
void cMemoryBigFile::func_0023BEA0()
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
char* cMemoryBigFile::getFile(int index, int flags)
{
    if (!gBigFileRequests[index].Buffer) {
        char* data;
        int size = 0;
        int offset = 0;
        BIG_locateentry(Data, gBigFileRequests[index].Path, 0, &offset, &size);
        gBigFileRequests[index].Data = offset + static_cast<char*>(Data);
        int unpackedSize = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        if (unpackedSize) {
            data = new ("ABigFileUnpack", flags) char[unpackedSize];
            REAL__unpack_wrapper_(gBigFileRequests[index].Data, data);
        } else {
            data = new ("ABigFileUnpack", flags) char[size];
            MEM_copy(data, gBigFileRequests[index].Data, size);
        }
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = data;
    }
    return gBigFileRequests[index].Buffer;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", takeFile__14cMemoryBigFileiiPCc);
#ifdef SKIP_ASM
char* cMemoryBigFile::takeFile(int index, int flags, const char* name)
{
    char* data = 0;
    if (!gBigFileRequests[index].Buffer) {
        int size = 0;
        int offset = 0;
        BIG_locateentry(Data, gBigFileRequests[index].Path, 0, &offset, &size);
        gBigFileRequests[index].Data = offset + static_cast<char*>(Data);
        int unpackedSize = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        if (unpackedSize) {
            data = new ("ABigFileUnpack", flags) char[unpackedSize];
            REAL__unpack_wrapper_(gBigFileRequests[index].Data, data);
        } else {
            data = new ("ABigFileUnpack", flags) char[size];
            MEM_copy(data, gBigFileRequests[index].Data, size);
        }
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = 0;
    }
    return data;
}
#endif

INCLUDE_RODATA("bx/asyncbigfile", D_003A4108);

INCLUDE_RODATA("bx/asyncbigfile", D_003A4110);

INCLUDE_RODATA("bx/asyncbigfile", _vt$14cMemoryBigFile);

INCLUDE_RODATA("bx/asyncbigfile", _vt$13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", __tf14cMemoryBigFile);

INCLUDE_ASM("bx/asyncbigfile", func_0023D040__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D040()
{
    Unknown0C = true;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023D050__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D050()
{
    Unknown0C = false;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023D058__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023D058()
{
    return Unknown0C;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023D060__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D060()
{
    Unknown08 = 1;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023D070__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D070()
{
    Unknown08 = 0;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023D078__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023D078()
{
    return Unknown08;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_0023D080__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023D080()
{
    return Unknown00;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", __tf13cAsyncBigFile);

INCLUDE_ASM("bx/asyncbigfile", func_0023D0C8__FPv);

INCLUDE_ASM("bx/asyncbigfile", func_0023D108__FPv);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
int gBigFileMutex = 0;
int gBigFileUsers = 0;
tBigFileRequest gBigFileRequests[100] = { { 0 } };
