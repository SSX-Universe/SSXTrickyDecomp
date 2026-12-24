#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "video/videostreamman.h"
#include "bx/appman.h"
#include "realmem.h"
#include "realstream.h"
#include "render/graphicsman.h"
#include "string.h"
#endif

INCLUDE_ASM("video/videostreamman", __12cVideoStreamii);
#ifdef SKIP_ASM
cVideoStream::cVideoStream(int width, int height)
{
    LastFrameTick = 0;
    UpdateTicks = 0;
    Width = width;
    Height = height;
    Ended = 0;
    Loop = 0;
    FileOpen = 0;
    FramesPerSecond = 10;
    Init();

    UnknownA4.NumMaterials = 4;
    for (int i = 0; i < 4; i++) {
        UnknownA4.Materials[i] = &UnknownA4.Material;
    }
    UnknownA4.Material.Texture = TextureID;
    UnknownA4.Material.Unknown02 = -1;
    UnknownA4.Material.Unknown04 = -1;
    UnknownA4.Material.Unknown06 = -1;
    UnknownA4.Material.Unknown40 = 1;

    int size = STREAM_overhead(2, 1, 1) + 0x18000;
    size += width * height / 2;
    size = size < 0x19000 ? 0x19000 : size;
    StreamBuffer = REAL__MEM_alloc("buffer", size, 0);
    Stream = STREAM_create(2, 1, 1, StreamBuffer, 0x19000);
    StreamRequest = 0;
}
#endif

INCLUDE_ASM("video/videostreamman", _$_12cVideoStream);
#ifdef SKIP_ASM
cVideoStream::~cVideoStream()
{
    if (FileOpen) {
        Stop();
    }
    STREAM_destroy(Stream);
    REAL__MEM_free(StreamBuffer);
    freeFrameShape();
}
#endif

INCLUDE_ASM("video/videostreamman", Init__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::Init()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    FrameShape = AllocStreamShape(Width, Height, 1);
    FrameSize = Width * Height * 2;
    MEM_fill(FrameShape + 1, 0, FrameSize);
    TextureID = graphics->AddTexture(FrameShape, "vbuf", GM_TEXTYPE_DYNAMIC);
}
#endif

INCLUDE_ASM("video/videostreamman", DecompressStreamChunk__12cVideoStreamPUc);
#ifdef SKIP_ASM
void cVideoStream::DecompressStreamChunk(unsigned char* data)
{
    data[0] = 0x60;
    SHAPE* shape = static_cast<SHAPE*>(UnpackStreamingShape(data));
    MEM_copy(FrameShape + 1, shape + 1, FrameSize);
    REAL__MEM_free(shape);
    FrameReady = 1;
}
#endif

