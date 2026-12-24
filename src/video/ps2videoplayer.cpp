#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "video/videoplayer.h"
#include "bx/appman.h"
#include "filesys.h"
#include "filesys_state.h"
#include "input/padcache.h"
#include "realmem.h"
#include "realthread.h"
#include "render/ps2graphicsman.h"
#include "snd.h"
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
    // Descriptive name: draws a decoded picture in columns of 16 pixels.
    void drawPicture(tMpeg* mpeg, unsigned char* picture);
    // Descriptive name: Gives the decoder the next chunk of the stream.
    int supplyData(tMpeg* mpeg, void* data);
    // Descriptive name: Destroys the streams and the decoder and frees the buffers.
    void shutDown();

    /* 0x04 */ int Unknown04; // the display mode to go back to
    // Descriptive name: Set when a button is pressed to skip the film.
    /* 0x08 */ int Skipped; // the player pressed a button to skip the film
    // Descriptive name: Whether the film may be skipped.
    /* 0x0C */ int CanSkip; // the film can be skipped
    // Descriptive name: Set once the player's work is over.
    /* 0x10 */ int Finished; // finished
    // Descriptive name: Set once the last picture has been shown.
    /* 0x14 */ int LastPictureShown; // the last picture has been shown
    // Descriptive name: The screen's width.
    /* 0x18 */ int ScreenWidth; // the screen's width
    // Descriptive name: The screen's height.
    /* 0x1C */ int ScreenHeight; // the screen's height
    // Descriptive name: The buffer tagged "Copy Buffer" that is uploaded in strips.
    /* 0x20 */ unsigned char* CopyBuffer; // "Copy Buffer"
    // Descriptive name: The buffer tagged "rgbbuff" that sceMpegGetPicture decodes into.
    /* 0x24 */ unsigned char* PictureBuffer; // "rgbbuff"
    // Descriptive name: The work buffer tagged "mpegbuff" for sceMpegCreate.
    /* 0x28 */ void* MpegBuffer; // "mpegbuff"
    // Descriptive name: The buffer tagged "streambuff" for STREAM_create.
    /* 0x2C */ void* StreamBuffer; // "streambuff"
    // Descriptive name: The buffer tagged "audiobuff" for the sound stream.
    /* 0x30 */ void* AudioBuffer; // "audiobuff"
    // Descriptive name: The handle STREAM_taphandle gives for the sound in the stream.
    /* 0x34 */ int AudioTap; // the handle of the sound in the stream
    // Descriptive name: The film's stream from STREAM_create.
    /* 0x38 */ int Stream; // the stream
    // Descriptive name: The request STREAM_queuefile gives for the film's file.
    /* 0x3C */ int FileRequest; // the request for the film's file
    /* 0x40 */ SNDPLAYOPTS Unknown40;
    /* 0x58 */ SNDREQUESTSTATUS Unknown58;
    /* 0x68 */ tMpeg Unknown68;
    // Descriptive name: The sound stream from SNDSTRM_createtap.
    /* 0xB0 */ int AudioStream; // the sound stream
    // Descriptive name: The sound stream's request, negative without sound.
    /* 0xB4 */ int AudioRequest; // the sound stream's request, negative without sound
    // Descriptive name: The buffer tagged "chunkbuff" as allocated.
    /* 0xB8 */ void* ChunkBuffer; // "chunkbuff"
    // Descriptive name: The same chunk buffer through its uncached address.
    /* 0xBC */ char* ChunkBufferUncached; // the same without the cache
};

// Descriptive name: Passes the MPEG library's request for data on to the player.
int supplyDataCallback(tMpeg* mpeg, void* data, void* player);
#endif

INCLUDE_ASM("video/ps2videoplayer", createVideoPlayer__Fv);
#ifdef SKIP_ASM
cVideoPlayer* createVideoPlayer()
{
    return new ("PS2VideoPlayer", mb_default) cPS2VideoPlayer();
}
#endif

INCLUDE_ASM("video/ps2videoplayer", __15cPS2VideoPlayer);
#ifdef SKIP_ASM
cPS2VideoPlayer::cPS2VideoPlayer()
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    graphics->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    graphics->FilterEnabled = false;
    Unknown04 = graphics->GetDisplayMode();
    ScreenWidth = 512;
    ScreenHeight = 448;
    CopyBuffer = static_cast<unsigned char*>(_MEM_allocalign("Copy Buffer", 0x5400, 0x80, 0, 0));
    int mode = graphics->GetDisplayMode(ScreenWidth, ScreenHeight, 24, 24);
    graphics->SetDisplayMode(mode);
    graphics->MinFlipWait = 1;
}
#endif

