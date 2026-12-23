#include "common.h"
#include "filesys_internal.h"
#include "eeasm.h"
#include "string.h"

#ifdef SKIP_ASM
extern void* (*D_003BB958)(const char* name, int size, int flags); // the file library's allocator
extern int (*D_003BB95C)(void* block);                              // and its free

// Writes back and invalidates the whole data cache: 64 sets of two 0x40-byte lines (cache operation 0x14).
// Descriptive name: both loaders below have this loop.
static inline void flushDataCache()
{
    int line;
    for (line = 0; line < 0x1000; line += 0x40) {
        EE_SYNC();
        EE_CACHE(0x14, 0, line);
        EE_SYNC();
        EE_CACHE(0x14, 1, line);
        EE_SYNC();
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpackz);
#ifdef SKIP_ASM
// Partial (96.2%, SN compiler): only the cache loop differs; retail's is hand-written, with
// $8 and $9 and two nops at its end.
// Loads a packed file and unpacks it into a new buffer. A file that isn't packed comes back as loaded.
void* FILE_loadpackz(const char* name, int memFlags)
{
    int size;
    void* file = FILE_loadsizez(name, &size, memFlags);
    void* packed;
    void* result;
    int unpackedSize;
    if (file == 0) {
        return 0;
    }
    unpackedSize = REAL__unpacksize(file);
    if (size == 0 || unpackedSize == 0) {
        return file;
    }
    packed = D_003BB958(name, size, memFlags ^ 0x10);
    if (packed == 0) {
        D_003BB95C(file);
        return 0;
    }
    MEM_copy(packed, file, size);
    D_003BB95C(file);
    result = D_003BB958(name, unpackedSize, memFlags);
    if (result != 0 && REAL__unpack(packed, result) == 0) {
        D_003BB95C(result);
        result = 0;
    }
    D_003BB95C(packed);
    flushDataCache();
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpack);
#ifdef SKIP_ASM
void* FILE_loadpack(const char* name, int memFlags)
{
    return FILE_loadpackz(name, memFlags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpackatz);
#ifdef SKIP_ASM
// Partial (94.9%, SN compiler): only the cache loop differs; retail's is hand-written, with
// $8 and $9 and two nops at its end.
// Loads a file, unpacking it if it is packed, into the caller's buffer (at most size bytes when size is positive).
// Returns the number of bytes copied.
int FILE_loadpackatz(const char* name, void* buffer, int size)
{
    int fileSize;
    void* file = FILE_loadsizez(name, &fileSize, 0x10);
    int unpackedSize;
    void* unpacked;
    if (file == 0) {
        return 0;
    }
    unpackedSize = REAL__unpacksize(file);
    if (fileSize > 0 && unpackedSize > 0) {
        unpacked = D_003BB958(name, unpackedSize, 0x10);
        if (unpacked != 0 && REAL__unpack(file, unpacked) == 0) {
            D_003BB95C(unpacked);
            unpacked = 0;
        }
        D_003BB95C(file);
        if (unpacked == 0) {
            return 0;
        }
        fileSize = unpackedSize;
        file = unpacked;
    }
    if (size > 0 && size < fileSize) {
        fileSize = size;
    }
    MEM_copy(buffer, file, fileSize);
    D_003BB95C(file);
    flushDataCache();
    return fileSize;
}
#endif

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpackat);
#ifdef SKIP_ASM
// SSX 3's FILE_loadpackat.
int FILE_loadpackat(const char* path, void* dest, int size)
{
    return FILE_loadpackatz(path, dest, size);
}
#endif
