#include "common.h"
#include "ai/ai.h"
#ifdef SKIP_ASM
#include "main/loadmodules.h"
#include "filesys.h"
#include "realmem.h"
#include "realthread.h"
#include "string.h"

// descriptive name
struct tBigFileRequest {
    /* 0x00 */ cAsyncBigFile* Owner;
    /* 0x04 */ char Unknown04[8];
    /* 0x0C */ int Status;
    /* 0x10 */ int Flags;
    /* 0x14 */ char Unknown14[4];
    /* 0x18 */ int Handle;
    /* 0x1C */ void* Data;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ char Path[0x5C - 0x24];
};

extern int D_00343A50;
extern int D_00343A54;
extern tBigFileRequest D_00343A58[100];

class cMemoryBigFile : public cAsyncBigFile {
public:
    cMemoryBigFile();
    virtual ~cMemoryBigFile();
    virtual void func_0023BE90(const char* path, int flags);
    virtual void func_0023BEA0();
    virtual void func_0023C190(char* dest, const char* path);
    virtual bool func_0023C370(int index);

    /* 0x14 */ void* Data;
};

void func_0023BEB0(int handle);
void func_0023BF18(int handle, void* data, int result);
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B520);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B548);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B588);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B5B8);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B5F8);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B6B0);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023B6E8__FRC8t3VectorT0RC8t4Vectorf);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BAB0);

INCLUDE_ASM("_Unknown/tu_0023B520", __14cUnknown23BB70);

INCLUDE_ASM("_Unknown/tu_0023B520", _$_14cUnknown23BB70);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BBE8);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BC28__14cUnknown23BB70PCci);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BCC0__14cUnknown23BB70);

INCLUDE_ASM("_Unknown/tu_0023B520", __13cAsyncBigFile);
#ifdef SKIP_ASM
// 71.0%, see doc/problematic_functions.md
cAsyncBigFile::cAsyncBigFile() : Unknown00(1), Unknown04(0), Unknown0C(0)
{
    if (D_00343A54 == 0) {
        D_00343A50 = func_002CF468();
    }
    D_00343A54++;
    Unknown08 = 0;
    Unknown0C = 1;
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
    libc__unoptimized_memset(D_00343A58, 0, sizeof(D_00343A58));
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BE40__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void func_0023BE40(int operation, int status, cAsyncBigFile* file)
{
    file->Unknown00 = 1;
    file->Unknown04 = func_002CA6F8(operation);
    file->func_0023C088();
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023BE88__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void func_0023BE88(int operation, int status, cAsyncBigFile* file)
{
    file->Unknown00 = 0;
    func_002CA6F8(operation);
}
#endif

void cAsyncBigFile::func_0023BE90(const char* path, int flags)
{
}

void cAsyncBigFile::func_0023BE98()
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

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C370__13cAsyncBigFilei);
#ifdef SKIP_ASM
bool cAsyncBigFile::func_0023C370(int index)
{
    return D_00343A58[index].Status == 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C398);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C5C0);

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

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C8D0__13cAsyncBigFilei);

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

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023CAD8);

void func_0023CB70()
{
}

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023C370__14cMemoryBigFilei);
#ifdef SKIP_ASM
bool cMemoryBigFile::func_0023C370(int index)
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023CB80);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023CDB8);

INCLUDE_ASM("_Unknown/tu_0023B520", __tf14cMemoryBigFile);

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D040__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D040()
{
    Unknown0C = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023B520", func_0023D050__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_0023D050()
{
    Unknown0C = 0;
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
