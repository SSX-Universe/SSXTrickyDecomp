#ifndef STREAM_H
#define STREAM_H

// EA's stream library (C): reads files in chunks in the background.

// What STREAM_state returns. Descriptive names.
#define STREAM_IDLE 0
#define STREAM_READING 1
#define STREAM_FULL 2 // waits until enough of the buffer has been released

// What STREAM_requeststate returns. Descriptive names.
#define STREAMREQ_FREE 0
#define STREAMREQ_QUEUED 1
#define STREAMREQ_READING 2
#define STREAMREQ_READ 3 // completely, but some of it may still be in the buffer
#define STREAMREQ_CANCELLED 4

#ifdef __cplusplus
extern "C" {
#endif

// The size of what STREAM_create needs besides the data buffer.
int STREAM_overhead(int requests, int filters, int taps);
// Makes a stream in buffer; returns its first tap's handle, or 0.
int STREAM_create(int requests, int filters, int taps, void* buffer, int bufferSize);
void STREAM_setfilter(int handle, int filternum, int mask, int value, int tapnum);
void STREAM_destroy(int handle);
// PSP name; ends with the stream state at 0. STREAM_destroy calls it first.
void STREAM_kill(int handle);
int STREAM_queuefile(int handle, const char* fileName, int offset, int id);
int STREAM_queuemem(int handle, void* data, int size, int id);
void STREAM_cancelrequest(int handle, int request);
// The next chunk that has arrived, or 0; it is held until released.
unsigned char* STREAM_get(int handle);
void STREAM_release(int handle, void* chunk);
// Nonzero when everything queued has been read and the tap has nothing left to get. Descriptive name.
int STREAM_isendofstream(int handle);
// The names below are not in the PSP build; they come from FIFA 2005's and NASCAR 2005's symbols, through the SSX 3 decomp.
// The priorities of the stream's file operation: low normally, high while it reads greedily.
void STREAM_setpriority(int handle, int low, int high);
// Sets a stream's greedystate; when it is set while the stream is reading, raises its file operation to the
// stream's high priority.
void STREAM_setgreedystate(int handle, int greedy);
// Sets the buffer usage below which the stream is greedy, and updates the greedy state when the usage is across it.
void STREAM_setgreedylevel(int handle, int level);
// The handle of tap number tapnum (1-based) of the handle's stream, or 0.
int STREAM_taphandle(int handle, int tapnum);
// The handle's tap's gettable count, its stream's state and its stream's buffer size; 0 for a bad handle.
int STREAM_gettable(int handle);
int STREAM_state(int handle);
int STREAM_buffersize(int handle);
// The handle's tap number, and how much of the stream's buffer is in use (in no symbol table).
int STREAM_tapnum(int handle); // descriptive name
int STREAM_bufferusage(int handle); // descriptive name
// The id of the request the tap's next chunk belongs to, and the state of a request.
int STREAM_taprequestid(int handle); // descriptive name
int STREAM_requeststate(int handle, int request); // descriptive name

#ifdef __cplusplus
}
#endif

#endif /* STREAM_H */
