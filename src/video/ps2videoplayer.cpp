#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "video/videoplayer.h"
#include "bx/appman.h"
#include "eeregs.h"
#include "filesys.h"
#include "filesys_state.h"
#include "input/padcache.h"
#include "memclass.h"
#include "realfile.h"
#include "realmem.h"
#include "realthread.h"
#include "render/ps2graphicsman.h"
#include "snd.h"
#include "synctask.h"
#include "videoplayer_callees.h"

// Descriptive names, all of them.
enum {
    kColumnWidth = 16, // a picture is drawn in columns of this width
    kScreenHeight = 448,
    kMacroblockSize = 16 * 16 * 4, // 16 by 16 pixels of 4 bytes
    kMaxMacroblocks = 1280, // in the largest picture
    kMpegBufferSize = 0x168800,
    kStreamBufferSize = 1024 * 1024,
    kChunkBufferSize = 200 * 1024,
    kPreloadSize = 400 * 1024, // what is read before the film starts
    kSoundRequests = 1,
    kSoundPackets = 30, // how much sound its stream holds
    kMaxInputs = 10, // that are read at a time
};

// Plays an MPEG film with its sound (RTTI name). Size 0xC0. The members' names are descriptive.
class cPS2VideoPlayer : public cVideoPlayer {
public:
    cPS2VideoPlayer();
    virtual ~cPS2VideoPlayer();
    virtual void play(const char* name, int canSkip);
    virtual void readInput();
    virtual void showNextPicture(int);
    virtual int isFinished();
    virtual int wasSkipped();

    // Descriptive name: throws away what a stream still holds.
    void drainStream(int stream);
    // Descriptive name: draws a decoded picture in columns of 16 pixels.
    void drawPicture(tMpeg* mpeg, unsigned char* picture);
    // Descriptive name: gives the decoder the next chunk of the film.
    int supplyData(tMpeg* mpeg, void* callbackData);
    // Descriptive name: destroys the streams and the decoder and frees the buffers.
    void shutDown();

    /* 0x04 */ int OldDisplayMode; // the display mode to go back to
    /* 0x08 */ int Skipped; // the player pressed a button to skip the film
    /* 0x0C */ int CanSkip; // the film can be skipped
    /* 0x10 */ int Finished; // the film is over and its memory is free again
    /* 0x14 */ int LastPictureShown; // the last picture has been shown
    /* 0x18 */ int ScreenWidth;
    /* 0x1C */ int ScreenHeight;
    /* 0x20 */ unsigned char* CopyBuffer; // one column of the picture, without its alpha
    /* 0x24 */ unsigned char* PictureBuffer; // the decoded picture
    /* 0x28 */ void* MpegBuffer; // the decoder's work memory
    /* 0x2C */ void* StreamBuffer; // what Stream has read of the film
    /* 0x30 */ void* AudioBuffer; // the sound stream's memory
    /* 0x34 */ int AudioTap; // the handle of the sound in Stream
    /* 0x38 */ int Stream; // the film's stream
    /* 0x3C */ int FileRequest; // the request for the film's file
    /* 0x40 */ SNDPLAYOPTS PlayOptions; // of the sound
    /* 0x58 */ SNDREQUESTSTATUS AudioStatus; // of AudioRequest
    /* 0x68 */ tMpeg Mpeg; // the decoder
    /* 0xB0 */ int AudioStream; // the sound stream
    /* 0xB4 */ int AudioRequest; // the sound stream's request, negative without sound
    /* 0xB8 */ void* ChunkBuffer; // the chunk that the decoder reads
    /* 0xBC */ char* ChunkBufferUncached; // the same memory, written past the cache
};

// Descriptive name: the MPEG library asks for more data through this.
int supplyDataCallback(tMpeg* mpeg, void* callbackData, void* player);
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
    OldDisplayMode = graphics->GetDisplayMode();
    ScreenWidth = 512;
    ScreenHeight = kScreenHeight;
    CopyBuffer = static_cast<unsigned char*>(_MEM_allocalign("Copy Buffer", kColumnWidth * kScreenHeight * 3, 128, 0, 0));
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
    graphics->SetDisplayMode(OldDisplayMode);
    graphics->MinFlipWait = 1;
}
#endif

