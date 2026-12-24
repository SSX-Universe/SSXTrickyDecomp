#include "common.h"

#include "filesys_state.h"

#ifdef SKIP_ASM
#include "cdvd_internal.h"
#include "filesys_internal.h"
#include "realthread.h"
#include "string.h"

const char* hostroot = "cd:"; // the disc prefix, in spite of the name

#define BIGHEADERSIZE 0x800 // what is read of a big file first; descriptive name

// Where to look for a file (type in the two functions that do it). Descriptive names.
#define LOOKIN_DEVICE 1
#define LOOKIN_ALLBIGS 2
#define LOOKIN_ONEBIG 4 // the name says which
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);
#ifdef SKIP_ASM
// Allocates the file system's memory and sets it up. Returns 0 if it was already set up.
int FILESYS_init(int handles, int names, int ops)
{
    if (gFileDevice.maxfileops == 0) {
        return FILESYS_initadr(handles, names, ops,
                               gFileAlloc("File Sys", FILESYS_overhead(handles, names, ops), MEMF_FROMTOP));
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);
#ifdef SKIP_ASM
// Sets up the file system in buffer (FILESYS_overhead bytes) for the given numbers of open files, file names and
// operations (0 picks 16, 1000 and 32). Returns 1, or 0 if it was already set up.
int FILESYS_initadr(int handles, int names, int ops, void* buffer)
{
    int files;
    if (handles == 0) {
        handles = 16;
    }
    if (names == 0) {
        names = 1000;
    }
    if (ops == 0) {
        ops = 32;
    }
    if (gFileDevice.maxfileops == 0) {
        gFileDevice.maxfileops = ops;
        gFileDevice.minpriority = 255;
        gFileDevice.maxopen = handles;
        MUTEX_create(&gFileDevice.mutex);
        gFileDevice.oplist = static_cast<FILEOPERATION_def*>(buffer);
        MEM_fill(gFileDevice.oplist, 0, FILESYS_overhead(handles, names, ops));
        gFileDevice.handlelist = reinterpret_cast<char*>(gFileDevice.oplist + gFileDevice.maxfileops);
        if (cdoptions.MediaMode != 0) {
            files = CDVD_init(names, gFileDevice.handlelist + gFileDevice.maxopen * sizeof(HANDLE_def),
                              iFILESYS_CommandCompleteCallback);
        } else {
            files = 0;
        }
        FILEDEV_init(handles, files);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_overhead);
#ifdef SKIP_ASM
int FILESYS_overhead(int handles, int names, int ops)
{
    if (handles == 0) {
        handles = 16;
    }
    if (names == 0) {
        names = 1000;
    }
    if (ops == 0) {
        ops = 32;
    }
    return ops * sizeof(FILEOPERATION_def) + handles * sizeof(HANDLE_def) + names * CDENTRYSIZE(cdoptions.NameLength) + 64;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);
#ifdef SKIP_ASM
int FILESYS_opstatus(int op)
{
    OP_def* id = reinterpret_cast<OP_def*>(&op);
    if (id->sep.count != gFileDevice.oplist[id->sep.index].op.sep.count) {
        return FOPSTATUS_INVALID;
    }
    return gFileDevice.oplist[id->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_operror);
#ifdef SKIP_ASM
int FILESYS_operror(int op)
{
    return gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opuserdata);
#ifdef SKIP_ASM
void* FILESYS_opuserdata(int op)
{
    return gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);
#ifdef SKIP_ASM
// Sets the function called when an operation finishes; calls it at once if the operation has already finished.
void FILESYS_callbackop(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index];
    fop->callback = callback;
    if (fop->status != FOPSTATUS_PENDING) {
        callback(op, fop->status, fop->userdata);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);
#ifdef SKIP_ASM
// Changes an operation's priority. A queued operation that hasn't started is moved to its new place in the queue
// (kept in priority order, lowest value first).
void FILESYS_priorityop(int op, int priority)
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index];
    FILEOPERATION_def* prev;
    FILEOPERATION_def* cur;
    int old;
    if (!OPVALID(op)) {
        return;
    }
    MUTEX_lock(&gFileDevice.mutex);
    old = fop->priority;
    fop->priority = priority;
    if (gFileDevice.numopsqueued >= 2 && fop != gFileDevice.exec && fop->status == FOPSTATUS_PENDING && old != priority) {
        prev = 0;
        for (cur = gFileDevice.opqhead; cur != 0 && cur != fop; cur = cur->next) {
            prev = cur;
        }
        if (prev != 0) {
            prev->next = fop->next;
        } else {
            gFileDevice.opqhead = fop->next;
        }
        prev = 0;
        for (fop->next = gFileDevice.opqhead; fop->next != 0 && fop->priority >= fop->next->priority;
             fop->next = prev->next) {
            prev = fop->next;
        }
        if (prev != 0) {
            prev->next = fop;
        } else {
            gFileDevice.opqhead = fop;
        }
    }
    MUTEX_unlock(&gFileDevice.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);
#ifdef SKIP_ASM
// Marks a live operation cancelled (closes and big-file removals can't be cancelled).
void FILESYS_cancelop(int op)
{
    if (OPVALID(op)) {
        switch (reinterpret_cast<OP_def*>(&op)->sep.type) {
        case FOPTYPE_close:
        case FOPTYPE_delbig:
            break;
        default:
            gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index].cancelled = 1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);
#ifdef SKIP_ASM
// Waits for an operation to finish, running the synchronous tasks meanwhile.
// Returns its status, or FOPSTATUS_INVALID if op is not (or stops being) a live operation.
int FILESYS_waitop(int op)
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index];
    if (!OPVALID(op)) {
        return FOPSTATUS_INVALID;
    }
    if (fop->status == FOPSTATUS_PENDING) {
        do {
            SYNCTASK_run(0);
            if (!OPVALID(op)) {
                return FOPSTATUS_INVALID;
            }
        } while (fop->status == FOPSTATUS_PENDING);
    }
    return fop->status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);
#ifdef SKIP_ASM
// Finishes an operation and returns its result: the handle for an open or addbig, the byte count for a read or
// write, the value for a size or exist, else the status. A failed open or addbig frees its handle.
int FILESYS_completeop(int op)
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index];
    int result = 0;
    switch (fop->status) {
    case FOPSTATUS_PENDING:
        break;
    case FOPSTATUS_DONE:
        switch (fop->op.sep.type) {
        case FOPTYPE_open:
        case FOPTYPE_addbig:
            result = reinterpret_cast<int>(fop->handle);
            break;
        case FOPTYPE_close:
        case FOPTYPE_null:
        case FOPTYPE_delbig:
            result = fop->status;
            break;
        case FOPTYPE_size:
        case FOPTYPE_exist:
            result = fop->value;
            break;
        case FOPTYPE_read:
        case FOPTYPE_write:
            result = fop->amount;
            break;
        }
        break;
    case FOPSTATUS_CANCELLED:
    case FOPSTATUS_FAILED:
        switch (fop->op.sep.type) {
        case FOPTYPE_open:
        case FOPTYPE_addbig:
            freehandle(fop->handle);
            break;
        }
        break;
    }
    freeop(fop);
    return result;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_exists);
