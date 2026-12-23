#include "common.h"
#include "filesys_internal.h"

#ifdef SKIP_ASM
// The host read func_002CC600 queues for FILEDEV_readexec (SSX 3's gReadRequest).
struct FILEDEV_READREQ {
    /* 0x00 */ int Unknown00; // 1 while a read is pending
    /* 0x04 */ int fd;
    /* 0x08 */ void* data;
    /* 0x0C */ int offset;
    /* 0x10 */ int size;
};
extern FILEDEV_READREQ D_004039E8;
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_init__Fii);

INCLUDE_ASM("realcore/file/ps2/filedev", func_002CC328);
#ifdef SKIP_ASM
void func_002CC328(const char* path)
{
    FILESYS_setcurrentpath(path);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", func_002CC348);
#ifdef SKIP_ASM
void func_002CC348(char* dest)
{
    FILESYS_getcurrentpath(dest);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", func_002CC368);

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_open__FPCcUiPi);
#ifdef SKIP_ASM
// Opens a file on the disc or the host. The handle gets the device in its top byte. On the host, mode 1 reads and
// 0, 2 and 6 write (the three sceOpen flag sets differ in the create, truncate and append bits). Returns 1 on success.
int FILEDEV_open(const char* path, unsigned int mode, int* handle)
{
    char name[0x100];
    int device;
    int flags;

    func_002CC368(path, name, &device);
    if (device == 1) {
        if (func_002C9CC0(name, mode, handle) == 0) {
            return 0;
        }
        *handle |= 0x1000000;
        return 1;
    }
    if (device != 2) {
        return 0;
    }
    switch (mode & 7) {
    case 1:
        flags = 1;
        break;
    case 0:
        flags = 0x103;
        break;
    case 2:
        flags = 0x203;
        break;
    case 6:
        flags = 0x603;
        break;
    default:
        *handle = -1;
        return 0;
    }
    *handle = sceOpen(name, flags);
    if (*handle < 0) {
        *handle = 0;
        return 0;
    }
    *handle |= device << 24;
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_close__Fi);

INCLUDE_ASM("realcore/file/ps2/filedev", func_002CC600);
#ifdef SKIP_ASM
// Partial, see doc/problematic_functions.md.
// Starts a read of size bytes at offset (SSX 3's FILEDEV_readreq): at once on the disc (device 1, the fd's top byte),
// else queued for the sync task. Returns 0 when a host read is already pending.
int func_002CC600(int fd, void* data, int offset, int size)
{
    int handle = fd & 0xFFFFFF;
    int device = fd >> 24;

    if (device == 1) {
        return CDVD_readstep(handle, data, offset, size);
    }
    if (device == 2 && D_004039E8.Unknown00 == 0) {
        D_004039E8.Unknown00 = 1;
        D_004039E8.fd = handle;
        D_004039E8.data = data;
        D_004039E8.offset = offset;
        D_004039E8.size = size;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_readexec__Fv);

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_write__FiPvii);
#ifdef SKIP_ASM
// Writes size bytes of data at offset in the device file fd, then finishes the running file operation. Returns 0.
int FILEDEV_write(int fd, void* data, int offset, int size)
{
    fd &= 0xFFFFFF;
    sceLseek(fd, offset, 0);
    sceWrite(fd, data, size);
    iFILESYS_CommandCompleteCallback(1);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", func_002CC7A0);
#ifdef SKIP_ASM
// The size of a device file (SSX 3's FILEDEV_getsize).
int func_002CC7A0(int handle)
{
    int device = handle >> 24;
    int size = 0;

    handle &= 0xFFFFFF;
    if (device == 1) {
        size = CDVD_getentry(handle, 0, 0);
    } else if (device == 2) {
        size = sceLseek(handle, 0, 2);
    }
    return size;
}
#endif
