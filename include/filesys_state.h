#ifndef FILESYS_STATE_H
#define FILESYS_STATE_H

// The file system's own types and internal calls (realcore/file/ps2/filesys.cpp). Names from SSX 3; the layouts are
// Tricky's.

#include "filevars.h"
#include "memvars.h"
#include "mutex.h"

// What an operation does (PSP names and values, through SSX 3).
enum FILEOPTYPE {
    FOPTYPE_unused = 0,
    FOPTYPE_used = 1,
    FOPTYPE_open = 2,
    FOPTYPE_close = 3,
    FOPTYPE_read = 4,
    FOPTYPE_write = 5,
    FOPTYPE_size = 6,
    FOPTYPE_null = 7,
    FOPTYPE_exist = 8,
    FOPTYPE_addbig = 9,
    FOPTYPE_delbig = 10
};

// An operation's handle: its slot in the operation table in the top byte, its type, and a use count.
union OP_def {
    struct {
        unsigned int count : 20;
        unsigned int type : 4; // FILEOPTYPE
        unsigned int index : 8;
    } sep;
    int id;
};

struct HANDLE_def;

// FILEOPERATION_def::status, and what FILESYS_opstatus and FILESYS_waitop return. Descriptive names.
#define FOPSTATUS_PENDING 0
#define FOPSTATUS_DONE 1
#define FOPSTATUS_CANCELLED -1
#define FOPSTATUS_FAILED -2
#define FOPSTATUS_INVALID -3 // only returned: not an operation, or one that has been completed

// FILEOPERATION_def::error. Descriptive names.
#define FOPERROR_BIGFILE 1      // FILESYS_delbig: not a big file, or a file in it is open
#define FOPERROR_NOHANDLES 2    // too many open files
#define FOPERROR_CLOSEBIG 3     // FILESYS_close: a big file's own handle
#define FOPERROR_BIGNOTFOUND 4  // FILESYS_addbig: the open failed
#define FOPERROR_NOHANDLE 6     // a null handle

#define FILE_MAXNAME 0x100 // descriptive name

// A queued file system operation. Size 0x30.
// status is volatile, as in SSX 3: iFILESYS_CommandCompleteCallback sets it, on the disc reader thread for a disc read,
// and the asm reads it again after storing it there and after FILESYS_waitop's loop.
struct FILEOPERATION_def {
    /* 0x00 */ OP_def op;
    /* 0x04 */ int cancelled;
    /* 0x08 */ volatile int status;
    /* 0x0C */ int error;
    /* 0x10 */ int priority;
    /* 0x14 */ void* userdata;
    /* 0x18 */ int value;
    /* 0x1C */ int amount;
    /* 0x20 */ void* data;
    /* 0x24 */ HANDLE_def* handle;
    /* 0x28 */ void (*callback)(int, int, void*);
    /* 0x2C */ FILEOPERATION_def* next;
};

// A big file added with FILESYS_addbig. Size 0x14 (SSX 3 also keeps the memory flags).
struct FILEBIG_def {
    /* 0x00 */ void* header;
    /* 0x04 */ int headersize;
    /* 0x08 */ HANDLE_def* handle;     // the big file's own open file
    /* 0x0C */ FILEOPERATION_def* fop; // the addbig operation
    /* 0x10 */ FILEBIG_def* next;
};

// An open file. A file on the device keeps its device handle in info.fh; a member of a big file keeps the big file in
// info.pBig and its offset there in bigoffset. Size 0x10C (SSX 3 also keeps the start sector).
struct HANDLE_def {
    /* 0x000 */ union {
        int fh;
        FILEBIG_def* pBig;
    } info;
    /* 0x004 */ int length;
    /* 0x008 */ int bigoffset; // 0 for a file on the device
    /* 0x00C */ char name[FILE_MAXNAME];
};

// The file system's state. Size 0x34.
// waitlevel is volatile, as in SSX 3: iFILESYS_CommandCompleteCallback changes it on the disc reader thread, and its asm
// reads it again straight after storing it. exec points to a volatile operation in the PSP debug info.
struct FILE_FILEDEVICE {
    /* 0x00 */ int maxfileops;  // operation slots
    /* 0x04 */ int maxopen;     // open-file slots
    /* 0x08 */ int minpriority; // the lowest priority (highest number) an operation may start with
    /* 0x0C */ int numopsqueued;
    /* 0x10 */ volatile int waitlevel;
    /* 0x14 */ MUTEX mutex;
    /* 0x20 */ volatile FILEOPERATION_def* exec; // the operation being run
    /* 0x24 */ FILEOPERATION_def* oplist;  // maxfileops operations, then maxopen handles
    /* 0x28 */ char* handlelist;           // maxopen HANDLE_defs
    /* 0x2C */ FILEOPERATION_def* opqhead; // queued operations, by priority
    /* 0x30 */ FILEBIG_def* bigfilelist;   // the added big files
};

extern FILE_FILEDEVICE gFileDevice;
extern char currentdirectory[];      // the current directory
extern const char* hostroot; // the disc prefix, "cd:"
extern int opcount;         // the next operation's count, 1 to 0xFFFFF
// Descriptive name: the file library's allocator.
extern void* (*gFileAlloc)(const char* name, int size, int flags);
// Descriptive name: what the file library frees its blocks with.
extern int (*gFileFree)(void* block);

extern "C" {
int FILESYS_initadr(int handles, int names, int ops, void* buffer);
void iFILESYS_ExecCommand(FILEOPERATION_def* command);
void iFILE_addbigopencallback(int op, int result, void* userdata);
void iFILE_addbigreadcallback(int op, int result, void* userdata);
void iFILE_delbigclosecallback(int op, int result, void* userdata);
}
FILEOPERATION_def* reserveop();
void freeop(FILEOPERATION_def* op);
HANDLE_def* reservehandle();
void freehandle(HANDLE_def* handle);
void iFILE_perror(FILEOPERATION_def* fop);

// Descriptive name: the slot of an operation's handle (a variable).
#define OPERATION(op) gFileDevice.oplist[reinterpret_cast<OP_def*>(&(op))->sep.index]

// Whether op (a variable) is a live operation's handle: its slot's handle has the same count.
#define OPVALID(op) (((op) & 0xFFFFF) == (OPERATION(op).op.id & 0xFFFFF))

#endif /* FILESYS_STATE_H */