INCLUDE_ASM("video/ps2videoplayer", _$_15cPS2VideoPlayer);
#ifdef SKIP_ASM
cPS2VideoPlayer::~cPS2VideoPlayer()
{
    REAL__MEM_free(CopyBuffer);
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    graphics->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    graphics->FilterEnabled = true;
    graphics->SetDisplayMode(Unknown04);
    graphics->MinFlipWait = 1;
}
#endif

INCLUDE_ASM("video/ps2videoplayer", drainStream__15cPS2VideoPlayeri);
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

INCLUDE_ASM("video/ps2videoplayer", drawPicture__15cPS2VideoPlayerP5tMpegPUc);
#ifdef SKIP_ASM
// 85.1%, see doc/problematic_functions.md
// Draws a decoded picture in columns of 16 pixels, leaving out the fourth byte of each pixel.
void cPS2VideoPlayer::drawPicture(tMpeg* mpeg, unsigned char* picture)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    int width = mpeg->Width;
    int height = mpeg->Height;
    int pictureWidth = width;
    int pictureHeight = height;
    int x = (ScreenWidth - pictureWidth) / 2;
    if (ScreenWidth < width) {
        width = ScreenWidth;
    }
    if (ScreenHeight < height) {
        height = ScreenHeight;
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
        unsigned char* out = CopyBuffer;
        unsigned char* in = picture;
        for (int j = 0; j < height * 16; j++) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            in += 4;
            out += 3;
        }
        graphics->UploadImage(x, 0, 16, height, reinterpret_cast<int>(CopyBuffer));
        picture += rows * 0x400;
        SYNCTASK_run(0);
        x += 16;
    }
}
#endif

INCLUDE_ASM("video/ps2videoplayer", supplyDataCallback__FP5tMpegPvT1);
#ifdef SKIP_ASM
// The MPEG library asks for more data through this.
int supplyDataCallback(tMpeg* mpeg, void* data, void* player)
{
    return static_cast<cPS2VideoPlayer*>(player)->supplyData(mpeg, data);
}
#endif

INCLUDE_ASM("video/ps2videoplayer", supplyData__15cPS2VideoPlayerP5tMpegPv);
#ifdef SKIP_ASM
// Hands the next chunk of the film to the MPEG library, or its end code once the stream is over.
int cPS2VideoPlayer::supplyData(tMpeg* mpeg, void* data)
{
    unsigned char* chunk;
    while ((chunk = STREAM_get(Stream)) == 0 && !STREAM_isendofstream(Stream)) {
        SYNCTASK_run(0);
    }
    int size;
    int i;
    if (chunk) {
        int length = reinterpret_cast<int*>(chunk)[1] - 8;
        size = (length + 15) & ~15;
        MEM_copy(ChunkBufferUncached, chunk + 8, length);
        for (i = length; i < size + 16; i += 4) {
            *reinterpret_cast<int*>(ChunkBufferUncached + i) = 0;
        }
        STREAM_release(Stream, chunk);
    } else {
        size = 16;
        for (i = 0; i < 16; i += 4) {
            *reinterpret_cast<int*>(ChunkBufferUncached + i) = 0xB7010000;
        }
    }
    func_002EA158(mpeg, ChunkBuffer, size);
    return 1;
}
#endif

INCLUDE_ASM("video/ps2videoplayer", unknownSlot1__15cPS2VideoPlayerPCci);
#ifdef SKIP_ASM
// Plays a film to its end.
void cPS2VideoPlayer::unknownSlot1(const char* name, int value)
{
    char fallback[128];
    Skipped = 0;
    CanSkip = value;
    Finished = 0;
    LastPictureShown = 0;
    if (!FILE_exists(name)) {
        __builtin_strcpy(fallback, "data/video/eabig.mpc");
        name = fallback;
    }
    MpegBuffer = REAL__MEM_alloc("mpegbuff", 0x168800, 0);
    PictureBuffer = static_cast<unsigned char*>(REAL__MEM_alloc("rgbbuff", 0x140000, 0x40));
    StreamBuffer = REAL__MEM_alloc("streambuff", 0x100000, 0);
    ChunkBuffer = REAL__MEM_alloc("chunkbuff", 0x32000, 0x40);
    ChunkBufferUncached = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(ChunkBuffer) & 0x0FFFFFFF) | 0x30000000);
    Stream = STREAM_create(2, 2, 2, StreamBuffer, 0x100000);
    AudioTap = STREAM_taphandle(Stream, 2);
    STREAM_setfilter(Stream, 1, 0xFFFF, 0x4353, 2);
    FileRequest = STREAM_queuefile(Stream, name, 0, 0);
    func_002E9E70();
    sceMpegCreate(&Unknown68, MpegBuffer, 0x168800);
    func_002EA370(&Unknown68, 1, supplyDataCallback, this);
    while (STREAM_gettable(Stream) < 0x64000 && STREAM_state(Stream) == STREAM_READING) {
        SYNCTASK_run(0);
    }
    SNDplaysetdef(&Unknown40);
    int size = SNDSTRM_overheadtap(1, 30);
    AudioBuffer = REAL__MEM_alloc("audiobuff", size, mb_default);
    AudioStream = SNDSTRM_createtap(AudioTap, &Unknown40, 1, 30, AudioBuffer, size);
    if (!STREAM_gettable(AudioTap)) {
        AudioRequest = -1;
    } else {
        AudioRequest = SNDSTRM_queuerequestid(AudioStream, 0, FileRequest);
    }
    while (!Finished) {
        unknownSlot2();
        SYNCTASK_run(0);
        unknownSlot3(-1);
    }
}
#endif