INCLUDE_ASM("video/ps2videoplayer", drainStream__15cPS2VideoPlayeri);
#ifdef SKIP_ASM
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
    int columns = pictureWidth >> 4; // of macroblocks
    int rows = pictureHeight >> 4;
    if (width >> 4 < columns) {
        columns = width >> 4;
    }
    for (int i = 0; i < columns; i++) {
        unsigned char* out = CopyBuffer;
        unsigned char* in = picture;
        for (int j = 0; j < height * kColumnWidth; j++) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            in += 4;
            out += 3;
        }
        graphics->UploadImage(x, 0, kColumnWidth, height, reinterpret_cast<int>(CopyBuffer));
        picture += rows * kMacroblockSize;
        SYNCTASK_run(0);
        x += kColumnWidth;
    }
}
#endif

INCLUDE_ASM("video/ps2videoplayer", supplyDataCallback__FP5tMpegPvT1);
#ifdef SKIP_ASM
int supplyDataCallback(tMpeg* mpeg, void* callbackData, void* player)
{
    return static_cast<cPS2VideoPlayer*>(player)->supplyData(mpeg, callbackData);
}
#endif

INCLUDE_ASM("video/ps2videoplayer", supplyData__15cPS2VideoPlayerP5tMpegPv);
#ifdef SKIP_ASM
// Hands the next chunk of the film to the MPEG library, or its end code once the stream is over.
int cPS2VideoPlayer::supplyData(tMpeg* mpeg, void* callbackData)
{
    unsigned char* chunk;
    while ((chunk = STREAM_get(Stream)) == 0 && !STREAM_isendofstream(Stream)) {
        SYNCTASK_run(0);
    }
    int size;
    int i;
    if (chunk) {
        int length = reinterpret_cast<STREAMCHUNKHDR*>(chunk)->size - sizeof(STREAMCHUNKHDR);
        size = (length + 15) & ~15;
        MEM_copy(ChunkBufferUncached, chunk + sizeof(STREAMCHUNKHDR), length);
        for (i = length; i < size + 16; i += 4) {
            *reinterpret_cast<int*>(ChunkBufferUncached + i) = 0;
        }
        STREAM_release(Stream, chunk);
    } else {
        size = 16;
        for (i = 0; i < 16; i += 4) {
            *reinterpret_cast<int*>(ChunkBufferUncached + i) = MPEG_SEQUENCE_END;
        }
    }
    sceMpegAddBs(mpeg, ChunkBuffer, size);
    return 1;
}
#endif

INCLUDE_ASM("video/ps2videoplayer", play__15cPS2VideoPlayerPCci);
#ifdef SKIP_ASM
// Plays a film to its end, or the fallback if there is no such file.
void cPS2VideoPlayer::play(const char* name, int canSkip)
{
    char fallback[128];
    Skipped = 0;
    CanSkip = canSkip;
    Finished = 0;
    LastPictureShown = 0;
    if (!FILE_exists(name)) {
        __builtin_strcpy(fallback, "data/video/eabig.mpc");
        name = fallback;
    }
    MpegBuffer = REAL__MEM_alloc("mpegbuff", kMpegBufferSize, 0);
    PictureBuffer = static_cast<unsigned char*>(REAL__MEM_alloc("rgbbuff", kMaxMacroblocks * kMacroblockSize,
                                                                MEMF_CLASSALIGN));
    StreamBuffer = REAL__MEM_alloc("streambuff", kStreamBufferSize, 0);
    ChunkBuffer = REAL__MEM_alloc("chunkbuff", kChunkBufferSize, MEMF_CLASSALIGN);
    // 0x30000000 is where the EE sees the same memory without its cache.
    ChunkBufferUncached =
        reinterpret_cast<char*>((reinterpret_cast<unsigned int>(ChunkBuffer) & 0x0FFFFFFF) | 0x30000000);
    Stream = STREAM_create(2, 2, 2, StreamBuffer, kStreamBufferSize);
    AudioTap = STREAM_taphandle(Stream, 2);
    STREAM_setfilter(Stream, 1, 0xFFFF, 0x4353, 2); // the chunks of the sound: their ids start with "SC"
    FileRequest = STREAM_queuefile(Stream, name, 0, 0);
    sceMpegInit();
    sceMpegCreate(&Mpeg, MpegBuffer, kMpegBufferSize);
    sceMpegAddCallback(&Mpeg, MPEG_CB_NODATA, supplyDataCallback, this);
    while (STREAM_gettable(Stream) < kPreloadSize && STREAM_state(Stream) == STREAM_READING) {
        SYNCTASK_run(0);
    }
    SNDplaysetdef(&PlayOptions);
    int size = SNDSTRM_overheadtap(kSoundRequests, kSoundPackets);
    AudioBuffer = REAL__MEM_alloc("audiobuff", size, mb_default);
    AudioStream = SNDSTRM_createtap(AudioTap, &PlayOptions, kSoundRequests, kSoundPackets, AudioBuffer, size);
    if (!STREAM_gettable(AudioTap)) {
        AudioRequest = -1;
    } else {
        AudioRequest = SNDSTRM_queuerequestid(AudioStream, 0, FileRequest);
    }
    while (!Finished) {
        readInput();
        SYNCTASK_run(0);
        showNextPicture(-1);
    }
}
#endif

