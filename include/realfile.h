#ifndef REALFILE_H
#define REALFILE_H

// EA realcore stream library (realcore/file/cmn/stream): layouts from the PSP debug info by way of
// SSX 3, sizes and offsets from Tricky's asm.
// hlafile has its own, different REQUESTSTRUCTtag, defined in hlafile.cpp. Names from SSX 3.

#include "mutex.h"

struct TAPSTRUCTtag;

// STREAMHEADERtag::id while the stream is valid: "STRM". Descriptive name.
#define STREAMID 0x4D525453

// STREAMCHUNKHDR::type of the stream's own marks. Descriptive names.
#define STREAMCHUNK_WRAP -1 // the data goes on at the start of the buffer
#define STREAMCHUNK_FREE -2 // released, or meant for no tap

// The parts of STREAMCHUNKHDR::size while the chunk waits for its tap. Descriptive names.
#define STREAMCHUNK_SIZE 0xFFFFFF
#define STREAMCHUNK_TAP 0xFF000000 // the tap's number

// A buffered read request on a stream. Size 0x124 on the PS2. The names from frommemory on are descriptive.
struct REQUESTSTRUCTtag {
    /* 0x000 */ int id;       // low byte: index in the stream's request array
    /* 0x004 */ int active;   // STREAMREQ_...
    /* 0x008 */ REQUESTSTRUCTtag* prevreq;
    /* 0x00C */ REQUESTSTRUCTtag* nextreq;
    /* 0x010 */ int frommemory;  // 1 for STREAM_queuemem's, 0 for a file
    /* 0x014 */ char name[0x100]; // the file's
    /* 0x114 */ char* data;      // of a request from memory: what is still to be copied
    /* 0x118 */ int offset;      // where to start in the file; of a request from memory its size
    /* 0x11C */ int endtype;     // the type of the chunk that ends the request
    /* 0x120 */ char* start;     // where its data starts in the buffer
};

// Routes chunks whose (type & mask) == value to a tap. Size 0xC.
struct FILTERSTRUCTtag {
    /* 0x0 */ int mask;
    /* 0x4 */ int value;
    /* 0x8 */ int tapnum;
};

// A chunk header in the stream data. Size 0x8.
struct STREAMCHUNKHDR {
    /* 0x0 */ int type;
    /* 0x4 */ int size; // with the header; in the buffer the tap number is in the top byte until STREAM_get
};

// A stream. Size 0x178 (SSX 3 adds a word to the mutex and a read block size).
struct STREAMHEADERtag {
    /* 0x000 */ int id; // 'STRM' while the stream is valid
    /* 0x004 */ MUTEX mutex;
    /* 0x010 */ REQUESTSTRUCTtag* request;
    /* 0x014 */ int requests;
    /* 0x018 */ FILTERSTRUCTtag* filter;
    /* 0x01C */ int filters;
    /* 0x020 */ TAPSTRUCTtag* tap;
    /* 0x024 */ int taps;
    /* 0x028 */ char* actualbufferstart;
    /* 0x02C */ char* bufferstart;
    /* 0x030 */ char* bufferend;
    /* 0x034 */ int state; // STREAM_...
    /* 0x038 */ int prioritylow;
    /* 0x03C */ int priorityhigh;
    /* 0x040 */ int greedylevel;
    /* 0x044 */ int greedystate;
    /* 0x048 */ int bufferusage;
    /* 0x04C */ char* datastart;
    /* 0x050 */ char* datatail;
    /* 0x054 */ char* dataend;
    /* 0x058 */ REQUESTSTRUCTtag* firstreq;
    /* 0x05C */ REQUESTSTRUCTtag* curreq;
    /* 0x060 */ REQUESTSTRUCTtag* lastreq;
    /* 0x064 */ REQUESTSTRUCTtag* freereq;
    /* 0x068 */ char fname[256];
    /* 0x168 */ int fhandle;
    /* 0x16C */ int foffset;
    /* 0x170 */ int fop;
    /* 0x174 */ int readsize;
};

// A reader's tap on a stream. Size 0x10.
struct TAPSTRUCTtag {
    /* 0x0 */ STREAMHEADERtag* stream;
    /* 0x4 */ int tapnum;
    /* 0x8 */ int gettable;
    /* 0xC */ char* getptr;
};

void restartstream(STREAMHEADERtag* stream, int priority);

#endif /* REALFILE_H */