INCLUDE_ASM("video/ps2videoplayer", unknownSlot3__15cPS2VideoPlayeri);
#ifdef SKIP_ASM
// Shows the next picture, or finishes once the pictures and the sound are over.
void cPS2VideoPlayer::unknownSlot3(int value)
{
    if (!LastPictureShown && func_002EA2A8(&Unknown68)) {
        LastPictureShown = 1;
    }
    if (Skipped || LastPictureShown) {
        if (!Finished) {
            if (Skipped) {
                Finished = 1;
            } else if (AudioRequest >= 0) {
                SNDSYS_entercritical();
                SNDSTRM_requeststatus(AudioRequest, &Unknown58);
                SNDSYS_leavecritical();
                if (Unknown58.state == 3) {
                    Finished = 1;
                } else if (AudioRequest < 0) {
                    drainStream(AudioTap);
                }
            }
            if (Finished) {
                shutDown();
            }
        }
        return;
    }
    sceMpegGetPicture(&Unknown68, PictureBuffer, 0x500);
    if (AudioRequest < 0) {
        drainStream(AudioTap);
    }
    drawPicture(&Unknown68, PictureBuffer);
    while (*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0x2000) { // GS_CSR's field bit
        SYNCTASK_run(0);
    }
    static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->PageFlip(true);
}
#endif

INCLUDE_ASM("video/ps2videoplayer", shutDown__15cPS2VideoPlayer);
#ifdef SKIP_ASM
// Frees everything the film used.
void cPS2VideoPlayer::shutDown()
{
    SNDSTRM_destroy(AudioStream);
    STREAM_destroy(Stream);
    func_002EA150(&Unknown68);
    REAL__MEM_free(AudioBuffer);
    REAL__MEM_free(ChunkBuffer);
    REAL__MEM_free(StreamBuffer);
    REAL__MEM_free(PictureBuffer);
    REAL__MEM_free(MpegBuffer);
}
#endif

INCLUDE_ASM("video/ps2videoplayer", unknownSlot2__15cPS2VideoPlayer);
#ifdef SKIP_ASM
// Reads up to ten waiting inputs of the pads; the buttons 13 and 100 skip the film.
void cPS2VideoPlayer::unknownSlot2()
{
    int count = 0;
    while (cAppMan::TheAppMan->Pads->GetInputs()) {
        if (CanSkip) {
            if (cAppMan::TheAppMan->Pads->GetPad(0)->Unknown2C == 13 || cAppMan::TheAppMan->Pads->GetPad(0)->Unknown2C == 100
                || cAppMan::TheAppMan->Pads->GetPad(1)->Unknown2C == 13 || cAppMan::TheAppMan->Pads->GetPad(1)->Unknown2C == 100) {
                Skipped = 1;
            }
        }
        count++;
        if (count >= 10) {
            cAppMan::TheAppMan->Pads->flush();
            break;
        }
    }
}
#endif

INCLUDE_ASM("video/ps2videoplayer", unknownSlot4__15cPS2VideoPlayer);
#ifdef SKIP_ASM
int cPS2VideoPlayer::unknownSlot4()
{
    return Finished;
}
#endif

INCLUDE_ASM("video/ps2videoplayer", unknownSlot5__15cPS2VideoPlayer);
#ifdef SKIP_ASM
int cPS2VideoPlayer::unknownSlot5()
{
    return Skipped;
}
#endif

INCLUDE_RODATA("video/ps2videoplayer", _vt$15cPS2VideoPlayer);

INCLUDE_ASM("video/ps2videoplayer", __tf15cPS2VideoPlayer);

INCLUDE_ASM("video/ps2videoplayer", _$_12cVideoPlayer);

INCLUDE_ASM("video/ps2videoplayer", __tf12cVideoPlayer);

INCLUDE_ASM("video/ps2videoplayer", func_002BABC0__FPv);

INCLUDE_RODATA("video/ps2videoplayer", _vt$12cVideoPlayer);
