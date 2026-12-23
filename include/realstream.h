#ifndef REALSTREAM_H
#define REALSTREAM_H

// Stream functions of EA's REAL library and the shape helpers that go with them (plain C), under the names the
// executable's symbols give them. The arguments follow the SSX 3 decomp's stream.h.
#ifdef __cplusplus
extern "C" {
#endif

int STREAM_overhead(int numRequests, int Unknown2, int Unknown3);
int REAL__CORE__STREAM_create(int numRequests, int Unknown2, int Unknown3, void* buffer, int bufferSize);
void REAL__CORE__STREAM_destroy(int handle);
int REAL__CORE__STREAM_queuefile(int handle, const char* fileName, int offset, int id);
void REAL__CORE__STREAM_cancel(int handle, int request); // SSX 3's STREAM_cancelrequest
unsigned char* REAL__CORE__STREAM_get(int handle);
void REAL__CORE__STREAM_release(int handle, void* chunk);
int REAL__CORE__STREAM_state(int handle); // SSX 3's STREAM_isendofstream

// Unpacks a shape into a block of its own (or returns it as it is); the caller frees the block.
void* UnpackStreamingShape(void* shape);
// The shape type of a pixel depth.
int func_002C26D8(int depth);
// The shape called name (four letters) of a shape file, or 0.
struct SHAPE* func_002C2528(void* shapes, const char* name);
// Loads a file into a block of its own; the caller frees it.
void* func_002C8A70(const char* path, int flags);

#ifdef __cplusplus
}
#endif

#endif /* REALSTREAM_H */
