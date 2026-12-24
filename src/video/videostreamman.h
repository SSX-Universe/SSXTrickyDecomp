#ifndef VIDEO_VIDEOSTREAMMAN_H
#define VIDEO_VIDEOSTREAMMAN_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "object/materialrecord.h"

struct SHAPE;

// The material a movie is drawn with: a tMaterialRecord with the members the movie sets. Size 0x48.
struct tVideoStreamMaterial { // descriptive name
    /* 0x00 */ short Texture;
    /* 0x02 */ short Unknown02;
    /* 0x04 */ short Unknown04;
    /* 0x06 */ short Unknown06;
    /* 0x08 */ char Unknown08[0x38];
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
};

// The material block of a movie, handed out as a tMaterialBlockRecord. Size 0x5C.
struct tVideoStreamMaterialBlock { // descriptive name
    /* 0x00 */ int NumMaterials;
    /* 0x04 */ tVideoStreamMaterial* Materials[4]; // all of them the one below
    /* 0x14 */ tVideoStreamMaterial Material;
};

// A movie decoded into a texture (the class name comes from the symbol table). Size 0x118.
class cVideoStream {
public:
    cVideoStream(int width, int height);
    ~cVideoStream();
    void Init();
    void DecompressStreamChunk(unsigned char* data);
    // Descriptive name: frees the shape that holds the current frame.
    void freeFrameShape(); // frees what Init allocated
    void OpenFile(const char* path, int loop, int framesPerSecond);
    void Stop();
    // Descriptive name: stops the film and makes the stream anew.
    void recreateStream(); // stops the movie and makes the stream anew
    void Update();
    void UploadShape();
    SHAPE* AllocStreamShape(int width, int height, int format);

    /* 0x000 */ char Path[0x80];
    // Descriptive name: The stream from STREAM_create.
    /* 0x080 */ int Stream; // the stream handle
    // Descriptive name: The request STREAM_queuefile gives.
    /* 0x084 */ int StreamRequest; // the stream request
    // Descriptive name: The buffer given to STREAM_create.
    /* 0x088 */ void* StreamBuffer; // the stream's buffer
    // Descriptive name: The texture the frames are uploaded to.
    /* 0x08C */ int TextureID; // the texture id
    // Descriptive name: Set when a new frame waits for its upload.
    /* 0x090 */ int FrameReady; // 1 when a new frame waits for its upload
    // Descriptive name: The shape that holds the current frame.
    /* 0x094 */ SHAPE* FrameShape; // the current frame
    // Descriptive name: The size of the frame's pixels in bytes.
    /* 0x098 */ int FrameSize; // size of its pixels
    /* 0x09C */ int Width;
    /* 0x0A0 */ int Height;
    /* 0x0A4 */ tVideoStreamMaterialBlock UnknownA4;
    // Descriptive name: The update count at the last new frame.
    /* 0x100 */ int LastFrameTick; // Unknown104 at the last new frame
    // Descriptive name: The updates since the file was opened.
    /* 0x104 */ int UpdateTicks; // updates since the file was opened
    // Descriptive name: The frames per second.
    /* 0x108 */ int FramesPerSecond; // frames per second
    // Descriptive name: Whether the film starts over at its end.
    /* 0x10C */ int Loop; // starts over at the end of the file
    // Descriptive name: Set once the film is over.
    /* 0x110 */ int Ended; // the movie is over
    // Descriptive name: Set while a file is open.
    /* 0x114 */ int FileOpen; // a file is open
};

// The movie manager (retail's RTTI name). Size 0x28.
class cVideoStreamMan : public cBxObjNode {
public:
    cVideoStreamMan(int bucket);
    virtual ~cVideoStreamMan();
    virtual void update();
    virtual void render(); // uploads the new frames

    // Makes a movie slot for files of the given size.
    bool CreateVideoStream(int width, int height);
    // Opens a movie file; returns its slot, or -1 when none of its size is free.
    int OpenFile(const char* path, int width, int height, int loop, int framesPerSecond);
    // Gives a slot's movie up; stops it when nothing else holds it. Returns the count left (unnamed).
    // Descriptive name: Releases a video stream.
    int releaseStream(int slot);
    // The same, but makes the slot's stream anew (unnamed).
    // Descriptive name: releases a video stream, and makes it anew when nothing else holds it.
    int resetStream(int slot);
    // resetStream for every slot (unnamed).
    // Descriptive name: Releases all video streams.
    void resetAll();
    // The texture of a slot's movie, or -1 when the slot is not in use.
    int GetGsMemoryHandle(int slot);
    // The material block a slot's movie is drawn with (unnamed; 0 when the slot is not in use).
    // Descriptive name: returns the material block that a stream's film is drawn with.
    int getMaterial(int slot);
    // Whether a slot's movie is over (unnamed).
    // Descriptive name: Returns the status of a video stream.
    int getStreamStatus(int slot);

    /* 0x0C */ int NumStreams;
    /* 0x10 */ cVideoStream* Streams[3];
    /* 0x1C */ int Unknown1C[3]; // how many hold each slot
};

#endif /* VIDEO_VIDEOSTREAMMAN_H */
