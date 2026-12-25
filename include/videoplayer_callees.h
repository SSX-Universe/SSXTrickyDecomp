#ifndef VIDEOPLAYER_CALLEES_H
#define VIDEOPLAYER_CALLEES_H

// Library functions that the PS2 video player calls.
#include "stream.h"

#ifdef __cplusplus
extern "C" {
#endif

// SND stream calls (see snd.h).
int SNDSTRM_overheadtap(int requests, int packets); // the memory a stream needs

// Sony's MPEG library. The object isn't modelled beyond the picture's size.
struct tMpeg {
    /* 0x00 */ int Width;
    /* 0x04 */ int Height;
    /* 0x08 */ char Unknown08[0x40]; // see above
};
// Descriptive name: the kind of callback that is called when the decoder needs more data.
#define MPEG_CB_NODATA 1
// Descriptive name: the code that ends an MPEG stream, 00 00 01 B7.
#define MPEG_SEQUENCE_END 0xB7010000

void sceMpegInit(void);
int sceMpegCreate(struct tMpeg* mpeg, void* work, int size);
int sceMpegGetPicture(struct tMpeg* mpeg, void* picture, int macroblocks); // decodes the next picture
int sceMpegDelete(struct tMpeg* mpeg);
int sceMpegAddBs(struct tMpeg* mpeg, void* data, int size); // gives the decoder a piece of the stream
int sceMpegIsEnd(struct tMpeg* mpeg);
// Returns the callback that was there.
void* sceMpegAddCallback(struct tMpeg* mpeg, int type, int (*callback)(struct tMpeg*, void*, void*), void* data);

#ifdef __cplusplus
}
#endif

#endif /* VIDEOPLAYER_CALLEES_H */