#ifdef SKIP_ASM
// Queues a check that name exists.
int FILESYS_exists(const char* name, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_exist;
    fop->userdata = userdata;
    fop->value = 1;
    fop->priority = priority;
    fop->handle = reservehandle();
    if (fop->handle == 0) {
        fop->error = FOPERROR_NOHANDLES;
        iFILE_perror(fop);
    }
    strncpy(fop->handle->name, name, FILE_MAXNAME);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_open);
#ifdef SKIP_ASM
// Queues an open of name. mode goes in the operation's value (bit 0: also look in the added big files).
int FILESYS_open(const char* name, int mode, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_open;
    fop->userdata = userdata;
    fop->value = mode;
    fop->priority = priority;
    fop->handle = reservehandle();
    if (fop->handle == 0) {
        fop->error = FOPERROR_NOHANDLES;
        iFILE_perror(fop);
    }
    strncpy(fop->handle->name, name, FILE_MAXNAME);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);
#ifdef SKIP_ASM
// Queues a close. Closing an added big file's own handle fails (FILESYS_delbig closes it).
int FILESYS_close(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    FILEBIG_def* big = gFileDevice.bigfilelist;
    fop->op.sep.type = FOPTYPE_close;
    fop->priority = priority;
    fop->userdata = userdata;
    fop->handle = reinterpret_cast<HANDLE_def*>(handle);
    while (big != 0) {
        if (big->handle == reinterpret_cast<HANDLE_def*>(handle)) {
            fop->error = FOPERROR_CLOSEBIG;
            iFILE_perror(fop);
            break;
        }
        big = big->next;
    }
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);
#ifdef SKIP_ASM
// Queues a read of size bytes at offset, cut short at the end of the file.
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_read;
    fop->userdata = userdata;
    fop->priority = priority;
    if (handle == 0) {
        fop->error = FOPERROR_NOHANDLE;
        iFILE_perror(fop);
    }
    fop->handle = reinterpret_cast<HANDLE_def*>(handle);
    if (fop->handle->length < offset + size) {
        size = fop->handle->length - offset;
    }
    fop->amount = size;
    fop->data = data;
    fop->value = offset;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);
