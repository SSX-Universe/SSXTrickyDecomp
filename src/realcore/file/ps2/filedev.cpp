#include "common.h"
#include "filevars.h"
#include "filesys_internal.h"
#include "string.h"
#include "filesys_state.h"

#ifdef SKIP_ASM
// The host read FILEDEV_readreq queues for FILEDEV_readexec.
struct FILEDEV_READREQ {
    /* 0x00 */ int pending;
    /* 0x04 */ int fd;
    /* 0x08 */ void* data;
    /* 0x0C */ int offset;
    /* 0x10 */ int size;
};
// volatile, as SSX 3 declares it: a completion callback that starts the next command can queue a request from the disc
// reader thread. FILEDEV_readexec's asm reads fd, offset and size again with no call in between; for the other two
// members only the order of the accesses shows it.
static volatile FILEDEV_READREQ gReadRequest;

const char* CDdevicename = "cd:"; // the disc prefix
// Descriptive names.
int hostreadfd = -1; // the host file FILEDEV_readexec last read
int hostreadpos = 0; // and where its read position is

int FILEDEV_readexec(void);
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_init__Fii);
#ifdef SKIP_ASM
// Starts the read task and picks the device: the host always, the disc too (and first) when names is nonzero.
void FILEDEV_init(int handles, int names)
{
    availablefilesystems = 0;
    SYNCTASK_add(FILEDEV_readexec, 0, 0);
    availablefilesystems |= FILESYSTEM_HOST;
    if (names != 0) {
        availablefilesystems |= FILESYSTEM_DISC;
        currentfilesystem = FILESYSTEM_DISC;
    } else {
        currentfilesystem = FILESYSTEM_HOST;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_setcurrentpath);
#ifdef SKIP_ASM
void FILEDEV_setcurrentpath(const char* path)
{
    FILESYS_setcurrentpath(path);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_getcurrentpath);
#ifdef SKIP_ASM
void FILEDEV_getcurrentpath(char* dest)
{
    FILESYS_getcurrentpath(dest);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_resolvename__FPCcPcPi);
#ifdef SKIP_ASM
// Turns a file name into a device path and says which device it is on. A name with a ':' must start with the disc or
// the host prefix (dropped); any other prefix is refused (empty out) if the disc is the default, or unless its third
// character is the ':'. Host paths get the host prefix back in front, a name that doesn't start with a
// slash or '~' gets the current directory in front, and backslashes become slashes. A refused name returns before kind is
// written.
void FILEDEV_resolvename(const char* path, char* out, int* kind)
{
    int device;
    out[0] = 0;
    device = currentfilesystem;
    if (libc__strchr(path, ':') != 0) {
        int length = func_002FD260(REAL_filedevice);
        if (libc__strncmp(path, CDdevicename, 3) == 0) {
            device = FILESYSTEM_DISC;
            path += 3;
        } else if (libc__strncmp(path, REAL_filedevice, length) == 0) {
            path += length;
            device = FILESYSTEM_HOST;
        } else {
            if (currentfilesystem == FILESYSTEM_DISC) {
                return;
            }
            if (path[2] != ':') {
                return;
            }
        }
    }
    if (device == FILESYSTEM_HOST) {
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
// 0, 2 and 6 write: 0 appends, 2 makes the file if it isn't there, 6 starts it anew. Returns 1 on success.
int FILEDEV_open(const char* path, unsigned int mode, int* handle)
{
    char name[FILE_MAXNAME];
    int device;
    int flags;

    FILEDEV_resolvename(path, name, &device);
    if (device == FILESYSTEM_DISC) {
        if (CDVD_findfile(name, mode, handle) == 0) {
            return 0;
        }
        *handle |= FILESYSTEM_DISC << 24;
        return 1;
    }
    if (device != FILESYSTEM_HOST) {
        return 0;
    }
    switch (mode & 7) {
    case 1:
        flags = SCE_RDONLY;
        break;
    case 0:
        flags = SCE_RDWR | SCE_APPEND;
        break;
    case 2:
        flags = SCE_RDWR | SCE_CREAT;
        break;
    case 6:
        flags = SCE_RDWR | SCE_CREAT | SCE_TRUNC;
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
// Closes a device file; the top byte of handle is the device. Only a host file has to be closed.
int FILEDEV_close(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;

    if (device == FILESYSTEM_HOST) {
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
// Starts a read of size bytes at offset: at once on the disc, else queued for the sync task. Returns 0 when
// a host read is already pending.
int FILEDEV_readreq(int fd, void* data, int offset, int size)
{
    int device = fd >> 24;
    int handle = fd & 0xFFFFFF;

    if (device == FILESYSTEM_DISC) {
        return CDVD_readstep(handle, data, offset, size);
    }
    if (device == FILESYSTEM_HOST && gReadRequest.pending == 0) {
        gReadRequest.pending = 1;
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
    if (gReadRequest.pending != 0) {
        if (hostreadfd != gReadRequest.fd || hostreadpos != gReadRequest.offset) {
            sceLseek(gReadRequest.fd, gReadRequest.offset, SCE_SEEK_SET);
        }
        {
            int ok = sceRead(gReadRequest.fd, gReadRequest.data, gReadRequest.size) == gReadRequest.size;
            hostreadfd = gReadRequest.fd;
            hostreadpos = gReadRequest.offset + gReadRequest.size;
            gReadRequest.pending = 0;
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
    sceLseek(fd, offset, SCE_SEEK_SET);
    sceWrite(fd, data, size);
    iFILESYS_CommandCompleteCallback(1);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_getsize__Fi);
#ifdef SKIP_ASM
// The size of a device file.
int FILEDEV_getsize(int handle)
{
    int device = handle >> 24;
    int size = 0;

    handle &= 0xFFFFFF;
    if (device == FILESYSTEM_DISC) {
        size = CDVD_getentry(handle, 0, 0);
    } else if (device == FILESYSTEM_HOST) {
        size = sceLseek(handle, 0, SCE_SEEK_END);
    }
    return size;
}
#endif
