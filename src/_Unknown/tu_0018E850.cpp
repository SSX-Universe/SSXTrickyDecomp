#include "common.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/tu_0018E850", __7cReplayiii);
#ifdef SKIP_ASM
// Works out how many frames fit in the replay's 0xC9800 bytes and how far apart they are, from the number of
// players and the length to record.
cReplay::cReplay(int players, int count, int minutes)
{
    FrameBlockSize = players * 0xC00 + 0x8000;
    Unknown08 = 0xC9800 / FrameBlockSize;
    if (Unknown08 > 16) {
        Unknown08 = 16;
    }
    SaveFrameTicks = minutes * 3600 / (Unknown08 - 10);
    SaveFrameTicks = SaveFrameTicks / 10 * 10;
    if (count == 1) {
        Unknown3940[0] = 4;
        Unknown3940[1] = 3;
        Unknown3940[2] = 1;
    } else {
        Unknown3940[0] = 2;
        Unknown3940[1] = 1;
        Unknown3940[2] = 1;
    }
    init();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", _$_7cReplay);
#ifdef SKIP_ASM
cReplay::~cReplay()
{
    frameSync();
    purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", init__7cReplay);
#ifdef SKIP_ASM
// Allocates the frames' blocks and resets the replay (SSX 3's init).
void cReplay::init()
{
    RecordingStartTick = 0xFFFFFFFF;
    Unknown00 = 0;
    Unknown04 = 0;
    Unknown10 = 0;
    Unknown24 = 0;
    RecordingSlot = 0;
    FreeSlots = 0;
    int i;
    for (i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        cache = 0;
        cUnknown193118*& player = Unknown3920[i];
        player = 0;
        NumSlots[i] = 0;
        for (int j = 0; j < 10; j++) {
            PlayerSlots[i][j] = 0;
        }
    }
    for (i = 0; i < Unknown08; i++) {
        Unknown3E68[i].initBlock(FrameBlockSize);
    }
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", frameSync__7cReplay);
#ifdef SKIP_ASM
// Empty, as in SSX 3.
void cReplay::frameSync()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", reset__7cReplay);
#ifdef SKIP_ASM
// Clears the recording and gets ready for a new race (SSX 3's reset).
void cReplay::reset()
{
    frameSync();
    State = kPreRace;
    RecordingStartTick = 0xFFFFFFFF;
    Unknown28 = 0;
    AutoReplay = 0;
    Loaded = 0;
    ReplayError = false;
    ShowError = 0;
    RecordTick = 0;
    EndRecordTick = 0;
    PlaybackTick = 0;
    Unknown48 = 0;
    Unknown44 = 0;
    SaveFrame = 0;
    Unknown391C = 0;
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown18 = 0;
    RecordingSlot = 0;
    EndReplay = 0;
    WriteBlock = 0;
    WriteData = 0;
    WriteTmp = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState = 0;
    WriteSize = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteBlockDataSize = 0;
    WriteCmdFrame = 0;
    Unknown40F0 = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    int i;
    cReplayFrame* frame;
    for (i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->func_00192750();
        }
        cUnknown193118*& player = Unknown3920[i];
        if (player) {
            player->func_001932E8();
        }
        for (int j = 0; j < NumSlots[i]; j++) {
            PlayerSlots[i][j]->func_001956C8();
            PlayerSlots[i][j] = 0;
        }
        NumSlots[i] = 0;
    }
    for (frame = Unknown00; frame; frame = frame->Next) {
        frame->clearFrame();
    }
    Unknown00 = 0;
    Unknown04 = 0;
    frame = Unknown3E68;
    for (i = 0; i < Unknown08; i++, frame++) {
        frame->Prev = 0;
        frame->Next = Unknown04;
        Unknown04 = frame;
    }
    for (i = 0; i < 4; i++) {
        Unknown5C[i].func_00194D10();
        Unknown5C[i].seek(0);
    }
    FreeSlots = Unknown3968;
    FreeSlots->Unknown14 = 0;
    for (int i = 1; i < 10; i++) {
        Unknown3968[i].Unknown14 = FreeSlots;
        FreeSlots = &Unknown3968[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", allocReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Takes a frame off the free list, freeing the oldest one it can when the list is empty (SSX 3's
// allocReplayFrame).
cReplayFrame* cReplay::allocReplayFrame()
{
    if (!Unknown04) {
        freeOneReplayFrame();
    }
    cReplayFrame* frame = Unknown04;
    Unknown04 = frame->Next;
    frame->FrameType = 0;
    frame->FrameEndTick = 0;
    frame->Next = 0;
    frame->Prev = 0;
    return frame;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", func_0018EEC0__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// The next frame after the given one, or after the first, with Unknown18 clear, if two such frames follow.
cReplayFrame* cReplay::func_0018EEC0(cReplayFrame* frame)
{
    if (!frame) {
        frame = Unknown00;
    }
    frame = frame->Next;
    while (true) {
        if (!frame) {
            return 0;
        }
        if (!frame->FrameEndTick) {
            break;
        }
        frame = frame->Next;
    }
    cReplayFrame* next = frame->Next;
    if (!next) {
        return 0;
    }
    if (next->FrameEndTick) {
        do {
            next = next->Next;
        } while (next && next->FrameEndTick);
        if (!next) {
            frame = 0;
        }
    }
    return frame;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", freeOneReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Frees the next frame that is not in use, going back to the start once (SSX 3's freeOneReplayFrame).
void cReplay::freeOneReplayFrame()
{
    cReplayFrame* frame = func_0018EEC0(Unknown18);
    if (!frame) {
        frame = func_0018EEC0(Unknown00->Next);
    }
    Unknown18 = frame->Next;
    cReplayFrame* next = frame->Next;
    while (next->FrameEndTick) {
        next = next->Next;
    }
    freeReplayFrame(frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018E850", freeReplayFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// Clears the frame and moves it to the free list (SSX 3's freeReplayFrame).
void cReplay::freeReplayFrame(cReplayFrame* frame)
{
    if (Unknown10 == frame) {
        Unknown10 = frame->Prev;
    }
    frame->clearFrame();
    if (frame->Prev) {
        frame->Prev->Next = frame->Next;
    }
    if (frame->Next) {
        frame->Next->Prev = frame->Prev;
    }
    frame->Next = Unknown04;
    frame->Prev = 0;
    Unknown04 = frame;
}
#endif