#ifdef SKIP_ASM
// Queues a write of size bytes at offset.
int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_write;
    fop->userdata = userdata;
    if (handle == 0) {
        fop->error = FOPERROR_NOHANDLE;
        iFILE_perror(fop);
    }
    fop->handle = reinterpret_cast<HANDLE_def*>(handle);
    fop->priority = priority;
    fop->amount = size;
    fop->value = offset;
    fop->data = data;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_size);
#ifdef SKIP_ASM
// Finds an open file's size. Nothing is queued: the operation finishes at once with the length as its value.
int FILESYS_size(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_size;
    fop->userdata = userdata;
    fop->priority = priority;
    if (handle != 0) {
        fop->value = reinterpret_cast<HANDLE_def*>(handle)->length;
        fop->status = FOPSTATUS_DONE;
    } else {
        fop->error = FOPERROR_NOHANDLE;
        iFILE_perror(fop);
    }
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_null);
#ifdef SKIP_ASM
// Queues an operation that does nothing (FOPTYPE_null); handle is not used.
int FILESYS_null(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->userdata = userdata;
    fop->priority = priority;
    fop->op.sep.type = FOPTYPE_null;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigreadcallback);
#ifdef SKIP_ASM
// The read of a big file's header finished. A header longer than what was read is read again in full; else the big
// file joins the list and the addbig operation runs.
void iFILE_addbigreadcallback(int op, int result, void* userdata)
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index];
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    int priority = fop->priority;
    int size;

    big->fop->handle = big->handle = fop->handle;
    FILESYS_completeop(op);
    if (!BIG_typeofheader(big->header)) {
        gFileFree(big->header);
    }
    size = BIG_sizeofheader(big->header);
    if (size > big->headersize) {
        gFileFree(big->header);
        big->headersize = size;
        big->header = gFileAlloc("bigfile buf", size, mb_default);
        op = FILESYS_read(reinterpret_cast<int>(big->handle), 0, big->header, size, priority, big);
        FILESYS_callbackop(op, iFILE_addbigreadcallback);
    } else {
        big->next = gFileDevice.bigfilelist;
        gFileDevice.bigfilelist = big;
        iFILESYS_ExecCommand(big->fop);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigopencallback);