INCLUDE_ASM("video/ps2videoplayer", showNextPicture__15cPS2VideoPlayeri);
#ifdef SKIP_ASM
// Shows the next picture, or finishes once the pictures and the sound are over. A mistake of the original: a film without
// sound never finishes by itself, only when it is skipped.
void cPS2VideoPlayer::showNextPicture(int)
{
    if (!LastPictureShown && sceMpegIsEnd(&Mpeg)) {
        LastPictureShown = 1;
    }
    if (Skipped || LastPictureShown) {
        if (!Finished) {
            if (Skipped) {
                Finished = 1;
            } else if (AudioRequest >= 0) {
                SNDSYS_entercritical();
                SNDSTRM_requeststatus(AudioRequest, &AudioStatus);
                SNDSYS_leavecritical();
                if (AudioStatus.state == REQUESTSTATE_FINISHED) {
                    Finished = 1;
                } else if (AudioRequest < 0) { // never so here, but the original asks
                    drainStream(AudioTap);
                }
            }
            if (Finished) {
                shutDown();
            }
        }
        return;
    }
    sceMpegGetPicture(&Mpeg, PictureBuffer, kMaxMacroblocks);
    if (AudioRequest < 0) {
        drainStream(AudioTap);
    }
    drawPicture(&Mpeg, PictureBuffer);
    while (*GS_CSR & GS_CSR_FIELD) {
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
    sceMpegDelete(&Mpeg);
    REAL__MEM_free(AudioBuffer);
    REAL__MEM_free(ChunkBuffer);
    REAL__MEM_free(StreamBuffer);
    REAL__MEM_free(PictureBuffer);
    REAL__MEM_free(MpegBuffer);
}
#endif

INCLUDE_ASM("video/ps2videoplayer", readInput__15cPS2VideoPlayer);
#ifdef SKIP_ASM
// Reads the waiting inputs of the pads: START and X skip the film.
void cPS2VideoPlayer::readInput()
{
    int count = 0;
    while (cAppMan::TheAppMan->Pads->GetInputs()) {
        if (CanSkip) {
            if (cAppMan::TheAppMan->Pads->GetPad(0)->Key == KEY_ENTER || cAppMan::TheAppMan->Pads->GetPad(0)->Key == 'd'
                || cAppMan::TheAppMan->Pads->GetPad(1)->Key == KEY_ENTER || cAppMan::TheAppMan->Pads->GetPad(1)->Key == 'd') {
                Skipped = 1;
            }
        }
        count++;
        if (count >= kMaxInputs) {
            cAppMan::TheAppMan->Pads->flush();
            break;
        }
    }
}
#endif

INCLUDE_ASM("video/ps2videoplayer", isFinished__15cPS2VideoPlayer);
#ifdef SKIP_ASM
int cPS2VideoPlayer::isFinished()
{
    return Finished;
}
#endif

INCLUDE_ASM("video/ps2videoplayer", wasSkipped__15cPS2VideoPlayer);
#ifdef SKIP_ASM
int cPS2VideoPlayer::wasSkipped()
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
