#include "common.h"
#include "filesys_internal.h"
#include "string.h"

#ifdef SKIP_ASM
// The host read FILEDEV_readreq queues for FILEDEV_readexec (SSX 3's gReadRequest).
struct FILEDEV_READREQ {
    /* 0x00 */ int Unknown00; // 1 while a read is pending
    /* 0x04 */ int fd;
    /* 0x08 */ void* data;
    /* 0x0C */ int offset;
    /* 0x10 */ int size;
};
// volatile, as SSX 3 declares it: a completion callback that starts the next command can queue a request from the disc
// reader thread. FILEDEV_readexec's asm reads fd, offset and size again with no call in between; for the other two
// members only the order of the accesses shows it.
extern volatile FILEDEV_READREQ gReadRequest;
extern int currentfilesystem;         // the file system in use: 1 the disc, 2 the host (SSX 3's currentfilesystem)
extern int availablefilesystems;         // the ones that can be used: bit 0 the disc, bit 1 the host (availablefilesystems)
extern const char* REAL_filedevice; // the host prefix (REAL_filedevice)
extern const char* CDdevicename; // the disc prefix (CDdevicename)
// Descriptive name: SSX 3 (descriptive): hostreadfd at 0x00450C40.
extern int hostreadfd;         // the host file FILEDEV_readexec last read (hostreadfd)
// Descriptive name: SSX 3 (descriptive): hostreadpos at 0x00450C4C.
extern int hostreadpos;         // and where its read position is (hostreadpos)
extern char currentdirectory[];      // the current directory (currentdirectory)

int func_002FD478(const char* a, const char* b, int length); // strncmp

int FILEDEV_readexec(void);
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_init__Fii);
#ifdef SKIP_ASM
// Starts the read task and picks the device: the host always, the disc too (and first) when names is nonzero.
void FILEDEV_init(int handles, int names)
{
    availablefilesystems = 0;
    SYNCTASK_add(FILEDEV_readexec, 0, 0);
    availablefilesystems |= 2;
    if (names != 0) {
        availablefilesystems |= 1;
        currentfilesystem = 1;
    } else {
        currentfilesystem = 2;
    }
}
#endif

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

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_resolvename__FPCcPcPi);
#ifdef SKIP_ASM
// Turns a file name into a device path and says which device it is on, 1 disc or 2 host. A name with a ':' must start
// with the disc or the host prefix (dropped); any other prefix is refused (empty out) if the disc is the default, or
// unless its third character is the ':'. Host paths get the host prefix back in front, a name that doesn't start with a
// slash or '~' gets the current directory in front, and backslashes become slashes. A refused name returns before kind is
// written.
void FILEDEV_resolvename(const char* path, char* out, int* kind)
{
    int device;
    out[0] = 0;
    device = currentfilesystem;
    if (func_002FCE78(path, ':') != 0) {
        int length = func_002FD260(REAL_filedevice);
        if (func_002FD478(path, CDdevicename, 3) == 0) {
            device = 1;
            path += 3;
        } else if (func_002FD478(path, REAL_filedevice, length) == 0) {
            path += length;
            device = 2;
        } else {
            if (currentfilesystem == 1) {
                return;
            }
            if (path[2] != ':') {
                return;
            }
        }
    }
    if (device == 2) {
        libc__strcat(out, REAL_filedevice);
    }
    if (path[0] != '\\' && path[0] != '/' && path[0] != '~') {
        libc__strcat(out, currentdirectory);
    }
    libc__strcat(out, path);
    for (; *out != 0; out++) {
        if (*out == '\\') {
            *out = '/';
        }
    }
    if (kind != 0) {
        *kind = device;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_open__FPCcUiPi);
#ifdef SKIP_ASM
// Opens a file on the disc or the host. The handle gets the device in its top byte. On the host, mode 1 reads and
// 0, 2 and 6 write (the three sceOpen flag sets differ in the create, truncate and append bits). Returns 1 on success.
int FILEDEV_open(const char* path, unsigned int mode, int* handle)
{
    char name[0x100];
    int device;
    int flags;

    FILEDEV_resolvename(path, name, &device);
    if (device == 1) {
        if (CDVD_findfile(name, mode, handle) == 0) {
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
#ifdef SKIP_ASM
// Closes a device file; the top byte of handle is the device (2 for the host, the only one that needs closing here).
int FILEDEV_close(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;

    if (device == 2) {
        sceClose(fd);
        if (hostreadfd == fd) {
            hostreadfd = -1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_readreq__FiPvii);
#ifdef SKIP_ASM
// Starts a read of size bytes at offset (SSX 3's FILEDEV_readreq): at once on the disc (device 1, the fd's top byte),
// else queued for the sync task. Returns 0 when a host read is already pending.
int FILEDEV_readreq(int fd, void* data, int offset, int size)
{
    int device = fd >> 24;
    int handle = fd & 0xFFFFFF;

    if (device == 1) {
        return CDVD_readstep(handle, data, offset, size);
    }
    if (device == 2 && gReadRequest.Unknown00 == 0) {
        gReadRequest.Unknown00 = 1;
        gReadRequest.fd = handle;
        gReadRequest.data = data;
        gReadRequest.offset = offset;
        gReadRequest.size = size;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_readexec__Fv);
#ifdef SKIP_ASM
// The synchronous task: does the host read FILEDEV_readreq queued. Seeks unless the file is already there, reads,
// remembers where the file now is and finishes the running file operation with whether everything was read. Returns 0.
int FILEDEV_readexec(void)
{
    if (gReadRequest.Unknown00 != 0) {
        if (hostreadfd != gReadRequest.fd || hostreadpos != gReadRequest.offset) {
            sceLseek(gReadRequest.fd, gReadRequest.offset, 0);
        }
        {
            int ok = func_0030AE30(gReadRequest.fd, gReadRequest.data, gReadRequest.size) == gReadRequest.size;
            hostreadfd = gReadRequest.fd;
            hostreadpos = gReadRequest.offset + gReadRequest.size;
            gReadRequest.Unknown00 = 0;
            iFILESYS_CommandCompleteCallback(ok);
        }
    }
    return 0;
}
#endif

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

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_getsize__Fi);
#ifdef SKIP_ASM
// The size of a device file (SSX 3's FILEDEV_getsize).
int FILEDEV_getsize(int handle)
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
