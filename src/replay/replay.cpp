#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "ai/ai.h"
#include "ai/player.h"
#include "sound/bxaudio.h"
#include "bx/bxobjnode.h"
#include "replay/replay.h"
#include "ai/aiworld.h"
#include "camera/bxcamera.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "object/animobject.h"
#include "object/splinepathnode.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "object/counternode.h"
#include "realmem.h"
#include <huff.h>
#include <string.h>
#include "camera/camcontrol.h"

// How a reference to a table entry is saved in a replay frame: its index, and what the entry holds.
struct tReplayRefRecord {
    int Id;
    unsigned short Flags;
    unsigned short Valid;
};

int peekObjNodeType(cBxReplayFrame* frame);

// Descriptive name: the buckets whose nodes a replay frame saves and restores one by one.
extern const int kReplayBuckets[4];

INCLUDE_RODATA("replay/replay", D_0038A0A0);

INCLUDE_ASM("replay/replay", __7cReplayiii);
#ifdef SKIP_ASM
// Works out how many frames fit in the replay's memory and how far apart they are, from the number of players and the length to
// record.
cReplay::cReplay(int players, int count, int minutes)
{
    FrameBlockSize = players * 3 * 1024 + 32 * 1024;
    MaxFrames = kReplayMemory / FrameBlockSize;
    if (MaxFrames > kMaxReplayFrames) {
        MaxFrames = kMaxReplayFrames;
    }
    SaveFrameTicks = minutes * kReplayTicksPerMinute / (MaxFrames - 10);
    SaveFrameTicks = SaveFrameTicks / 10 * 10; // a multiple of 10
    if (count == 1) {
        MaxHighlights[0] = 4;
        MaxHighlights[kHighlight_Trick] = 3;
        MaxHighlights[kHighlight_Wipeout] = 1;
    } else {
        MaxHighlights[0] = 2;
        MaxHighlights[kHighlight_Trick] = 1;
        MaxHighlights[kHighlight_Wipeout] = 1;
    }
    init();
}
#endif

INCLUDE_ASM("replay/replay", _$_7cReplay);
#ifdef SKIP_ASM
cReplay::~cReplay()
{
    frameSync();
    purge();
}
#endif

INCLUDE_ASM("replay/replay", init__7cReplay);
#ifdef SKIP_ASM
// Allocates the frames' blocks and resets the replay (SSX 3's name).
void cReplay::init()
{
    RecordingStartTick = kNoTick;
    FirstFrame = 0;
    FreeFrames = 0;
    LastFrame = 0;
    Player = 0;
    RecordingHighlight = 0;
    FreeHighlights = 0;
    int i;
    for (i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        cache = 0;
        cHighlightRecorder*& recorder = HighlightRecorders[i];
        recorder = 0;
        NumHighlights[i] = 0;
        for (int j = 0; j < kMaxPlayerHighlights; j++) {
            Highlights[i][j] = 0;
        }
    }
    for (i = 0; i < MaxFrames; i++) {
        Frames[i].initBlock(FrameBlockSize);
    }
    reset();
}
#endif

INCLUDE_ASM("replay/replay", frameSync__7cReplay);
#ifdef SKIP_ASM
// Empty, as in SSX 3.
void cReplay::frameSync()
{
}
#endif

INCLUDE_ASM("replay/replay", reset__7cReplay);
#ifdef SKIP_ASM
// Clears the recording and gets ready for a new race (SSX 3's name).
void cReplay::reset()
{
    frameSync();
    State = kPreRace;
    RecordingStartTick = kNoTick;
    Cmd = kReplayCmd_None;
    AutoReplay = 0;
    Loaded = 0;
    ReplayError = false;
    ShowError = 0;
    RecordTick = 0;
    EndRecordTick = 0;
    PlaybackTick = 0;
    NextFrame = 0;
    Unknown44 = 0;
    SaveFrame = 0;
    Playlist = 0;
    LastFrame = 0;
    PlaybackFrame = 0;
    NextToFree = 0;
    RecordingHighlight = 0;
    EndReplay = 0;
    WriteBlock = 0;
    WriteData = 0;
    WriteTmp = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState = kWrite_HeaderStart;
    WriteSize = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteBlockDataSize = 0;
    WriteCmdFrame = 0;
    WriteCmdCounts = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    int i;
    cReplayFrame* frame;
    for (i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->clear();
        }
        cHighlightRecorder*& recorder = HighlightRecorders[i];
        if (recorder) {
            recorder->reset();
        }
        for (int j = 0; j < NumHighlights[i]; j++) {
            Highlights[i][j]->purge();
            Highlights[i][j] = 0;
        }
        NumHighlights[i] = 0;
    }
    for (frame = FirstFrame; frame; frame = frame->Next) {
        frame->clearFrame();
    }
    FirstFrame = 0;
    FreeFrames = 0;
    frame = Frames;
    for (i = 0; i < MaxFrames; i++, frame++) {
        frame->Prev = 0;
        frame->Next = FreeFrames;
        FreeFrames = frame;
    }
    for (i = 0; i < 4; i++) {
        CameraTracks[i].reset();
        CameraTracks[i].seek(0);
    }
    FreeHighlights = HighlightPool;
    FreeHighlights->NextFree = 0;
    for (int i = 1; i < kMaxPlayerHighlights; i++) {
        HighlightPool[i].NextFree = FreeHighlights;
        FreeHighlights = &HighlightPool[i];
    }
}
#endif