INCLUDE_ASM("video/videostreamman", freeFrameShape__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::freeFrameShape()
{
    REAL__MEM_free(FrameShape);
}
#endif

INCLUDE_ASM("video/videostreamman", OpenFile__12cVideoStreamPCcii);
#ifdef SKIP_ASM
void cVideoStream::OpenFile(const char* path, int loop, int framesPerSecond)
{
    if (FileOpen) {
        return;
    }
    Loop = loop;
    FileOpen = 1;
    if (framesPerSecond <= 0) {
        framesPerSecond = 1;
    } else if (framesPerSecond > 30) {
        framesPerSecond = 30;
    }
    FramesPerSecond = framesPerSecond;
    libc__strcpy_newlib_(Path, path);
    Ended = 0;
    StreamRequest = STREAM_queuefile(Stream, Path, 0, 0);
    LastFrameTick = 0;
    UpdateTicks = 0;
}
#endif

INCLUDE_ASM("video/videostreamman", Stop__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::Stop()
{
    if (FileOpen) {
        FileOpen = 0;
        STREAM_cancelrequest(Stream, StreamRequest);
    }
}
#endif

INCLUDE_ASM("video/videostreamman", recreateStream__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::recreateStream()
{
    Stop();
    STREAM_destroy(Stream);
    Stream = STREAM_create(2, 1, 1, StreamBuffer, 0x19000);
}
#endif

INCLUDE_ASM("video/videostreamman", Update__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::Update()
{
    if (!FileOpen || Ended) {
        return;
    }
    UpdateTicks++;
    if (UpdateTicks - LastFrameTick < 60 / FramesPerSecond) {
        return;
    }
    unsigned char* chunk = STREAM_get(Stream);
    if (chunk) {
        LastFrameTick = UpdateTicks;
        // Nothing reads it: retail copies the chunk's first word to the stack.
        int header[2];
        header[0] = *reinterpret_cast<int*>(chunk);
        DecompressStreamChunk(chunk + 8);
        STREAM_release(Stream, chunk);
    }
    if (STREAM_isendofstream(Stream)) {
        if (Loop) {
            StreamRequest = STREAM_queuefile(Stream, Path, 0, 0);
        } else {
            Ended = 1;
            Stop();
        }
    }
}
#endif

INCLUDE_ASM("video/videostreamman", UploadShape__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::UploadShape()
{
    if (FrameReady && FileOpen) {
        FrameReady = 0;
        cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(TextureID, FrameShape);
    }
}
#endif

INCLUDE_ASM("video/videostreamman", AllocStreamShape__12cVideoStreamiii);
#ifdef SKIP_ASM
SHAPE* cVideoStream::AllocStreamShape(int width, int height, int format)
{
    int type;
    int pixelSize;
    int size;
    switch (format) {
    case 0:
        pixelSize = (width * height) >> 1;
        size = pixelSize + sizeof(SHAPE);
        break;
    case 1:
        pixelSize = width * height * 2;
        size = pixelSize + sizeof(SHAPE);
        type = SHAPE_type(16);
        break;
    case 2:
        pixelSize = width * height;
        size = pixelSize + sizeof(SHAPE);
        size += sizeof(SHAPE) + 0x400;
        type = SHAPE_type(8);
        break;
    }

    char* data = new ("VidStreamShape", 0) char[size];
    SHAPE* shape = reinterpret_cast<SHAPE*>(data);
    SHAPE* clut = reinterpret_cast<SHAPE*>(data + (pixelSize + sizeof(SHAPE)));
    MEM_fill(shape, 0, sizeof(SHAPE));
    shape->type = type;
    shape->width = width;
    shape->height = height;
    if (format == 2) {
        int clutType = SHAPE_cluttype(32);
        shape->next = reinterpret_cast<char*>(clut) - data;
        MEM_fill(clut, 0, sizeof(SHAPE));
        clut->type = clutType;
        clut->width = 256;
        clut->height = 1;
        unsigned char* colour = reinterpret_cast<unsigned char*>(clut + 1);
        for (int i = 0; i < 256; i++) {
            colour[2] = i;
            colour[1] = i;
            colour[0] = i;
            colour[3] = 255;
            colour += 4;
        }
    }
    return shape;
}
#endif

INCLUDE_ASM("video/videostreamman", __15cVideoStreamMani);
#ifdef SKIP_ASM
cVideoStreamMan::cVideoStreamMan(int bucket) : cBxObjNode(bucket)
{
    NumStreams = 0;
    for (int i = 0; i < 3; i++) {
        Unknown1C[i] = 0;
    }
}
#endif

INCLUDE_ASM("video/videostreamman", _$_15cVideoStreamMan);
#ifdef SKIP_ASM
cVideoStreamMan::~cVideoStreamMan()
{
    for (int i = 0; i < NumStreams; i++) {
        delete Streams[i];
    }
}
#endif

INCLUDE_ASM("video/videostreamman", CreateVideoStream__15cVideoStreamManii);
#ifdef SKIP_ASM
bool cVideoStreamMan::CreateVideoStream(int width, int height)
{
    if (NumStreams >= 3) {
        return false;
    }
    Streams[NumStreams] = new ("VideoStream", 0) cVideoStream(width, height);
    NumStreams++;
    return true;
}
#endif

INCLUDE_ASM("video/videostreamman", OpenFile__15cVideoStreamManPCciiii);
#ifdef SKIP_ASM
int cVideoStreamMan::OpenFile(const char* path, int width, int height, int loop, int framesPerSecond)
{
    for (int i = 0; i < NumStreams; i++) {
        if (Streams[i]->FileOpen && libc__strcmp(Streams[i]->Path, path) == 0 && Streams[i]->Loop == loop
            && Streams[i]->FramesPerSecond == framesPerSecond) {
            Unknown1C[i]++;
            return i;
        }
    }
    for (int i = 0; i < NumStreams; i++) {
        if (!Streams[i]->FileOpen && Streams[i]->Width == width && Streams[i]->Height == height) {
            Streams[i]->OpenFile(path, loop, framesPerSecond);
            Unknown1C[i]++;
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("video/videostreamman", releaseStream__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::releaseStream(int slot)
{
    if (Unknown1C[slot] == 0) {
        return 0;
    }
    if (--Unknown1C[slot] == 0) {
        Streams[slot]->Stop();
    }
    return Unknown1C[slot];
}
#endif

INCLUDE_ASM("video/videostreamman", resetStream__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::resetStream(int slot)
{
    if (Unknown1C[slot] > 0) {
        Unknown1C[slot]--;
    }
    if (Unknown1C[slot] == 0) {
        Streams[slot]->recreateStream();
    }
    return Unknown1C[slot];
}
#endif

INCLUDE_ASM("video/videostreamman", resetAll__15cVideoStreamMan);
#ifdef SKIP_ASM
void cVideoStreamMan::resetAll()
{
    for (int i = 0; i < NumStreams; i++) {
        resetStream(i);
    }
}
#endif

INCLUDE_ASM("video/videostreamman", GetGsMemoryHandle__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::GetGsMemoryHandle(int slot)
{
    if (Unknown1C[slot] <= 0) {
        return -1;
    }
    return Streams[slot]->TextureID;
}
#endif

INCLUDE_ASM("video/videostreamman", getMaterial__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::getMaterial(int slot)
{
    if (Unknown1C[slot] <= 0) {
        return 0;
    }
    return reinterpret_cast<int>(&Streams[slot]->UnknownA4);
}
#endif

INCLUDE_ASM("video/videostreamman", update__15cVideoStreamMan);
#ifdef SKIP_ASM
void cVideoStreamMan::update()
{
    for (int i = 0; i < NumStreams; i++) {
        if (Unknown1C[i] > 0) {
            Streams[i]->Update();
        }
    }
}
#endif

INCLUDE_ASM("video/videostreamman", render__15cVideoStreamMan);
#ifdef SKIP_ASM
void cVideoStreamMan::render()
{
    for (int i = 0; i < NumStreams; i++) {
        if (Unknown1C[i] > 0) {
            Streams[i]->UploadShape();
        }
    }
}
#endif

INCLUDE_ASM("video/videostreamman", getStreamStatus__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::getStreamStatus(int slot)
{
    return Streams[slot]->Ended;
}
#endif

INCLUDE_RODATA("video/videostreamman", _vt$15cVideoStreamMan);

INCLUDE_ASM("video/videostreamman", __tf15cVideoStreamMan);

INCLUDE_ASM("video/videostreamman", func_00200350);
