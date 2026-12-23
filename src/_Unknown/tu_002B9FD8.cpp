#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "filesys.h"
#include "filesys_state.h"
#include "input/padcache.h"
#include "realmem.h"
#include "realthread.h"
#include "render/ps2graphicsman.h"
#include "snd.h"
#include "video/videoplayer.h"
#include "synctask.h"
#include "videoplayer_callees.h"

// Plays an MPEG film with its sound (the class name is from its type information). Size 0xC0.
class cPS2VideoPlayer : public cVideoPlayer {
public:
    cPS2VideoPlayer();
    virtual ~cPS2VideoPlayer();
    virtual void unknownSlot1(const char* name, int value);
    virtual void unknownSlot2();
    virtual void unknownSlot3(int value);
    virtual int unknownSlot4();
    virtual int unknownSlot5();

    // Descriptive name: Throws away what a stream still holds.
    void drainStream(int stream);
    void func_002BA290(tMpeg* mpeg, unsigned char* picture);
    // Descriptive name: Gives the decoder the next chunk of the stream.
    int supplyData(tMpeg* mpeg, void* data);
    // Descriptive name: Destroys the streams and the decoder and frees the buffers.
    void shutDown();

    /* 0x04 */ int Unknown04; // the display mode to go back to
    /* 0x08 */ int Unknown08; // the player pressed a button to skip the film
    /* 0x0C */ int Unknown0C; // the film can be skipped
    /* 0x10 */ int Unknown10; // finished
    /* 0x14 */ int Unknown14; // the last picture has been shown
    /* 0x18 */ int Unknown18; // the screen's width
    /* 0x1C */ int Unknown1C; // the screen's height
    /* 0x20 */ unsigned char* Unknown20; // "Copy Buffer"
    /* 0x24 */ unsigned char* Unknown24; // "rgbbuff"
    /* 0x28 */ void* Unknown28; // "mpegbuff"
    /* 0x2C */ void* Unknown2C; // "streambuff"
    /* 0x30 */ void* Unknown30; // "audiobuff"
    /* 0x34 */ int Unknown34; // the handle of the sound in the stream
    /* 0x38 */ int Unknown38; // the stream
    /* 0x3C */ int Unknown3C; // the request for the film's file
    /* 0x40 */ SNDPLAYOPTS Unknown40;
    /* 0x58 */ SNDREQUESTSTATUS Unknown58;
    /* 0x68 */ tMpeg Unknown68;
    /* 0xB0 */ int UnknownB0; // the sound stream
    /* 0xB4 */ int UnknownB4; // the sound stream's request, negative without sound
    /* 0xB8 */ void* UnknownB8; // "chunkbuff"
    /* 0xBC */ char* UnknownBC; // the same without the cache
};

