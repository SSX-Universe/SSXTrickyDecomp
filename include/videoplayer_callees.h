#ifndef VIDEOPLAYER_CALLEES_H
#define VIDEOPLAYER_CALLEES_H

// Library functions that the PS2 video player calls, under the executable's symbol names. Unnamed ones keep their
// address; what they do is read from the player's use of them.
#ifdef __cplusplus
extern "C" {
#endif

// EA's stream library. The names and types are SSX 3's (its stream.h).
int REAL__CORE__STREAM_create(int a, int b, int c, void* buffer, int bufferSize);
void REAL__CORE__STREAM_destroy(int handle);
int REAL__CORE__STREAM_queuefile(int handle, const char* fileName, int offset, int id);
unsigned char* REAL__CORE__STREAM_get(int handle);
void REAL__CORE__STREAM_release(int handle, void* chunk);
int REAL__CORE__STREAM_state(int handle);
void STREAM_setfilter(int handle, int filternum, int mask, int value, int tapnum);
int STREAM_taphandle(int handle, int tapnum);
int func_002C7C10(int handle); // how much is buffered
int func_002C7C40(int handle);

// Allocates a named block with an alignment.
void* func_002CCF50(const char* name, int size, int flags, int d, int e);

// SND stream calls (see snd.h).
int func_002D2A88(int a, int b); // the memory a stream needs
int func_002D2DD8(int streamHandle, struct SNDPLAYOPTS* options, int a, int b, void* memory, int size); // create
int func_002D2DB0(int stream, int a, int request); // queue a request of the tapped stream

// Sony's MPEG library. The object isn't modelled beyond the picture size.
struct tMpeg {
    /* 0x00 */ int Width;
    /* 0x04 */ int Height;
    /* 0x08 */ char Unknown08[0x40];
};
void func_002E9E70(void); // set-up
int sceMpegCreate(struct tMpeg* mpeg, void* work, int size);
int sceMpegGetPicture(struct tMpeg* mpeg, void* picture, int size);
int func_002EA150(struct tMpeg* mpeg); // delete
int func_002EA158(struct tMpeg* mpeg, void* data, int size); // queue a piece of the stream
int func_002EA2A8(struct tMpeg* mpeg); // whether the stream has ended
void* func_002EA370(struct tMpeg* mpeg, int type, int (*callback)(struct tMpeg*, void*, void*), void* data);

extern int D_003BB978; // the default allocation flags

#ifdef __cplusplus
}
int func_002CED00(int value); // unnamed: called in every wait loop
#endif

#endif /* VIDEOPLAYER_CALLEES_H */
