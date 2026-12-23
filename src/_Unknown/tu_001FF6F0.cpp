#include "common.h"
#ifdef SKIP_ASM
#include "video/videostreamman.h"
#include "bx/appman.h"
#include "realmem.h"
#include "realstream.h"
#include "render/ps2graphicsman.h"
#include "string.h"

int SHAPE_isclut(int depth);
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", __12cVideoStreamii);
#ifdef SKIP_ASM
cVideoStream::cVideoStream(int width, int height)
{
    Unknown100 = 0;
    Unknown104 = 0;
    Width = width;
    Height = height;
    Unknown110 = 0;
    Unknown10C = 0;
    Unknown114 = 0;
    Unknown108 = 10;
    Init();

    UnknownA4.NumMaterials = 4;
    for (int i = 0; i < 4; i++) {
        UnknownA4.Materials[i] = &UnknownA4.Material;
    }
    UnknownA4.Material.Texture = Unknown8C;
    UnknownA4.Material.Unknown02 = -1;
    UnknownA4.Material.Unknown04 = -1;
    UnknownA4.Material.Unknown06 = -1;
    UnknownA4.Material.Unknown40 = 1;

    int size = STREAM_overhead(2, 1, 1) + 0x18000;
    size += width * height / 2;
    size = size < 0x19000 ? 0x19000 : size;
    Unknown88 = REAL__MEM_alloc("buffer", size, 0);
    Unknown80 = REAL__CORE__STREAM_create(2, 1, 1, Unknown88, 0x19000);
    Unknown84 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", _$_12cVideoStream);
#ifdef SKIP_ASM
cVideoStream::~cVideoStream()
{
    if (Unknown114) {
        Stop();
    }
    REAL__CORE__STREAM_destroy(Unknown80);
    REAL__MEM_free(Unknown88);
    func_001FF988();
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", Init__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::Init()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    Unknown94 = AllocStreamShape(Width, Height, 1);
    Unknown98 = Width * Height * 2;
    MEM_fill(Unknown94 + 1, 0, Unknown98);
    Unknown8C = graphics->AddTexture(Unknown94, "vbuf", GM_TEXTYPE_DYNAMIC);
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", DecompressStreamChunk__12cVideoStreamPUc);
#ifdef SKIP_ASM
// 99.6%, see doc/problematic_functions.md
void cVideoStream::DecompressStreamChunk(unsigned char* data)
{
    data[0] = 0x60;
    SHAPE* shape = static_cast<SHAPE*>(UnpackStreamingShape(data));
    MEM_copy(Unknown94 + 1, shape + 1, Unknown98);
    REAL__MEM_free(shape);
    Unknown90 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_001FF988__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::func_001FF988()
{
    REAL__MEM_free(Unknown94);
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", OpenFile__12cVideoStreamPCcii);
#ifdef SKIP_ASM
void cVideoStream::OpenFile(const char* path, int loop, int framesPerSecond)
{
    if (Unknown114) {
        return;
    }
    Unknown10C = loop;
    Unknown114 = 1;
    if (framesPerSecond <= 0) {
        framesPerSecond = 1;
    } else if (framesPerSecond > 30) {
        framesPerSecond = 30;
    }
    Unknown108 = framesPerSecond;
    libc__strcpy_newlib_(Path, path);
    Unknown110 = 0;
    Unknown84 = REAL__CORE__STREAM_queuefile(Unknown80, Path, 0, 0);
    Unknown100 = 0;
    Unknown104 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", Stop__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::Stop()
{
    if (Unknown114) {
        Unknown114 = 0;
        REAL__CORE__STREAM_cancel(Unknown80, Unknown84);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_001FFA38__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::func_001FFA38()
{
    Stop();
    REAL__CORE__STREAM_destroy(Unknown80);
    Unknown80 = REAL__CORE__STREAM_create(2, 1, 1, Unknown88, 0x19000);
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", Update__12cVideoStream);
#ifdef SKIP_ASM
// 94.8%, see doc/problematic_functions.md
void cVideoStream::Update()
{
    if (!Unknown114 || Unknown110) {
        return;
    }
    Unknown104++;
    if (Unknown104 - Unknown100 < 60 / Unknown108) {
        return;
    }
    unsigned char* chunk = REAL__CORE__STREAM_get(Unknown80);
    if (chunk) {
        Unknown100 = Unknown104;
        DecompressStreamChunk(chunk + 8);
        REAL__CORE__STREAM_release(Unknown80, chunk);
    }
    if (REAL__CORE__STREAM_state(Unknown80)) {
        if (Unknown10C) {
            Unknown84 = REAL__CORE__STREAM_queuefile(Unknown80, Path, 0, 0);
        } else {
            Unknown110 = 1;
            Stop();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", UploadShape__12cVideoStream);
#ifdef SKIP_ASM
void cVideoStream::UploadShape()
{
    if (Unknown90 && Unknown114) {
        Unknown90 = 0;
        D_00337C58->Unknown724->SetNewTextureData(Unknown8C, Unknown94);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", AllocStreamShape__12cVideoStreamiii);
#ifdef SKIP_ASM
// 93.1%, see doc/problematic_functions.md
SHAPE* cVideoStream::AllocStreamShape(int width, int height, int format)
{
    int type;
    int pixelSize;
    int imageSize;
    int size;
    switch (format) {
    case 0:
        pixelSize = (width * height) >> 1;
        imageSize = pixelSize + sizeof(SHAPE);
        size = imageSize;
        break;
    case 1:
        pixelSize = width * height * 2;
        imageSize = pixelSize + sizeof(SHAPE);
        size = imageSize;
        type = func_002C26D8(16);
        break;
    case 2:
        pixelSize = width * height;
        imageSize = pixelSize + sizeof(SHAPE);
        size = imageSize + sizeof(SHAPE) + 0x400;
        type = func_002C26D8(8);
        break;
    }

    char* data = new ("VidStreamShape", 0) char[size];
    SHAPE* shape = reinterpret_cast<SHAPE*>(data);
    SHAPE* clut = reinterpret_cast<SHAPE*>(data + imageSize);
    MEM_fill(shape, 0, sizeof(SHAPE));
    *reinterpret_cast<unsigned char*>(&shape->Unknown00) = type;
    shape->width = width;
    shape->height = height;
    if (format == 2) {
        int clutType = SHAPE_isclut(32);
        shape->Unknown00 = (shape->Unknown00 & 0xFF) | ((reinterpret_cast<char*>(clut) - data) << 8);
        MEM_fill(clut, 0, sizeof(SHAPE));
        *reinterpret_cast<unsigned char*>(&clut->Unknown00) = clutType;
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

INCLUDE_ASM("_Unknown/tu_001FF6F0", __15cVideoStreamMani);
#ifdef SKIP_ASM
cVideoStreamMan::cVideoStreamMan(int bucket) : cBxObjNode(bucket)
{
    NumStreams = 0;
    for (int i = 0; i < 3; i++) {
        Unknown1C[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", _$_15cVideoStreamMan);
#ifdef SKIP_ASM
// 89.5%, see doc/problematic_functions.md
cVideoStreamMan::~cVideoStreamMan()
{
    for (int i = 0; i < NumStreams; i++) {
        delete Streams[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", CreateVideoStream__15cVideoStreamManii);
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

INCLUDE_ASM("_Unknown/tu_001FF6F0", OpenFile__15cVideoStreamManPCciiii);
#ifdef SKIP_ASM
// 5.7%, see doc/problematic_functions.md
int cVideoStreamMan::OpenFile(const char* path, int width, int height, int loop, int framesPerSecond)
{
    for (int i = 0; i < NumStreams; i++) {
        if (Streams[i]->Unknown114 && libc__strcmp(Streams[i]->Path, path) == 0 && Streams[i]->Unknown10C == loop
            && Streams[i]->Unknown108 == framesPerSecond) {
            Unknown1C[i]++;
            return i;
        }
    }
    for (int i = 0; i < NumStreams; i++) {
        if (!Streams[i]->Unknown114 && Streams[i]->Width == width && Streams[i]->Height == height) {
            Streams[i]->OpenFile(path, loop, framesPerSecond);
            Unknown1C[i]++;
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_00200098__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::func_00200098(int slot)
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

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_002000F0__15cVideoStreamMani);
#ifdef SKIP_ASM
// 90.7%, see doc/problematic_functions.md
int cVideoStreamMan::func_002000F0(int slot)
{
    if (Unknown1C[slot] > 0) {
        Unknown1C[slot]--;
    }
    if (Unknown1C[slot] == 0) {
        Streams[slot]->func_001FFA38();
    }
    return Unknown1C[slot];
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_00200148__15cVideoStreamMan);
#ifdef SKIP_ASM
void cVideoStreamMan::func_00200148()
{
    for (int i = 0; i < NumStreams; i++) {
        func_002000F0(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", GetGsMemoryHandle__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::GetGsMemoryHandle(int slot)
{
    if (Unknown1C[slot] <= 0) {
        return -1;
    }
    return Streams[slot]->Unknown8C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_002001C8__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::func_002001C8(int slot)
{
    if (Unknown1C[slot] <= 0) {
        return 0;
    }
    return reinterpret_cast<int>(&Streams[slot]->UnknownA4);
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", update__15cVideoStreamMan);
#ifdef SKIP_ASM
// 75.3%, see doc/problematic_functions.md
void cVideoStreamMan::update()
{
    for (int i = 0; i < NumStreams; i++) {
        if (Unknown1C[i] > 0) {
            Streams[i]->Update();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_0017DF00__15cVideoStreamMan);
#ifdef SKIP_ASM
// 75.3%, see doc/problematic_functions.md
void cVideoStreamMan::func_0017DF00()
{
    for (int i = 0; i < NumStreams; i++) {
        if (Unknown1C[i] > 0) {
            Streams[i]->UploadShape();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", func_002002E8__15cVideoStreamMani);
#ifdef SKIP_ASM
int cVideoStreamMan::func_002002E8(int slot)
{
    return Streams[slot]->Unknown110;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FF6F0", __tf15cVideoStreamMan);
