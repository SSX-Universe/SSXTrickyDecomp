#include "common.h"
#include "stream.h"
#include "filesys_internal.h"
#include "realfile.h"
#include "realthread.h"
#include "string.h"

#ifdef SKIP_ASM
int validatehandle(int handle, STREAMHEADERtag** stream, TAPSTRUCTtag** tap);
int inbetween(char* start, char* end, char* ptr);
void decbufferusage(STREAMHEADERtag* stream, int size);
REQUESTSTRUCTtag* getfreerequest(STREAMHEADERtag* stream);
void queuerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req);
REQUESTSTRUCTtag* locaterequest(STREAMHEADERtag* stream, int id);
void freerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req);
int filterchunk(STREAMHEADERtag* stream, STREAMCHUNKHDR* chunk);
int parsechunks(STREAMHEADERtag* stream);
void opencallback(int op, int result, void* userdata);
void readcallback(int op, int result, void* userdata);
void startnextrequest(STREAMHEADERtag* stream, int priority);
#endif

INCLUDE_ASM("realcore/file/cmn/stream", validatehandle__FiPP15STREAMHEADERtagPP12TAPSTRUCTtag);
#ifdef SKIP_ASM
// A stream handle is its tap's address; returns nonzero when the handle is bad.
int validatehandle(int handle, STREAMHEADERtag** stream, TAPSTRUCTtag** tap)
{
    TAPSTRUCTtag* t = reinterpret_cast<TAPSTRUCTtag*>(handle);
    STREAMHEADERtag* s;
    if (t == 0) {
        return 1;
    }
    s = t->stream;
    if (s->id != STREAMID) {
        return 1;
    }
    *tap = t;
    *stream = s;
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", inbetween__FPcN20);
#ifdef SKIP_ASM
// Whether ptr lies in [start, end) of a circular buffer; end may have wrapped below start.
int inbetween(char* start, char* end, char* ptr)
{
    if (start <= end) {
        return ptr >= start && ptr < end;
    }
    return ptr >= start || ptr < end;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", decbufferusage__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Takes size bytes off the stream's buffer usage. When that drops it below the greedy level, the stream turns
// greedy again and a running read goes back to the high priority.
void decbufferusage(STREAMHEADERtag* stream, int size)
{
    int oldusage;
    int usage;

    MUTEX_lock(&stream->mutex);
    oldusage = stream->bufferusage;
    usage = oldusage - size;
    stream->bufferusage = usage;
    MUTEX_unlock(&stream->mutex);
    if (oldusage >= stream->greedylevel && usage < stream->greedylevel) {
        stream->greedystate = 1;
        if (stream->state == STREAM_READING) {
            FILESYS_priorityop(stream->fop, stream->priorityhigh);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", getfreerequest__FP15STREAMHEADERtag);
#ifdef SKIP_ASM
// Descriptive name: counts the ids of the stream requests, in steps of 0x100.
static int gStreamRequestIds;

// Takes a request off the stream's free list and gives it a new id (the index byte is kept).
REQUESTSTRUCTtag* getfreerequest(STREAMHEADERtag* stream)
{
    REQUESTSTRUCTtag* req;
    MUTEX_lock(&stream->mutex);
    req = 0;
    if (stream->freereq != 0) {
        req = stream->freereq;
        stream->freereq = req->nextreq;
        gStreamRequestIds += 0x100;
        if (gStreamRequestIds == 0) {
            gStreamRequestIds = 0x100;
        }
        req->id = (req->id & 0xFF) | gStreamRequestIds;
    }
    MUTEX_unlock(&stream->mutex);
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Appends a request to the stream's request list.
void queuerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req)
{
    req->nextreq = 0;
    req->active = STREAMREQ_QUEUED;
    MUTEX_lock(&stream->mutex);
    if (stream->lastreq == 0) {
        req->prevreq = 0;
        stream->firstreq = req;
        stream->curreq = req;
        stream->lastreq = req;
    } else {
        req->prevreq = stream->lastreq;
        stream->lastreq->nextreq = req;
        stream->lastreq = req;
    }
    MUTEX_unlock(&stream->mutex);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", locaterequest__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
REQUESTSTRUCTtag* locaterequest(STREAMHEADERtag* stream, int id)
{
    int index = id & 0xFF;
    REQUESTSTRUCTtag* req;
    if (index >= stream->requests) {
        return 0;
    }
    req = &stream->request[index];
    if (id != req->id) {
        return 0;
    }
    if (req->active == STREAMREQ_FREE) {
        req = 0;
    }
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", freerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Unlinks a request from the stream's request list and puts it on the free list.
void freerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req)
{
    if (req == stream->firstreq) {
        stream->firstreq = req->nextreq;
    } else {
        req->prevreq->nextreq = req->nextreq;
    }
    if (req == stream->lastreq) {
        stream->lastreq = req->prevreq;
    } else {
        req->nextreq->prevreq = req->prevreq;
    }
    if (req == stream->curreq) {
        stream->curreq = req->nextreq ? req->nextreq : req->prevreq;
    }
    req->active = STREAMREQ_FREE;
    req->nextreq = stream->freereq;
    stream->freereq = req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", filterchunk__FP15STREAMHEADERtagP14STREAMCHUNKHDR);
#ifdef SKIP_ASM
// The tap a chunk goes to: the first filter whose mask and value match its type, or -2 for none.
int filterchunk(STREAMHEADERtag* stream, STREAMCHUNKHDR* chunk)
{
    int i = 0;
    int type = chunk->type;
    while (i < stream->filters) {
        FILTERSTRUCTtag* filter = &stream->filter[i];
        if ((type & filter->mask) == filter->value) {
            return filter->tapnum;
        }
        i++;
    }
    return -2;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", parsechunks__FP15STREAMHEADERtag);
#ifdef SKIP_ASM
// Hands the complete chunks that have been read to their taps. Returns 1 after the chunk that ends the current
// request (its type is the request's endtype); 0 when more data is needed or the request was cancelled.
int parsechunks(STREAMHEADERtag* stream)
{
    REQUESTSTRUCTtag* req = stream->curreq;
    STREAMCHUNKHDR* chunk;
    int size;
    int tapnum;
    int cancelled;

    while (stream->dataend - stream->datatail >= static_cast<int>(sizeof(STREAMCHUNKHDR))
           && ((size = (chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datatail))->size) & STREAMCHUNK_TAP) == 0
           && stream->datatail + size <= stream->dataend) {
        if (chunk->type == req->endtype) {
            int offset = reinterpret_cast<int>(stream->datatail) & 0x3F;
            size = ((size + offset + 0x3F) & ~0x3F) - offset;
        }
        tapnum = filterchunk(stream, chunk);
        if (tapnum < 0) {
            MUTEX_lock(&stream->mutex);
            cancelled = req->active == STREAMREQ_CANCELLED;
            if (!cancelled) {
                chunk->type = STREAMCHUNK_FREE;
                stream->datatail += size;
            }
            MUTEX_unlock(&stream->mutex);
        } else {
            chunk->size = size | (tapnum << 24);
            MUTEX_lock(&stream->mutex);
            cancelled = req->active == STREAMREQ_CANCELLED;
            if (!cancelled) {
                TAPSTRUCTtag* tap = &stream->tap[tapnum - 1];
                int oldusage;
                int usage;
                tap->gettable += size;
                if (tap->gettable == size) {
                    tap->getptr = reinterpret_cast<char*>(chunk);
                }
                oldusage = stream->bufferusage;
                usage = oldusage + size;
                stream->bufferusage = usage;
                stream->datatail += size;
                if (oldusage < stream->greedylevel && usage >= stream->greedylevel) {
                    stream->greedystate = 0;
                }
            }
            MUTEX_unlock(&stream->mutex);
        }
        if (cancelled) {
            if (chunk->type != req->endtype) {
                int offset = reinterpret_cast<int>(stream->datatail) & 0x3F;
                size = ((size + offset + 0x3F) & ~0x3F) - offset;
                chunk->size = size | (tapnum << 24);
            }
            break;
        }
        if (chunk->type == req->endtype) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", opencallback__FiiPv);
#ifdef SKIP_ASM
void opencallback(int op, int result, void* userdata)
{
    STREAMHEADERtag* stream = static_cast<STREAMHEADERtag*>(userdata);
    stream->fhandle = FILESYS_completeop(stream->fop);
    if (stream->fhandle != 0) {
        restartstream(stream, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", closecallback__FiiPv);
#ifdef SKIP_ASM
void opencallback(int op, int result, void* userdata);

// The stream's file was closed: reopen it, and restart the stream once the open finishes.
void closecallback(int op, int result, void* userdata)
{
    STREAMHEADERtag* stream = static_cast<STREAMHEADERtag*>(userdata);
    FILESYS_completeop(stream->fop);
    stream->fop = FILESYS_open(stream->fname, FILEMODE_READ, stream->priorityhigh, stream);
    if (stream->fop != 0) {
        FILESYS_callbackop(stream->fop, opencallback);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", readcallback__FiiPv);
#ifdef SKIP_ASM
int parsechunks(STREAMHEADERtag* stream);
void startnextrequest(STREAMHEADERtag* stream, int priority);

// A read finished: account for the bytes, parse the chunks, then either read more or move to the next request.
void readcallback(int op, int result, void* userdata)
{
    STREAMHEADERtag* stream = static_cast<STREAMHEADERtag*>(userdata);
    REQUESTSTRUCTtag* req = stream->curreq;
    int size;
    int done;
    int parsed;
    if (req->frommemory == 1) {
        size = stream->readsize;
        done = stream->foffset + size >= req->offset;
    } else {
        size = FILESYS_completeop(stream->fop);
        done = size < stream->readsize;
    }
    stream->foffset += size;
    stream->dataend += size;
    parsed = parsechunks(stream);
    if (req->active == STREAMREQ_CANCELLED) {
        startnextrequest(stream, stream->priorityhigh);
    } else if (done || parsed != 0) {
        MUTEX_lock(&stream->mutex);
        if (req->active != STREAMREQ_CANCELLED) {
            req->active = STREAMREQ_READ;
        }
        MUTEX_unlock(&stream->mutex);
        startnextrequest(stream, stream->priorityhigh);
    } else {
        restartstream(stream, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", startnextrequest__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Steps to the next request. Returns 0 if it did or if the current request is still queued, and 1 if there is none
// left. Descriptive name.
static inline int advancerequest(STREAMHEADERtag* stream)
{
    REQUESTSTRUCTtag* cur = stream->curreq;
    if (cur == 0) {
        return 1;
    }
    if (cur->active == STREAMREQ_QUEUED) {
        return 0;
    }
    if (cur->nextreq == 0) {
        return 1;
    }
    stream->curreq = cur->nextreq;
    return 0;
}

// Moves to the next request unless the current one is still queued; with none left the stream goes idle.
// A request from memory restarts the stream at offset 0. Any other request starts at its offset; the stream restarts at
// once if its file is already open, and otherwise opens it (or closes the old file first).
void startnextrequest(STREAMHEADERtag* stream, int priority)
{
    REQUESTSTRUCTtag* req = 0;
    int done;

    MUTEX_lock(&stream->mutex);
    done = advancerequest(stream);
    if (done != 0) {
        stream->state = STREAM_IDLE;
    } else {
        req = stream->curreq;
        req->start = stream->datatail;
        req->active = STREAMREQ_READING;
    }
    MUTEX_unlock(&stream->mutex);
    if (done != 0) {
        return;
    }
    stream->dataend = stream->datatail;
    if (req->frommemory == 1) {
        stream->foffset = 0;
    } else {
        stream->foffset = req->offset;
        if (libc__strcmp(req->name, stream->fname) != 0) {
            libc__strcpy_newlib_(stream->fname, req->name);
            if (stream->fhandle == 0) {
                stream->fop = FILESYS_open(stream->fname, FILEMODE_READ, priority, stream);
                if (stream->fop != 0) {
                    FILESYS_callbackop(stream->fop, opencallback);
                }
            } else {
                stream->fop = FILESYS_close(stream->fhandle, priority, stream);
                if (stream->fop != 0) {
                    FILESYS_callbackop(stream->fop, closecallback);
                }
            }
            return;
        }
    }
    restartstream(stream, priority);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", restartstream__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Reclaims the released chunks and the requests behind them, then reads the next block. When too little is left at
// the end of the buffer, the unparsed bytes move back to its start. With no room the stream stops (STREAM_FULL).
void restartstream(STREAMHEADERtag* stream, int priority)
{
    REQUESTSTRUCTtag* req;
    REQUESTSTRUCTtag* next;
    int space;
    int partial;
    STREAMCHUNKHDR* chunk;

    while (stream->datastart != stream->datatail) {
        chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datastart);
        if (chunk->type == STREAMCHUNK_WRAP) {
            stream->datastart = stream->bufferstart;
        } else if (chunk->type == STREAMCHUNK_FREE) {
            stream->datastart += chunk->size;
        } else {
            break;
        }
    }
    MUTEX_lock(&stream->mutex);
    for (;;) {
        req = stream->firstreq;
        next = req->nextreq;
        if (next == 0 || next->active == STREAMREQ_QUEUED
            || inbetween(stream->datastart, stream->dataend, next->start - 1)) {
            break;
        }
        freerequest(stream, req);
    }
    MUTEX_unlock(&stream->mutex);
    if (stream->datastart > stream->dataend) {
        space = stream->datastart - stream->dataend - 65;
    } else {
        space = stream->bufferend - stream->dataend - 64;
        if (space < FILEBLOCKSIZE) {
            partial = stream->dataend - stream->datatail;
            if (stream->curreq->frommemory == 1) {
                if (stream->datastart - stream->bufferstart < partial + 1) {
                    stream->state = STREAM_FULL;
                    return;
                }
            } else {
                if (stream->datastart - stream->bufferstart - 64 < partial + 1) {
                    stream->state = STREAM_FULL;
                    return;
                }
            }
            if (partial % 64 == 0 || stream->curreq->frommemory == 1) {
                stream->bufferstart = stream->actualbufferstart;
            } else {
                stream->bufferstart = stream->actualbufferstart + 64 - partial % 64;
            }
            MEM_copy(stream->bufferstart, stream->datatail, partial);
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datatail);
            chunk->type = STREAMCHUNK_WRAP;
            chunk->size = sizeof(STREAMCHUNKHDR);
            stream->datatail = stream->bufferstart;
            stream->dataend = stream->datatail + partial;
            space = stream->datastart - stream->dataend - 1;
        }
    }
    if (space < FILEBLOCKSIZE) {
        stream->state = STREAM_FULL;
        return;
    }
    req = stream->curreq;
    if (req->frommemory == 1) {
        if (req->offset < stream->foffset + space) {
            stream->readsize = req->offset - stream->foffset;
        } else {
            stream->readsize = space;
        }
        MEM_copy(stream->dataend, req->data, stream->readsize);
        req->data += stream->readsize;
        readcallback(0, 0, stream);
    } else {
        stream->readsize = FILEBLOCKSIZE;
        stream->fop = FILESYS_read(stream->fhandle, stream->foffset, stream->dataend, stream->readsize, priority,
                                   stream);
        if (stream->fop != 0) {
            FILESYS_callbackop(stream->fop, readcallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_overhead);
#ifdef SKIP_ASM
// Bytes a stream needs besides its buffer: the header, its requests, filters and taps, and 64 of alignment.
int STREAM_overhead(int requests, int filters, int taps)
{
    return sizeof(STREAMHEADERtag) + requests * sizeof(REQUESTSTRUCTtag) + filters * sizeof(FILTERSTRUCTtag)
         + taps * sizeof(TAPSTRUCTtag) + 64;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_create);
#ifdef SKIP_ASM
// Builds a stream in the caller's buffer: the header, its requests, filters and taps, then the data buffer on a
// 64-byte boundary. Returns the first tap's handle, or 0 when the arguments are out of range.
int STREAM_create(int requests, int filters, int taps, void* buffer, int bufferSize)
{
    STREAMHEADERtag* stream;
    char* data;
    int size;
    int i;

    size = bufferSize - STREAM_overhead(requests, filters, taps);
    if (size < 3 * FILEBLOCKSIZE) {
        return 0;
    }
    if (requests < 2) {
        return 0;
    }
    if (requests > 256) {
        return 0;
    }
    if (filters < 1 || filters > 16) {
        return 0;
    }
    if (taps < 1 || taps > filters) {
        return 0;
    }
    stream = static_cast<STREAMHEADERtag*>(buffer);
    stream->id = STREAMID;
    MUTEX_create(&stream->mutex);
    stream->requests = requests;
    stream->filters = filters;
    stream->taps = taps;
    stream->request = reinterpret_cast<REQUESTSTRUCTtag*>(stream + 1);
    stream->filter = reinterpret_cast<FILTERSTRUCTtag*>(stream->request + requests);
    stream->tap = reinterpret_cast<TAPSTRUCTtag*>(stream->filter + filters);
    stream->state = STREAM_IDLE;
    stream->greedylevel = 0;
    stream->greedystate = 0;
    stream->bufferusage = 0;
    stream->firstreq = 0;
    stream->curreq = 0;
    stream->lastreq = 0;
    data = reinterpret_cast<char*>((reinterpret_cast<int>(stream->tap + taps) & ~0x3F) + 0x40);
    stream->bufferend = static_cast<char*>(buffer) + bufferSize;
    stream->prioritylow = 150;
    stream->priorityhigh = 50;
    stream->actualbufferstart = data;
    stream->bufferstart = data;
    stream->datastart = data;
    stream->datatail = data;
    stream->dataend = data;
    stream->freereq = stream->request;
    memset(stream->fname, 0, sizeof(stream->fname));
    stream->fhandle = 0;
    for (i = 0; i < requests; i++) {
        REQUESTSTRUCTtag* req = &stream->request[i];
        req->id = i;
        req->active = STREAMREQ_FREE;
        req->nextreq = &stream->request[i + 1];
    }
    stream->request[requests - 1].nextreq = 0;
    for (i = 0; i < filters; i++) {
        FILTERSTRUCTtag* f = &stream->filter[i];
        f->mask = 0;
        f->value = 0;
        f->tapnum = 1;
    }
    for (i = 0; i < taps; i++) {
        TAPSTRUCTtag* t = &stream->tap[i];
        t->stream = stream;
        t->tapnum = i + 1;
        t->gettable = 0;
    }
    return reinterpret_cast<int>(stream->tap);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setfilter);
#ifdef SKIP_ASM
// Sets filter number `filternum` (1-based) while the stream is idle. Tap numbers -1 and -2 are allowed besides
// the stream's taps, and the last filter takes only a mask and value of 0.
void STREAM_setfilter(int handle, int filternum, int mask, int value, int tapnum)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;

    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    if (filternum > 0 && filternum <= stream->filters && (filternum != stream->filters || (mask | value) == 0)
        && (tapnum > 0 || tapnum == -1 || tapnum == -2) && tapnum <= stream->taps && stream->state == STREAM_IDLE) {
        FILTERSTRUCTtag* filter = &stream->filter[filternum - 1];
        filter->mask = mask;
        filter->value = value;
        filter->tapnum = tapnum;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_destroy);
#ifdef SKIP_ASM
// Kills the stream, waits for its read to stop, then frees it and closes its file.
void STREAM_destroy(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;

    if (validatehandle(handle, &stream, &tap) == 0) {
        STREAM_kill(handle);
        while (stream->state == STREAM_READING) {
            if (THREAD_iscurrent(0)) {
                SYNCTASK_run(0);
            }
            THREAD_yield(0);
        }
        stream->id = 0;
        MUTEX_destroy(&stream->mutex);
        FILESYS_closesync(stream->fhandle, 100);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setpriority);
#ifdef SKIP_ASM
void STREAM_setpriority(int handle, int low, int high)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    stream->prioritylow = low;
    stream->priorityhigh = high;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setgreedylevel);
#ifdef SKIP_ASM
// Sets the buffer usage below which the stream reads greedily, and switches the greedy state when the
// current usage is on the other side of the new level.
void STREAM_setgreedylevel(int handle, int level)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    int old;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    old = stream->greedylevel;
    stream->greedylevel = level;
    if ((stream->bufferusage < old) != (stream->bufferusage < level)) {
        STREAM_setgreedystate(handle, stream->bufferusage < level);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setgreedystate);
#ifdef SKIP_ASM
void STREAM_setgreedystate(int handle, int greedy)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    stream->greedystate = greedy;
    if (greedy != 0 && stream->state == STREAM_READING) {
        FILESYS_priorityop(stream->fop, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_taphandle);
#ifdef SKIP_ASM
// The handle of the stream's tap number `tapnum` (1-based); 0 when there is no such tap.
int STREAM_taphandle(int handle, int tapnum)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    if (tapnum <= 0 || stream->taps < tapnum) {
        return 0;
    }
    return reinterpret_cast<int>(&stream->tap[tapnum - 1]);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_tapnum);
#ifdef SKIP_ASM
int STREAM_tapnum(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->tapnum;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_queuefile);
#ifdef SKIP_ASM
// Queues a file on the stream and starts the stream if it was idle; returns the request's id (0 on failure).
int STREAM_queuefile(int handle, const char* fileName, int offset, int id)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    int state;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    req = getfreerequest(stream);
    if (req == 0) {
        return 0;
    }
    req->frommemory = 0;
    strncpy(req->name, fileName, sizeof(req->name) - 1);
    req->offset = offset;
    req->endtype = id;
    queuerequest(stream, req);
    MUTEX_lock(&stream->mutex);
    state = stream->state;
    if (state == STREAM_IDLE) {
        stream->state = STREAM_READING;
    }
    MUTEX_unlock(&stream->mutex);
    if (state == STREAM_IDLE) {
        if (stream->greedystate != 0) {
            startnextrequest(stream, stream->priorityhigh);
        } else {
            startnextrequest(stream, stream->prioritylow);
        }
    }
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_queuemem);
#ifdef SKIP_ASM
// Queues chunks already in memory on the stream; returns the request's id (0 on failure). A size of 0 is worked
// out by walking the chunks up to the one of type `id`.
int STREAM_queuemem(int handle, void* data, int size, int id)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    int state;

    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    req = getfreerequest(stream);
    if (req == 0) {
        return 0;
    }
    if (size == 0) {
        STREAMCHUNKHDR* chunk = static_cast<STREAMCHUNKHDR*>(data);
        while (chunk->type != id) {
            size += chunk->size;
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + chunk->size);
        }
        size += chunk->size;
    }
    req->offset = size;
    req->data = static_cast<char*>(data);
    req->endtype = id;
    req->frommemory = 1;
    queuerequest(stream, req);
    MUTEX_lock(&stream->mutex);
    state = stream->state;
    if (state == STREAM_IDLE) {
        stream->state = STREAM_READING;
    }
    MUTEX_unlock(&stream->mutex);
    if (state == STREAM_IDLE) {
        startnextrequest(stream, 0);
    }
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_cancelrequest);
#ifdef SKIP_ASM
// Cancels a request. One that is only queued is freed; otherwise it is marked cancelled and the chunks it
// has already put in the buffer are dropped from every tap.
void STREAM_cancelrequest(int handle, int request)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    char* datastart = 0;
    char* reqstart = 0;
    char* reqend = 0;
    int done;
    int i;

    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    MUTEX_lock(&stream->mutex);
    req = locaterequest(stream, request);
    if (req == 0 || req->active == STREAMREQ_CANCELLED) {
        done = 1;
    } else if (req->active == STREAMREQ_QUEUED) {
        freerequest(stream, req);
        done = 1;
    } else {
        req->active = STREAMREQ_CANCELLED;
        datastart = stream->datastart;
        reqstart = req == stream->firstreq ? datastart : req->start;
        req = req->nextreq;
        reqend = req == 0 || req->active == STREAMREQ_QUEUED ? stream->datatail : req->start;
        done = 0;
    }
    MUTEX_unlock(&stream->mutex);
    if (done != 0) {
        return;
    }
    for (i = 0; i < stream->taps; i++) {
        tap = &stream->tap[i];
        if (tap->gettable > 0) {
            if (inbetween(datastart, reqstart, tap->getptr)) {
                STREAMCHUNKHDR* chunk = reinterpret_cast<STREAMCHUNKHDR*>(reqstart);
                int mask = tap->tapnum << 24;
                while (reinterpret_cast<char*>(chunk) != reqend) {
                    if (chunk->type == STREAMCHUNK_WRAP) {
                        chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->bufferstart);
                    } else {
                        int size = chunk->size & STREAMCHUNK_SIZE;
                        if ((chunk->size & STREAMCHUNK_TAP) == mask) {
                            MUTEX_lock(&stream->mutex);
                            tap->gettable -= size;
                            MUTEX_unlock(&stream->mutex);
                            decbufferusage(stream, size);
                            chunk->type = STREAMCHUNK_FREE;
                            chunk->size = size;
                        }
                        chunk = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + size);
                    }
                }
            } else if (inbetween(reqstart, reqend, tap->getptr)) {
                do {
                    unsigned char* got = STREAM_get(reinterpret_cast<int>(tap));
                    STREAM_release(reinterpret_cast<int>(tap), got);
                } while (tap->gettable > 0 && inbetween(reqstart, reqend, tap->getptr));
            }
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_kill);
#ifdef SKIP_ASM
// Cancels every running request, frees the finished ones and empties the buffer. A stream stopped on a full
// buffer goes idle.
void STREAM_kill(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* chunk;
    REQUESTSTRUCTtag* req;
    int size = 0;
    int i;

    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    req = stream->lastreq;
    if (req == 0) {
        return;
    }
    while (req->active == STREAMREQ_QUEUED || req->active == STREAMREQ_READING) {
        STREAM_cancelrequest(handle, req->id);
        req = stream->lastreq;
    }
    while (stream->firstreq != stream->curreq) {
        freerequest(stream, stream->firstreq);
    }
    stream->curreq->active = STREAMREQ_CANCELLED;
    for (i = 0; i < stream->taps; i++) {
        stream->tap[i].gettable = 0;
    }
    decbufferusage(stream, stream->bufferusage);
    chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datastart);
    while (reinterpret_cast<char*>(chunk) != stream->datatail) {
        if (chunk->type == STREAMCHUNK_WRAP) {
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->bufferstart);
        } else {
            size = chunk->size & STREAMCHUNK_SIZE;
            chunk->type = STREAMCHUNK_FREE;
            chunk->size = size;
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + size);
        }
    }
    if (stream->state == STREAM_FULL) {
        if (reinterpret_cast<char*>(chunk) == stream->bufferstart) {
            stream->bufferstart = stream->datatail = stream->actualbufferstart;
        } else {
            int pad = 64 - (reinterpret_cast<int>(stream->datatail) & 0x3F);
            if (pad == 64) {
                pad = 0;
            }
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datatail - size);
            size += pad;
            chunk->size = size;
            stream->datatail += pad;
        }
        stream->state = STREAM_IDLE;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_get);
#ifdef SKIP_ASM
// Takes the tap's next chunk: its size loses the tap number in the top byte, the tap's gettable count drops by it,
// and the tap moves on to the next chunk tagged with its number (wrapping at the end-of-buffer marker).
unsigned char* STREAM_get(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* chunk;
    STREAMCHUNKHDR* next;
    int size;
    int left;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    if (tap->gettable == 0) {
        return 0;
    }
    chunk = reinterpret_cast<STREAMCHUNKHDR*>(tap->getptr);
    size = chunk->size & STREAMCHUNK_SIZE;
    chunk->size = size;
    MUTEX_lock(&stream->mutex);
    left = tap->gettable - size;
    tap->gettable = left;
    MUTEX_unlock(&stream->mutex);
    if (left > 0) {
        next = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + size);
        while ((next->size & STREAMCHUNK_TAP) != (tap->tapnum << 24)) {
            if (next->type == STREAMCHUNK_WRAP) {
                next = reinterpret_cast<STREAMCHUNKHDR*>(stream->bufferstart);
            } else {
                size = next->size & STREAMCHUNK_SIZE;
                next = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(next) + size);
            }
        }
        tap->getptr = reinterpret_cast<char*>(next);
    }
    return reinterpret_cast<unsigned char*>(chunk);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_release);
#ifdef SKIP_ASM
// Hands a chunk taken with STREAM_get back to the stream: marks it free and takes its size off the buffer
// usage. A stream that stopped on a full buffer starts reading again.
void STREAM_release(int handle, void* chunk)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* hdr = static_cast<STREAMCHUNKHDR*>(chunk);
    int state;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    if (reinterpret_cast<char*>(hdr) < stream->bufferstart
        || stream->bufferend - sizeof(STREAMCHUNKHDR) < reinterpret_cast<char*>(hdr)) {
        return;
    }
    if (hdr->type == STREAMCHUNK_FREE) {
        return;
    }
    hdr->type = STREAMCHUNK_FREE;
    decbufferusage(stream, hdr->size);
    MUTEX_lock(&stream->mutex);
    state = stream->state;
    if (state == STREAM_FULL) {
        stream->state = STREAM_READING;
    }
    MUTEX_unlock(&stream->mutex);
    if (state == STREAM_FULL) {
        if (stream->greedystate != 0) {
            restartstream(stream, stream->priorityhigh);
        } else {
            restartstream(stream, stream->prioritylow);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_gettable);
#ifdef SKIP_ASM
int STREAM_gettable(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->gettable;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_state);
#ifdef SKIP_ASM
int STREAM_state(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->state;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_isendofstream);
#ifdef SKIP_ASM
int STREAM_isendofstream(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    int result;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    result = 0;
    if (stream->state == STREAM_IDLE) {
        result = tap->gettable == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_buffersize);
#ifdef SKIP_ASM
int STREAM_buffersize(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->bufferend - stream->actualbufferstart;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_bufferusage);
#ifdef SKIP_ASM
// Returns how much of the buffer is in use.
int STREAM_bufferusage(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->bufferusage;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_taprequestid);
#ifdef SKIP_ASM
// Returns the id of the request that the tap's next chunk belongs to (0 when the tap
// has nothing to get).
int STREAM_taprequestid(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    char* start;
    char* ptr;

    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    if (tap->gettable == 0) {
        return 0;
    }
    MUTEX_lock(&stream->mutex);
    ptr = tap->getptr;
    req = stream->firstreq;
    start = stream->datastart;
    while (req->nextreq != 0 && req->nextreq->active != 1) {
        char* end = req->nextreq->start;
        if (inbetween(start, end, ptr)) {
            break;
        }
        start = end;
        req = req->nextreq;
    }
    MUTEX_unlock(&stream->mutex);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_requeststate);
#ifdef SKIP_ASM
// Returns the state of a request (0 when the id is not queued).
int STREAM_requeststate(int handle, int request)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;

    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    req = locaterequest(stream, request);
    if (req == 0) {
        return 0;
    }
    return req->active;
}
#endif
