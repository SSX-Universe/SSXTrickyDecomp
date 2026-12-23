#include "common.h"
#include "ai/ai.h"
#include "_Unknown/tu_0023B520.h"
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
extern int D_00343A50;
extern int D_00343A54;
extern tBigFileRequest D_00343A58[100];

#ifdef SKIP_ASM
#include "main/loadmodules.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realthread.h"
#include "string.h"

void func_0023BEB0(int handle);
void func_0023BF18(int handle, void* data, int result);
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", _$_18SphereTreeBufCache);
#ifdef SKIP_ASM
SphereTreeBufCache::~SphereTreeBufCache()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", __tf18SphereTreeBufCache);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B588);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B5B8);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B5F8__FRC8t3VectorT0T0T0f);
#ifdef SKIP_ASM
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon);

// gIsPointInsideTri for t3Vectors.
bool func_0023B5F8(const t3Vector& a, const t3Vector& b, const t3Vector& c, const t3Vector& d, float epsilon)
{
    return gIsPointInsideTri(t4Vector(a.Vector.X, a.Vector.Y, a.Vector.Z, 1.0f),
                         t4Vector(b.Vector.X, b.Vector.Y, b.Vector.Z, 1.0f),
                         t4Vector(c.Vector.X, c.Vector.Y, c.Vector.Z, 1.0f),
                         t4Vector(d.Vector.X, d.Vector.Y, d.Vector.Z, 1.0f), epsilon);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", gIsPointInsideTri__FRC8t4VectorT0T0T0f);
#ifdef SKIP_ASM
// Whether point lies inside the triangle a, b, c. epsilon isn't passed on to the micro code.
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon)
{
    return vu0Micro570(a, b, c, point) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", gIsBoxSphereInt__FRC8t3VectorT0RC8t4VectorfR8t4VectorT4Rf);
#ifdef SKIP_ASM
// Whether a sphere touches a box from the inside of one of its slabs: for each axis on which the centre lies within the
// box's other two extents, takes the nearer face the sphere reaches. Returns the point on that face, its outward normal
// and the depth (SSX 3 name and parameters).
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param)
{
    const float kBoxSphereInfinity = 1e30f;
    float minP;
    float maxP;
    param = kBoxSphereInfinity;
    if (cen.Vector.Y >= bMin.Vector.Y && cen.Vector.Y <= bMax.Vector.Y &&
        cen.Vector.Z >= bMin.Vector.Z && cen.Vector.Z <= bMax.Vector.Z) {
        minP = cen.Vector.X - bMin.Vector.X + rad;
        maxP = bMax.Vector.X - cen.Vector.X + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.X = bMin.Vector.X;
                param = minP;
                inorm = t4Vector(-1.0f, 0.0f, 0.0f, 0.0f);
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.X = bMax.Vector.X;
                param = maxP;
                inorm = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
    if (cen.Vector.X >= bMin.Vector.X && cen.Vector.X <= bMax.Vector.X &&
        cen.Vector.Z >= bMin.Vector.Z && cen.Vector.Z <= bMax.Vector.Z) {
        minP = cen.Vector.Y - bMin.Vector.Y + rad;
        maxP = bMax.Vector.Y - cen.Vector.Y + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.Y = bMin.Vector.Y;
                param = minP;
                inorm = t4Vector(0.0f, -1.0f, 0.0f, 0.0f);
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.Y = bMax.Vector.Y;
                param = maxP;
                inorm = t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
            }
        }
    }
    if (cen.Vector.Y >= bMin.Vector.Y && cen.Vector.Y <= bMax.Vector.Y &&
        cen.Vector.X >= bMin.Vector.X && cen.Vector.X <= bMax.Vector.X) {
        minP = cen.Vector.Z - bMin.Vector.Z + rad;
        maxP = bMax.Vector.Z - cen.Vector.Z + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.Z = bMin.Vector.Z;
                param = minP;
                inorm = t4Vector(0.0f, 0.0f, -1.0f, 0.0f);
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.Z = bMax.Vector.Z;
                param = maxP;
                inorm = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
            }
        }
    }
    return param != kBoxSphereInfinity;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", _GLOBAL_$I$_$_18SphereTreeBufCache);
