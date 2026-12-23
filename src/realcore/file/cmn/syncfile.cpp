#include "common.h"
#include "filesys_internal.h"

#ifdef SKIP_ASM
// A transfer syncblockio runs in blocks; the completion callback updates it. Size 0x24. The names and volatile are EA's
// (PSP debug info).
struct SYNC_TRANSFER_OP {
    /* 0x00 */ volatile int priority;
    /* 0x04 */ volatile int handle;
    /* 0x08 */ volatile int offset;    // where the next block goes
    /* 0x0C */ volatile int amount;    // bytes still to move; 0 ends the transfer
    /* 0x10 */ volatile int result;    // bytes moved so far
    /* 0x14 */ volatile int requested; // the size of the block in flight
    /* 0x18 */ volatile void* buffer;
    /* 0x1C */ int (*opfunc)(int handle, int offset, void* data, int size, int priority, void* userdata);
    /* 0x20 */ int fileop; // the operation in flight, or 0
};
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", synccallback__FiiPv);
#ifdef SKIP_ASM
// Partial (97.1%, SN compiler): the order the arguments of io->func are loaded.
// Called when one block of a syncblockio finishes: advances past the bytes moved and queues the next block of at
// most 0x8000 bytes, or ends the transfer (on a failure or a short block).
void synccallback(int op, int status, void* userdata)
{
    SYNC_TRANSFER_OP* io = static_cast<SYNC_TRANSFER_OP*>(userdata);
    int size = FILESYS_completeop(op);
    io->fileop = 0;
    if (status == 1) {
        io->offset += size;
        io->buffer = static_cast<volatile char*>(io->buffer) + size;
        io->result += size;
        if (size < io->requested) {
            io->amount = 0;
        } else {
            io->amount -= size;
        }
        if (io->amount <= 0) {
            return;
        }
        if (io->amount > 0x8000) {
            io->requested = 0x8000;
        } else {
            io->requested = io->amount;
        }
        io->fileop = io->opfunc(io->handle, io->offset, const_cast<void*>(io->buffer), io->requested, io->priority, io);
        if (io->fileop != 0) {
            FILESYS_callbackop(io->fileop, synccallback);
            return;
        }
    }
    io->amount = 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", syncblockio__FiiPviiPFiiPviiPv_i);
#ifdef SKIP_ASM
// Partial (73.3%, SN compiler): the order io's members are stored.
// Reads or writes size bytes with op in blocks of at most 0x8000 bytes and waits for the whole transfer.
// Returns the number of bytes moved.
int syncblockio(int handle, int offset, void* data, int size, int priority,
                int (*op)(int, int, void*, int, int, void*))
{
    SYNC_TRANSFER_OP io;
    int result;
    io.priority = priority;
    io.handle = handle;
    io.offset = offset;
    io.amount = size;
    io.result = 0;
    io.requested = size;
    io.buffer = data;
    io.opfunc = op;
    if (io.requested > 0x8000) {
        io.requested = 0x8000;
    }
    result = op(handle, offset, const_cast<void*>(io.buffer), io.requested, priority, &io);
    io.fileop = result;
    if (result != 0) {
        FILESYS_callbackop(result, synccallback);
        while (io.amount != 0 || io.fileop != 0) {
            FILESYS_waitop(io.fileop);
        }
    }
    return io.result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_opensync);
#ifdef SKIP_ASM
int FILESYS_opensync(const char* name, int mode, int priority, int* handle)
{
    int result = 0;
    int op = FILESYS_open(name, mode, priority, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_opstatus(op) == 1;
        *handle = FILESYS_completeop(op);
    } else {
        *handle = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_readsync);
#ifdef SKIP_ASM
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority)
{
    return syncblockio(handle, offset, data, size, priority, FILESYS_read);
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_writesync);
#ifdef SKIP_ASM
int FILESYS_writesync(int handle, int offset, void* data, int size, int priority)
{
    return syncblockio(handle, offset, data, size, priority, FILESYS_write);
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_closesync);
#ifdef SKIP_ASM
int FILESYS_closesync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_close(handle, priority, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_sizesync);
#ifdef SKIP_ASM
int FILESYS_sizesync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_size(handle, priority, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", func_002C8EF8);
#ifdef SKIP_ASM
// An operation this version leaves out: func_002CEBB0 always returns 0.
int func_002C8EF8(int arg0, int arg1, int arg2)
{
    int result = 0;
    int op = func_002CEBB0(arg0, arg1, arg2, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_addbigsync);
#ifdef SKIP_ASM
int FILESYS_addbigsync(const char* name, int arg1, int arg2, int* handle)
{
    int result = 0;
    int op = FILESYS_addbig(name, arg1, arg2, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_opstatus(op) == 1;
        *handle = FILESYS_completeop(op);
    } else {
        *handle = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_delbigsync);
#ifdef SKIP_ASM
int FILESYS_delbigsync(int handle, int arg)
{
    int result = 0;
    int op = FILESYS_delbig(handle, arg, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_existssync);
#ifdef SKIP_ASM
int FILESYS_existssync(const char* name, int arg)
{
    int result = 0;
    int op = FILESYS_exists(name, arg, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", func_002C9070);
#ifdef SKIP_ASM
// Another operation this version leaves out.
int func_002C9070(int arg0, int arg1)
{
    int result = 0;
    int op = func_002CEBB0(arg0, arg1, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif
