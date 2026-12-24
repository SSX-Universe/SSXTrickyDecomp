#ifndef VIDEO_VIDEOSTREAMMAN_H
#define VIDEO_VIDEOSTREAMMAN_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "object/materialrecord.h"

struct SHAPE;

// Descriptive name: the material block of a film, handed out as a tMaterialBlockRecord. Size 0x5C.
struct tVideoStreamMaterialBlock {
    /* 0x00 */ int NumMaterials;
    /* 0x04 */ tMaterialRecord* Materials[4]; // all of them the one below
    /* 0x14 */ tMaterialRecord Material;
};

// What AllocStreamShape makes: the bits of a pixel. Descriptive names.
enum tStreamShapeFormat {
    STREAMSHAPE_4BIT,
    STREAMSHAPE_16BIT,
    STREAMSHAPE_8BIT, // with a palette of greys
};

// Descriptive name: the most films a cVideoStreamMan has.
enum { kMaxVideoStreams = 3 };

// A film decoded into a texture (retail's symbol name). Size 0x118.
class cVideoStream {
public:
    cVideoStream(int width, int height);
    ~cVideoStream();
    void Init();
    void DecompressStreamChunk(unsigned char* data);
    // Descriptive name: frees what Init allocated.
    void freeFrameShape();
    void OpenFile(const char* path, int loop, int framesPerSecond);
    void Stop();
    // Descriptive name: stops the film and makes the stream anew.
    void recreateStream();
    void Update();
    void UploadShape();
    SHAPE* AllocStreamShape(int width, int height, int format); // a tStreamShapeFormat

    // The names of Stream to FileOpen are descriptive.
    /* 0x000 */ char Path[0x80];
    /* 0x080 */ int Stream;
    /* 0x084 */ int StreamRequest; // for the film's file
    /* 0x088 */ void* StreamBuffer;
    /* 0x08C */ int TextureID; // the texture that the frames are uploaded to
    /* 0x090 */ int FrameReady; // 1 when a new frame waits for its upload
    /* 0x094 */ SHAPE* FrameShape; // the current frame
    /* 0x098 */ int FrameSize; // size of its pixels
    /* 0x09C */ int Width;
    /* 0x0A0 */ int Height;
    /* 0x0A4 */ tVideoStreamMaterialBlock Materials;
    /* 0x100 */ int LastFrameTick; // UpdateTicks at the last new frame
    /* 0x104 */ int UpdateTicks; // updates since the file was opened
    /* 0x108 */ int FramesPerSecond;
    /* 0x10C */ int Loop; // starts over at the end of the file
    /* 0x110 */ int Ended; // the film is over
    /* 0x114 */ int FileOpen; // a file is open
};

// The films that are drawn as textures (RTTI name). Size 0x28.
class cVideoStreamMan : public cBxObjNode {
public:
    cVideoStreamMan(int bucket);
    virtual ~cVideoStreamMan();
    virtual void update();
    virtual void render(); // uploads the new frames

    // Makes a slot for films of that size.
    bool CreateVideoStream(int width, int height);
    // Opens a film; returns its slot, or -1 when none of its size is free.
    int OpenFile(const char* path, int width, int height, int loop, int framesPerSecond);
    // Descriptive name: gives a slot's film up, and stops it when nothing else holds it. Returns how many still do.
    int releaseStream(int slot);
    // Descriptive name: the same, but makes the slot's stream anew.
    int resetStream(int slot);
    // Descriptive name: resetStream for every slot.
    void resetAll();
    // The texture of a slot's film, or -1 when the slot isn't in use.
    int GetGsMemoryHandle(int slot);
    // Descriptive name: the tMaterialBlockRecord that a slot's film is drawn with, or 0 when the slot isn't in use.
    int getMaterial(int slot);
    // Descriptive name: whether a slot's film is over.
    int getStreamStatus(int slot);

    /* 0x0C */ int NumStreams;
    /* 0x10 */ cVideoStream* Streams[kMaxVideoStreams];
    /* 0x1C */ int UseCounts[kMaxVideoStreams]; // how many hold each slot
};

#endif /* VIDEO_VIDEOSTREAMMAN_H */