#ifdef SKIP_ASM
// The eight corners of a cube.
t4Vector D_003439D0[8] = {
    t4Vector(-1.0f, -1.0f, -1.0f, 0.0f), t4Vector(-1.0f, -1.0f, 1.0f, 0.0f),
    t4Vector(-1.0f, 1.0f, -1.0f, 0.0f), t4Vector(-1.0f, 1.0f, 1.0f, 0.0f),
    t4Vector(1.0f, -1.0f, -1.0f, 0.0f), t4Vector(1.0f, -1.0f, 1.0f, 0.0f),
    t4Vector(1.0f, 1.0f, -1.0f, 0.0f), t4Vector(1.0f, 1.0f, 1.0f, 0.0f),
};
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", __14cUnknown23BB70);
#ifdef SKIP_ASM
cUnknown23BB70::cUnknown23BB70()
{
    func_0023BBE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", _$_14cUnknown23BB70);
#ifdef SKIP_ASM
cUnknown23BB70::~cUnknown23BB70()
{
    func_0023BCC0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BBE8__14cUnknown23BB70);
#ifdef SKIP_ASM
void cUnknown23BB70::func_0023BBE8()
{
    Handle = -1;
    MEM_fill(Name, 0, sizeof(Name));
    Mounted = false;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BC28__14cUnknown23BB70PCci);
#ifdef SKIP_ASM
// Mounts the archive if it exists, with the file library's memory flags set for the call.
bool cUnknown23BB70::func_0023BC28(const char* path, int flags)
{
    libc__strcpy_newlib_(Name, path);
    int oldFlags = D_003BB978;
    D_003BB978 = flags;
    Mounted = FILESYS_existssync(Name, 100) != 0;
    if (Mounted) {
        Mounted = FILESYS_addbigsync(Name, flags, 100, &Handle) != 0;
    }
    D_003BB978 = oldFlags;
    return Mounted;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BCC0__14cUnknown23BB70);
#ifdef SKIP_ASM
bool cUnknown23BB70::func_0023BCC0()
{
    bool closed = false;
    if (Mounted) {
        closed = FILESYS_delbigsync(Handle, 100) != 0;
    }
    func_0023BBE8();
    return closed;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", __13cAsyncBigFile);
#ifdef SKIP_ASM
cAsyncBigFile::cAsyncBigFile() : Unknown00(1), Unknown04(0), Unknown0C(false)
{
    if (D_00343A54 == 0) {
        D_00343A50 = func_002CF468();
    }
    D_00343A54++;
    Unknown08 = 0;
    Unknown0C = true;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", _$_13cAsyncBigFile);
#ifdef SKIP_ASM
cAsyncBigFile::~cAsyncBigFile()
{
    if (Unknown00) {
        func_0023BEA0();
    }
    if (--D_00343A54 == 0) {
        func_002CF4B0(D_00343A50);
        D_00343A50 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BE28__Fv);
#ifdef SKIP_ASM
void func_0023BE28()
{
    memset(D_00343A58, 0, sizeof(D_00343A58));
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BE40__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void func_0023BE40(int operation, int status, cAsyncBigFile* file)
{
    file->Unknown00 = 1;
    file->Unknown04 = FILESYS_completeop(operation);
    file->func_0023C088();
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BE88__FiiP13cAsyncBigFile);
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

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BEB0__Fi);
#ifdef SKIP_ASM
void func_0023BEB0(int handle)
{
    func_002CF4D0(D_00343A50);
    void* data = 0;
    int size = 0;
    ASYNCFILE_release(handle, &data, &size);
    func_0023BF18(handle, data, size);
    func_002CF550(D_00343A50);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BF18__FiPvi);
#ifdef SKIP_ASM
// Finishes the request that was loading through handle.
// Retail clears Handle twice too, before and after the other members.
void func_0023BF18(int handle, void* data, int size)
{
    for (int i = 0; i < 100; i++) {
        if (D_00343A58[i].Status == 2 && D_00343A58[i].Handle == handle) {
            D_00343A58[i].Handle = 0;
            D_00343A58[i].Status = 3;
            D_00343A58[i].Size = size;
            D_00343A58[i].Data = static_cast<char*>(data);
            D_00343A58[i].Handle = 0;
            void (*callback)(int, void*) = D_00343A58[i].Callback;
            if (callback) {
                callback(D_00343A58[i].CallbackData, data);
            }
            cAsyncBigFile* owner = D_00343A58[i].Owner;
            if (owner->Unknown0C) {
                owner->Unknown08 = 0;
                owner->func_0023C088();
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C010__13cAsyncBigFilePCci);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023C010(const char* path, int flags)
{
    int handle = ASYNCFILE_load(path, flags);
    ASYNCFILE_setcallback(handle, func_0023BEB0);
    return handle;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C050__13cAsyncBigFileP15tBigFileRequest);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023C050(tBigFileRequest* request)
{
    ASYNCFILE_cancel(request->Handle);
    ASYNCFILE_release(request->Handle, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C088__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023C088()
{
    if (Unknown0C && Unknown08) {
        return;
    }
    if (!Unknown00) {
        return;
    }
    for (int i = 0; i < 100; i++) {
        if (D_00343A58[i].Status == 1 && D_00343A58[i].Owner == this) {
            D_00343A58[i].Handle = 0;
            D_00343A58[i].Status = 2;
            D_00343A58[i].Handle = func_0023C010(D_00343A58[i].Path, D_00343A58[i].Flags);
            if (D_00343A58[i].Status == 3) {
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

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C190__13cAsyncBigFilePcPCc);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023C190(char* dest, const char* path)
{
    if (*path != '|') {
        __builtin_strcpy(dest, "|");
        libc__strcat(dest, path);
    } else {
        libc__strcpy_newlib_(dest, path);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C1D0__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023C1D0()
{
    int count = 0;
    for (int i = 0; i < 100; i++) {
        if (D_00343A58[i].Status != 0 && D_00343A58[i].Status != 3) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C210__13cAsyncBigFilePCciii);
#ifdef SKIP_ASM
// Queues a file, or adds a reference to the request already holding it. Returns the request's index.
// 99.9%, see doc/problematic_functions.md
int cAsyncBigFile::func_0023C210(const char* path, int flags, int callback, int callbackData)
{
    char name[0x80];
    func_0023C190(name, path);
    for (int i = 0; i < 100; i++) {
        if (D_00343A58[i].Status != 0 && libc__strcmp(name, D_00343A58[i].Path) == 0) {
            D_00343A58[i].RefCount++;
            return i;
        }
    }
    int index = -1;
    for (int i = 0; i < 100; i++) {
        if (D_00343A58[i].Status == 0) {
            index = i;
            D_00343A58[i].Callback = reinterpret_cast<void (*)(int, void*)>(callback);
            D_00343A58[i].Owner = this;
            D_00343A58[i].Size = 0;
            D_00343A58[i].Flags = flags;
            D_00343A58[i].CallbackData = callbackData;
            D_00343A58[i].Status = 1;
            D_00343A58[i].Handle = 0;
            D_00343A58[i].Buffer = 0;
            D_00343A58[i].RefCount = 1;
            libc__strcpy_newlib_(D_00343A58[i].Path, name);
            break;
        }
    }
    func_0023C088();
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C370__13cAsyncBigFilei);
#ifdef SKIP_ASM
bool cAsyncBigFile::func_0023C370(int index)
{
    return D_00343A58[index].Status == 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C398__13cAsyncBigFileii);
#ifdef SKIP_ASM
// The request's data, unpacked into a new buffer the first time.
char* cAsyncBigFile::func_0023C398(int index, int flags)
{
    if (!D_00343A58[index].Buffer) {
        char* data;
        int size = REAL__unpacksize_wrapper_(D_00343A58[index].Data);
        if (size) {
            data = new ("ABigFileUnpack", flags) char[size];
            REAL__unpack_wrapper_(D_00343A58[index].Data, data);
        } else {
            size = func_002CD9B0(D_00343A58[index].Data);
            data = new ("ABigFileUnpack", flags) char[size];
            MEM_copy(data, D_00343A58[index].Data, size);
        }
        REAL__MEM_free(D_00343A58[index].Data);
        D_00343A58[index].Data = 0;
        D_00343A58[index].Buffer = data;
    }
    return D_00343A58[index].Buffer;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C5C0__13cAsyncBigFileiiPCc);
#ifdef SKIP_ASM
// The same, handing the buffer over to the caller.
char* cAsyncBigFile::func_0023C5C0(int index, int flags, const char* name)
{
    char* data;
    int size = REAL__unpacksize_wrapper_(D_00343A58[index].Data);
    if (size) {
        data = new (name, flags) char[size];
        REAL__unpack_wrapper_(D_00343A58[index].Data, data);
    } else {
        size = func_002CD9B0(D_00343A58[index].Data);
        data = new (name, flags) char[size];
        MEM_copy(data, D_00343A58[index].Data, size);
    }
    REAL__MEM_free(D_00343A58[index].Data);
    D_00343A58[index].Data = 0;
    D_00343A58[index].Buffer = 0;
    return data;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C7C8__13cAsyncBigFilei);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023C7C8(int index)
{
    int size = REAL__unpacksize_wrapper_(D_00343A58[index].Data);
    if (size == 0) {
        size = func_002CD9B0(D_00343A58[index].Data);
    }
    return size;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C818__13cAsyncBigFileiPv);
#ifdef SKIP_ASM
// Unpacks or copies the request's data into dest and frees it.
void cAsyncBigFile::func_0023C818(int index, void* dest)
{
    if (REAL__unpacksize_wrapper_(D_00343A58[index].Data)) {
        REAL__unpack_wrapper_(D_00343A58[index].Data, dest);
    } else {
        MEM_copy(dest, D_00343A58[index].Data, func_002CD9B0(D_00343A58[index].Data));
    }
    REAL__MEM_free(D_00343A58[index].Data);
    D_00343A58[index].Data = 0;
    D_00343A58[index].Buffer = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C8D0__13cAsyncBigFilei);
#ifdef SKIP_ASM
// Drops a reference; the last one cancels the request and frees its data.
void cAsyncBigFile::func_0023C8D0(int index)
{
    if (--D_00343A58[index].RefCount <= 0) {
        func_002CF4D0(D_00343A50);
        if (D_00343A58[index].Status == 2) {
            func_0023C050(&D_00343A58[index]);
        }
        if (D_00343A58[index].Data) {
            REAL__MEM_free(D_00343A58[index].Data);
        }
        if (D_00343A58[index].Buffer) {
            delete[] D_00343A58[index].Buffer;
        }
        MEM_fill(&D_00343A58[index], 0, sizeof(tBigFileRequest));
        Unknown08 = 0;
        func_002CF550(D_00343A50);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", __14cMemoryBigFile);
#ifdef SKIP_ASM
cMemoryBigFile::cMemoryBigFile()
{
    Data = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", _$_14cMemoryBigFile);
#ifdef SKIP_ASM
cMemoryBigFile::~cMemoryBigFile()
{
    Unknown00 = 0;
    func_0023BEA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C190__14cMemoryBigFilePcPCc);
#ifdef SKIP_ASM
void cMemoryBigFile::func_0023C190(char* dest, const char* path)
{
    if (*path == '|') {
        libc__strcpy_newlib_(dest, path + 1);
    } else {
        libc__strcpy_newlib_(dest, path);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BE90__14cMemoryBigFilePCci);
#ifdef SKIP_ASM
void cMemoryBigFile::func_0023BE90(const char* path, int flags)
{
    Data = REAL__loadfileadr_(path, flags);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BEA0__14cMemoryBigFile);
#ifdef SKIP_ASM
void cMemoryBigFile::func_0023BEA0()
{
    if (Data) {
        REAL__MEM_free(Data);
        Data = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C8D0__14cMemoryBigFilei);
#ifdef SKIP_ASM
void cMemoryBigFile::func_0023C8D0(int index)
{
    if (--D_00343A58[index].RefCount <= 0) {
        if (D_00343A58[index].Buffer) {
            delete[] D_00343A58[index].Buffer;
            D_00343A58[index].Buffer = 0;
        }
        MEM_fill(&D_00343A58[index], 0, sizeof(tBigFileRequest));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C088__14cMemoryBigFile);
#ifdef SKIP_ASM
void cMemoryBigFile::func_0023C088()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C370__14cMemoryBigFilei);
#ifdef SKIP_ASM
bool cMemoryBigFile::func_0023C370(int index)
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C398__14cMemoryBigFileii);
#ifdef SKIP_ASM
char* cMemoryBigFile::func_0023C398(int index, int flags)
{
    if (!D_00343A58[index].Buffer) {
        char* data;
        int size = 0;
        int offset = 0;
        BIG_locateentry(Data, D_00343A58[index].Path, 0, &offset, &size);
        D_00343A58[index].Data = offset + static_cast<char*>(Data);
        int unpackedSize = REAL__unpacksize_wrapper_(D_00343A58[index].Data);
        if (unpackedSize) {
            data = new ("ABigFileUnpack", flags) char[unpackedSize];
            REAL__unpack_wrapper_(D_00343A58[index].Data, data);
        } else {
            data = new ("ABigFileUnpack", flags) char[size];
            MEM_copy(data, D_00343A58[index].Data, size);
        }
        D_00343A58[index].Data = 0;
        D_00343A58[index].Buffer = data;
    }
    return D_00343A58[index].Buffer;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C5C0__14cMemoryBigFileiiPCc);
#ifdef SKIP_ASM
char* cMemoryBigFile::func_0023C5C0(int index, int flags, const char* name)
{
    char* data = 0;
    if (!D_00343A58[index].Buffer) {
        int size = 0;
        int offset = 0;
        BIG_locateentry(Data, D_00343A58[index].Path, 0, &offset, &size);
        D_00343A58[index].Data = offset + static_cast<char*>(Data);
        int unpackedSize = REAL__unpacksize_wrapper_(D_00343A58[index].Data);
        if (unpackedSize) {
            data = new ("ABigFileUnpack", flags) char[unpackedSize];
            REAL__unpack_wrapper_(D_00343A58[index].Data, data);
        } else {
            data = new ("ABigFileUnpack", flags) char[size];
            MEM_copy(data, D_00343A58[index].Data, size);
        }
        D_00343A58[index].Data = 0;
        D_00343A58[index].Buffer = 0;
    }
    return data;
}
#endif

INCLUDE_RODATA("_Unknown/tu_0023B520", D_003A40F8);

INCLUDE_RODATA("_Unknown/tu_0023B520", D_003A4108);

INCLUDE_RODATA("_Unknown/tu_0023B520", D_003A4110);

INCLUDE_RODATA("_Unknown/tu_0023B520", _vt$14cMemoryBigFile);

INCLUDE_RODATA("_Unknown/tu_0023B520", _vt$13cAsyncBigFile);

INCLUDE_ASM("_Unknown/tu_0023B520", __tf14cMemoryBigFile);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D040__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D040()
{
    Unknown0C = true;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D050__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D050()
{
    Unknown0C = false;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D058__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023D058()
{
    return Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D060__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D060()
{
    Unknown08 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D070__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D070()
{
    Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D078__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023D078()
{
    return Unknown08;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D080__13cAsyncBigFile);
#ifdef SKIP_ASM
int cAsyncBigFile::func_0023D080()
{
    return Unknown00;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", __tf13cAsyncBigFile);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D0C8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_0023D0C8(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D108__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_0023D108(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
int D_00343A50 = 0;
int D_00343A54 = 0;
tBigFileRequest D_00343A58[100] = { { 0 } };