// Descriptive name: Passes the MPEG library's request for data on to the player.
int supplyDataCallback(tMpeg* mpeg, void* data, void* player);
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", createVideoPlayer__Fv);
#ifdef SKIP_ASM
cVideoPlayer* createVideoPlayer()
{
    return new ("PS2VideoPlayer", mb_default) cPS2VideoPlayer();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", __15cPS2VideoPlayer);
#ifdef SKIP_ASM
cPS2VideoPlayer::cPS2VideoPlayer()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    graphics->FilterEnabled = false;
    Unknown04 = graphics->GetDisplayMode();
    Unknown18 = 512;
    Unknown1C = 448;
    Unknown20 = static_cast<unsigned char*>(func_002CCF50("Copy Buffer", 0x5400, 0x80, 0, 0));
    int mode = graphics->GetDisplayMode(Unknown18, Unknown1C, 24, 24);
    graphics->SetDisplayMode(mode);
    graphics->MinFlipWait = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", _$_15cPS2VideoPlayer);
#ifdef SKIP_ASM
cPS2VideoPlayer::~cPS2VideoPlayer()
{
    REAL__MEM_free(Unknown20);
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    graphics->FilterEnabled = true;
    graphics->SetDisplayMode(Unknown04);
    graphics->MinFlipWait = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", drainStream__15cPS2VideoPlayeri);
#ifdef SKIP_ASM
// Throws away what a stream has buffered.
void cPS2VideoPlayer::drainStream(int stream)
{
    unsigned char* chunk = STREAM_get(stream);
    while (chunk) {
        STREAM_release(stream, chunk);
        chunk = STREAM_get(stream);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", func_002BA290__15cPS2VideoPlayerP5tMpegPUc);
#ifdef SKIP_ASM
// 85.1%, see doc/problematic_functions.md
// Draws a decoded picture in columns of 16 pixels, leaving out the fourth byte of each pixel.
void cPS2VideoPlayer::func_002BA290(tMpeg* mpeg, unsigned char* picture)
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int width = mpeg->Width;
    int height = mpeg->Height;
    int pictureWidth = width;
    int pictureHeight = height;
    int x = (Unknown18 - pictureWidth) / 2;
    if (Unknown18 < width) {
        width = Unknown18;
    }
    if (Unknown1C < height) {
        height = Unknown1C;
    }
    if (x < 0) {
        x = 0;
    }
    int columns = pictureWidth >> 4;
    int rows = pictureHeight >> 4;
    if (width >> 4 < columns) {
        columns = width >> 4;
    }
    for (int i = 0; i < columns; i++) {
        unsigned char* out = Unknown20;
        unsigned char* in = picture;
        for (int j = 0; j < height * 16; j++) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            in += 4;
            out += 3;
        }
        graphics->UploadImage(x, 0, 16, height, reinterpret_cast<int>(Unknown20));
        picture += rows * 0x400;
        SYNCTASK_run(0);
        x += 16;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", supplyDataCallback__FP5tMpegPvT1);
#ifdef SKIP_ASM
// The MPEG library asks for more data through this.
int supplyDataCallback(tMpeg* mpeg, void* data, void* player)
{
    return static_cast<cPS2VideoPlayer*>(player)->supplyData(mpeg, data);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", supplyData__15cPS2VideoPlayerP5tMpegPv);
#ifdef SKIP_ASM
// Hands the next chunk of the film to the MPEG library, or its end code once the stream is over.
int cPS2VideoPlayer::supplyData(tMpeg* mpeg, void* data)
{
    unsigned char* chunk;
    while ((chunk = STREAM_get(Unknown38)) == 0 && !STREAM_isendofstream(Unknown38)) {
        SYNCTASK_run(0);
    }
    int size;
    int i;
    if (chunk) {
        int length = reinterpret_cast<int*>(chunk)[1] - 8;
        size = (length + 15) & ~15;
        MEM_copy(UnknownBC, chunk + 8, length);
        for (i = length; i < size + 16; i += 4) {
            *reinterpret_cast<int*>(UnknownBC + i) = 0;
        }
        STREAM_release(Unknown38, chunk);
    } else {
        size = 16;
        for (i = 0; i < 16; i += 4) {
            *reinterpret_cast<int*>(UnknownBC + i) = 0xB7010000;
        }
    }
    func_002EA158(mpeg, UnknownB8, size);
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", unknownSlot1__15cPS2VideoPlayerPCci);
#ifdef SKIP_ASM
// Plays a film to its end.
void cPS2VideoPlayer::unknownSlot1(const char* name, int value)
{
    char fallback[128];
    Unknown08 = 0;
    Unknown0C = value;
    Unknown10 = 0;
    Unknown14 = 0;
    if (!FILE_exists(name)) {
        __builtin_strcpy(fallback, "data/video/eabig.mpc");
        name = fallback;
    }
    Unknown28 = REAL__MEM_alloc("mpegbuff", 0x168800, 0);
    Unknown24 = static_cast<unsigned char*>(REAL__MEM_alloc("rgbbuff", 0x140000, 0x40));
    Unknown2C = REAL__MEM_alloc("streambuff", 0x100000, 0);
    UnknownB8 = REAL__MEM_alloc("chunkbuff", 0x32000, 0x40);
    UnknownBC = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(UnknownB8) & 0x0FFFFFFF) | 0x30000000);
    Unknown38 = STREAM_create(2, 2, 2, Unknown2C, 0x100000);
    Unknown34 = STREAM_taphandle(Unknown38, 2);
    STREAM_setfilter(Unknown38, 1, 0xFFFF, 0x4353, 2);
    Unknown3C = STREAM_queuefile(Unknown38, name, 0, 0);
    func_002E9E70();
    sceMpegCreate(&Unknown68, Unknown28, 0x168800);
    func_002EA370(&Unknown68, 1, supplyDataCallback, this);
    while (STREAM_gettable(Unknown38) < 0x64000 && STREAM_state(Unknown38) == 1) {
        SYNCTASK_run(0);
    }
    SNDplaysetdef(&Unknown40);
    int size = SNDSTRM_overheadtap(1, 30);
    Unknown30 = REAL__MEM_alloc("audiobuff", size, mb_default);
    UnknownB0 = SNDSTRM_createtap(Unknown34, &Unknown40, 1, 30, Unknown30, size);
    if (!STREAM_gettable(Unknown34)) {
        UnknownB4 = -1;
    } else {
        UnknownB4 = SNDSTRM_queuerequestid(UnknownB0, 0, Unknown3C);
    }
    while (!Unknown10) {
        unknownSlot2();
        SYNCTASK_run(0);
        unknownSlot3(-1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", unknownSlot3__15cPS2VideoPlayeri);
#ifdef SKIP_ASM
// Shows the next picture, or finishes once the pictures and the sound are over.
void cPS2VideoPlayer::unknownSlot3(int value)
{
    if (!Unknown14 && func_002EA2A8(&Unknown68)) {
        Unknown14 = 1;
    }
    if (Unknown08 || Unknown14) {
        if (!Unknown10) {
            if (Unknown08) {
                Unknown10 = 1;
            } else if (UnknownB4 >= 0) {
                SNDSYS_entercritical();
                SNDSTRM_requeststatus(UnknownB4, &Unknown58);
                SNDSYS_leavecritical();
                if (Unknown58.state == 3) {
                    Unknown10 = 1;
                } else if (UnknownB4 < 0) {
                    drainStream(Unknown34);
                }
            }
            if (Unknown10) {
                shutDown();
            }
        }
        return;
    }
    sceMpegGetPicture(&Unknown68, Unknown24, 0x500);
    if (UnknownB4 < 0) {
        drainStream(Unknown34);
    }
    func_002BA290(&Unknown68, Unknown24);
    while (*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0x2000) { // GS_CSR's field bit
        SYNCTASK_run(0);
    }
    cAppMan::TheAppMan->Unknown724->PageFlip(true);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", shutDown__15cPS2VideoPlayer);
#ifdef SKIP_ASM
// Frees everything the film used.
void cPS2VideoPlayer::shutDown()
{
    SNDSTRM_destroy(UnknownB0);
    STREAM_destroy(Unknown38);
    func_002EA150(&Unknown68);
    REAL__MEM_free(Unknown30);
    REAL__MEM_free(UnknownB8);
    REAL__MEM_free(Unknown2C);
    REAL__MEM_free(Unknown24);
    REAL__MEM_free(Unknown28);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", unknownSlot2__15cPS2VideoPlayer);
#ifdef SKIP_ASM
// Reads up to ten waiting inputs of the pads; the buttons 13 and 100 skip the film.
void cPS2VideoPlayer::unknownSlot2()
{
    int count = 0;
    while (cAppMan::TheAppMan->Pads->GetInputs()) {
        if (Unknown0C) {
            if (cAppMan::TheAppMan->Pads->GetPad(0)->Unknown2C == 13 || cAppMan::TheAppMan->Pads->GetPad(0)->Unknown2C == 100
                || cAppMan::TheAppMan->Pads->GetPad(1)->Unknown2C == 13 || cAppMan::TheAppMan->Pads->GetPad(1)->Unknown2C == 100) {
                Unknown08 = 1;
            }
        }
        count++;
        if (count >= 10) {
            cAppMan::TheAppMan->Pads->func_0017A658();
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", unknownSlot4__15cPS2VideoPlayer);
#ifdef SKIP_ASM
int cPS2VideoPlayer::unknownSlot4()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B9FD8", unknownSlot5__15cPS2VideoPlayer);
#ifdef SKIP_ASM
int cPS2VideoPlayer::unknownSlot5()
{
    return Unknown08;
}
#endif

INCLUDE_RODATA("_Unknown/tu_002B9FD8", _vt$15cPS2VideoPlayer);

INCLUDE_ASM("_Unknown/tu_002B9FD8", __tf15cPS2VideoPlayer);
