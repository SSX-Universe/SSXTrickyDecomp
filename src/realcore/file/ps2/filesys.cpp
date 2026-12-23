#include "common.h"

#include "filesys_state.h"

#ifdef SKIP_ASM
#include "cdvd_internal.h"
#include "filesys_internal.h"
#include "realthread.h"
#include "string.h"

int func_002FD260(const char* text);                         // strlen
int func_002FD478(const char* a, const char* b, int length); // strncmp
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);
#ifdef SKIP_ASM
// Allocates the file system's memory and sets it up. Returns 0 if it was already set up.
int FILESYS_init(int handles, int names, int ops)
{
    if (D_0034EEC0.maxfileops == 0) {
        return FILESYS_initadr(handles, names, ops,
                               D_003BB958("File Sys", FILESYS_overhead(handles, names, ops), 0x10));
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
    if (D_0034EEC0.maxfileops == 0) {
        D_0034EEC0.maxfileops = ops;
        D_0034EEC0.minpriority = 0xFF;
        D_0034EEC0.maxopen = handles;
        MUTEX_create(&D_0034EEC0.mutex);
        D_0034EEC0.oplist = static_cast<FILEOPERATION_def*>(buffer);
        MEM_fill(D_0034EEC0.oplist, 0, FILESYS_overhead(handles, names, ops));
        D_0034EEC0.handlelist = reinterpret_cast<char*>(D_0034EEC0.oplist + D_0034EEC0.maxfileops);
        if (D_00349D40.MediaMode != 0) {
            files = CDVD_init(names, D_0034EEC0.handlelist + D_0034EEC0.maxopen * sizeof(HANDLE_def),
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
    return ops * sizeof(FILEOPERATION_def) + handles * sizeof(HANDLE_def) + names * (D_00349D40.NameLength + 12) + 0x40;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);
#ifdef SKIP_ASM
int FILESYS_opstatus(int op)
{
    OP_def* id = (OP_def*)&op;
    if (id->sep.count != D_0034EEC0.oplist[id->sep.index].op.sep.count) {
        return -3;
    }
    return D_0034EEC0.oplist[id->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_operror);
#ifdef SKIP_ASM
int FILESYS_operror(int op)
{
    return D_0034EEC0.oplist[((OP_def*)&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opuserdata);
#ifdef SKIP_ASM
void* FILESYS_opuserdata(int op)
{
    return D_0034EEC0.oplist[((OP_def*)&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);
#ifdef SKIP_ASM
// Sets the function called when an operation finishes; calls it at once if the operation has already finished.
void FILESYS_callbackop(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &D_0034EEC0.oplist[((OP_def*)&op)->sep.index];
    fop->callback = callback;
    if (fop->status != 0) {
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
    FILEOPERATION_def* fop = &D_0034EEC0.oplist[((OP_def*)&op)->sep.index];
    FILEOPERATION_def* prev;
    FILEOPERATION_def* cur;
    int old;
    if (!OPVALID(op)) {
        return;
    }
    MUTEX_lock(&D_0034EEC0.mutex);
    old = fop->priority;
    fop->priority = priority;
    if (D_0034EEC0.numopsqueued >= 2 && fop != D_0034EEC0.exec && fop->status == 0 && old != priority) {
        prev = 0;
        for (cur = D_0034EEC0.opqhead; cur != 0 && cur != fop; cur = cur->next) {
            prev = cur;
        }
        if (prev != 0) {
            prev->next = fop->next;
        } else {
            D_0034EEC0.opqhead = fop->next;
        }
        prev = 0;
        for (fop->next = D_0034EEC0.opqhead; fop->next != 0 && fop->priority >= fop->next->priority;
             fop->next = prev->next) {
            prev = fop->next;
        }
        if (prev != 0) {
            prev->next = fop;
        } else {
            D_0034EEC0.opqhead = fop;
        }
    }
    MUTEX_unlock(&D_0034EEC0.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);
#ifdef SKIP_ASM
// Marks a live operation cancelled (closes and big-file removals can't be cancelled).
void FILESYS_cancelop(int op)
{
    if (OPVALID(op)) {
        switch (((OP_def*)&op)->sep.type) {
        case FOPTYPE_close:
        case FOPTYPE_delbig:
            break;
        default:
            D_0034EEC0.oplist[((OP_def*)&op)->sep.index].cancelled = 1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);
#ifdef SKIP_ASM
// Waits for an operation to finish, running the synchronous tasks meanwhile.
// Returns its status, or -3 if op is not (or stops being) a live operation.
int FILESYS_waitop(int op)
{
    FILEOPERATION_def* fop = &D_0034EEC0.oplist[((OP_def*)&op)->sep.index];
    if (!OPVALID(op)) {
        return -3;
    }
    if (fop->status == 0) {
        do {
            SYNCTASK_run(0);
            if (!OPVALID(op)) {
                return -3;
            }
        } while (fop->status == 0);
    }
    return fop->status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);
#ifdef SKIP_ASM
// Finishes an operation and returns its result: the handle for an open or addbig, the byte count for a read or
// write, the value for a size or exist, else the status. A failed open or
// addbig frees its handle.
int FILESYS_completeop(int op)
{
    FILEOPERATION_def* fop = &D_0034EEC0.oplist[((OP_def*)&op)->sep.index];
    int result = 0;
    switch (fop->status) {
    case 0:
        break;
    case 1:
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
    case -1:
    case -2:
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
        fop->error = 2;
        iFILE_perror(fop);
    }
    strncpy(fop->handle->name, name, 0x100);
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
        fop->error = 2;
        iFILE_perror(fop);
    }
    strncpy(fop->handle->name, name, 0x100);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);
#ifdef SKIP_ASM
// Queues a close. Closing an added big file's own handle fails with error 3 (FILESYS_delbig closes it).
int FILESYS_close(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    FILEBIG_def* big = D_0034EEC0.bigfilelist;
    fop->op.sep.type = FOPTYPE_close;
    fop->priority = priority;
    fop->userdata = userdata;
    fop->handle = reinterpret_cast<HANDLE_def*>(handle);
    while (big != 0) {
        if (big->handle == reinterpret_cast<HANDLE_def*>(handle)) {
            fop->error = 3;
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
        fop->error = 6;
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
        fop->error = 6;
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
        fop->status = 1;
    } else {
        fop->error = 6;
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
    FILEOPERATION_def* fop = &D_0034EEC0.oplist[((OP_def*)&op)->sep.index];
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    int priority = fop->priority;
    int size;

    big->fop->handle = big->handle = fop->handle;
    FILESYS_completeop(op);
    if (!BIG_typeofheader(big->header)) {
        D_003BB95C(big->header);
    }
    size = BIG_sizeofheader(big->header);
    if (size > big->headersize) {
        D_003BB95C(big->header);
        big->headersize = size;
        big->header = D_003BB958("bigfile buf", size, D_003BB978);
        op = FILESYS_read(reinterpret_cast<int>(big->handle), 0, big->header, size, priority, big);
        FILESYS_callbackop(op, iFILE_addbigreadcallback);
    } else {
        big->next = D_0034EEC0.bigfilelist;
        D_0034EEC0.bigfilelist = big;
        iFILESYS_ExecCommand(big->fop);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigopencallback);
#ifdef SKIP_ASM
// The open of a big file finished: reads its header, or fails the addbig operation with error 4.
void iFILE_addbigopencallback(int op, int result, void* userdata)
{
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    int priority = D_0034EEC0.oplist[((OP_def*)&op)->sep.index].priority;
    int handle = FILESYS_completeop(op);

    if (result != 1) {
        big->fop->error = 4;
        iFILESYS_ExecCommand(big->fop);
    } else {
        op = FILESYS_read(handle, 0, big->header, 0x800, priority, big);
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
    FILEBIG_def* big = D_0034EEC0.bigfilelist;
    FILEOPERATION_def* fop = reserveop();

    fop->op.sep.type = FOPTYPE_addbig;
    fop->userdata = userdata;
    fop->priority = priority;
    while (big != 0) {
        if (func_002FD478(name, big->handle->name, 0x100) == 0) {
            fop->handle = big->handle;
            iFILESYS_ExecCommand(fop);
            return reinterpret_cast<int>(fop);
        }
        big = big->next;
    }
    big = static_cast<FILEBIG_def*>(D_003BB958(name, sizeof(FILEBIG_def), memFlags));
    big->fop = fop;
    big->headersize = 0x800;
    big->header = D_003BB958("bigfile buf", 0x800, D_003BB978);
    FILESYS_callbackop(FILESYS_open(name, 1, priority, big), iFILE_addbigopencallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_delbigclosecallback);
#ifdef SKIP_ASM
void iFILE_delbigclosecallback(int op, int result, void* userdata)
{
    FILESYS_completeop(op);
    iFILESYS_ExecCommand((struct FILEOPERATION_def*)userdata);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);
#ifdef SKIP_ASM
// Removes an added big file: queues the close of its handle, and when the close finishes runs the delbig operation
// (iFILE_delbigclosecallback). Fails with error 1 when a file inside it is open (status -2 too), when
// handle is itself a member of a big file, and when it is not an added big file. Returns the delbig operation.
int FILESYS_delbig(int handle, int priority, void* userdata)
{
    FILEBIG_def* big = D_0034EEC0.bigfilelist;
    FILEBIG_def* prevBig = 0;
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(D_0034EEC0.handlelist);
    int i;
    fop->op.sep.type = FOPTYPE_delbig;
    fop->userdata = userdata;
    fop->priority = priority;
    if (reinterpret_cast<HANDLE_def*>(handle)->bigoffset != 0) {
        fop->error = 1;
    }
    for (i = 0; i < D_0034EEC0.maxopen; i++, file++) {
        if (file != 0 && file->bigoffset != 0 && file->info.pBig->handle == reinterpret_cast<HANDLE_def*>(handle)) {
            fop->status = -2;
            fop->error = 1;
            break;
        }
    }
    while (big != 0 && big->handle != reinterpret_cast<HANDLE_def*>(handle)) {
        prevBig = big;
        big = big->next;
    }
    if (big == 0) {
        fop->error = 1;
    }
    if (prevBig != 0) {
        prevBig->next = big->next;
    } else {
        D_0034EEC0.bigfilelist = D_0034EEC0.bigfilelist->next;
    }
    D_003BB95C(big->header);
    D_003BB95C(big);
    FILESYS_callbackop(FILESYS_close(handle, priority, fop), iFILE_delbigclosecallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);
#ifdef SKIP_ASM
// Runs atom(priority, data) with the file system's priority limit raised to priority, then restores
// the limit and starts any operation that can now run.
int FILESYS_atomic(int (*atom)(int priority, void* data), int arg1, int priority, void* data)
{
    int oldLimit = D_0034EEC0.minpriority;
    int result;
    D_0034EEC0.minpriority = priority;
    result = atom(priority, data);
    D_0034EEC0.minpriority = oldLimit;
    iFILESYS_ExecCommand(0);
    return result;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setminpriority);
#ifdef SKIP_ASM
// Sets the priority limit and starts any operation that can now run.
void FILESYS_setminpriority(int priority)
{
    D_0034EEC0.minpriority = priority;
    iFILESYS_ExecCommand(0);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setcurrentpath);
#ifdef SKIP_ASM
// Sets the current directory. A leading disc or host prefix also selects that device, and nothing changes when
// that device can't be used. A '/' is added at the end when there is none.
void FILESYS_setcurrentpath(const char* path)
{
    int length = func_002FD260(D_003BBA58);

    if (func_002FD478(path, D_003BB94C, 3) == 0) {
        if ((D_003BBA64 & 3) == 2) {
            return;
        }
        D_003BBA60 = 1;
        path += 3;
    } else if (func_002FD478(path, D_003BBA58, length) == 0) {
        if (!(D_003BBA64 & 2)) {
            return;
        }
        D_003BBA60 = 2;
        path += length;
    }
    libc__strcpy_newlib_(D_0034EEF8, path);
    if (D_0034EEF8[0xFF] == 0) {
        int end = func_002FD260(D_0034EEF8);
        if (end > 0 && D_0034EEF8[end - 1] != '/') {
            libc__strcat(D_0034EEF8, "/");
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_getcurrentpath);
#ifdef SKIP_ASM
// Copies the current directory (at most 0x100 characters).
void FILESYS_getcurrentpath(char* dest)
{
    strncpy(dest, D_0034EEF8, 0x100);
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
    MUTEX_lock(&D_0034EEC0.mutex);
    if (command != 0) {
        prev = 0;
        for (command->next = D_0034EEC0.opqhead; command->next != 0 && command->priority >= command->next->priority;
             command->next = prev->next) {
            prev = command->next;
        }
        if (prev != 0) {
            prev->next = command;
        } else {
            D_0034EEC0.opqhead = command;
        }
        D_0034EEC0.numopsqueued++;
    }
    if (D_0034EEC0.exec != 0 || D_0034EEC0.waitlevel != 0) {
        MUTEX_unlock(&D_0034EEC0.mutex);
        return;
    }
    command = D_0034EEC0.opqhead;
    if (command != 0 && command->priority <= D_0034EEC0.minpriority) {
        D_0034EEC0.opqhead = command->next;
        D_0034EEC0.numopsqueued--;
    } else {
        command = 0;
    }
    D_0034EEC0.exec = command;
    MUTEX_unlock(&D_0034EEC0.mutex);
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
        char bigName[0x100];
        char memberName[0x100];
        int offset;
        int size;
        int found;
        int type;
        FILEBIG_def* big;
        memberName[0] = 0;
        if (func_002FCE78(command->handle->name, '|') != 0) {
            if (command->handle->name[0] == '|') {
                type = 2;
            } else {
                int length = func_002FCE78(command->handle->name, '|') - command->handle->name;
                type = 4;
                bigName[0] = 0;
                strncpy(bigName, command->handle->name, length);
                bigName[length] = 0;
            }
            libc__strcpy_newlib_(memberName, func_002FCE78(command->handle->name, '|') + 1);
        } else {
            type = 1;
            if (command->value & 1) {
                type |= 2;
                libc__strcpy_newlib_(memberName, command->handle->name);
            }
        }
        found = 0;
        if (type & 1) {
            if (FILEDEV_open(command->handle->name, command->value, &command->handle->info.fh) != 0) {
                found = 1;
                if (static_cast<int>(command->op.sep.type) == FOPTYPE_exist) {
                    FILEDEV_close(command->handle->info.fh);
                } else {
                    command->handle->length = FILEDEV_getsize(command->handle->info.fh);
                }
            }
        }
        if (!found && (type & 6)) {
            big = D_0034EEC0.bigfilelist;
            while (big != 0 && !found) {
                if ((type & 4) && libc__strcmp(big->handle->name, bigName) != 0) {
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
// Finishes the running operation: sets its status (1, -2 on failure, -1 if cancelled), calls its callback and,
// when no completion is still being handled, starts the next operation.
void iFILESYS_CommandCompleteCallback(int success)
{
    FILEOPERATION_def* fop;

    D_0034EEC0.waitlevel++;
    fop = const_cast<FILEOPERATION_def*>(D_0034EEC0.exec);
    if (fop != 0) {
        if (fop->cancelled) {
            fop->status = -1;
        } else {
            fop->status = success ? 1 : -2;
        }
        D_0034EEC0.exec = 0;
        if (fop->callback != 0) {
            fop->callback(fop->op.id, fop->status, fop->userdata);
        }
        D_0034EEC0.waitlevel--;
        if (D_0034EEC0.waitlevel == 0) {
            iFILESYS_ExecCommand(0);
        }
    }
}
#endif

void func_002CB828()
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_bypassqueuefileinfo);
#ifdef SKIP_ASM
// Finds a file without queueing an operation and stores its size in length. The name is either a plain file, which
// is looked for on the device (when flags has bit 0) and then in the added big files, or "big|member" (or
// "|member" for any big file). Returns 1 if it was found.
int FILESYS_bypassqueuefileinfo(const char* fileName, int flags, int* length)
{
    char bigName[0x100];
    char memberName[0x100];
    int fd;
    int offset;
    int size;
    int found = 0;
    int type;
    FILEBIG_def* big;
    *length = 0;
    memberName[0] = 0;
    if (func_002FCE78(fileName, '|') != 0) {
        if (fileName[0] == '|') {
            type = 2;
        } else {
            int prefix = func_002FCE78(fileName, '|') - fileName;
            type = 4;
            strncpy(bigName, fileName, prefix);
            bigName[prefix] = 0;
        }
        libc__strcpy_newlib_(memberName, func_002FCE78(fileName, '|') + 1);
    } else {
        type = 1;
        if (flags & 1) {
            type |= 2;
            libc__strcpy_newlib_(memberName, fileName);
        }
    }
    if (type & 1) {
        if (FILEDEV_open(fileName, flags, &fd) != 0) {
            found = 1;
            *length = FILEDEV_getsize(fd);
            FILEDEV_close(fd);
        }
    }
    if (found) {
        return found;
    }
    if (type & 6) {
        big = D_0034EEC0.bigfilelist;
        while (big != 0 && !found) {
            if ((type & 4) && libc__strcmp(big->handle->name, bigName) != 0) {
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

void iFILE_perror(FILEOPERATION_def* fop)
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", reserveop__Fv);
#ifdef SKIP_ASM
// Takes a free operation slot and gives it a new handle (PSP name and signature).
FILEOPERATION_def* reserveop()
{
    int i;

    MUTEX_lock(&D_0034EEC0.mutex);
    for (i = 0; i < D_0034EEC0.maxfileops; i++) {
        if ((FILEOPTYPE)D_0034EEC0.oplist[i].op.sep.type == FOPTYPE_unused) {
            D_0034EEC0.oplist[i].op.sep.type = FOPTYPE_used;
            D_0034EEC0.oplist[i].op.sep.index = i;
            D_0034EEC0.oplist[i].op.sep.count = D_003BB954++;
            if (D_003BB954 > 0xFFFFF) {
                D_003BB954 = 1;
            }
            break;
        }
    }
    MUTEX_unlock(&D_0034EEC0.mutex);
    if (i == D_0034EEC0.maxfileops) {
        for (;;) {
        }
    }
    return &D_0034EEC0.oplist[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", freeop__FP17FILEOPERATION_def);
#ifdef SKIP_ASM
// Clears the operation so it can be reserved again (reserveop).
void freeop(FILEOPERATION_def* op)
{
    MUTEX_lock(&D_0034EEC0.mutex);
    MEM_fill(op, 0, sizeof(FILEOPERATION_def));
    MUTEX_unlock(&D_0034EEC0.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", reservehandle__Fv);
#ifdef SKIP_ASM
// Takes a free open-file slot (PSP name and signature).
HANDLE_def* reservehandle()
{
    int i;

    MUTEX_lock(&D_0034EEC0.mutex);
    for (i = 0; i < D_0034EEC0.maxopen; i++) {
        if (reinterpret_cast<HANDLE_def*>(D_0034EEC0.handlelist)[i].info.fh == 0) {
            reinterpret_cast<HANDLE_def*>(D_0034EEC0.handlelist)[i].info.fh = 1;
            break;
        }
    }
    MUTEX_unlock(&D_0034EEC0.mutex);
    if (i == D_0034EEC0.maxopen) {
        for (;;) {
        }
    }
    return &reinterpret_cast<HANDLE_def*>(D_0034EEC0.handlelist)[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", freehandle__FP10HANDLE_def);
#ifdef SKIP_ASM
// Returns a handle to the pool by clearing it.
void freehandle(HANDLE_def* handle)
{
    MUTEX_lock(&D_0034EEC0.mutex);
    MEM_fill(handle, 0, sizeof(HANDLE_def));
    MUTEX_unlock(&D_0034EEC0.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CBC78);
#ifdef SKIP_ASM
// Sets the file library's allocator and its free.
void func_002CBC78(void* (*allocate)(const char* name, int size, int flags), int (*release)(void* block))
{
    D_003BB958 = allocate;
    D_003BB95C = release;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#ifndef SKIP_ASM
#include "filesys_state.h"
#endif

FILE_FILEDEVICE D_0034EEC0 = { 0 };