INCLUDE_ASM("replay/replay", allocReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Takes a frame off the free list, freeing the oldest one it can when the list is empty (SSX 3's name).
cReplayFrame* cReplay::allocReplayFrame()
{
    if (!FreeFrames) {
        freeOneReplayFrame();
    }
    cReplayFrame* frame = FreeFrames;
    FreeFrames = frame->Next;
    frame->FrameType = 0;
    frame->HoldCount = 0;
    frame->Next = 0;
    frame->Prev = 0;
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", findFreeableFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// The search starts after the given frame, or after the first one.
cReplayFrame* cReplay::findFreeableFrame(cReplayFrame* frame)
{
    if (!frame) {
        frame = FirstFrame;
    }
    // Both searches are written out: with plain conditions the function does not match.
    frame = frame->Next;
    while (true) {
        if (!frame) {
            return 0;
        }
        if (!frame->HoldCount) {
            break;
        }
        frame = frame->Next;
    }
    cReplayFrame* next = frame->Next;
    if (!next) {
        return 0;
    }
    if (next->HoldCount) {
        do {
            next = next->Next;
        } while (next && next->HoldCount);
        if (!next) {
            frame = 0;
        }
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", freeOneReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Frees the next frame that is not in use, going back to the start once (SSX 3's name).
void cReplay::freeOneReplayFrame()
{
    cReplayFrame* frame = findFreeableFrame(NextToFree);
    if (!frame) {
        frame = findFreeableFrame(FirstFrame->Next);
    }
    NextToFree = frame->Next;
    cReplayFrame* next = frame->Next;
    while (next->HoldCount) {
        next = next->Next;
    }
    freeReplayFrame(frame);
}
#endif

INCLUDE_ASM("replay/replay", freeReplayFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// Clears the frame and moves it to the free list (SSX 3's name).
void cReplay::freeReplayFrame(cReplayFrame* frame)
{
    if (LastFrame == frame) {
        LastFrame = frame->Prev;
    }
    frame->clearFrame();
    if (frame->Prev) {
        frame->Prev->Next = frame->Next;
    }
    if (frame->Next) {
        frame->Next->Prev = frame->Prev;
    }
    frame->Next = FreeFrames;
    frame->Prev = 0;
    FreeFrames = frame;
}
#endif

INCLUDE_ASM("replay/replay", isPauseAI__C7cReplay);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
// Whether the AI should hold still for the current replay state.
bool cReplay::isPauseAI() const
{
    bool ret = false;
    switch (State) {
    case kGamePlayback:
    case kInstantPlayback:
    case kPlaybackStart:
        if (!NextFrame) {
            ret = true;
        }
        if (PlaybackTick >= EndRecordTick) {
            ret = true;
        }
        if (Playlist && PlaybackTick >= Playlist->getEndTick()) {
            return true;
        }
        break;
    case kPlaybackStep:
        if (PlaybackTick >= EndRecordTick) {
            ret = true;
        }
        break;
    case kPlaybackInput:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackLoad:
    case kStartAutoReplay:
        ret = true;
        break;
    case kGameRecording:
    case kPreRace:
    case kStartRace:
    case kStartRace1:
    case kReplayEnd:
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", rewind__7cReplay);
#ifdef SKIP_ASM
void cReplay::rewind()
{
    NextFrame = 0;
    if (Playlist) {
        PlaybackTick = Playlist->getStartTick();
        PlaybackFrame = Playlist->getCurrentFrame();
    } else {
        PlaybackTick = 0;
        PlaybackFrame = FirstFrame;
    }
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", lastFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::lastFrame()
{
    NextFrame = 0;
    if (Playlist) {
        PlaybackTick = Playlist->getStartTick();
        PlaybackFrame = Playlist->getCurrentFrame();
    } else {
        cReplayFrame* frame = findFrame(100000000); // later than any frame
        PlaybackFrame = frame;
        PlaybackTick = frame->FrameStartTick;
    }
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", purge__7cReplay);
#ifdef SKIP_ASM
// Empties the replay: the players' highlights, then the blocks of its frames.
void cReplay::purge()
{
    int i;
    for (i = 0; i < 4; i++) {
        cHighlightRecorder*& recorder = HighlightRecorders[i];
        if (recorder) {
            recorder->freeHighlights();
        }
        for (int j = 0; j < NumHighlights[i]; j++) {
            Highlights[i][j]->clearFrame();
        }
        NumHighlights[i] = 0;
    }
    for (i = 0; i < MaxFrames; i++) {
        Frames[i].purgeBlock();
    }
    FirstFrame = 0;
}
#endif

INCLUDE_ASM("replay/replay", saveReplayFrame__7cReplayii);
#ifdef SKIP_ASM
cReplayFrame* cReplay::saveReplayFrame(int tick, int purge)
{
    cReplayFrame* frame = allocReplayFrame();
    if (!LastFrame) {
        FirstFrame = frame;
    } else {
        cReplayFrame* prev;
        for (prev = FirstFrame; prev->Next; prev = prev->Next) {
            if (tick < prev->Next->FrameStartTick) {
                break;
            }
        }
        if (prev->Next) {
            prev->Next->Prev = frame;
        }
        frame->Next = prev->Next;
        prev->Next = frame;
        frame->Prev = prev;
    }
    saveFrame(frame, tick, purge);
    cAppMan::TheAppMan->Game->OverlapMan->sortEdges();
    cAppMan::TheAppMan->Game->OverlapMan->sortPairs();
    if (FrameOverflow) {
        freeReplayFrame(frame);
        return 0;
    }
    if (!frame->Next) {
        LastFrame = frame;
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", saveFrame__7cReplayP12cReplayFrameii);
#ifdef SKIP_ASM
// Writes the game's state into the frame's block (SSX 3's name).
void cReplay::saveFrame(cReplayFrame* frame, int tick, int purge)
{
    FrameOverflow = 0;
    frame->writeRewind();
    saveAIRandom(frame);
    frame->FrameStartTick = tick;
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(kReplayBuckets[i]); node;
            node = gBucketMan.next(node, kReplayBuckets[i])) {
            node->writeToReplayFrame(frame);
        }
    }
    if (purge) {
        gBucketMan.purgeBucket(kBucket_Objects);
        gBucketMan.purgeBucket(4);
    }
    saveBucket(frame, kBucket_Objects);
    saveBucket(frame, 4);
    saveDeadBucket(frame);
    if (!FrameOverflow) {
        frame->putFrameBlock(false);
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::restoreFrame(cReplayFrame* frame)
{
    restoreFrame(static_cast<cBxReplayFrame*>(frame));
}
#endif

INCLUDE_ASM("replay/replay", saveBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Saves how many object nodes the bucket holds, then each node's state.
void cReplay::saveBucket(cBxReplayFrame* data, int bucket)
{
    tNumObj numobj;
    numobj.clear();
    cBxObjNode* node = gBucketMan.first(bucket);
    for (; node; node = gBucketMan.next(node, bucket)) {
        numobj.Count++;
    }
    data->write(reinterpret_cast<const char*>(&numobj), sizeof(numobj));
    if (numobj.Count > 0) {
        for (node = gBucketMan.first(bucket); node; node = gBucketMan.next(node, bucket)) {
            node->writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreFrame__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
// Puts the game back to the state the frame's block holds (SSX 3's name).
void cReplay::restoreFrame(cBxReplayFrame* data)
{
    data->getFrameBlock(true);
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(4);
    data->readRewind();
    restoreAIRandom(data);
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(kReplayBuckets[i]); node;
            node = gBucketMan.next(node, kReplayBuckets[i])) {
            node->readFromReplayFrame(data);
        }
    }
    restoreBucket(data, kBucket_Objects);
    restoreBucket(data, 4);
    restoreDeadBucket(data);
}
#endif

INCLUDE_ASM("replay/replay", restoreBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
void cReplay::restoreBucket(cBxReplayFrame* data, int bucket)
{
    tNumObj numobj;
    data->read(reinterpret_cast<char*>(&numobj), sizeof(numobj));
    for (int i = 0; i < numobj.Count; i++) {
        restoreObject(data, bucket);
    }
    gBucketMan.mergeBucket(bucket);
}
#endif

INCLUDE_ASM("replay/replay", restoreObject__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Makes the node the frame's next object record describes; the node's constructor reads the record.
void cReplay::restoreObject(cBxReplayFrame* data, int bucket)
{
    switch (peekObjNodeType(data)) {
    case ATYPE_DEBOUNCE:
        new ("Debounce", 0x40000000) cDebounceNode(bucket, data);
        break;
    case ATYPE_ROLLER:
        new ("Roller", 0x40000000) cRollerNode(bucket, data);
        break;
    case ATYPE_ANIMOBJECT:
        new ("AnimObject", 0x40000000) cAnimObjectNode(bucket, data);
        break;
    case ATYPE_ANIMDELTA:
        new ("AnimDelta", 0x40000000) cAnimDeltaNode(bucket, data);
        break;
    case ATYPE_ANIMCOMBO:
        new ("AnimCombo", 0x40000000) cAnimComboNode(bucket, data);
        break;
    case ATYPE_COUNTER:
        new ("Counter", 0x40000000) cCounterNode(bucket, data);
        break;
    case ATYPE_SCRIPT:
        new ("Script", 0x40000000) cScriptNode(bucket, data);
        break;
    case ATYPE_SPLINEPATH:
        new ("Splinepath", 0x40000000) cSplinePathNode(bucket, data);
        break;
    case ATYPE_BOOST:
        new ("Boost", 0x40000000) cBoostNode(bucket, data);
        break;
    case ATYPE_EMITTER:
        new ("Emitter", 0x40000000) cEmitterNode(bucket, data);
        break;
    case ATYPE_TIMER:
        new ("Timer", 0x40000000) cTimerNode(bucket, data);
        break;
    case ATYPE_RAIL:
        new ("Rail", 0x40000000) cRailNode(bucket, data);
        break;
    case ATYPE_UVSCROLL:
        new ("UVScroll", 0x40000000) cUVScrollNode(bucket, data);
        break;
    case ATYPE_TEXFLIP:
        new ("TexFlip", 0x40000000) cTexFlipNode(bucket, data);
        break;
    case ATYPE_UVSCROLLTEXFLIP:
        new ("UVScrollTexFlip", 0x40000000) cUVScrollTexFlipNode(bucket, data);
        break;
    case ATYPE_FENCE:
        new ("Fence", 0x40000000) cFenceNode(bucket, data);
        break;
    case ATYPE_FLAG:
        new ("Flag", 0x40000000) cFlagNode(bucket, data);
        break;
    case ATYPE_CRACKED:
        new ("Cracked", 0x40000000) cCrackedNode(bucket, data);
        break;
    case ATYPE_LAPBOOST:
        new ("LapBoost", 0x40000000) cLapBoostNode(bucket, data);
        break;
    case ATYPE_RANDOMBOOST:
        new ("RandomBoost", 0x40000000) cRandomBoostNode(bucket, data);
        break;
    case ATYPE_CROWDBOX:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(bucket, data);
        break;
    case ATYPE_ZBOOST:
        new ("ZBoost", 0x40000000) cZBoostNode(bucket, data);
        break;
    case ATYPE_ANIMTEXFLIP:
        new ("AnimTexFlip", 0x40000000) cAnimTexFlipNode(bucket, data);
        break;
    case ATYPE_MESHANIM:
        new ("MeshAnim", 0x40000000) cMeshAnimNode(bucket, data);
        break;
    case ATYPE_TRICKTRIGGER:
        new ("TrickTrigger", 0x40000000) cTrickTriggerNode(bucket, data);
        break;
    case ATYPE_PARTICLE:
        new ("Particle", 0x40000000) cParticleNode(bucket, data);
        break;
    case ATYPE_COLLIDEEMITTER:
        new ("CollideEmitter", 0x40000000) cCollideEmitterNode(bucket, data);
        break;
    case ATYPE_MOVIE:
        new ("Movie", 0x40000000) cMovieNode(bucket, data);
        break;
    case ATYPE_TUBEENDBOOST:
        new ("TubeEndBoost", 0x40000000) cTubeEndBoostNode(bucket, data);
        break;
    case ATYPE_RAILMAN:
        new ("RailMan", 0x40000000) cRailManNode(bucket, data);
        break;
    case ATYPE_RESTORE:
        new ("Restore", 0x40000000) cRestoreNode(bucket, data);
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", saveDeadBucket__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
void cReplay::saveDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    numobj.clear();
    cBxObjNode* node = gBucketMan.first(kBucket_Dead);
    for (; node; node = gBucketMan.next(node, kBucket_Dead)) {
        numobj.Count++;
    }
    data->write(reinterpret_cast<const char*>(&numobj), sizeof(numobj));
    if (numobj.Count > 0) {
        for (node = gBucketMan.first(kBucket_Dead); node; node = gBucketMan.next(node, kBucket_Dead)) {
            // The instance that the controller node drives.
            int id = reinterpret_cast<tInstanceRecord*>(static_cast<cBxTypeObjNode*>(node)->getInstance())
                - gCourseData.Resolver.getInstances();
            data->write(reinterpret_cast<const char*>(&id), sizeof(id));
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreDeadBucket__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
void cReplay::restoreDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    data->read(reinterpret_cast<char*>(&numobj), sizeof(numobj));
    for (int i = 0; i < numobj.Count; i++) {
        int id;
        data->read(reinterpret_cast<char*>(&id), sizeof(id));
        new ("Dead Object", 0x40000000)
            cDeadNode(reinterpret_cast<tInstanceRecord*>(gCourseData.Resolver.RefMan.getInstance(id)), 0);
    }
}
#endif

INCLUDE_ASM("replay/replay", stepFrame__7cReplayi);
#ifdef SKIP_ASM
void cReplay::stepFrame(int restore)
{
    if (restore) {
        if (Playlist) {
            PlaybackFrame = Playlist->getCurrentFrame();
        } else {
            PlaybackFrame = findFrame(PlaybackTick);
        }
        PlaybackTick = PlaybackFrame->FrameStartTick;
        for (int i = 0; i < 4; i++) {
            cReplayCache*& cache = Caches[i];
            if (cache) {
                cache->moveTo(PlaybackTick);
            }
        }
        restoreFrame(PlaybackFrame);
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayPopFinish, -1);
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayCountdown, -1);
        cAppMan::TheAppMan->Game->AI->resetAllEffects();
        if (AutoReplay && Playlist) {
            int index = AutoPlaylist.getCurrent()->Player;
            cBoarder* rider = cAppMan::TheAppMan->Game->AI->Players[index];
            float yaw, pitch, distance, zoom;
            int unused;
            getReplayCamera(&yaw, &pitch, &distance, &zoom, &unused);
            setReplayCamera(yaw, pitch, distance, zoom, rider->AIIndex, 0);
            setReplayCameraMode(kCameraMode_Demo);
        } else {
            CameraTracks[Player].seek(PlaybackTick);
            applyCamera();
        }
        if (Playlist) {
            startFade();
        }
        cAppMan::TheAppMan->Game->PostAI->poseRiders();
        return;
    }
    if (PlaybackTick >= EndRecordTick) {
        if (AutoReplay) {
            Playlist = 0;
            PlaybackTick = 0;
            rewind();
            stepFrame(1);
        } else {
            PlaybackTick = EndRecordTick;
            State = kPlaybackInput;
        }
        return;
    }
    if (Playlist && PlaybackTick >= Playlist->getEndTick()) {
        if (!Playlist->next()) {
            if (AutoReplay) {
                Player = cAppMan::TheAppMan->Game->LeaderView;
                if (Player < 0) {
                    Player = 0;
                }
                Playlist = 0;
                PlaybackTick = 0;
                rewind();
                stepFrame(1);
                cBoarder* rider = cAppMan::TheAppMan->Game->AI->Players[Player];
                float yaw, pitch, distance, zoom;
                int index;
                getReplayCamera(&yaw, &pitch, &distance, &zoom, &index);
                setReplayCamera(yaw, pitch, distance, zoom, rider->AIIndex, 0);
            } else {
                State = kPlaybackInput;
            }
            return;
        }
        rewind();
        stepFrame(1);
    }
    if (CameraTracks[Player].advance(PlaybackTick)) {
        applyCamera();
    }
    if (PlaybackTick % kReplayTicksPerSecond == 0) {
        cAppMan::TheAppMan->Game->PostAI->poseRiders();
    } else if (PlaybackTick % 10 == 0) {
        cAppMan::TheAppMan->Game->OverlapMan->sortEdges();
        cAppMan::TheAppMan->Game->OverlapMan->sortPairs();
    }
    PlaybackTick++;
}
#endif

INCLUDE_ASM("replay/replay", applyCamera__7cReplay);
#ifdef SKIP_ASM
void cReplay::applyCamera()
{
    CameraTracks[Player].applyCamera();
}
#endif

INCLUDE_ASM("replay/replay", addCameraCut__7cReplayUi);
#ifdef SKIP_ASM
int cReplay::addCameraCut(unsigned int tick)
{
    return CameraTracks[Player].addCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", updateCameraCut__7cReplayUi);
#ifdef SKIP_ASM
void cReplay::updateCameraCut(unsigned int tick)
{
    CameraTracks[Player].updateCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", hasCameraRoom__7cReplay);
#ifdef SKIP_ASM
int cReplay::hasCameraRoom()
{
    return CameraTracks[Player].hasRoom();
}
#endif

INCLUDE_ASM("replay/replay", removeCameraCut__7cReplayi);
#ifdef SKIP_ASM
int cReplay::removeCameraCut(int tick)
{
    if (CameraTracks[Player].removeCut(tick)) {
        if (CameraTracks[Player].advance(tick)) {
            applyCamera();
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", initCameras__7cReplay);
#ifdef SKIP_ASM
void cReplay::initCameras()
{
    for (int i = 0; i < 4; i++) {
        CameraTracks[i].init(i);
    }
}
#endif

INCLUDE_ASM("replay/replay", getFrame__7cReplayi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::getFrame(int index)
{
    cReplayFrame* frame = FirstFrame;
    while (index && frame) {
        frame = frame->Next;
        index--;
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", findFrame__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::findFrame(unsigned int ticks)
{
    cReplayFrame* p;
    for (p = FirstFrame; p->Next; p = p->Next) {
        if (p->FrameStartTick == ticks) {
            if (!p->HoldCount || isHighlightFrame(Player, p)) {
                break;
            }
        }
        if (p->FrameStartTick < ticks && ticks < p->Next->FrameStartTick) {
            if (!p->HoldCount || isHighlightFrame(Player, p)) {
                break;
            }
        }
    }
    return p;
}
#endif

INCLUDE_ASM("replay/replay", findNextFrame__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::findNextFrame(unsigned int ticks)
{
    cReplayFrame* found = findFrame(ticks);
    cReplayFrame* p = found->Next;
    while (p) {
        if (!p->HoldCount || isHighlightFrame(Player, p)) {
            break;
        }
        p = p->Next;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", findPrevFrame__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::findPrevFrame(unsigned int ticks)
{
    cReplayFrame* found = findFrame(ticks);
    cReplayFrame* p = found->Prev;
    while (p) {
        if (!p->HoldCount || isHighlightFrame(Player, p)) {
            break;
        }
        p = p->Prev;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", isHighlightFrame__7cReplayiP12cReplayFrame);
#ifdef SKIP_ASM
int cReplay::isHighlightFrame(int player, cReplayFrame* frame)
{
    for (int i = 0; i < NumHighlights[player]; i++) {
        if (Highlights[player][i]->Frame == frame) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getFrameIndex__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
int cReplay::getFrameIndex(cReplayFrame* frame)
{
    int index = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (p == frame) {
            return index;
        }
        index++;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getNumFrames__7cReplay);
#ifdef SKIP_ASM
int cReplay::getNumFrames()
{
    if (!LastFrame) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", getSavedFrameIndex__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
int cReplay::getSavedFrameIndex(cReplayFrame* frame)
{
    int index = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (p == frame) {
            return index;
        }
        if (p != SaveFrame) {
            index++;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", countFrames__7cReplay);
#ifdef SKIP_ASM
int cReplay::countFrames()
{
    if (!LastFrame) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (p != SaveFrame) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", getLastFrameIndex__7cReplay);
#ifdef SKIP_ASM
int cReplay::getLastFrameIndex()
{
    cReplayFrame* last = LastFrame;
    if (!last) {
        return 0;
    }
    int index = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (p == last) {
            break;
        }
        index++;
    }
    return index;
}
#endif

INCLUDE_ASM("replay/replay", rewindFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::rewindFrame()
{
    if (Playlist) {
        PlaybackFrame = Playlist->getCurrentFrame();
    } else {
        PlaybackFrame = findFrame(PlaybackTick);
    }
    PlaybackTick = PlaybackFrame->FrameStartTick;
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", nextFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::nextFrame()
{
    if (!Playlist) {
        cReplayFrame* frame = findNextFrame(PlaybackTick);
        PlaybackFrame = frame;
        PlaybackTick = frame->FrameStartTick;
        rewindFrame();
    }
}
#endif

INCLUDE_ASM("replay/replay", prevFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::prevFrame()
{
    if (!Playlist) {
        cReplayFrame* frame = findPrevFrame(PlaybackTick);
        PlaybackFrame = frame;
        PlaybackTick = frame->FrameStartTick;
        rewindFrame();
    }
}
#endif

INCLUDE_ASM("replay/replay", endReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::endReplay()
{
    if (!EndReplay && !Loaded) {
        cancelSnapShots();
    }
    EndReplay = 1;
}
#endif

INCLUDE_ASM("replay/replay", startRace__7cReplay);
#ifdef SKIP_ASM
void cReplay::startRace()
{
    if (State == kPreRace) {
        State = kStartRace;
    }
}
#endif

INCLUDE_ASM("replay/replay", update__7cReplay);
#ifdef SKIP_ASM
// Steps the replay by a frame, by its state.
void cReplay::update()
{
    if (cAppMan::TheAppMan->Game->isPausedOrInMenu()) {
        return;
    }
    if (ShowError > 0) {
        ShowError--;
    }
    NextFrame = 0;
    if (Cmd == kReplayCmd_Pause) {
        State = kPlaybackInput;
    }
    switch (State) {
    case kStartRace:
        gBucketMan.purgeBucket(kBucket_Objects);
        gBucketMan.purgeBucket(kBucket_Dead);
        gBucketMan.purgeBucket(4);
        cAppMan::TheAppMan->Game->AIWorld->clear();
        resetObjects(cAppMan::TheAppMan->Game->AIWorld);
        initCameras();
        State = kStartRace1;
        break;
    case kGameRecording:
    case kStartRace1:
        State = kGameRecording;
        SaveFrame = 0;
        if (EndReplay) {
            if (!Loaded) {
                purgeIdleFrames(1);
                cReplayFrame* frame = saveReplayFrame(RecordTick, 0);
                if (frame) {
                    frame->FrameType++;
                }
                State = kReplayEnd;
            }
        } else {
            if (!ReplayError && RecordTick % kReplayTicksPerSecond == 0) {
                purgeIdleFrames(0);
                cReplayFrame* frame = saveReplayFrame(RecordTick, 0);
                if (RecordTick % SaveFrameTicks == 0) {
                    if (frame) {
                        frame->FrameType++;
                    }
                }
            } else if (RecordTick % 10 == 0) {
                cAppMan::TheAppMan->Game->OverlapMan->sortEdges();
                cAppMan::TheAppMan->Game->OverlapMan->sortPairs();
            }
            if (!ReplayError) {
                EndRecordTick++;
            }
            RecordTick++;
        }
        break;
    case kPlaybackInput:
        endHighlight();
        processInput();
        break;
    case kInstantPlayback:
        if (PlaybackTick % 10 == 0) {
            if (beginHighlight()) {
                State = kGamePlayback;
            } else {
                State = kPlaybackInput;
            }
        }
        processInput();
        break;
    case kStartAutoReplay: {
        cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
        AutoPlaylist.clear();
        Player = cAppMan::TheAppMan->Game->LeaderView;
        if (Player < 0) {
            Player = 0;
        }
        cHighlightRecorder** first = &HighlightRecorders[0];
        cHighlightRecorder** other = first + 1;
        if (Player) {
            other = first;
        }
        cHighlightRecorder** player = &HighlightRecorders[Player];
        int count = 0;
        if (*player) {
            for (int i = 0; i < 4; i++) {
                if ((*player)->Highlights[i] && (*player)->Highlights[i]->Type == kHighlight_Trick) {
                    AutoPlaylist.add((*player)->Highlights[i]);
                    count++;
                }
            }
        }
        if (*other) {
            for (int i = 0; i < 4; i++) {
                if ((*other)->Highlights[i] && (*other)->Highlights[i]->Type == kHighlight_Trick) {
                    AutoPlaylist.add((*other)->Highlights[i]);
                    count++;
                }
            }
        }
        if (*player) {
            for (int i = 0; i < 4; i++) {
                if ((*player)->Highlights[i] && (*player)->Highlights[i]->Type != kHighlight_Trick) {
                    AutoPlaylist.add((*player)->Highlights[i]);
                    count++;
                }
            }
        }
        if (*other) {
            for (int i = 0; i < 4; i++) {
                if ((*other)->Highlights[i] && (*other)->Highlights[i]->Type != kHighlight_Trick) {
                    AutoPlaylist.add((*other)->Highlights[i]);
                    count++;
                }
            }
        }
        initCameras();
        startReplayCamera(1, Player);
        if (count > 0) {
            startReplay(&AutoPlaylist);
        } else {
            startReplay(0);
        }
        State = kGamePlayback;
        AutoReplay = 1;
        break;
    }
    case kPlaybackLoad:
        processInput();
    case kPlaybackStep:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackStart:
        State = kPlaybackInput;
        break;
    case kPreRace:
    case kReplayEnd:
        break;
    default:
        processInput();
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", freeIfIdle__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::freeIfIdle(cReplayFrame* frame)
{
    if (frame->Prev && frame->Next && frame->Next->Next && !frame->FrameType && !frame->HoldCount) {
        freeReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("replay/replay", purgeIdleFrames__7cReplayi);
#ifdef SKIP_ASM
// Frees the frames nothing holds, from the second one on; the last one is kept unless all is set.
void cReplay::purgeIdleFrames(int all)
{
    if (!FirstFrame) {
        return;
    }
    cReplayFrame* next;
    for (cReplayFrame* p = FirstFrame->Next; p && (all || p->Next); p = next) {
        next = p->Next;
        if (!p->FrameType && !p->HoldCount) {
            freeReplayFrame(p);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", getFrameBeforeLast__7cReplay);
#ifdef SKIP_ASM
cReplayFrame* cReplay::getFrameBeforeLast()
{
    return LastFrame->Prev ? LastFrame->Prev : LastFrame;
}
#endif

INCLUDE_ASM("replay/replay", processInput__7cReplay);
#ifdef SKIP_ASM
// Carries out the command given in Cmd, or plays the next tick.
void cReplay::processInput()
{
    switch (Cmd) {
    case kReplayCmd_NextHighlight:
    case kReplayCmd_PrevHighlight:
        rewind();
        stepFrame(1);
        State = kPlaybackUpdate;
        break;
    case kReplayCmd_FirstFrame:
        Playlist = 0;
        rewind();
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    case kReplayCmd_LastFrame:
        Playlist = 0;
        lastFrame();
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    case kReplayCmd_PrevFrame: {
        Playlist = 0;
        cReplayFrame* frame = findFrame(PlaybackTick);
        PlaybackFrame = frame;
        if (PlaybackTick == frame->FrameStartTick) {
            prevFrame();
        } else if (frame->Next && frame->Next->FrameStartTick == PlaybackTick) {
            prevFrame();
        }
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    }
    case kReplayCmd_NextFrame:
        Playlist = 0;
        if (PlaybackFrame->Next) {
            nextFrame();
            stepFrame(1);
            State = kPlaybackUpdate;
            startFade();
        }
        break;
    case kReplayCmd_Step:
        Playlist = 0;
        stepFrame(0);
        State = kPlaybackStep;
        break;
    case kReplayCmd_Pause:
        State = kPlaybackInput;
        break;
    case kReplayCmd_PlayPause:
        if (State == kPlaybackInput) {
            State = kGamePlayback;
        } else {
            State = kPlaybackInput;
        }
        break;
    case kReplayCmd_RecordHighlight:
        State = kInstantPlayback;
        break;
    default:
        if (State != kPlaybackInput) {
            NextFrame = 1;
            stepFrame(0);
        }
        break;
    }
    Cmd = kReplayCmd_None;
}
#endif

INCLUDE_ASM("replay/replay", addSnapShot__7cReplayi);
#ifdef SKIP_ASM
// Gives 0 when there are four recorders already.
cHighlightRecorder* cReplay::addSnapShot(int player)
{
    for (int i = 0; i < 4; i++) {
        if (HighlightRecorders[i] == 0) {
            HighlightRecorders[i] = new ("PlayerSnapShot", 0x40000000) cHighlightRecorder(player);
            return HighlightRecorders[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeSnapShot__7cReplayP18cHighlightRecorder);
#ifdef SKIP_ASM
void cReplay::removeSnapShot(cHighlightRecorder* recorder)
{
    for (int i = 0; i < 4; i++) {
        if (HighlightRecorders[i] == recorder) {
            if (HighlightRecorders[i]) {
                delete HighlightRecorders[i];
            }
            HighlightRecorders[i] = 0;
            break;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", setPlaylist__7cReplayP18cHighlightPlaylist);
#ifdef SKIP_ASM
void cReplay::setPlaylist(cHighlightPlaylist* playlist)
{
    Playlist = playlist;
    if (playlist) {
        rewind();
        stepFrame(1);
    }
}
#endif

INCLUDE_ASM("replay/replay", startReplay__7cReplayP18cHighlightPlaylist);
#ifdef SKIP_ASM
void cReplay::startReplay(cHighlightPlaylist* playlist)
{
    cancelSnapShots();
    if (!Loaded && !SaveFrame) {
        SaveFrame = saveReplayFrame(RecordTick, 1);
    }
    Playlist = playlist;
    Cmd = kReplayCmd_None;
    AutoReplay = 0;
    State = kPlaybackStart;
    rewind();
    stepFrame(1);
}
#endif

INCLUDE_ASM("replay/replay", stopReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::stopReplay()
{
    if (AutoReplay) {
        Player = 0;
        startReplayCamera(0, 0);
    }
    AutoReplay = 0;
    cancelSnapShots();
    if (!Loaded) {
        Playlist = 0;
        if (SaveFrame) {
            restoreFrame(SaveFrame);
        }
        if (EndReplay) {
            cAppMan::TheAppMan->Game->PostAI->poseRiders();
            State = kReplayEnd;
        } else {
            if (SaveFrame) {
                freeReplayFrame(SaveFrame);
                SaveFrame = 0;
            }
            cAppMan::TheAppMan->Game->PostAI->poseRiders();
            State = kGameRecording;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", addCache__7cReplay);
#ifdef SKIP_ASM
cReplayCache* cReplay::addCache()
{
    for (int i = 0; i < 4; i++) {
        if (Caches[i] == 0) {
            Caches[i] = new ("ReplayCache", 0) cReplayCache;
            return Caches[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeCache__7cReplayP12cReplayCache);
#ifdef SKIP_ASM
void cReplay::removeCache(cReplayCache* cache)
{
    for (int i = 0; i < 4; i++) {
        if (Caches[i] == cache) {
            if (Caches[i]) {
                delete Caches[i];
            }
            Caches[i] = 0;
            break;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", fillSaveInfo__7cReplayP15cReplaySaveInfo);
#ifdef SKIP_ASM
void cReplay::fillSaveInfo(cReplaySaveInfo* info)
{
    info->clear();
    info->FrameCount = getNumFrames();
    info->Length = EndRecordTick;
    int i = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (!p->HoldCount || p == SaveFrame) {
            info->FrameTicks[i] = p->getFrameStartTick();
        }
        i++;
    }
    info->NumHighlights = 0;
    for (int j = 0; j < NumHighlights[Player]; j++) {
        info->Highlights[info->NumHighlights++] = Highlights[Player][j];
    }
    info->CameraTrack = &CameraTracks[Player];
}
#endif

INCLUDE_ASM("replay/replay", allocHighlight__7cReplayUii);
#ifdef SKIP_ASM
// Takes a free highlight for the player and puts it in tick order; 0 when the player holds ten already, or one of them
// is at the tick.
cHighlight* cReplay::allocHighlight(unsigned int tick, int player)
{
    if (NumHighlights[player] >= kMaxPlayerHighlights) {
        return 0;
    }
    for (int i = 0; i < NumHighlights[player]; i++) {
        if (Highlights[player][i]->Frame->FrameStartTick == tick) {
            return 0;
        }
        if (Highlights[player][i]->Frame->FrameStartTick >= tick) {
            cHighlight* highlight = FreeHighlights;
            FreeHighlights = highlight->NextFree;
            highlight->init();
            highlight->Player = player;
            for (int j = NumHighlights[player] - 1; j >= i; j--) {
                Highlights[player][j + 1] = Highlights[player][j];
            }
            NumHighlights[player]++;
            Highlights[player][i] = highlight;
            return highlight;
        }
    }
    cHighlight* highlight = FreeHighlights;
    FreeHighlights = highlight->NextFree;
    highlight->init();
    highlight->Player = player;
    Highlights[player][NumHighlights[player]++] = highlight;
    return highlight;
}
#endif

INCLUDE_ASM("replay/replay", freeHighlight__7cReplayiP10cHighlight);
#ifdef SKIP_ASM
void cReplay::freeHighlight(int player, cHighlight* highlight)
{
    if (highlight->Frame) {
        highlight->Frame->HoldCount--;
        cAppMan::TheAppMan->Game->Replay->freeIfIdle(highlight->Frame);
    }
    highlight->clearFrame();
    for (int i = 0; i < NumHighlights[player]; i++) {
        if (highlight == Highlights[player][i]) {
            highlight->NextFree = FreeHighlights;
            FreeHighlights = highlight;
            for (int j = i; j < NumHighlights[player] - 1; j++) {
                Highlights[player][j] = Highlights[player][j + 1];
            }
            NumHighlights[player]--;
            break;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", findHighlight__7cReplayiUi);
#ifdef SKIP_ASM
cHighlight* cReplay::findHighlight(int player, unsigned int ticks)
{
    for (int i = 0; i < NumHighlights[player]; i++) {
        cHighlight* highlight = Highlights[player][i];
        if (highlight->Frame->FrameStartTick == ticks) {
            return highlight;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", canAddHighlight__7cReplay);
#ifdef SKIP_ASM
// Whether the current tick can go into a highlight: -1 at the end, 1 inside one the player holds, else whether a highlight
// is left.
int cReplay::canAddHighlight()
{
    if (PlaybackTick == EndRecordTick) {
        return -1;
    }
    int i;
    for (i = 0; i < NumHighlights[Player]; i++) {
        int ticks = PlaybackTick - Highlights[Player][i]->Frame->FrameStartTick;
        if (ticks >= 0 && ticks <= Highlights[Player][i]->Length) {
            break;
        }
    }
    if (i < NumHighlights[Player]) {
        return 1;
    }
    return NumHighlights[Player] < kMaxPlayerHighlights;
}
#endif

INCLUDE_ASM("replay/replay", beginHighlight__7cReplay);
#ifdef SKIP_ASM
// Starts recording a highlight at the current tick, or goes on with the one that covers it.
int cReplay::beginHighlight()
{
    if (RecordingHighlight) {
        return 0;
    }
    if (PlaybackTick != EndRecordTick) {
        int i;
        for (i = 0; i < NumHighlights[Player]; i++) {
            int ticks = PlaybackTick - Highlights[Player][i]->Frame->FrameStartTick;
            if (ticks >= 0 && ticks <= Highlights[Player][i]->Length + 11) {
                break;
            }
        }
        if (i < NumHighlights[Player]) {
            RecordingStartTick = PlaybackTick;
            RecordingHighlight = Highlights[Player][i];
            RecordingHighlight->Length = PlaybackTick - Highlights[Player][i]->Frame->FrameStartTick;
            return 1;
        }
        cHighlight* highlight = allocHighlight(PlaybackTick, Player);
        if (highlight) {
            RecordingHighlight = highlight;
            RecordingStartTick = PlaybackTick;
            highlight->Frame = findFrame(PlaybackTick);
            if (highlight->Frame->FrameStartTick != RecordingStartTick) {
                highlight->Frame = saveReplayFrame(RecordingStartTick, 0);
                if (!highlight->Frame) {
                    RecordingHighlight = 0;
                    freeHighlight(Player, highlight);
                    return 0;
                }
            }
            highlight->Frame->HoldCount++;
            highlight->TrickScore = 0.0f;
            highlight->WipeoutScore = 0.0f;
            highlight->Length = 0;
            highlight->Player = Player;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", cancelSnapShots__7cReplay);
#ifdef SKIP_ASM
void cReplay::cancelSnapShots()
{
    for (int i = 0; i < 4; i++) {
        cHighlightRecorder*& recorder = HighlightRecorders[i];
        if (recorder) {
            recorder->cancel();
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", endHighlight__7cReplay);
#ifdef SKIP_ASM
// Ends the highlight being recorded, and takes in the player's other highlights that start inside it.
void cReplay::endHighlight()
{
    if (RecordingHighlight) {
        RecordingHighlight->Length += PlaybackTick - RecordingStartTick;
        int player = RecordingHighlight->Player;
        unsigned int start = RecordingHighlight->Frame->FrameStartTick;
        unsigned int end = PlaybackTick;
        for (int i = 0; i < NumHighlights[player]; i++) {
            if (Highlights[player][i] != RecordingHighlight) {
                unsigned int tick = Highlights[player][i]->Frame->FrameStartTick;
                if (tick >= start && tick < end) {
                    int left = end - tick;
                    left = Highlights[player][i]->Length - left;
                    if (left > 0) {
                        RecordingHighlight->Length += left;
                    }
                    cHighlightRecorder*& recorder = HighlightRecorders[player];
                    if (recorder) {
                        recorder->forgetHighlight(Highlights[player][i]);
                    }
                    freeHighlight(player, Highlights[player][i]);
                    i--;
                }
            }
        }
    }
    RecordingHighlight = 0;
}
#endif

INCLUDE_ASM("replay/replay", removeHighlight__7cReplay);
#ifdef SKIP_ASM
// Gives up the highlight that covers the current tick; whether there was one.
int cReplay::removeHighlight()
{
    for (int i = 0; i < NumHighlights[Player]; i++) {
        cHighlight* highlight = Highlights[Player][i];
        int ticks = PlaybackTick - highlight->Frame->FrameStartTick;
        if (highlight->Length >= ticks) {
            cHighlightRecorder*& recorder = HighlightRecorders[Player];
            if (recorder) {
                recorder->forgetHighlight(highlight);
            }
            freeHighlight(Player, Highlights[Player][i]);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", __12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::cReplayCache()
{
    reset();
}
#endif

INCLUDE_ASM("replay/replay", _$_12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::~cReplayCache() {}
#endif

INCLUDE_ASM("replay/replay", reset__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::reset()
{
    RecordCursor = 0;
    PlaybackCursor = 0;
    PlaybackLeft = 0;
}
#endif

INCLUDE_ASM("replay/replay", clear__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::clear()
{
    reset();
}
#endif

INCLUDE_ASM("replay/replay", moveTo__12cReplayCacheUi);
#ifdef SKIP_ASM
bool cReplayCache::moveTo(unsigned int ticks)
{
    unsigned char* count = Counts;
    unsigned int total = 0;
    int index;
    for (index = 0; index < RecordCursor; index++) {
        total += *count;
        count++;
        if (ticks < total) {
            break;
        }
    }
    if (index >= RecordCursor) {
        return false;
    }
    PlaybackCursor = index;
    PlaybackLeft = total - ticks;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", updateControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::updateControlCmd(tControlCmd& cmd)
{
    bool ret = false;
    switch (cAppMan::TheAppMan->Game->Replay->State) {
    case kGameRecording:
        if (cAppMan::TheAppMan->Game->Replay->EndReplay || cAppMan::TheAppMan->Game->Replay->Loaded
            || cAppMan::TheAppMan->Game->Replay->ReplayError) {
            break;
        }
        addControlCmd(cmd);
        ret = true;
    case kPlaybackInput:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackStart:
    case kPlaybackLoad:
    case kStartAutoReplay:
    case kPreRace:
    case kStartRace:
    case kStartRace1:
    case kReplayEnd:
        break;
    case kGamePlayback:
    case kInstantPlayback:
    case kPlaybackStep:
        ret = getControlCmd(cmd);
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", addCmdFrame__12cReplayCacheRC11tControlCmd);
#ifdef SKIP_ASM
void cReplayCache::addCmdFrame(const tControlCmd& cmd)
{
    if (RecordCursor >= kMaxControlCmds) {
        cAppMan::TheAppMan->Game->Replay->ReplayError = true;
        cAppMan::TheAppMan->Game->Replay->ShowError = 3 * kReplayTicksPerSecond;
    } else {
        Counts[RecordCursor] = 1;
        Commands[RecordCursor] = cmd;
        RecordCursor++;
    }
}
#endif

INCLUDE_ASM("replay/replay", addControlCmd__12cReplayCacheRC11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::addControlCmd(const tControlCmd& cmd)
{
    if (RecordCursor > 0) {
        int last = RecordCursor - 1;
        if (cmd != Commands[last]) {
            addCmdFrame(cmd);
        } else if (Counts[last] < 255) {
            Counts[last]++;
        } else {
            addCmdFrame(cmd);
        }
    } else {
        addCmdFrame(cmd);
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", getControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::getControlCmd(tControlCmd& cmd)
{
    MEM_fill(&cmd, 0, sizeof(cmd));
    if (PlaybackCursor >= RecordCursor) {
        return false;
    }
    if (PlaybackLeft <= 0) {
        PlaybackLeft = Counts[PlaybackCursor];
    }
    cmd = Commands[PlaybackCursor];
    if (--PlaybackLeft <= 0) {
        PlaybackCursor++;
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", load__12cReplayCachePPc);
#ifdef SKIP_ASM
// The header is followed by the two arrays, each as its packed size and the packed data.
bool cReplayCache::load(char** d)
{
    tReplayCacheSave tmp;
    MEM_copy(&tmp, *d, sizeof(tmp));
    *d += sizeof(tmp);
    RecordCursor = tmp.RecordCursor;
    int size;
    MEM_copy(&size, *d, sizeof(size));
    *d += sizeof(size);
    HUFF_decode(*d, 0, Commands);
    *d += size;
    MEM_copy(&size, *d, sizeof(size));
    *d += sizeof(size);
    HUFF_decode(*d, 0, Counts);
    *d += size;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", __14cBxReplayFrame);
#ifdef SKIP_ASM
cBxReplayFrame::cBxReplayFrame()
{
    Block = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/replay", initBlock__14cBxReplayFramei);
#ifdef SKIP_ASM
void cBxReplayFrame::initBlock(int size)
{
    Block = new ("Frame Block", 0) char[size];
    WriteData = Block;
    ReadData = Block;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/replay", purgeBlock__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::purgeBlock()
{
    if (Block) {
        delete[] Block;
    }
    Block = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/replay", readRewind__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::readRewind()
{
    ReadData = Block;
}
#endif

INCLUDE_ASM("replay/replay", writeRewind__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::writeRewind()
{
    Size = 0;
    WriteData = Block;
}
#endif

INCLUDE_ASM("replay/replay", write__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// Appends to the block; a write that doesn't fit marks the replay as failed instead.
void cBxReplayFrame::write(const char* data, int size)
{
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (!replay->FrameOverflow) {
        if (replay->FrameBlockSize - (WriteData - Block) < size) {
            replay->FrameOverflow = 1;
        } else {
            MEM_copy(WriteData, data, size);
            WriteData += size;
            Size += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", read__14cBxReplayFramePci);
#ifdef SKIP_ASM
void cBxReplayFrame::read(char* data, int size)
{
    MEM_copy(data, ReadData, size);
    ReadData += size;
}
#endif

INCLUDE_ASM("replay/replay", peekReplayData__14cBxReplayFramePci);
#ifdef SKIP_ASM
void cBxReplayFrame::peekReplayData(char* data, int size)
{
    char* save = ReadData;
    read(data, size);
    ReadData = save;
}
#endif

INCLUDE_ASM("replay/replay", peekObjNodeType__FP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads the type of the node state that comes next in the frame, without moving the read cursor (SSX 3's
// cReplayFramePtr::peekObjNodeType, which is a member there).
int peekObjNodeType(cBxReplayFrame* frame)
{
    cBxTypeObjNodeState state;
    char* save = frame->ReadData;
    frame->read(reinterpret_cast<char*>(&state), sizeof(state));
    frame->ReadData = save;
    return state.ObjNodeType;
}
#endif

INCLUDE_ASM("replay/replay", loadBlock__14cBxReplayFramePPcP13tFramePtrSave);
#ifdef SKIP_ASM
// Unpacks a saved block into this one and moves the pointer past it (SSX 3's name).
bool cBxReplayFrame::loadBlock(char** d, tFramePtrSave* ptrsave)
{
    int type;
    MEM_copy(&type, ptrsave, sizeof(type));
    int packedSize;
    MEM_copy(&packedSize, *d, sizeof(packedSize));
    *d += sizeof(packedSize);
    int size = HUFF_decode(*d, 0, Block);
    *d += packedSize;
    WriteData = Block + size;
    readRewind();
    return true;
}
#endif

INCLUDE_ASM("replay/replay", readReplayInstance__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
// Reads a reference from the frame and gives the table entry it names, or 0. The first parameter is unused.
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    tInstanceRecord* item = 0;
    int id;
    data->read(reinterpret_cast<char*>(&id), sizeof(id));
    if (id >= 0) {
        item = gCourseData.Resolver.RefMan.getInstance(id);
    }
    return item;
}
#endif

INCLUDE_ASM("replay/replay", readReplayInstance__FP14cBxReplayFrameP10cBxObjNodeT0);
#ifdef SKIP_ASM
// As readReplayInstance, and when the saved reference was valid, points the entry at the node with its saved flags.
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data)
{
    tInstanceRecord* item = 0;
    tReplayRefRecord record;
    data->read(reinterpret_cast<char*>(&record), sizeof(record));
    if (record.Id >= 0) {
        item = gCourseData.Resolver.RefMan.getInstance(record.Id);
        if (record.Valid) {
            item->m_pActiveNode = static_cast<cControllerNode*>(node);
            item->m_iFlags = (item->m_iFlags & 0xFFFF0000) | record.Flags;
        }
    }
    return item;
}
#endif

INCLUDE_ASM("replay/replay", readReplayEmitterData__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* readReplayEmitterData(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), sizeof(offset));
    return reinterpret_cast<char*>(gCourseData.Scripts) + offset;
}
#endif

INCLUDE_ASM("replay/replay", readReplayNodeData__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* readReplayNodeData(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), sizeof(offset));
    return reinterpret_cast<char*>(gCourseData.Scripts) + offset;
}
#endif

INCLUDE_ASM("replay/replay", writeReplayInstance__FP14cBxReplayFrameP15tInstanceRecordT0);
#ifdef SKIP_ASM
void writeReplayInstance(cBxReplayFrame* unused, tInstanceRecord* item, cBxReplayFrame* data)
{
    int id = -1;
    if (item) {
        id = item - gCourseData.Resolver.getInstances();
    }
    data->write(reinterpret_cast<const char*>(&id), sizeof(id));
}
#endif

INCLUDE_ASM("replay/replay", writeReplayInstance__FP14cBxReplayFrameP10cBxObjNodeP15tInstanceRecordT0);
#ifdef SKIP_ASM
void writeReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, tInstanceRecord* item, cBxReplayFrame* data)
{
    tReplayRefRecord record;
    if (item) {
        record.Id = item - gCourseData.Resolver.getInstances();
        record.Valid = item->m_pActiveNode == node;
        record.Flags = item->m_iFlags;
    } else {
        record.Valid = 0;
        record.Id = -1;
        record.Flags = 0;
    }
    data->write(reinterpret_cast<const char*>(&record), sizeof(record));
}
#endif

INCLUDE_ASM("replay/replay", writeReplayEmitterData__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void writeReplayEmitterData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - reinterpret_cast<char*>(gCourseData.Scripts);
    data->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
}
#endif

INCLUDE_ASM("replay/replay", writeReplayNodeData__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void writeReplayNodeData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - reinterpret_cast<char*>(gCourseData.Scripts);
    data->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
}
#endif

void cBxReplayFrame::putFrameBlock(bool) {}

void cBxReplayFrame::getFrameBlock(bool) {}

INCLUDE_ASM("replay/replay", clearFrame__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::clearFrame()
{
    FrameStartTick = 0;
    HoldCount = 0;
    FrameType = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/replay", loadFrame__12cReplayFramePPc);
#ifdef SKIP_ASM
bool cReplayFrame::loadFrame(char** d)
{
    tReplayFrameSave* src = reinterpret_cast<tReplayFrameSave*>(*d);
    *d += sizeof(tReplayFrameSave);
    tReplayFrameSave tmp;
    MEM_copy(&tmp, src, sizeof(tmp));
    Size = tmp.Size;
    FrameStartTick = tmp.Tick;
    HoldCount = tmp.HoldCount;
    FrameType = tmp.FrameType;
    loadBlock(d, &src->Data);
    putFrameBlock(true);
    return true;
}
#endif

INCLUDE_ASM("replay/replay", __18cHighlightRecorderi);
#ifdef SKIP_ASM
cHighlightRecorder::cHighlightRecorder(int player)
{
    Player = player;
    clear();
}
#endif

INCLUDE_ASM("replay/replay", _$_18cHighlightRecorder);
#ifdef SKIP_ASM
cHighlightRecorder::~cHighlightRecorder()
{
    freeHighlights();
}
#endif

INCLUDE_ASM("replay/replay", clear__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::clear()
{
    Current = 0;
    HeldFrame = 0;
    for (int i = 0; i < 4; i++) {
        Highlights[i] = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", freeHighlights__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::freeHighlights()
{
    dropCurrent();
    for (int i = 0; i < 4; i++) {
        if (Highlights[i]) {
            cAppMan::TheAppMan->Game->Replay->freeHighlight(Player, Highlights[i]);
            Highlights[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", getLimit__18cHighlightRecorderi);
#ifdef SKIP_ASM
int cHighlightRecorder::getLimit(int type)
{
    int limit = 0;
    switch (type) {
    case kHighlight_Trick:
        limit = cAppMan::TheAppMan->Game->Replay->MaxHighlights[kHighlight_Trick];
        break;
    case kHighlight_Wipeout:
        limit = cAppMan::TheAppMan->Game->Replay->MaxHighlights[kHighlight_Wipeout];
        break;
    }
    return limit;
}
#endif

INCLUDE_ASM("replay/replay", countType__18cHighlightRecorderi);
#ifdef SKIP_ASM
int cHighlightRecorder::countType(int type)
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (Highlights[i] && Highlights[i]->Type == type) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", reset__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::reset()
{
    freeHighlights();
}
#endif

INCLUDE_ASM("replay/replay", cancel__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::cancel()
{
    dropCurrent();
}
#endif

INCLUDE_ASM("replay/replay", dropCurrent__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::dropCurrent()
{
    cReplayFrame* held = HeldFrame;
    if (held) {
        held->HoldCount--;
        cAppMan::TheAppMan->Game->Replay->freeIfIdle(held);
        HeldFrame = 0;
    }
    HeldFrame = 0;
    if (Current) {
        cAppMan::TheAppMan->Game->Replay->freeHighlight(Player, Current);
        Current = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", begin__18cHighlightRecorderi);
#ifdef SKIP_ASM
void cHighlightRecorder::begin(int type)
{
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (replay->ReplayError || replay->isPlayback() || replay->EndReplay) {
        return;
    }
    cancel();
    cReplayFrame* frame = cAppMan::TheAppMan->Game->Replay->getFrameBeforeLast();
    frame->HoldCount++;
    HeldFrame = frame;
    Current = cAppMan::TheAppMan->Game->Replay->allocHighlight(frame->FrameStartTick, Player);
    if (!Current) {
        cancel();
        return;
    }
    Current->Type = type;
}
#endif

INCLUDE_ASM("replay/replay", end__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::end()
{
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (replay->isPlayback()) {
        return;
    }
    if (replay->ReplayError) {
        cancel();
        return;
    }
    if (Current) {
        if (!HeldFrame) {
            cancel();
            return;
        }
        Current->setLength(HeldFrame->FrameStartTick);
    }
    keepHighlight();
}
#endif

INCLUDE_ASM("replay/replay", findWorst__18cHighlightRecorderi);
#ifdef SKIP_ASM
// The index of the held highlight with the lowest score of the type, or -1.
int cHighlightRecorder::findWorst(int type)
{
    int best = -1;
    float bestValue = 1.0e10f;
    for (int i = 0; i < cAppMan::TheAppMan->Game->Replay->MaxHighlights[0]; i++) {
        if (Highlights[i]) {
            if (Highlights[i]->getScore(type) < bestValue) {
                best = i;
                bestValue = Highlights[i]->getScore(type);
            }
        }
    }
    return best;
}
#endif

INCLUDE_ASM("replay/replay", findSlotFor__18cHighlightRecorderP10cHighlight);
#ifdef SKIP_ASM
int cHighlightRecorder::findSlotFor(cHighlight* highlight)
{
    int type = highlight->Type;
    int index = -1;
    if (type == kHighlight_Trick && highlight->getScore(kHighlight_Trick) <= 0.0f) {
        return -1;
    }
    for (int i = 0; i < cAppMan::TheAppMan->Game->Replay->MaxHighlights[0]; i++) {
        if (!Highlights[i]) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        if (countType(type) >= getLimit(type) - 1) {
            index = findWorst(type);
            if (index >= 0) {
                if (highlight->getScore(type) < Highlights[index]->getScore(type)) {
                    index = -1;
                }
            }
        } else {
            switch (type) {
            case kHighlight_Trick:
                if (countType(kHighlight_Wipeout) >= getLimit(kHighlight_Wipeout)) {
                    index = findWorst(kHighlight_Wipeout);
                }
                break;
            case kHighlight_Wipeout:
                if (countType(kHighlight_Trick) >= getLimit(kHighlight_Trick)) {
                    index = findWorst(kHighlight_Trick);
                }
                break;
            }
        }
    }
    return index;
}
#endif

INCLUDE_ASM("replay/replay", keepHighlight__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::keepHighlight()
{
    if (Current && Current->Type) {
        int player = Current->Player;
        int index = findSlotFor(Current);
        if (index >= 0) {
            if (Highlights[index]) {
                cAppMan::TheAppMan->Game->Replay->freeHighlight(player, Highlights[index]);
            }
            Highlights[index] = Current;
            Current->Frame = HeldFrame;
            Current = 0;
            HeldFrame = 0;
            return;
        }
    }
    cancel();
}
#endif

INCLUDE_ASM("replay/replay", forgetHighlight__18cHighlightRecorderP10cHighlight);
#ifdef SKIP_ASM
void cHighlightRecorder::forgetHighlight(cHighlight* highlight)
{
    for (int i = 0; i < 4; i++) {
        if (Highlights[i] == highlight) {
            Highlights[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", save__18cHighlightRecorderPPc);
#ifdef SKIP_ASM
// Saves the highlights that are held: a header, then each of them.
void cHighlightRecorder::save(char** data)
{
    char* dest = *data;
    tHighlightRecorderSave save;
    save.Marker = kSaveMark_Recorder;
    *data = dest + sizeof(save);
    save.Count = 0;
    for (int i = 0; i < 4; i++) {
        cHighlight*& highlight = Highlights[i];
        if (highlight) {
            save.Ticks[save.Count++] = highlight->Frame->FrameStartTick;
        }
    }
    MEM_copy(dest, &save, sizeof(save));
    for (int i = 0; i < 4; i++) {
        cHighlight* highlight = Highlights[i];
        if (highlight) {
            highlight->save(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", load__18cHighlightRecorderPPc);
#ifdef SKIP_ASM
bool cHighlightRecorder::load(char** data)
{
    char* src = *data;
    tHighlightRecorderSave save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    for (int i = 0; i < save.Count; i++) {
        Highlights[i] = cAppMan::TheAppMan->Game->Replay->findHighlight(Player, save.Ticks[i]);
        Highlights[i]->load(data);
    }
    Current = 0;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", clear__10cHighlight);
#ifdef SKIP_ASM
void cHighlight::clear()
{
    Player = -1;
    TrickScore = 0.0f;
    WipeoutScore = 0.0f;
    Length = 0;
    Frame = 0;
    NextFree = 0;
    Type = 0;
}
#endif

INCLUDE_ASM("replay/replay", getScore__10cHighlighti);
#ifdef SKIP_ASM
float cHighlight::getScore(int type)
{
    float result = 0.0f;
    switch (type) {
    case kHighlight_Trick:
        result = TrickScore;
        break;
    case kHighlight_Wipeout:
        result = WipeoutScore;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("replay/replay", clearFrame__10cHighlight);
#ifdef SKIP_ASM
void cHighlight::clearFrame()
{
    Frame = 0;
}
#endif

INCLUDE_ASM("replay/replay", setLength__10cHighlighti);
#ifdef SKIP_ASM
void cHighlight::setLength(int startTick)
{
    Length = cAppMan::TheAppMan->Game->Replay->RecordTick - startTick + kReplayTicksPerSecond;
}
#endif

INCLUDE_ASM("replay/replay", save__10cHighlightPPc);
#ifdef SKIP_ASM
void cHighlight::save(char** data)
{
    char* dest = *data;
    tHighlightSave save;
    save.Marker = kSaveMark_Highlight;
    *data = dest + sizeof(save);
    if (Frame) {
        save.Type = Type;
        save.Tick = Frame->FrameStartTick;
        save.Length = Length;
        save.TrickScore = TrickScore;
        save.WipeoutScore = WipeoutScore;
        save.Index = cAppMan::TheAppMan->Game->Replay->getSavedFrameIndex(Frame);
        save.Player = Player;
    } else {
        Type = 0;
        save.Tick = kNoTick;
        save.Index = -1;
        save.Length = 0;
        save.TrickScore = 0.0f;
        save.WipeoutScore = 0.0f;
        save.Player = 0;
    }
    MEM_copy(dest, &save, sizeof(save));
}
#endif

INCLUDE_ASM("replay/replay", load__10cHighlightPPc);
#ifdef SKIP_ASM
bool cHighlight::load(char** data)
{
    char* src = *data;
    tHighlightSave save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    if (save.Index != -1) {
        Frame = cAppMan::TheAppMan->Game->Replay->getFrame(save.Index);
    } else {
        Frame = 0;
    }
    Type = save.Type;
    Length = save.Length;
    TrickScore = save.TrickScore;
    WipeoutScore = save.WipeoutScore;
    Player = save.Player;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", startAutoReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::startAutoReplay()
{
    if (!AutoReplay && State != kStartAutoReplay) {
        State = kStartAutoReplay;
        gpBXAudio->BeginAllRiderSound();
    }
}
#endif

INCLUDE_ASM("replay/replay", stopAutoReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::stopAutoReplay()
{
    if (AutoReplay) {
        stopReplay();
        gpBXAudio->StopAllRiderSounds();
    }
    State = kReplayEnd;
}
#endif

INCLUDE_ASM("replay/replay", isCameraTarget__7cReplayP8cBoarder);
#ifdef SKIP_ASM
bool cReplay::isCameraTarget(cBoarder* rider)
{
    if (rider) {
        float yaw, pitch, distance, zoom;
        int target;
        getReplayCamera(&yaw, &pitch, &distance, &zoom, &target);
        if (rider->AIIndex == target) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("replay/replay", saveGameState__7cReplay);
#ifdef SKIP_ASM
void cReplay::saveGameState()
{
    Playlist = 0;
    if (!SaveFrame) {
        if (!cAppMan::TheAppMan->Game->Replay->Loaded) {
            endHighlight();
            SaveFrame = saveReplayFrame(RecordTick, 1);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", initSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::initSave()
{
    WriteBlock = static_cast<char*>(operator new(kWriteBlockSize, "WriteBlock", 0x10));
    WriteTmp = new ("WriteTmp", 0x10) char[kWriteTmpSize];
    WriteState = kWrite_HeaderStart;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteSize = 0;
    WriteData = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteBlockDataSize = 0;
    WriteCmdFrame = 0;
    WriteCmdCounts = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    WriteCheckSum.Size = 0;
    WriteCheckSum.CheckSum = 0xDEADBEEF;
}
#endif

INCLUDE_ASM("replay/replay", writeBuffered__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeBuffered()
{
    if (WriteSrc && WriteSrcSize > 0) {
        int size = WriteSrcSize <? (kWriteBlockSize - WriteSize);
        if (size > 0) {
            MEM_copy(WriteData, WriteSrc, size);
            WriteData += size;
            WriteSrc += size;
            WriteSrcSize -= size;
            WriteSize += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", writeSetup__7cReplayPci);
#ifdef SKIP_ASM
void cReplay::writeSetup(char* data, int size)
{
    WriteCheckSum.Size += size;
    for (int i = 0; i < size; i++) {
        WriteCheckSum.CheckSum += data[i];
    }
    WriteSrc = data;
    WriteSrcSize = size;
    WriteSaveSize += size;
}
#endif

INCLUDE_ASM("replay/replay", getSaveData__7cReplayPPcRi);
#ifdef SKIP_ASM
bool cReplay::getSaveData(char** data, int& size)
{
    if (WriteState == kWrite_Done) {
        return false;
    }
    WriteSize = 0;
    WriteData = WriteBlock;
    do {
        writeBuffered();
        if (WriteSize < kWriteBlockSize) {
            switch (WriteState) {
            case kWrite_HeaderStart:
                writeHeaderStart();
                break;
            case kWrite_Header:
                writeHeader();
                break;
            case kWrite_CamerasStart:
                writeCamerasStart();
                break;
            case kWrite_Cameras:
                writeCameras();
                break;
            case kWrite_FramesStart:
                writeFramesStart();
                break;
            case kWrite_Frames:
                writeFrames();
                break;
            case kWrite_HighlightsStart:
                writeHighlightsStart();
                break;
            case kWrite_Highlights:
                writeHighlights();
                break;
            case kWrite_InputStart:
                writeInputStart();
                break;
            case kWrite_Input:
                writeInput();
                break;
            case kWrite_SnapShotsStart:
                writeSnapShotsStart();
                break;
            case kWrite_SnapShots:
                writeSnapShots();
                break;
            case kWrite_PadStart:
                writePadStart();
                break;
            case kWrite_Pad:
                writePad();
                break;
            case kWrite_CheckSumStart:
                writeCheckSumStart();
                break;
            case kWrite_CheckSum:
                writeCheckSum();
                break;
            case kWrite_End:
                WriteState++;
                break;
            case kWrite_Done:
                break;
            }
        }
        if (WriteSize >= kWriteBlockSize) {
            break;
        }
    } while (WriteState != kWrite_Done);
    size = WriteSize;
    *data = WriteBlock;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", writeHeaderStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeaderStart()
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(WriteTmp);
    header->NumSaveFrames = countFrames();
    header->SaveFrameTicks = SaveFrameTicks;
    header->ReplayError = ReplayError;
    header->RecordTick = RecordTick;
    header->EndRecordTick = EndRecordTick;
    header->Players = cAppMan::TheAppMan->Game->AI->NumberOfPlayersAllocated;
    header->Version = kReplaySaveVersion;
    header->Player = Player;
    for (int i = 0; i < 4; i++) {
        header->NumHighlights[i] = NumHighlights[i];
    }
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeHeader__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeader()
{
    writeSetup(WriteTmp, sizeof(tReplayManSaveHeader));
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeCamerasStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeCamerasStart()
{
    WriteIndex = 0;
    WriteIndexMax = cAppMan::TheAppMan->Game->AI->NumberOfPlayersAllocated;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeCameras__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeCameras()
{
    if (WriteIndex < WriteIndexMax) {
        writeSetup(CameraTracks[WriteIndex++].getSaveData(), sizeof(cCameraTrack));
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeFramesStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeFramesStart()
{
    WriteFrame = FirstFrame;
    if (WriteFrame && WriteFrame == SaveFrame) {
        WriteFrame = WriteFrame->Next;
    }
    WriteBlockData = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeFrames__7cReplay);
#ifdef SKIP_ASM
// Queues the next piece of the frames: each frame's header, then its block, Huffman-compressed. SaveFrame
// is skipped.
void cReplay::writeFrames()
{
    if (WriteBlockData) {
        int options = 0;
        int size = HUFF_encode(WriteBlockData, WriteBlockDataSize, WriteTmp + sizeof(size), &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + sizeof(size));
        WriteBlockData = 0;
    } else if (WriteFrame) {
        WriteFrame->getFrameBlock(true);
        tReplayFrameSave* save = reinterpret_cast<tReplayFrameSave*>(WriteTmp);
        save->Marker = kSaveMark_Frame;
        save->Tick = WriteFrame->FrameStartTick;
        save->Size = WriteFrame->Size;
        save->HoldCount = WriteFrame->HoldCount;
        save->FrameType = WriteFrame->FrameType;
        save->Data.Type = kSaveMark_FrameBlock;
        writeSetup(reinterpret_cast<char*>(save), sizeof(tReplayFrameSave));
        WriteBlockData = WriteFrame->Block;
        WriteBlockDataSize = WriteFrame->Size;
        WriteFrame = WriteFrame->Next;
        if (WriteFrame && WriteFrame == SaveFrame) {
            WriteFrame = WriteFrame->Next;
        }
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeHighlightsStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHighlightsStart()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeHighlights__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHighlights()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < NumHighlights[i]; j++) {
            Highlights[i][j]->save(&data);
        }
    }
    writeSetup(WriteTmp, data - WriteTmp);
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInputStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeInputStart()
{
    WriteIndex = 0;
    WriteIndexMax = 4;
    WriteCacheSave = 0;
    WriteCmdCounts = 0;
    WriteCmdFrame = 0;
    WriteCmdFrameSize = 0;
    WriteCmdCountsSize = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInput__7cReplay);
#ifdef SKIP_ASM
// Queues the next piece of the input caches: each cache's header, then its commands and their run lengths,
// Huffman-compressed.
void cReplay::writeInput()
{
    if (WriteCacheSave) {
        writeSetup(reinterpret_cast<char*>(WriteCacheSave), sizeof(tReplayCacheSave));
        WriteCacheSave = 0;
    } else if (WriteCmdFrame) {
        int options = 0;
        int size = HUFF_encode(WriteCmdFrame, WriteCmdFrameSize, WriteTmp + sizeof(size), &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + sizeof(size));
        WriteCmdFrame = 0;
    } else if (WriteCmdCounts) {
        int options = 0;
        int size = HUFF_encode(WriteCmdCounts, WriteCmdCountsSize, WriteTmp + sizeof(size), &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + sizeof(size));
        WriteCmdCounts = 0;
    } else if (WriteIndex < WriteIndexMax) {
        WriteCmdFrame = 0;
        WriteCmdCounts = 0;
        WriteCacheSave = 0;
        WriteCmdFrameSize = 0;
        WriteCmdCountsSize = 0;
        cReplayCache*& entry = Caches[WriteIndex];
        cReplayCache* cache = entry;
        if (cache) {
            WriteCmdFrame = cache->Commands;
            WriteCmdFrameSize = sizeof(cache->Commands);
            WriteCmdCounts = cache->Counts;
            WriteCmdCountsSize = sizeof(cache->Counts);
            WriteCacheSave = reinterpret_cast<tReplayCacheSave*>(WriteTmp);
            WriteCacheSave->Type = kSaveMark_Cache;
            WriteCacheSave->RecordCursor = cache->RecordCursor;
            WriteIndex++;
        } else {
            WriteSrc = 0;
            WriteSrcSize = 0;
            WriteIndex++;
        }
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeSnapShotsStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeSnapShotsStart()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeSnapShots__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeSnapShots()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        if (HighlightRecorders[i]) {
            HighlightRecorders[i]->save(&data);
        }
    }
    writeSetup(WriteTmp, data - WriteTmp);
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePadStart__7cReplay);
#ifdef SKIP_ASM
// Clears the temporary buffer and works out how much padding brings the save up to its full size.
void cReplay::writePadStart()
{
    MEM_fill(WriteTmp, 0, kWriteTmpSize);
    WriteRemaining = kReplaySaveSize - WriteSaveSize;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePad__7cReplay);
#ifdef SKIP_ASM
// Writes the padding at the end of a save, at most a block at a time.
void cReplay::writePad()
{
    if (WriteRemaining > 0) {
        int size = WriteRemaining;
        if (size > kWriteBlockSize) {
            size = kWriteBlockSize;
        }
        writeSetup(WriteTmp, size);
        WriteRemaining -= size;
    } else {
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeCheckSumStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeCheckSumStart()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeCheckSum__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeCheckSum()
{
    MEM_copy(WriteTmp, &WriteCheckSum, sizeof(WriteCheckSum));
    writeSetup(WriteTmp, sizeof(WriteCheckSum));
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", freeSaveBuffers__7cReplay);
#ifdef SKIP_ASM
void cReplay::freeSaveBuffers()
{
    if (WriteBlock) {
        delete[] WriteBlock;
    }
    if (WriteTmp) {
        delete[] WriteTmp;
    }
    WriteBlock = 0;
    WriteTmp = 0;
}
#endif

INCLUDE_ASM("replay/replay", finishSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::finishSave()
{
    if (WriteBlock) {
        delete[] WriteBlock;
    }
    if (WriteTmp) {
        delete[] WriteTmp;
    }
    WriteBlock = 0;
    WriteTmp = 0;
}
#endif

INCLUDE_ASM("replay/replay", load__7cReplayPPc);
#ifdef SKIP_ASM
// Loads a saved replay, moves the pointer past it, and gets ready to play it back. Fails if it was saved with a
// different number of players.
bool cReplay::load(char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    if (header->Players != cAppMan::TheAppMan->Game->AI->NumberOfPlayersAllocated) {
        return false;
    }
    SaveFrameTicks = header->SaveFrameTicks;
    Loaded = true;
    ReplayError = header->ReplayError != 0;
    RecordTick = header->RecordTick;
    EndRecordTick = header->EndRecordTick;
    for (int i = 0; i < 4; i++) {
        NumHighlights[i] = 0;
    }
    PlaybackTick = 0;
    *data = reinterpret_cast<char*>(header + 1);
    Player = header->Player;
    LastFrame = 0;
    SaveFrame = 0;
    for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfPlayersAllocated; i++) {
        MEM_copy(&CameraTracks[i], *data, sizeof(cCameraTrack));
        *data += sizeof(cCameraTrack);
    }
    for (int i = 0; i < header->NumSaveFrames; i++) {
        cReplayFrame* frame = allocReplayFrame();
        if (LastFrame) {
            LastFrame->Next = frame;
            frame->Prev = LastFrame;
            LastFrame = frame;
        } else {
            FirstFrame = frame;
            LastFrame = frame;
        }
        frame->loadFrame(data);
    }
    for (int i = 0; i < 4; i++) {
        NumHighlights[i] = 0;
        while (NumHighlights[i] < header->NumHighlights[i]) {
            Highlights[i][NumHighlights[i]] = FreeHighlights;
            FreeHighlights = FreeHighlights->NextFree;
            Highlights[i][NumHighlights[i]]->init();
            Highlights[i][NumHighlights[i]]->load(data);
            NumHighlights[i]++;
        }
    }
    for (int i = 0; i < header->Players; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->load(data);
        }
    }
    for (int i = 0; i < header->Players; i++) {
        cHighlightRecorder*& recorder = HighlightRecorders[i];
        if (recorder) {
            recorder->load(data);
        }
    }
    Playlist = 0;
    State = kPlaybackLoad;
    Cmd = kReplayCmd_FirstFrame;
    for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
        cAppMan::TheAppMan->Game->getRider(i)->Handler->updateLights();
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", getLastTick__12cCameraTrack);
#ifdef SKIP_ASM
unsigned int cCameraTrack::getLastTick()
{
    if (gGameData.Options.Settings.FullReplayControls && Count > 0) {
        return Entries[Count - 1].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", clear__12cCameraTrack);
#ifdef SKIP_ASM
void cCameraTrack::clear()
{
    MEM_fill(Entries, 0, sizeof(Entries));
    MEM_fill(&Default, 0, sizeof(Default));
    Count = 0;
    Current = -1;
}
#endif

INCLUDE_ASM("replay/replay", reset__12cCameraTrack);
#ifdef SKIP_ASM
void cCameraTrack::reset()
{
    clear();
}
#endif

INCLUDE_ASM("replay/replay", init__12cCameraTracki);
#ifdef SKIP_ASM
// Starts the record with the replay camera's first settings for the player.
void cCameraTrack::init(int player)
{
    reset();
    startReplayCamera(1, player);
    addCut(0);
    startReplayCamera(0, player);
    seek(0);
}
#endif

INCLUDE_ASM("replay/replay", addCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Records the camera's settings at the tick, in tick order. Gives whether an entry was added: one that is already
// there is changed instead.
int cCameraTrack::addCut(unsigned int tick)
{
    float yaw, pitch, distance, zoom;
    int rider;
    getReplayCamera(&yaw, &pitch, &distance, &zoom, &rider);
    if (!tick) {
        Default.Mode = getReplayCameraMode();
        Default.Yaw = yaw;
        Default.Pitch = pitch;
        Default.Distance = distance;
        Default.Zoom = zoom;
        Default.Rider = rider;
    }
    for (int i = 0; i < Count; i++) {
        if (Entries[i].Tick == tick) {
            Entries[i].Mode = getReplayCameraMode();
            Entries[i].Yaw = yaw;
            Entries[i].Pitch = pitch;
            Entries[i].Distance = distance;
            Entries[i].Zoom = zoom;
            Entries[i].Rider = rider;
            seek(tick);
            return 0;
        }
    }
    if (Count < kMaxCameraCuts) {
        for (int i = Count - 1; i >= 0; i--) {
            if (Entries[i].Tick < tick) {
                for (int j = Count - 1; j > i; j--) {
                    Entries[j + 1] = Entries[j];
                }
                i++;
                Entries[i].Mode = getReplayCameraMode();
                Entries[i].Yaw = yaw;
                Entries[i].Pitch = pitch;
                Entries[i].Distance = distance;
                Entries[i].Zoom = zoom;
                Entries[i].Rider = rider;
                Entries[i].Tick = tick;
                Count++;
                seek(tick);
                return 1;
            }
        }
        Entries[Count].Mode = getReplayCameraMode();
        Entries[Count].Yaw = yaw;
        Entries[Count].Pitch = pitch;
        Entries[Count].Distance = distance;
        Entries[Count].Zoom = zoom;
        Entries[Count].Rider = rider;
        Entries[Count++].Tick = tick;
        seek(tick);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", updateCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Changes the entry in use at the tick to the camera's settings.
void cCameraTrack::updateCut(unsigned int tick)
{
    float yaw, pitch, distance, zoom;
    int rider;
    getReplayCamera(&yaw, &pitch, &distance, &zoom, &rider);
    if (gGameData.Options.Settings.FullReplayControls) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Entries[i].Mode = getReplayCameraMode();
                Entries[i].Yaw = yaw;
                Entries[i].Pitch = pitch;
                Entries[i].Distance = distance;
                Entries[i].Zoom = zoom;
                Entries[i].Rider = rider;
                break;
            }
        }
    } else {
        Default.Mode = getReplayCameraMode();
        Default.Yaw = yaw;
        Default.Pitch = pitch;
        Default.Distance = distance;
        Default.Zoom = zoom;
        Default.Rider = rider;
    }
}
#endif

INCLUDE_ASM("replay/replay", hasRoom__12cCameraTrack);
#ifdef SKIP_ASM
int cCameraTrack::hasRoom()
{
    if (gGameData.Options.Settings.FullReplayControls) {
        return Count < kMaxCameraCuts;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Removes the first entry at the tick or after it, except entry 0.
int cCameraTrack::removeCut(unsigned int tick)
{
    if (gGameData.Options.Settings.FullReplayControls) {
        for (int i = 1; i < Count; i++) {
            if (!(Entries[i].Tick < tick)) {
                for (int j = i; j < Count - 1; j++) {
                    Entries[j] = Entries[j + 1];
                }
                Count--;
                return 1;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", seek__12cCameraTrackUi);
#ifdef SKIP_ASM
// Makes the last entry that is not after the tick the current one.
void cCameraTrack::seek(unsigned int tick)
{
    if (gGameData.Options.Settings.FullReplayControls) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Current = i;
                return;
            }
        }
        Current = Count - 1;
    } else {
        Current = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", advance__12cCameraTrackUi);
#ifdef SKIP_ASM
// Moves to the next entry once its tick is reached.
int cCameraTrack::advance(unsigned int tick)
{
    if (gGameData.Options.Settings.FullReplayControls) {
        if (Count <= 0 || Current + 1 >= Count) {
            return 0;
        }
        if (!(tick < Entries[Current + 1].Tick)) {
            Current++;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getTick__12cCameraTracki);
#ifdef SKIP_ASM
unsigned int cCameraTrack::getTick(int index)
{
    if (gGameData.Options.Settings.FullReplayControls) {
        return Entries[index].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", applyCamera__12cCameraTrack);
#ifdef SKIP_ASM
void cCameraTrack::applyCamera()
{
    tCameraCut* entry = &Default;
    if (gGameData.Options.Settings.FullReplayControls) {
        entry = &Entries[Current];
    }
    setReplayCameraMode(entry->Mode);
    setReplayCamera(entry->Yaw, entry->Pitch, entry->Distance, entry->Zoom, entry->Rider, 1);
}
#endif

INCLUDE_ASM("replay/replay", getCurrent__18cHighlightPlaylist);
#ifdef SKIP_ASM
cHighlight* cHighlightPlaylist::getCurrent()
{
    return Highlights[Current];
}
#endif

INCLUDE_ASM("replay/replay", getStartTick__18cHighlightPlaylist);
#ifdef SKIP_ASM
unsigned int cHighlightPlaylist::getStartTick()
{
    return Highlights[Current]->Frame->FrameStartTick;
}
#endif

INCLUDE_ASM("replay/replay", getEndTick__18cHighlightPlaylist);
#ifdef SKIP_ASM
unsigned int cHighlightPlaylist::getEndTick()
{
    return Highlights[Current]->Frame->FrameStartTick + Highlights[Current]->Length;
}
#endif

INCLUDE_ASM("replay/replay", next__18cHighlightPlaylist);
#ifdef SKIP_ASM
int cHighlightPlaylist::next()
{
    if (Current >= Count - 1) {
        return 0;
    }
    Current++;
    return 1;
}
#endif

INCLUDE_ASM("replay/replay", seekNext__18cHighlightPlaylistUi);
#ifdef SKIP_ASM
int cHighlightPlaylist::seekNext(unsigned int tick)
{
    for (int i = 0; i < Count; i++) {
        if (tick < Highlights[i]->Frame->FrameStartTick) {
            Current = i;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", seekPrev__18cHighlightPlaylistUi);
#ifdef SKIP_ASM
int cHighlightPlaylist::seekPrev(unsigned int tick)
{
    for (int i = Count - 1; i > 0; i--) {
        if (Highlights[i]->Frame->FrameStartTick == tick) {
            Current = i - 1;
            return 1;
        }
        if (Highlights[i]->Frame->FrameStartTick < tick) {
            Current = i;
            return 1;
        }
    }
    if (Highlights[0]->Frame->FrameStartTick < tick) {
        Current = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getCurrentFrame__18cHighlightPlaylist);
#ifdef SKIP_ASM
cReplayFrame* cHighlightPlaylist::getCurrentFrame()
{
    return Highlights[Current]->Frame;
}
#endif

INCLUDE_ASM("replay/replay", add__18cHighlightPlaylistP10cHighlight);
#ifdef SKIP_ASM
void cHighlightPlaylist::add(cHighlight* highlight)
{
    if (Count < kMaxPlayerHighlights) {
        Highlights[Count++] = highlight;
    }
}
#endif

INCLUDE_ASM("replay/replay", setCurrent__18cHighlightPlaylisti);
#ifdef SKIP_ASM
void cHighlightPlaylist::setCurrent(int index)
{
    Current = index;
}
#endif

INCLUDE_ASM("replay/replay", _GLOBAL_$I$__7cReplayiii);

INCLUDE_ASM("replay/replay", clear__18cHighlightPlaylist);

INCLUDE_ASM("replay/replay", clear__15cReplaySaveInfo);

INCLUDE_ASM("replay/replay", init__10cHighlight);

INCLUDE_ASM("replay/replay", purge__10cHighlight);

INCLUDE_ASM("replay/replay", _$_10cHighlight);

INCLUDE_ASM("replay/replay", _$_12cReplayFrame);

INCLUDE_ASM("replay/replay", func_00195730__FPv);

INCLUDE_ASM("replay/replay", func_00195770__FPv);

INCLUDE_RODATA("replay/replay", D_0038A3F8);

extern const int kReplayBuckets[4] = {
    2, 5, 7, 8,
};

