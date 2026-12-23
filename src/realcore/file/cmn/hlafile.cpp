#include "common.h"
#include "filesys_internal.h"
#include "mutex.h"

#ifdef SKIP_ASM
// An asynchronous load request (names from SSX 3). Size 0x30. stream.cpp has a different struct of the same name.
struct REQUESTSTRUCTtag {
    /* 0x00 */ int id; // low byte: index in the request array; above it a counter, so stale ids don't match
    /* 0x04 */ REQUESTSTRUCTtag* nextreq;
    /* 0x08 */ int bytesread;
    /* 0x0C */ int releaseflag;
    /* 0x10 */ int cancelflag;
    /* 0x14 */ char* loadaddr;
    /* 0x18 */ void (*callback)(int id); // told the request's id when it finishes
    /* 0x1C */ int fop;                  // the running file operation, 0 once done
    /* 0x20 */ int fhandle;
    /* 0x24 */ int foffset;
    /* 0x28 */ int readsize;
    /* 0x2C */ char* destaddr;
};

// A singly linked list of requests. Size 0x8.
struct REQUESTQUEUE {
    /* 0x0 */ REQUESTSTRUCTtag* head;
    /* 0x4 */ REQUESTSTRUCTtag* tail;
};

extern MUTEX D_004039D8; // guards the requests

REQUESTSTRUCTtag* locaterequest(int id);
void releaserequest(REQUESTSTRUCTtag* req);
void loadfilesizecallback(int op, int result, void* data);
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", queueadd__FP12REQUESTQUEUEP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
void queueadd(REQUESTQUEUE* queue, REQUESTSTRUCTtag* req)
{
    MUTEX_lock(&D_004039D8);
    if (queue->head == 0) {
        queue->head = req;
    } else {
        queue->tail->nextreq = req;
    }
    queue->tail = req;
    req->nextreq = 0;
    MUTEX_unlock(&D_004039D8);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", queuefetch__FP12REQUESTQUEUE);
#ifdef SKIP_ASM
REQUESTSTRUCTtag* queuefetch(REQUESTQUEUE* queue)
{
    REQUESTSTRUCTtag* req;
    MUTEX_lock(&D_004039D8);
    req = 0;
    if (queue->head != 0) {
        req = queue->head;
        queue->head = req->nextreq;
    }
    MUTEX_unlock(&D_004039D8);
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", newrequestid__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", locaterequest__Fi);

INCLUDE_ASM("realcore/file/cmn/hlafile", releaserequest__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", finishrequest__FP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Ends a request's file work: a cancelled request is released (unless its owner is releasing it), otherwise
// its callback is told.
void finishrequest(REQUESTSTRUCTtag* req)
{
    int cancelflag;
    void (*callback)(int id);
    int releaseflag;

    MUTEX_lock(&D_004039D8);
    req->fop = 0;
    cancelflag = req->cancelflag;
    callback = req->callback;
    releaseflag = req->releaseflag;
    MUTEX_unlock(&D_004039D8);
    if (cancelflag != 0) {
        if (releaseflag == 0) {
            releaserequest(req);
        }
    } else if (callback != 0) {
        callback(req->id);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileclosecallback__FiiPv);
#ifdef SKIP_ASM
// Partial, see doc/problematic_functions.md.
void loadfileclosecallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    FILESYS_completeop(req->fop);
    finishrequest(req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilereadcallback__FiiPv);
#ifdef SKIP_ASM
// Partial, see doc/problematic_functions.md.
// One block of a load has been read: queues the next block of at most 0x8000 bytes, or closes the file after a
// short block or a cancel.
void loadfilereadcallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    int size = FILESYS_completeop(req->fop);
    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        req->fop = FILESYS_close(req->fhandle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfileclosecallback);
        }
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilereadcallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilesizecallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileopencallback__FiiPv);
#ifdef SKIP_ASM
// Partial, see doc/problematic_functions.md.
// The file is open: a load into a new buffer asks for the size first, a load at an address starts reading.
void loadfileopencallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    int handle = FILESYS_completeop(req->fop);
    req->fhandle = handle;
    if (handle == 0) {
        finishrequest(req);
    } else if (req->cancelflag != 0) {
        req->fop = FILESYS_close(handle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfileclosecallback);
        }
    } else if (req->loadaddr == 0) {
        req->fop = FILESYS_read(handle, req->foffset, req->destaddr,
                                req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilereadcallback);
        }
    } else {
        req->fop = FILESYS_size(handle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilesizecallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", readfilereadcallback__FiiPv);
#ifdef SKIP_ASM
// Partial, see doc/problematic_functions.md.
// loadfilereadcallback for a read from a file that stays open (ASYNCFILE_read): finishes instead of closing.
void readfilereadcallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    int size = FILESYS_completeop(req->fop);
    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        finishrequest(req);
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, readfilereadcallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002C5C60);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002C5D30);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load__FPCci);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002C5ED0);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_read__FiiPvi);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_setcallback__FiPFi_v);
#ifdef SKIP_ASM
// Sets a request's callback (if it has none); calls it now if the request has already finished.
void ASYNCFILE_setcallback(int id, void (*callback)(int id))
{
    REQUESTSTRUCTtag* req = locaterequest(id);
    if (req != 0 && req->callback == 0) {
        int done;
        MUTEX_lock(&D_004039D8);
        done = req->fop == 0;
        req->callback = callback;
        MUTEX_unlock(&D_004039D8);
        if (done) {
            callback(id);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_getstatus__Fi);
#ifdef SKIP_ASM
// 1 when the request has finished, 0 while it runs, -1 for an unknown handle.
int ASYNCFILE_getstatus(int handle)
{
    REQUESTSTRUCTtag* req;
    int status;
    MUTEX_lock(&D_004039D8);
    req = locaterequest(handle);
    status = req != 0 ? req->fop == 0 : -1;
    MUTEX_unlock(&D_004039D8);
    return status;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release__FiPPvPi);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_cancel__Fi);
#ifdef SKIP_ASM
// Cancels a request: stops its file operation, or frees it at once if nothing is running and nobody is
// releasing it. Returns 1, or -1 when the handle is unknown or already cancelled.
int ASYNCFILE_cancel(int handle)
{
    REQUESTSTRUCTtag* req;
    int fop = 0;
    int cancelflag = 0;
    int releaseflag = 0;

    MUTEX_lock(&D_004039D8);
    req = locaterequest(handle);
    if (req != 0) {
        fop = req->fop;
        cancelflag = req->cancelflag;
        releaseflag = req->releaseflag;
        if (fop != 0 || releaseflag == 0) {
            req->cancelflag = 1;
        }
    }
    MUTEX_unlock(&D_004039D8);
    if (req == 0 || cancelflag != 0 || req->cancelflag == 0) {
        return -1;
    }
    if (fop != 0) {
        FILESYS_cancelop(fop);
    } else if (releaseflag == 0) {
        releaserequest(req);
    }
    return 1;
}
#endif