#ifdef SKIP_ASM
// The open of a big file finished: reads its header, or fails the addbig operation.
void iFILE_addbigopencallback(int op, int result, void* userdata)
{
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    int priority = gFileDevice.oplist[reinterpret_cast<OP_def*>(&op)->sep.index].priority;
    int handle = FILESYS_completeop(op);

    if (result != FOPSTATUS_DONE) {
        big->fop->error = FOPERROR_BIGNOTFOUND;
        iFILESYS_ExecCommand(big->fop);
    } else {
        op = FILESYS_read(handle, 0, big->header, BIGHEADERSIZE, priority, big);
        FILESYS_callbackop(op, iFILE_addbigreadcallback);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_addbig);
#ifdef SKIP_ASM
// Queues adding a big file. A name already added reuses its handle. Returns the operation (for a name already
// added, retail returns the operation's address instead).
int FILESYS_addbig(const char* name, int memFlags, int priority, void* userdata)
{
    FILEBIG_def* big = gFileDevice.bigfilelist;
    FILEOPERATION_def* fop = reserveop();

    fop->op.sep.type = FOPTYPE_addbig;
    fop->userdata = userdata;
    fop->priority = priority;
    while (big != 0) {
        if (libc__strncmp(name, big->handle->name, FILE_MAXNAME) == 0) {
            fop->handle = big->handle;
            iFILESYS_ExecCommand(fop);
            return reinterpret_cast<int>(fop);
        }
        big = big->next;
    }
    big = static_cast<FILEBIG_def*>(gFileAlloc(name, sizeof(FILEBIG_def), memFlags));
    big->fop = fop;
    big->headersize = BIGHEADERSIZE;
    big->header = gFileAlloc("bigfile buf", BIGHEADERSIZE, mb_default);
    FILESYS_callbackop(FILESYS_open(name, FILEMODE_READ, priority, big), iFILE_addbigopencallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_delbigclosecallback);
#ifdef SKIP_ASM
void iFILE_delbigclosecallback(int op, int result, void* userdata)
{
    FILESYS_completeop(op);
    iFILESYS_ExecCommand(static_cast<FILEOPERATION_def*>(userdata));
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);
#ifdef SKIP_ASM
// Removes an added big file: queues the close of its handle, and when the close finishes runs the delbig operation
// (iFILE_delbigclosecallback). Fails when a file inside it is open, when handle is itself a member of a big
// file, and when it is not an added big file. Returns the delbig operation.
int FILESYS_delbig(int handle, int priority, void* userdata)
{
    FILEBIG_def* big = gFileDevice.bigfilelist;
    FILEBIG_def* prevBig = 0;
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(gFileDevice.handlelist);
    int i;
    fop->op.sep.type = FOPTYPE_delbig;
    fop->userdata = userdata;
    fop->priority = priority;
    if (reinterpret_cast<HANDLE_def*>(handle)->bigoffset != 0) {
        fop->error = FOPERROR_BIGFILE;
    }
    for (i = 0; i < gFileDevice.maxopen; i++, file++) {
        if (file != 0 && file->bigoffset != 0 && file->info.pBig->handle == reinterpret_cast<HANDLE_def*>(handle)) {
            fop->status = FOPSTATUS_FAILED;
            fop->error = FOPERROR_BIGFILE;
            break;
        }
    }
    while (big != 0 && big->handle != reinterpret_cast<HANDLE_def*>(handle)) {
        prevBig = big;
        big = big->next;
    }
    if (big == 0) {
        fop->error = FOPERROR_BIGFILE;
    }
    if (prevBig != 0) {
        prevBig->next = big->next;
    } else {
        gFileDevice.bigfilelist = gFileDevice.bigfilelist->next;
    }
    gFileFree(big->header);
    gFileFree(big);
    FILESYS_callbackop(FILESYS_close(handle, priority, fop), iFILE_delbigclosecallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);
#ifdef SKIP_ASM
// Runs atom(priority, data) with the file system's priority limit raised to priority, then restores
// the limit and starts any operation that can now run.
int FILESYS_atomic(int (*atom)(int priority, void* data), int unused, int priority, void* data)
{
    int oldLimit = gFileDevice.minpriority;
    int result;
    gFileDevice.minpriority = priority;
    result = atom(priority, data);
    gFileDevice.minpriority = oldLimit;
    iFILESYS_ExecCommand(0);
    return result;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setminpriority);
#ifdef SKIP_ASM
// Sets the priority limit and starts any operation that can now run.
void FILESYS_setminpriority(int priority)
{
    gFileDevice.minpriority = priority;
    iFILESYS_ExecCommand(0);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setcurrentpath);
#ifdef SKIP_ASM
// Sets the current directory. A leading disc or host prefix also selects that device, and nothing changes when
// that device can't be used. A '/' is added at the end when there is none.
void FILESYS_setcurrentpath(const char* path)
{
    int length = libc__strlen(REAL_filedevice);

    if (libc__strncmp(path, hostroot, 3) == 0) {
        if ((availablefilesystems & (FILESYSTEM_DISC | FILESYSTEM_HOST)) == FILESYSTEM_HOST) {
            return;
        }
        currentfilesystem = FILESYSTEM_DISC;
        path += 3;
    } else if (libc__strncmp(path, REAL_filedevice, length) == 0) {
        if (!(availablefilesystems & FILESYSTEM_HOST)) {
            return;
        }
        currentfilesystem = FILESYSTEM_HOST;
        path += length;
    }
    libc__strcpy_newlib_(currentdirectory, path);
    if (currentdirectory[FILE_MAXNAME - 1] == 0) {
        int end = libc__strlen(currentdirectory);
        if (end > 0 && currentdirectory[end - 1] != '/') {
            libc__strcat(currentdirectory, "/");
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_getcurrentpath);
#ifdef SKIP_ASM
// Copies the current directory (at most FILE_MAXNAME characters).
void FILESYS_getcurrentpath(char* dest)
{
    strncpy(dest, currentdirectory, FILE_MAXNAME);
}
#endif

INCLUDE_RODATA("realcore/file/ps2/filesys", D_003B9088);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);
#ifdef SKIP_ASM
// Queues command (if not null) by priority, then, unless an operation is running or the system is paused (waitlevel),
// starts the first queued operation whose priority is within minpriority. Opens and existence checks look the file
// up on the device and in the added big files as FILESYS_bypassqueuefileinfo does; reads and writes go to the
// device (a read of a big file's member reads the big file at its offset). Operations that finish here report
// through iFILESYS_CommandCompleteCallback.
void iFILESYS_ExecCommand(FILEOPERATION_def* command)
{
    FILEOPERATION_def* prev;
    MUTEX_lock(&gFileDevice.mutex);
    if (command != 0) {
        prev = 0;
        for (command->next = gFileDevice.opqhead; command->next != 0 && command->priority >= command->next->priority;
             command->next = prev->next) {
            prev = command->next;
        }
        if (prev != 0) {
            prev->next = command;
        } else {
            gFileDevice.opqhead = command;
        }
        gFileDevice.numopsqueued++;
    }
    if (gFileDevice.exec != 0 || gFileDevice.waitlevel != 0) {
        MUTEX_unlock(&gFileDevice.mutex);
        return;
    }
    command = gFileDevice.opqhead;
    if (command != 0 && command->priority <= gFileDevice.minpriority) {
        gFileDevice.opqhead = command->next;
        gFileDevice.numopsqueued--;
    } else {
        command = 0;
    }
    gFileDevice.exec = command;
    MUTEX_unlock(&gFileDevice.mutex);
    if (command == 0) {
        return;
    }
    if (command->cancelled) {
        iFILESYS_CommandCompleteCallback(0);
        return;
    }
    switch (command->op.sep.type) {
    case FOPTYPE_open:
    case FOPTYPE_exist: {
        char bigName[FILE_MAXNAME];
        char memberName[FILE_MAXNAME];
        int offset;
        int size;
        int found;
        int type;
        FILEBIG_def* big;
        memberName[0] = 0;
        if (libc__strchr(command->handle->name, '|') != 0) {
            if (command->handle->name[0] == '|') {
                type = LOOKIN_ALLBIGS;
            } else {
                int length = libc__strchr(command->handle->name, '|') - command->handle->name;
                type = LOOKIN_ONEBIG;
                bigName[0] = 0;
                strncpy(bigName, command->handle->name, length);
                bigName[length] = 0;
            }
            libc__strcpy_newlib_(memberName, libc__strchr(command->handle->name, '|') + 1);
        } else {
            type = LOOKIN_DEVICE;
            if (command->value & 1) {
                type |= LOOKIN_ALLBIGS;
                libc__strcpy_newlib_(memberName, command->handle->name);
            }
        }
        found = 0;
        if (type & LOOKIN_DEVICE) {
            if (FILEDEV_open(command->handle->name, command->value, &command->handle->info.fh) != 0) {
                found = 1;
                if (static_cast<int>(command->op.sep.type) == FOPTYPE_exist) {
                    FILEDEV_close(command->handle->info.fh);
                } else {
                    command->handle->length = FILEDEV_getsize(command->handle->info.fh);
                }
            }
        }
        if (!found && (type & (LOOKIN_ALLBIGS | LOOKIN_ONEBIG))) {
            big = gFileDevice.bigfilelist;
            while (big != 0 && !found) {
                if ((type & LOOKIN_ONEBIG) && libc__strcmp(big->handle->name, bigName) != 0) {
                    big = big->next;
                    continue;
                }
                if (BIG_locateentryz(big->header, memberName, 0, &offset, &size) != 0) {
                    found = 1;
                    command->handle->info.pBig = big;
                    command->handle->length = size;
                    command->handle->bigoffset = offset;
                }
                big = big->next;
            }
        }
        if (static_cast<int>(command->op.sep.type) == FOPTYPE_exist) {
            freehandle(command->handle);
            command->value = found;
        }
        iFILESYS_CommandCompleteCallback(found);
        break;
    }
    case FOPTYPE_close:
        command->error = 0;
        if (command->handle != 0) {
            if (command->handle->bigoffset == 0) {
                command->error = FILEDEV_close(command->handle->info.fh);
            }
            freehandle(command->handle);
            command->handle = 0;
        }
        iFILESYS_CommandCompleteCallback(command->error == 0);
        break;
    case FOPTYPE_read:
        if (command->amount > 0) {
            if (command->handle->bigoffset != 0) {
                FILEDEV_readreq(command->handle->info.pBig->handle->info.fh, command->data,
                              command->handle->bigoffset + command->value, command->amount);
            } else {
                FILEDEV_readreq(command->handle->info.fh, command->data, command->value, command->amount);
            }
        } else {
            iFILESYS_CommandCompleteCallback(1);
        }
        break;
    case FOPTYPE_write:
        FILEDEV_write(command->handle->info.fh, command->data, command->value, command->amount);
        break;
    case FOPTYPE_size:
        command->value = command->handle->length;
        iFILESYS_CommandCompleteCallback(1);
        break;
    case FOPTYPE_null:
    case FOPTYPE_addbig:
    case FOPTYPE_delbig:
        iFILESYS_CommandCompleteCallback(command->error == 0);
        break;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);
#ifdef SKIP_ASM
// Finishes the running operation: sets its status, calls its callback and, when no completion is still being
// handled, starts the next operation.
void iFILESYS_CommandCompleteCallback(int success)
{
    FILEOPERATION_def* fop;

    gFileDevice.waitlevel++;
    fop = const_cast<FILEOPERATION_def*>(gFileDevice.exec);
    if (fop != 0) {
        if (fop->cancelled) {
            fop->status = FOPSTATUS_CANCELLED;
        } else {
            fop->status = success ? FOPSTATUS_DONE : FOPSTATUS_FAILED;
        }
        gFileDevice.exec = 0;
        if (fop->callback != 0) {
            fop->callback(fop->op.id, fop->status, fop->userdata);
        }
        gFileDevice.waitlevel--;
        if (gFileDevice.waitlevel == 0) {
            iFILESYS_ExecCommand(0);
        }
    }
}
#endif

// Empty in this build.
void FILE_printinfo()
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_bypassqueuefileinfo);
#ifdef SKIP_ASM
// Finds a file without queueing an operation and stores its size in length. The name is either a plain file, which
// is looked for on the device (when flags has bit 0) and then in the added big files, or "big|member" (or
// "|member" for any big file). Returns 1 if it was found.
int FILESYS_bypassqueuefileinfo(const char* fileName, int flags, int* length)
{
    char bigName[FILE_MAXNAME];
    char memberName[FILE_MAXNAME];
    int fd;
    int offset;
    int size;
    int found = 0;
    int type;
    FILEBIG_def* big;
    *length = 0;
    memberName[0] = 0;
    if (libc__strchr(fileName, '|') != 0) {
        if (fileName[0] == '|') {
            type = LOOKIN_ALLBIGS;
        } else {
            int prefix = libc__strchr(fileName, '|') - fileName;
            type = LOOKIN_ONEBIG;
            strncpy(bigName, fileName, prefix);
            bigName[prefix] = 0;
        }
        libc__strcpy_newlib_(memberName, libc__strchr(fileName, '|') + 1);
    } else {
        type = LOOKIN_DEVICE;
        if (flags & 1) {
            type |= LOOKIN_ALLBIGS;
            libc__strcpy_newlib_(memberName, fileName);
        }
    }
    if (type & LOOKIN_DEVICE) {
        if (FILEDEV_open(fileName, flags, &fd) != 0) {
            found = 1;
            *length = FILEDEV_getsize(fd);
            FILEDEV_close(fd);
        }
    }
    if (found) {
        return found;
    }
    if (type & (LOOKIN_ALLBIGS | LOOKIN_ONEBIG)) {
        big = gFileDevice.bigfilelist;
        while (big != 0 && !found) {
            if ((type & LOOKIN_ONEBIG) && libc__strcmp(big->handle->name, bigName) != 0) {
                big = big->next;
                continue;
            }
            if (BIG_locateentryz(big->header, memberName, 0, &offset, &size) != 0) {
                found = 1;
                *length = size;
            }
            big = big->next;
        }
    }
    return found;
}
#endif

// Empty in this build.
void iFILE_perror(FILEOPERATION_def* fop)
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", reserveop__Fv);
#ifdef SKIP_ASM
// Takes a free operation slot and gives it a new handle.
FILEOPERATION_def* reserveop()
{
    int i;

    MUTEX_lock(&gFileDevice.mutex);
    for (i = 0; i < gFileDevice.maxfileops; i++) {
        if ((FILEOPTYPE)gFileDevice.oplist[i].op.sep.type == FOPTYPE_unused) {
            gFileDevice.oplist[i].op.sep.type = FOPTYPE_used;
            gFileDevice.oplist[i].op.sep.index = i;
            gFileDevice.oplist[i].op.sep.count = opcount++;
            if (opcount > 0xFFFFF) {
                opcount = 1;
            }
            break;
        }
    }
    MUTEX_unlock(&gFileDevice.mutex);
    if (i == gFileDevice.maxfileops) { // too many: stops here
        for (;;) {
        }
    }
    return &gFileDevice.oplist[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", freeop__FP17FILEOPERATION_def);
#ifdef SKIP_ASM
// Clears the operation so it can be reserved again (reserveop).
void freeop(FILEOPERATION_def* op)
{
    MUTEX_lock(&gFileDevice.mutex);
    MEM_fill(op, 0, sizeof(FILEOPERATION_def));
    MUTEX_unlock(&gFileDevice.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", reservehandle__Fv);
#ifdef SKIP_ASM
// Takes a free open-file slot.
HANDLE_def* reservehandle()
{
    int i;

    MUTEX_lock(&gFileDevice.mutex);
    for (i = 0; i < gFileDevice.maxopen; i++) {
        if (reinterpret_cast<HANDLE_def*>(gFileDevice.handlelist)[i].info.fh == 0) {
            reinterpret_cast<HANDLE_def*>(gFileDevice.handlelist)[i].info.fh = 1;
            break;
        }
    }
    MUTEX_unlock(&gFileDevice.mutex);
    if (i == gFileDevice.maxopen) { // too many: stops here
        for (;;) {
        }
    }
    return &reinterpret_cast<HANDLE_def*>(gFileDevice.handlelist)[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", freehandle__FP10HANDLE_def);
#ifdef SKIP_ASM
// Returns a handle to the pool by clearing it.
void freehandle(HANDLE_def* handle)
{
    MUTEX_lock(&gFileDevice.mutex);
    MEM_fill(handle, 0, sizeof(HANDLE_def));
    MUTEX_unlock(&gFileDevice.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setmemcallbacks);
#ifdef SKIP_ASM
// Sets the file library's allocator and its free.
void FILESYS_setmemcallbacks(void* (*allocate)(const char* name, int size, int flags), int (*release)(void* block))
{
    gFileAlloc = allocate;
    gFileFree = release;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "filesys_state.h"

FILE_FILEDEVICE gFileDevice = { 0 };
char currentdirectory[FILE_MAXNAME] = { 0 };

#ifdef SKIP_ASM
#include "realmemlib.h"

int opcount = 1; // the next operation's count, 1 to 0xFFFFF
void* (*gFileAlloc)(const char* name, int size, int flags) = REAL__MEM_alloc; // the file library's allocator
int (*gFileFree)(void* block) = REAL__MEM_free;                              // and its free
#endif
