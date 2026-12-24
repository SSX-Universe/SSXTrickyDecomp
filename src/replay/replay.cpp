#include "common.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "sound/bxaudio.h"
#include "bx/bxobjnode.h"
#include "replay/replay.h"
#include "ai/aiworld.h"
#include "camera/camera.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "_Unknown/tu_00198810.h"
#include "object/splinepathnode.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "object/counternode.h"
#include "realmem.h"
#include <huff.h>
#include <string.h>

// The base the replay saves pointers into the game's table of references against (unnamed).
// Descriptive name: The base that the replay stores pointers as offsets from.
extern char* gReplayPointerBase;

// How a reference to a table entry is saved in a replay frame: its index, and what the entry holds.
struct tReplayRefRecord {
    int Id;
    unsigned short Flags;
    unsigned short Valid;
};

int peekObjNodeType(cBxReplayFrame* frame);

// The buckets a replay frame restores node by node.
extern const int D_0038AAC0[4];

void func_0023D5B0(cBxReplayFrame* data);
void func_0023D5C0(cBxReplayFrame* data);
void startReplayCamera(int a, int b);
void setReplayCameraMode(int value);
int getReplayCameraMode();
// Set while the replay keeps more than one camera setting per player (unnamed).
extern int D_0032CA4C;
void startFade();
// The camera's saved offsets and rider.
void getReplayCamera(float* a, float* b, float* c, float* d, int* rider);
void setReplayCamera(float a, float b, float c, float d, int rider, int arg);

INCLUDE_RODATA("replay/replay", D_0038A0A0);

INCLUDE_ASM("replay/replay", __7cReplayiii);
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

INCLUDE_ASM("replay/replay", frameSync__7cReplay);
#ifdef SKIP_ASM
// Empty, as in SSX 3.
void cReplay::frameSync()
{
}
#endif

INCLUDE_ASM("replay/replay", reset__7cReplay);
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

INCLUDE_ASM("replay/replay", allocReplayFrame__7cReplay);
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

INCLUDE_ASM("replay/replay", func_0018EEC0__7cReplayP12cReplayFrame);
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

INCLUDE_ASM("replay/replay", freeOneReplayFrame__7cReplay);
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

INCLUDE_ASM("replay/replay", freeReplayFrame__7cReplayP12cReplayFrame);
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

INCLUDE_ASM("replay/replay", isPauseAI__C7cReplay);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
// Whether the AI should hold still for the current replay state (SSX 3's isPauseAI, older layout).
bool cReplay::isPauseAI() const
{
    bool ret = false;
    switch (State) {
    case kGamePlayback:
    case kInstantPlayback:
    case kPlaybackStart:
        if (!Unknown48) {
            ret = true;
        }
        if (!(PlaybackTick < EndRecordTick)) {
            ret = true;
        }
        if (Unknown391C && !(PlaybackTick < Unknown391C->getEndTick())) {
            return true;
        }
        break;
    case kPlaybackStep:
        if (!(PlaybackTick < EndRecordTick)) {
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
    Unknown48 = 0;
    if (Unknown391C) {
        PlaybackTick = Unknown391C->getStartTick();
        Unknown14 = Unknown391C->func_001955A0();
    } else {
        PlaybackTick = 0;
        Unknown14 = Unknown00;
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
    Unknown48 = 0;
    if (Unknown391C) {
        PlaybackTick = Unknown391C->getStartTick();
        Unknown14 = Unknown391C->func_001955A0();
    } else {
        cReplayFrame* frame = findFrame(100000000);
        Unknown14 = frame;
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
// Empties the replay: the players' slots, then the blocks of its frames.
void cReplay::purge()
{
    int i;
    for (i = 0; i < 4; i++) {
        cUnknown193118*& record = Unknown3920[i];
        if (record) {
            record->func_001931D0();
        }
        for (int j = 0; j < NumSlots[i]; j++) {
            PlayerSlots[i][j]->clearFrame();
        }
        NumSlots[i] = 0;
    }
    for (i = 0; i < Unknown08; i++) {
        Unknown3E68[i].purgeBlock();
    }
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("replay/replay", saveReplayFrame__7cReplayii);
#ifdef SKIP_ASM
cReplayFrame* cReplay::saveReplayFrame(int ticks, int arg)
{
    cReplayFrame* frame = allocReplayFrame();
    if (!Unknown10) {
        Unknown00 = frame;
    } else {
        cReplayFrame* p;
        for (p = Unknown00; p->Next; p = p->Next) {
            if (ticks < p->Next->FrameStartTick) {
                break;
            }
        }
        if (p->Next) {
            p->Next->Prev = frame;
        }
        frame->Next = p->Next;
        p->Next = frame;
        frame->Prev = p;
    }
    saveFrame(frame, ticks, arg);
    cAppMan::TheAppMan->Unknown730->Unknown30->sortEdges();
    cAppMan::TheAppMan->Unknown730->Unknown30->sortPairs();
    if (Unknown58) {
        freeReplayFrame(frame);
        return 0;
    }
    if (!frame->Next) {
        Unknown10 = frame;
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", saveFrame__7cReplayP12cReplayFrameii);
#ifdef SKIP_ASM
// Writes the game's state into the frame's block (SSX 3's saveFrame, older layout).
void cReplay::saveFrame(cReplayFrame* frame, int ticks, int purge)
{
    Unknown58 = 0;
    frame->writeRewind();
    func_0023D5B0(frame);
    frame->FrameStartTick = ticks;
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(D_0038AAC0[i]); node; node = gBucketMan.next(node, D_0038AAC0[i])) {
            node->writeToReplayFrame(frame);
        }
    }
    if (purge) {
        gBucketMan.purgeBucket(3);
        gBucketMan.purgeBucket(4);
    }
    saveBucket(frame, 3);
    saveBucket(frame, 4);
    saveDeadBucket(frame);
    if (!Unknown58) {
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
// Puts the game back to the state the frame's block holds (SSX 3's restoreFrame).
void cReplay::restoreFrame(cBxReplayFrame* data)
{
    data->getFrameBlock(true);
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    data->readRewind();
    func_0023D5C0(data);
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(D_0038AAC0[i]); node; node = gBucketMan.next(node, D_0038AAC0[i])) {
            node->readFromReplayFrame(data);
        }
    }
    restoreBucket(data, 3);
    restoreBucket(data, 4);
    restoreDeadBucket(data);
}
#endif

INCLUDE_ASM("replay/replay", restoreBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
void cReplay::restoreBucket(cBxReplayFrame* data, int bucket)
{
    int header[2];
    data->read(reinterpret_cast<char*>(header), 8);
    for (int i = 0; i < header[0]; i++) {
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
    case 0x2:
        new ("Debounce", 0x40000000) cDebounceNode(bucket, data);
        break;
    case 0x0:
        new ("Roller", 0x40000000) cRollerNode(bucket, data);
        break;
    case 0x100:
        new ("AnimObject", 0x40000000) cAnimObjectNode(bucket, data);
        break;
    case 0x101:
        new ("AnimDelta", 0x40000000) cAnimDeltaNode(bucket, data);
        break;
    case 0x102:
        new ("AnimCombo", 0x40000000) cAnimComboNode(bucket, data);
        break;
    case 0x6:
        new ("Counter", 0x40000000) cCounterNode(bucket, data);
        break;
    case 0x3E9:
        new ("Script", 0x40000000) cScriptNode(bucket, data);
        break;
    case 0x3EA:
        new ("Splinepath", 0x40000000) cSplinePathNode(bucket, data);
        break;
    case 0x7:
        new ("Boost", 0x40000000) cBoostNode(bucket, data);
        break;
    case 0x3EB:
        new ("Emitter", 0x40000000) cEmitterNode(bucket, data);
        break;
    case 0x8:
        new ("Timer", 0x40000000) cTimerNode(bucket, data);
        break;
    case 0x9:
        new ("Rail", 0x40000000) cRailNode(bucket, data);
        break;
    case 0xA:
        new ("UVScroll", 0x40000000) cUVScrollNode(bucket, data);
        break;
    case 0xB:
        new ("TexFlip", 0x40000000) cTexFlipNode(bucket, data);
        break;
    case 0x13:
        new ("UVScrollTexFlip", 0x40000000) cUVScrollTexFlipNode(bucket, data);
        break;
    case 0xC:
        new ("Fence", 0x40000000) cFenceNode(bucket, data);
        break;
    case 0xD:
        new ("Flag", 0x40000000) cFlagNode(bucket, data);
        break;
    case 0xE:
        new ("Cracked", 0x40000000) cCrackedNode(bucket, data);
        break;
    case 0xF:
        new ("LapBoost", 0x40000000) cLapBoostNode(bucket, data);
        break;
    case 0x10:
        new ("RandomBoost", 0x40000000) cRandomBoostNode(bucket, data);
        break;
    case 0x11:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(bucket, data);
        break;
    case 0x12:
        new ("ZBoost", 0x40000000) cZBoostNode(bucket, data);
        break;
    case 0x103:
        new ("AnimTexFlip", 0x40000000) cAnimTexFlipNode(bucket, data);
        break;
    case 0x14:
        new ("MeshAnim", 0x40000000) cMeshAnimNode(bucket, data);
        break;
    case 0x15:
        new ("TrickTrigger", 0x40000000) cTrickTriggerNode(bucket, data);
        break;
    case 0x16:
        new ("Particle", 0x40000000) cParticleNode(bucket, data);
        break;
    case 0x3EC:
        new ("CollideEmitter", 0x40000000) cCollideEmitterNode(bucket, data);
        break;
    case 0x17:
        new ("Movie", 0x40000000) cMovieNode(bucket, data);
        break;
    case 0x18:
        new ("TubeEndBoost", 0x40000000) cTubeEndBoostNode(bucket, data);
        break;
    case 0x3ED:
        new ("RailMan", 0x40000000) cRailManNode(bucket, data);
        break;
    case 0x3EE:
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
    cBxObjNode* node = gBucketMan.first(0xD);
    for (; node; node = gBucketMan.next(node, 0xD)) {
        numobj.Count++;
    }
    data->write(reinterpret_cast<const char*>(&numobj), sizeof(numobj));
    if (numobj.Count > 0) {
        for (node = gBucketMan.first(0xD); node; node = gBucketMan.next(node, 0xD)) {
            // Slot 10 gives the instance a controller node drives.
            int id = reinterpret_cast<cAIUnknownRefItem*>(static_cast<cBxTypeObjNode*>(node)->func_0017DD98())
                - gCourseData.Resolver.RefMan.Header->Items;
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
// Plays the replay on by a tick, or with a nonzero argument puts the game back to the current one.
void cReplay::stepFrame(int arg)
{
    if (arg) {
        if (Unknown391C) {
            Unknown14 = Unknown391C->func_001955A0();
        } else {
            Unknown14 = findFrame(PlaybackTick);
        }
        PlaybackTick = Unknown14->FrameStartTick;
        for (int i = 0; i < 4; i++) {
            cReplayCache*& cache = Caches[i];
            if (cache) {
                cache->moveTo(PlaybackTick);
            }
        }
        restoreFrame(Unknown14);
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(7, -1);
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(4, -1);
        cAppMan::TheAppMan->Unknown730->Unknown1C->func_001128B8();
        if (AutoReplay && Unknown391C) {
            int index = Unknown38EC.getCurrent()->Unknown18;
            cBoarder* rider = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[index];
            float a, b, c, d;
            int unused;
            getReplayCamera(&a, &b, &c, &d, &unused);
            setReplayCamera(a, b, c, d, rider->Unknown460, 0);
            setReplayCameraMode(7);
        } else {
            Unknown5C[Unknown24].seek(PlaybackTick);
            func_00190C28();
        }
        if (Unknown391C) {
            startFade();
        }
        cAppMan::TheAppMan->Unknown730->PostAI->poseRiders();
        return;
    }
    if (!(PlaybackTick < EndRecordTick)) {
        if (AutoReplay) {
            Unknown391C = 0;
            PlaybackTick = 0;
            rewind();
            stepFrame(1);
        } else {
            PlaybackTick = EndRecordTick;
            State = kPlaybackInput;
        }
        return;
    }
    if (Unknown391C && !(PlaybackTick < Unknown391C->getEndTick())) {
        if (!Unknown391C->next()) {
            if (AutoReplay) {
                Unknown24 = cAppMan::TheAppMan->Unknown730->Unknown68;
                if (Unknown24 < 0) {
                    Unknown24 = 0;
                }
                Unknown391C = 0;
                PlaybackTick = 0;
                rewind();
                stepFrame(1);
                cBoarder* rider = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[Unknown24];
                float a, b, c, d;
                int index;
                getReplayCamera(&a, &b, &c, &d, &index);
                setReplayCamera(a, b, c, d, rider->Unknown460, 0);
            } else {
                State = kPlaybackInput;
            }
            return;
        }
        rewind();
        stepFrame(1);
    }
    if (Unknown5C[Unknown24].advance(PlaybackTick)) {
        func_00190C28();
    }
    if (PlaybackTick % 60 == 0) {
        cAppMan::TheAppMan->Unknown730->PostAI->poseRiders();
    } else if (PlaybackTick % 10 == 0) {
        cAppMan::TheAppMan->Unknown730->Unknown30->sortEdges();
        cAppMan::TheAppMan->Unknown730->Unknown30->sortPairs();
    }
    PlaybackTick++;
}
#endif

INCLUDE_ASM("replay/replay", func_00190C28__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00190C28()
{
    Unknown5C[Unknown24].func_001953C8();
}
#endif

INCLUDE_ASM("replay/replay", func_00190C40__7cReplayUi);
#ifdef SKIP_ASM
int cReplay::func_00190C40(unsigned int tick)
{
    return Unknown5C[Unknown24].addCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_00190C70__7cReplayUi);
#ifdef SKIP_ASM
void cReplay::func_00190C70(unsigned int tick)
{
    Unknown5C[Unknown24].updateCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_00190C88__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00190C88()
{
    return Unknown5C[Unknown24].hasRoom();
}
#endif

INCLUDE_ASM("replay/replay", func_00190CB8__7cReplayi);
#ifdef SKIP_ASM
int cReplay::func_00190CB8(int arg)
{
    if (Unknown5C[Unknown24].func_001951F8(arg)) {
        if (Unknown5C[Unknown24].advance(arg)) {
            func_00190C28();
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00190D40__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00190D40()
{
    for (int i = 0; i < 4; i++) {
        Unknown5C[i].init(i);
    }
}
#endif

INCLUDE_ASM("replay/replay", getFrame__7cReplayi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::getFrame(int index)
{
    cReplayFrame* frame = Unknown00;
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
    for (p = Unknown00; p->Next; p = p->Next) {
        if (p->FrameStartTick == ticks) {
            if (!p->FrameEndTick || func_00190F58(Unknown24, p)) {
                break;
            }
        }
        if (p->FrameStartTick < ticks && ticks < p->Next->FrameStartTick) {
            if (!p->FrameEndTick || func_00190F58(Unknown24, p)) {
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
        if (!p->FrameEndTick || func_00190F58(Unknown24, p)) {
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
        if (!p->FrameEndTick || func_00190F58(Unknown24, p)) {
            break;
        }
        p = p->Prev;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", func_00190F58__7cReplayiP12cReplayFrame);
#ifdef SKIP_ASM
int cReplay::func_00190F58(int player, cReplayFrame* frame)
{
    for (int i = 0; i < NumSlots[player]; i++) {
        if (PlayerSlots[player][i]->Unknown00 == frame) {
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
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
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
    if (!Unknown10) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", func_00191038__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
int cReplay::func_00191038(cReplayFrame* frame)
{
    int index = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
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

INCLUDE_ASM("replay/replay", func_00191078__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00191078()
{
    if (!Unknown10) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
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
    cReplayFrame* last = Unknown10;
    if (!last) {
        return 0;
    }
    int index = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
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
    if (Unknown391C) {
        Unknown14 = Unknown391C->func_001955A0();
    } else {
        Unknown14 = findFrame(PlaybackTick);
    }
    PlaybackTick = Unknown14->FrameStartTick;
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
    if (!Unknown391C) {
        cReplayFrame* frame = findNextFrame(PlaybackTick);
        Unknown14 = frame;
        PlaybackTick = frame->FrameStartTick;
        rewindFrame();
    }
}
#endif

INCLUDE_ASM("replay/replay", prevFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::prevFrame()
{
    if (!Unknown391C) {
        cReplayFrame* frame = findPrevFrame(PlaybackTick);
        Unknown14 = frame;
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
        func_00192458();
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
    if (cAppMan::TheAppMan->Unknown730->func_0017F0F8()) {
        return;
    }
    if (ShowError > 0) {
        ShowError--;
    }
    Unknown48 = 0;
    if (Unknown28 == 7) {
        State = kPlaybackInput;
    }
    switch (State) {
    case kStartRace:
        gBucketMan.purgeBucket(3);
        gBucketMan.purgeBucket(0xD);
        gBucketMan.purgeBucket(4);
        cAppMan::TheAppMan->Unknown730->Unknown14->clear();
        resetObjects(cAppMan::TheAppMan->Unknown730->Unknown14);
        func_00190D40();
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
            if (!ReplayError && RecordTick % 60 == 0) {
                purgeIdleFrames(0);
                cReplayFrame* frame = saveReplayFrame(RecordTick, 0);
                if (RecordTick % SaveFrameTicks == 0) {
                    if (frame) {
                        frame->FrameType++;
                    }
                }
            } else if (RecordTick % 10 == 0) {
                cAppMan::TheAppMan->Unknown730->Unknown30->sortEdges();
                cAppMan::TheAppMan->Unknown730->Unknown30->sortPairs();
            }
            if (!ReplayError) {
                EndRecordTick++;
            }
            RecordTick++;
        }
        break;
    case kPlaybackInput:
        func_001924A0();
        processInput();
        break;
    case kInstantPlayback:
        if (PlaybackTick % 10 == 0) {
            if (func_001922A8()) {
                State = kGamePlayback;
            } else {
                State = kPlaybackInput;
            }
        }
        processInput();
        break;
    case kStartAutoReplay: {
        cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
        Unknown38EC.clear();
        Unknown24 = cAppMan::TheAppMan->Unknown730->Unknown68;
        if (Unknown24 < 0) {
            Unknown24 = 0;
        }
        cUnknown193118** first = &Unknown3920[0];
        cUnknown193118** other = first + 1;
        if (Unknown24) {
            other = first;
        }
        cUnknown193118** player = &Unknown3920[Unknown24];
        int count = 0;
        if (*player) {
            for (int i = 0; i < 4; i++) {
                if ((*player)->Unknown08[i] && (*player)->Unknown08[i]->Unknown08 == 1) {
                    Unknown38EC.func_001955B8((*player)->Unknown08[i]);
                    count++;
                }
            }
        }
        if (*other) {
            for (int i = 0; i < 4; i++) {
                if ((*other)->Unknown08[i] && (*other)->Unknown08[i]->Unknown08 == 1) {
                    Unknown38EC.func_001955B8((*other)->Unknown08[i]);
                    count++;
                }
            }
        }
        if (*player) {
            for (int i = 0; i < 4; i++) {
                if ((*player)->Unknown08[i] && (*player)->Unknown08[i]->Unknown08 != 1) {
                    Unknown38EC.func_001955B8((*player)->Unknown08[i]);
                    count++;
                }
            }
        }
        if (*other) {
            for (int i = 0; i < 4; i++) {
                if ((*other)->Unknown08[i] && (*other)->Unknown08[i]->Unknown08 != 1) {
                    Unknown38EC.func_001955B8((*other)->Unknown08[i]);
                    count++;
                }
            }
        }
        func_00190D40();
        startReplayCamera(1, Unknown24);
        if (count > 0) {
            func_00191B60(&Unknown38EC);
        } else {
            func_00191B60(0);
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
    if (frame->Prev && frame->Next && frame->Next->Next && !frame->FrameType && !frame->FrameEndTick) {
        freeReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("replay/replay", purgeIdleFrames__7cReplayi);
#ifdef SKIP_ASM
// Frees the frames nothing holds, from the second one on; the last one is kept unless all is set.
void cReplay::purgeIdleFrames(int all)
{
    if (!Unknown00) {
        return;
    }
    cReplayFrame* next;
    for (cReplayFrame* p = Unknown00->Next; p && (all || p->Next); p = next) {
        next = p->Next;
        if (!p->FrameType && !p->FrameEndTick) {
            freeReplayFrame(p);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", getFrameBeforeLast__7cReplay);
#ifdef SKIP_ASM
cReplayFrame* cReplay::getFrameBeforeLast()
{
    return Unknown10->Prev ? Unknown10->Prev : Unknown10;
}
#endif

INCLUDE_ASM("replay/replay", processInput__7cReplay);
#ifdef SKIP_ASM
// Carries out the command given in Unknown28, or plays the next tick.
void cReplay::processInput()
{
    switch (Unknown28) {
    case 9:
    case 10:
        rewind();
        stepFrame(1);
        State = kPlaybackUpdate;
        break;
    case 1:
        Unknown391C = 0;
        rewind();
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    case 2:
        Unknown391C = 0;
        lastFrame();
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    case 3: {
        Unknown391C = 0;
        cReplayFrame* frame = findFrame(PlaybackTick);
        Unknown14 = frame;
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
    case 4:
        Unknown391C = 0;
        if (Unknown14->Next) {
            nextFrame();
            stepFrame(1);
            State = kPlaybackUpdate;
            startFade();
        }
        break;
    case 5:
        Unknown391C = 0;
        stepFrame(0);
        State = kPlaybackStep;
        break;
    case 7:
        State = kPlaybackInput;
        break;
    case 6:
        if (State == kPlaybackInput) {
            State = kGamePlayback;
        } else {
            State = kPlaybackInput;
        }
        break;
    case 8:
        State = kInstantPlayback;
        break;
    default:
        if (State != kPlaybackInput) {
            Unknown48 = 1;
            stepFrame(0);
        }
        break;
    }
    Unknown28 = 0;
}
#endif

INCLUDE_ASM("replay/replay", addSnapShot__7cReplayi);
#ifdef SKIP_ASM
// Makes the record of a player in the first free place, or gives 0 when all four are taken.
cUnknown193118* cReplay::addSnapShot(int player)
{
    for (int i = 0; i < 4; i++) {
        if (Unknown3920[i] == 0) {
            Unknown3920[i] = new ("PlayerSnapShot", 0x40000000) cUnknown193118(player);
            return Unknown3920[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeSnapShot__7cReplayP14cUnknown193118);
#ifdef SKIP_ASM
void cReplay::removeSnapShot(cUnknown193118* player)
{
    int i = 0;
    cUnknown193118** p = Unknown3920;
    do {
        if (*p == player) {
            if (*p) {
                delete *p;
            }
            *p = 0;
            break;
        }
        i++;
        p++;
    } while (i < 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00191B18__7cReplayP14cUnknown195440);
#ifdef SKIP_ASM
void cReplay::func_00191B18(cUnknown195440* arg)
{
    Unknown391C = arg;
    if (arg) {
        rewind();
        stepFrame(1);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00191B60__7cReplayP14cUnknown195440);
#ifdef SKIP_ASM
void cReplay::func_00191B60(cUnknown195440* arg)
{
    func_00192458();
    if (!Loaded && !SaveFrame) {
        SaveFrame = saveReplayFrame(RecordTick, 1);
    }
    Unknown391C = arg;
    Unknown28 = 0;
    AutoReplay = 0;
    State = kPlaybackStart;
    rewind();
    stepFrame(1);
}
#endif

INCLUDE_ASM("replay/replay", func_00191BE0__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00191BE0()
{
    if (AutoReplay) {
        Unknown24 = 0;
        startReplayCamera(0, 0);
    }
    AutoReplay = 0;
    func_00192458();
    if (!Loaded) {
        Unknown391C = 0;
        if (SaveFrame) {
            restoreFrame(SaveFrame);
        }
        if (EndReplay) {
            cAppMan::TheAppMan->Unknown730->PostAI->poseRiders();
            State = kReplayEnd;
        } else {
            if (SaveFrame) {
                freeReplayFrame(SaveFrame);
                SaveFrame = 0;
            }
            cAppMan::TheAppMan->Unknown730->PostAI->poseRiders();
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
    int i = 0;
    cReplayCache** p = Caches;
    do {
        if (*p == cache) {
            if (*p) {
                delete *p;
            }
            *p = 0;
            break;
        }
        i++;
        p++;
    } while (i < 4);
}
#endif

INCLUDE_ASM("replay/replay", fillSaveInfo__7cReplayP14cUnknown1956B0);
#ifdef SKIP_ASM
void cReplay::fillSaveInfo(cUnknown1956B0* info)
{
    info->func_001956B0();
    info->FrameCount = getNumFrames();
    info->Unknown04 = EndRecordTick;
    int i = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
        if (!p->FrameEndTick || p == SaveFrame) {
            info->FrameTicks[i] = p->getFrameStartTick();
        }
        i++;
    }
    info->SlotCount = 0;
    for (int j = 0; j < NumSlots[Unknown24]; j++) {
        info->Slots[info->SlotCount++] = PlayerSlots[Unknown24][j];
    }
    info->Unknown74 = &Unknown5C[Unknown24];
}
#endif

INCLUDE_ASM("replay/replay", func_00191EB0__7cReplayUii);
#ifdef SKIP_ASM
// Takes a free slot for the player and puts it in tick order; 0 when the player holds ten already, or one of them
// is at the tick.
cUnknown193A78* cReplay::func_00191EB0(unsigned int tick, int player)
{
    if (NumSlots[player] >= 10) {
        return 0;
    }
    for (int i = 0; i < NumSlots[player]; i++) {
        if (PlayerSlots[player][i]->Unknown00->FrameStartTick == tick) {
            return 0;
        }
        if (PlayerSlots[player][i]->Unknown00->FrameStartTick >= tick) {
            cUnknown193A78* slot = FreeSlots;
            FreeSlots = slot->Unknown14;
            slot->func_001956C0();
            slot->Unknown18 = player;
            for (int j = NumSlots[player] - 1; j >= i; j--) {
                PlayerSlots[player][j + 1] = PlayerSlots[player][j];
            }
            NumSlots[player]++;
            PlayerSlots[player][i] = slot;
            return slot;
        }
    }
    cUnknown193A78* slot = FreeSlots;
    FreeSlots = slot->Unknown14;
    slot->func_001956C0();
    slot->Unknown18 = player;
    PlayerSlots[player][NumSlots[player]++] = slot;
    return slot;
}
#endif

INCLUDE_ASM("replay/replay", func_00192058__7cReplayiP14cUnknown193A78);
#ifdef SKIP_ASM
// Gives a player's slot back to the free ones.
void cReplay::func_00192058(int player, cUnknown193A78* slot)
{
    if (slot->Unknown00) {
        slot->Unknown00->FrameEndTick--;
        cAppMan::TheAppMan->Unknown730->Unknown40->freeIfIdle(slot->Unknown00);
    }
    slot->clearFrame();
    for (int i = 0; i < NumSlots[player]; i++) {
        if (slot == PlayerSlots[player][i]) {
            slot->Unknown14 = FreeSlots;
            FreeSlots = slot;
            for (int j = i; j < NumSlots[player] - 1; j++) {
                PlayerSlots[player][j] = PlayerSlots[player][j + 1];
            }
            NumSlots[player]--;
            break;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", findHighlight__7cReplayiUi);
#ifdef SKIP_ASM
cUnknown193A78* cReplay::findHighlight(int player, unsigned int ticks)
{
    for (int i = 0; i < NumSlots[player]; i++) {
        cUnknown193A78* slot = PlayerSlots[player][i];
        if (slot->Unknown00->FrameStartTick == ticks) {
            return slot;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001921E0__7cReplay);
#ifdef SKIP_ASM
// Whether the current tick can go into a slot: -1 at the end, 1 inside one the player holds, else whether a slot
// is left.
int cReplay::func_001921E0()
{
    if (PlaybackTick == EndRecordTick) {
        return -1;
    }
    int i;
    for (i = 0; i < NumSlots[Unknown24]; i++) {
        int ticks = PlaybackTick - PlayerSlots[Unknown24][i]->Unknown00->FrameStartTick;
        if (ticks >= 0 && ticks <= PlayerSlots[Unknown24][i]->Unknown04) {
            break;
        }
    }
    if (i < NumSlots[Unknown24]) {
        return 1;
    }
    return NumSlots[Unknown24] < 10;
}
#endif

INCLUDE_ASM("replay/replay", func_001922A8__7cReplay);
#ifdef SKIP_ASM
// Starts recording a slot at the current tick, or goes on with the one that covers it.
int cReplay::func_001922A8()
{
    if (RecordingSlot) {
        return 0;
    }
    if (PlaybackTick != EndRecordTick) {
        int i;
        for (i = 0; i < NumSlots[Unknown24]; i++) {
            int ticks = PlaybackTick - PlayerSlots[Unknown24][i]->Unknown00->FrameStartTick;
            if (ticks >= 0 && ticks <= PlayerSlots[Unknown24][i]->Unknown04 + 11) {
                break;
            }
        }
        if (i < NumSlots[Unknown24]) {
            RecordingStartTick = PlaybackTick;
            RecordingSlot = PlayerSlots[Unknown24][i];
            RecordingSlot->Unknown04 = PlaybackTick - PlayerSlots[Unknown24][i]->Unknown00->FrameStartTick;
            return 1;
        }
        cUnknown193A78* slot = func_00191EB0(PlaybackTick, Unknown24);
        if (slot) {
            RecordingSlot = slot;
            RecordingStartTick = PlaybackTick;
            slot->Unknown00 = findFrame(PlaybackTick);
            if (slot->Unknown00->FrameStartTick != RecordingStartTick) {
                slot->Unknown00 = saveReplayFrame(RecordingStartTick, 0);
                if (!slot->Unknown00) {
                    RecordingSlot = 0;
                    func_00192058(Unknown24, slot);
                    return 0;
                }
            }
            slot->Unknown00->FrameEndTick++;
            slot->Unknown0C = 0.0f;
            slot->Unknown10 = 0.0f;
            slot->Unknown04 = 0;
            slot->Unknown18 = Unknown24;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00192458__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00192458()
{
    for (int i = 0; i < 4; i++) {
        cUnknown193118*& player = Unknown3920[i];
        if (player) {
            player->func_001932F0();
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001924A0__7cReplay);
#ifdef SKIP_ASM
// Ends the slot being recorded, and takes in the player's other slots that start inside it.
void cReplay::func_001924A0()
{
    if (RecordingSlot) {
        RecordingSlot->Unknown04 += PlaybackTick - RecordingStartTick;
        int player = RecordingSlot->Unknown18;
        unsigned int start = RecordingSlot->Unknown00->FrameStartTick;
        unsigned int end = PlaybackTick;
        for (int i = 0; i < NumSlots[player]; i++) {
            if (PlayerSlots[player][i] != RecordingSlot) {
                unsigned int tick = PlayerSlots[player][i]->Unknown00->FrameStartTick;
                if (tick >= start && tick < end) {
                    int left = end - tick;
                    left = PlayerSlots[player][i]->Unknown04 - left;
                    if (left > 0) {
                        RecordingSlot->Unknown04 += left;
                    }
                    cUnknown193118*& record = Unknown3920[player];
                    if (record) {
                        record->func_001938A0(PlayerSlots[player][i]);
                    }
                    func_00192058(player, PlayerSlots[player][i]);
                    i--;
                }
            }
        }
    }
    RecordingSlot = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001925F8__7cReplay);
#ifdef SKIP_ASM
// Gives up the slot that covers the current tick; whether there was one.
int cReplay::func_001925F8()
{
    for (int i = 0; i < NumSlots[Unknown24]; i++) {
        cUnknown193A78* slot = PlayerSlots[Unknown24][i];
        int ticks = PlaybackTick - slot->Unknown00->FrameStartTick;
        if (slot->Unknown04 >= ticks) {
            cUnknown193118*& record = Unknown3920[Unknown24];
            if (record) {
                record->func_001938A0(slot);
            }
            func_00192058(Unknown24, PlayerSlots[Unknown24][i]);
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

INCLUDE_ASM("replay/replay", func_00192750__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::func_00192750()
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
    switch (cAppMan::TheAppMan->Unknown730->Unknown40->State) {
    case kGameRecording:
        if (cAppMan::TheAppMan->Unknown730->Unknown40->EndReplay || cAppMan::TheAppMan->Unknown730->Unknown40->Loaded
            || cAppMan::TheAppMan->Unknown730->Unknown40->ReplayError) {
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
    if (RecordCursor >= 0x1999) {
        cAppMan::TheAppMan->Unknown730->Unknown40->ReplayError = 1;
        cAppMan::TheAppMan->Unknown730->Unknown40->ShowError = 180;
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
        } else if (Counts[last] < 0xFF) {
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
    MEM_fill(&cmd, 0, 4);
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
// Reads a saved command cache: two header words (a signature, then the record cursor), then the two arrays,
// each as its packed size and the packed data, moving *d past them (SSX 3's load, older layout).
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
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (!replay->Unknown58) {
        if (replay->FrameBlockSize - (WriteData - Block) < size) {
            replay->Unknown58 = 1;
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
    frame->read(reinterpret_cast<char*>(&state), 12);
    frame->ReadData = save;
    return state.ObjNodeType;
}
#endif

INCLUDE_ASM("replay/replay", loadBlock__14cBxReplayFramePPcP13tFramePtrSave);
#ifdef SKIP_ASM
// Unpacks a saved block into this one and moves *d past it (SSX 3's cReplayFramePtr::loadBlock).
bool cBxReplayFrame::loadBlock(char** d, tFramePtrSave* ptrsave)
{
    int type;
    MEM_copy(&type, ptrsave, 4);
    int packedSize;
    MEM_copy(&packedSize, *d, 4);
    *d += 4;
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
cAIUnknownRefItem* readReplayInstance(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    cAIUnknownRefItem* item = 0;
    int id;
    data->read(reinterpret_cast<char*>(&id), 4);
    if (id >= 0) {
        item = gCourseData.Resolver.RefMan.getInstance(id);
    }
    return item;
}
#endif

INCLUDE_ASM("replay/replay", readReplayInstance__FP14cBxReplayFrameP10cBxObjNodeT0);
#ifdef SKIP_ASM
// As readReplayInstance, and when the saved reference was valid, points the entry at the node with its saved flags.
cAIUnknownRefItem* readReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data)
{
    cAIUnknownRefItem* item = 0;
    tReplayRefRecord record;
    data->read(reinterpret_cast<char*>(&record), 8);
    if (record.Id >= 0) {
        item = gCourseData.Resolver.RefMan.getInstance(record.Id);
        if (record.Valid) {
            item->UnknownE4 = node;
            item->UnknownE8 = (item->UnknownE8 & 0xFFFF0000) | record.Flags;
        }
    }
    return item;
}
#endif

INCLUDE_ASM("replay/replay", func_00192EC0__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* func_00192EC0(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return gReplayPointerBase + offset;
}
#endif

INCLUDE_ASM("replay/replay", func_00192EF8__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* func_00192EF8(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return gReplayPointerBase + offset;
}
#endif

INCLUDE_ASM("replay/replay", writeReplayInstance__FP14cBxReplayFrameP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
void writeReplayInstance(cBxReplayFrame* unused, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    int id = -1;
    if (item) {
        id = item - gCourseData.Resolver.RefMan.Header->Items;
    }
    data->write(reinterpret_cast<const char*>(&id), 4);
}
#endif

INCLUDE_ASM("replay/replay", writeReplayInstance__FP14cBxReplayFrameP10cBxObjNodeP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
void writeReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    tReplayRefRecord record;
    if (item) {
        record.Valid = item->UnknownE4 == node;
        record.Flags = item->UnknownE8;
        record.Id = item - gCourseData.Resolver.RefMan.Header->Items;
    } else {
        record.Valid = 0;
        record.Id = -1;
        record.Flags = 0;
    }
    data->write(reinterpret_cast<const char*>(&record), 8);
}
#endif

INCLUDE_ASM("replay/replay", func_00192FE8__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void func_00192FE8(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - gReplayPointerBase;
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00193020__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void func_00193020(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - gReplayPointerBase;
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

void cBxReplayFrame::putFrameBlock(bool) {}

void cBxReplayFrame::getFrameBlock(bool) {}

INCLUDE_ASM("replay/replay", clearFrame__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::clearFrame()
{
    FrameStartTick = 0;
    FrameEndTick = 0;
    FrameType = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/replay", loadFrame__12cReplayFramePPc);
#ifdef SKIP_ASM
// Reads a saved frame: its header, then its block (SSX 3's loadFrame, older layout).
bool cReplayFrame::loadFrame(char** d)
{
    tReplayFrameSave* src = reinterpret_cast<tReplayFrameSave*>(*d);
    *d += sizeof(tReplayFrameSave);
    tReplayFrameSave tmp;
    MEM_copy(&tmp, src, sizeof(tmp));
    Size = tmp.Size;
    FrameStartTick = tmp.Tick;
    FrameEndTick = tmp.Unknown0C;
    FrameType = tmp.Unknown10;
    loadBlock(d, &src->Data);
    putFrameBlock(true);
    return true;
}
#endif

INCLUDE_ASM("replay/replay", __14cUnknown193118i);
#ifdef SKIP_ASM
cUnknown193118::cUnknown193118(int player)
{
    Unknown00 = player;
    func_00193198();
}
#endif

INCLUDE_ASM("replay/replay", _$_14cUnknown193118);
#ifdef SKIP_ASM
cUnknown193118::~cUnknown193118()
{
    func_001931D0();
}
#endif

INCLUDE_ASM("replay/replay", func_00193198__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_00193198()
{
    Unknown04 = 0;
    Unknown18 = 0;
    int n = 3;
    cUnknown193A78** p = &Unknown08[3];
    do {
        *p = 0;
        n--;
        p--;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_001931D0__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001931D0()
{
    func_001932F8();
    for (int i = 0; i < 4; i++) {
        if (Unknown08[i]) {
            cAppMan::TheAppMan->Unknown730->Unknown40->func_00192058(Unknown00, Unknown08[i]);
            Unknown08[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00193250__14cUnknown193118i);
#ifdef SKIP_ASM
// How many slots of this type a player may hold (the replay keeps the limits).
int cUnknown193118::func_00193250(int which)
{
    int limit = 0;
    switch (which) {
    case 1:
        limit = cAppMan::TheAppMan->Unknown730->Unknown40->Unknown3940[1];
        break;
    case 2:
        limit = cAppMan::TheAppMan->Unknown730->Unknown40->Unknown3940[2];
        break;
    }
    return limit;
}
#endif

INCLUDE_ASM("replay/replay", func_001932A8__14cUnknown193118i);
#ifdef SKIP_ASM
// How many of the four slots are of this type.
int cUnknown193118::func_001932A8(int type)
{
    int count = 0;
    cUnknown193A78** p = Unknown08;
    int n = 3;
    do {
        cUnknown193A78* slot = *p;
        if (slot) {
            if (slot->Unknown08 == type) {
                count++;
            }
        }
        n--;
        p++;
    } while (n >= 0);
    return count;
}
#endif

INCLUDE_ASM("replay/replay", func_001932E8__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001932E8()
{
    func_001931D0();
}
#endif

INCLUDE_ASM("replay/replay", func_001932F0__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001932F0()
{
    func_001932F8();
}
#endif

INCLUDE_ASM("replay/replay", func_001932F8__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001932F8()
{
    cReplayFrame* held = Unknown18;
    if (held) {
        held->FrameEndTick--;
        cAppMan::TheAppMan->Unknown730->Unknown40->freeIfIdle(held);
        Unknown18 = 0;
    }
    Unknown18 = 0;
    if (Unknown04) {
        cAppMan::TheAppMan->Unknown730->Unknown40->func_00192058(Unknown00, Unknown04);
        Unknown04 = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00193370__14cUnknown193118i);
#ifdef SKIP_ASM
void cUnknown193118::func_00193370(int value)
{
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (replay->ReplayError || replay->isPlayback() || replay->EndReplay) {
        return;
    }
    func_001932F0();
    cReplayFrame* frame = cAppMan::TheAppMan->Unknown730->Unknown40->getFrameBeforeLast();
    frame->FrameEndTick++;
    Unknown18 = frame;
    Unknown04 = cAppMan::TheAppMan->Unknown730->Unknown40->func_00191EB0(frame->FrameStartTick, Unknown00);
    if (!Unknown04) {
        func_001932F0();
        return;
    }
    Unknown04->Unknown08 = value;
}
#endif

INCLUDE_ASM("replay/replay", func_00193448__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_00193448()
{
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (replay->isPlayback()) {
        return;
    }
    if (replay->ReplayError) {
        func_001932F0();
        return;
    }
    if (Unknown04) {
        if (!Unknown18) {
            func_001932F0();
            return;
        }
        Unknown04->func_00193AD8(Unknown18->FrameStartTick);
    }
    func_001937D0();
}
#endif

INCLUDE_ASM("replay/replay", func_001934F0__14cUnknown193118i);
#ifdef SKIP_ASM
// The index of the held slot with the smallest value of the given kind (see func_00193AA0), or -1.
int cUnknown193118::func_001934F0(int which)
{
    int best = -1;
    float bestValue = 1.0e10f;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown40->Unknown3940[0]; i++) {
        if (Unknown08[i]) {
            if (Unknown08[i]->func_00193AA0(which) < bestValue) {
                best = i;
                bestValue = Unknown08[i]->func_00193AA0(which);
            }
        }
    }
    return best;
}
#endif

INCLUDE_ASM("replay/replay", func_001935D8__14cUnknown193118P14cUnknown193A78);
#ifdef SKIP_ASM
// Which of the held slots a new one should replace, or -1 for none.
int cUnknown193118::func_001935D8(cUnknown193A78* slot)
{
    int type = slot->Unknown08;
    int index = -1;
    if (type == 1 && slot->func_00193AA0(1) <= 0.0f) {
        return -1;
    }
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown40->Unknown3940[0]; i++) {
        if (!Unknown08[i]) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        if (func_001932A8(type) >= func_00193250(type) - 1) {
            index = func_001934F0(type);
            if (index >= 0) {
                if (slot->func_00193AA0(type) < Unknown08[index]->func_00193AA0(type)) {
                    index = -1;
                }
            }
        } else {
            switch (type) {
            case 1:
                if (func_001932A8(2) >= func_00193250(2)) {
                    index = func_001934F0(2);
                }
                break;
            case 2:
                if (func_001932A8(1) >= func_00193250(1)) {
                    index = func_001934F0(1);
                }
                break;
            }
        }
    }
    return index;
}
#endif

INCLUDE_ASM("replay/replay", func_001937D0__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001937D0()
{
    if (Unknown04 && Unknown04->Unknown08) {
        int player = Unknown04->Unknown18;
        int index = func_001935D8(Unknown04);
        if (index >= 0) {
            if (Unknown08[index]) {
                cAppMan::TheAppMan->Unknown730->Unknown40->func_00192058(player, Unknown08[index]);
            }
            Unknown08[index] = Unknown04;
            Unknown04->Unknown00 = Unknown18;
            Unknown04 = 0;
            Unknown18 = 0;
            return;
        }
    }
    func_001932F0();
}
#endif

INCLUDE_ASM("replay/replay", func_001938A0__14cUnknown193118P14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193118::func_001938A0(cUnknown193A78* slot)
{
    cUnknown193A78** p = Unknown08;
    int n = 3;
    do {
        if (*p == slot) {
            *p = 0;
        }
        n--;
        p++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_001938C8__14cUnknown193118PPc);
#ifdef SKIP_ASM
// Saves what the player holds: a header (marker, how many slots, each slot's frame tick), then each slot.
void cUnknown193118::func_001938C8(char** data)
{
    char* dest = *data;
    tUnknown193118Save save;
    save.Marker = 0x11111114;
    *data = dest + sizeof(save);
    save.Count = 0;
    for (int i = 0; i < 4; i++) {
        cUnknown193A78*& slot = Unknown08[i];
        if (slot) {
            save.Ticks[save.Count++] = slot->Unknown00->FrameStartTick;
        }
    }
    MEM_copy(dest, &save, sizeof(save));
    for (int i = 0; i < 4; i++) {
        cUnknown193A78* slot = Unknown08[i];
        if (slot) {
            slot->func_00193B00(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001939A0__14cUnknown193118PPc);
#ifdef SKIP_ASM
// Reads what func_001938C8 saved.
bool cUnknown193118::func_001939A0(char** data)
{
    char* src = *data;
    tUnknown193118Save save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    for (int i = 0; i < save.Count; i++) {
        Unknown08[i] = cAppMan::TheAppMan->Unknown730->Unknown40->findHighlight(Unknown00, save.Ticks[i]);
        Unknown08[i]->func_00193BD0(data);
    }
    Unknown04 = 0;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00193A78__14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193A78::func_00193A78()
{
    Unknown18 = -1;
    Unknown0C = 0.0f;
    Unknown10 = 0.0f;
    Unknown04 = 0;
    Unknown00 = 0;
    Unknown14 = 0;
    Unknown08 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00193AA0__14cUnknown193A78i);
#ifdef SKIP_ASM
float cUnknown193A78::func_00193AA0(int which)
{
    float result = 0.0f;
    switch (which) {
    case 1:
        result = Unknown0C;
        break;
    case 2:
        result = Unknown10;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("replay/replay", clearFrame__14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193A78::clearFrame()
{
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00193AD8__14cUnknown193A78i);
#ifdef SKIP_ASM
void cUnknown193A78::func_00193AD8(int frames)
{
    Unknown04 = cAppMan::TheAppMan->Unknown730->Unknown40->RecordTick - frames + 60;
}
#endif

INCLUDE_ASM("replay/replay", func_00193B00__14cUnknown193A78PPc);
#ifdef SKIP_ASM
void cUnknown193A78::func_00193B00(char** data)
{
    char* dest = *data;
    tUnknown193A78Save save;
    save.Marker = 0x11111115;
    *data = dest + 0x20;
    if (Unknown00) {
        save.Type = Unknown08;
        save.Tick = Unknown00->FrameStartTick;
        save.Unknown04 = Unknown04;
        save.Unknown0C = Unknown0C;
        save.Unknown10 = Unknown10;
        save.Index = cAppMan::TheAppMan->Unknown730->Unknown40->func_00191038(Unknown00);
        save.Player = Unknown18;
    } else {
        Unknown08 = 0;
        save.Tick = 0xFFFFFFFF;
        save.Index = -1;
        save.Unknown04 = 0;
        save.Unknown0C = 0.0f;
        save.Unknown10 = 0.0f;
        save.Player = 0;
    }
    MEM_copy(dest, &save, 0x20);
}
#endif

INCLUDE_ASM("replay/replay", func_00193BD0__14cUnknown193A78PPc);
#ifdef SKIP_ASM
bool cUnknown193A78::func_00193BD0(char** data)
{
    char* src = *data;
    tUnknown193A78Save save;
    *data = src + 0x20;
    MEM_copy(&save, src, 0x20);
    if (save.Index != -1) {
        Unknown00 = cAppMan::TheAppMan->Unknown730->Unknown40->getFrame(save.Index);
    } else {
        Unknown00 = 0;
    }
    Unknown08 = save.Type;
    Unknown04 = save.Unknown04;
    Unknown0C = save.Unknown0C;
    Unknown10 = save.Unknown10;
    Unknown18 = save.Player;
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
        func_00191BE0();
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
        float a, b, c, d;
        int index;
        getReplayCamera(&a, &b, &c, &d, &index);
        if (rider->Unknown460 == index) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("replay/replay", func_00193D30__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00193D30()
{
    Unknown391C = 0;
    if (!SaveFrame) {
        if (!cAppMan::TheAppMan->Unknown730->Unknown40->Loaded) {
            func_001924A0();
            SaveFrame = saveReplayFrame(RecordTick, 1);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", initSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::initSave()
{
    WriteBlock = static_cast<char*>(operator new(0x4000, "WriteBlock", 0x10));
    WriteTmp = new ("WriteTmp", 0x10) char[0xC800];
    WriteState = 0;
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
    Unknown40F0 = 0;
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
        int size = WriteSrcSize <? (0x4000 - WriteSize);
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
    if (WriteState == 17) {
        return false;
    }
    WriteSize = 0;
    WriteData = WriteBlock;
    do {
        writeBuffered();
        if (WriteSize < 0x4000) {
            switch (WriteState) {
            case 0:
                writeHeaderStart();
                break;
            case 1:
                writeHeader();
                break;
            case 2:
                func_00194230();
                break;
            case 3:
                func_00194268();
                break;
            case 4:
                writeFramesStart();
                break;
            case 5:
                writeFrames();
                break;
            case 6:
                func_00194400();
                break;
            case 7:
                func_00194418();
                break;
            case 8:
                writeInputStart();
                break;
            case 9:
                writeInput();
                break;
            case 10:
                func_001946B8();
                break;
            case 11:
                func_001946D0();
                break;
            case 12:
                writePadStart();
                break;
            case 13:
                writePad();
                break;
            case 14:
                writeCheckSumStart();
                break;
            case 15:
                writeCheckSum();
                break;
            case 16:
                WriteState++;
                break;
            case 17:
                break;
            }
        }
        if (WriteSize >= 0x4000) {
            break;
        }
    } while (WriteState != 17);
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
    header->NumSaveFrames = func_00191078();
    header->SaveFrameTicks = SaveFrameTicks;
    header->ReplayError = ReplayError;
    header->RecordTick = RecordTick;
    header->EndRecordTick = EndRecordTick;
    header->Players = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown7C;
    header->Version = 0x12300003;
    header->Player = Unknown24;
    for (int i = 0; i < 4; i++) {
        header->SlotCounts[i] = NumSlots[i];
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

INCLUDE_ASM("replay/replay", func_00194230__7cReplay);
#ifdef SKIP_ASM
// Gets ready to save the players' camera records.
void cReplay::func_00194230()
{
    WriteIndex = 0;
    WriteIndexMax = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown7C;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_00194268__7cReplay);
#ifdef SKIP_ASM
// Saves the next player's camera record.
void cReplay::func_00194268()
{
    if (WriteIndex < WriteIndexMax) {
        writeSetup(Unknown5C[WriteIndex++].getSaveData(), sizeof(cUnknown194D18));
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
    WriteFrame = Unknown00;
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
// Queues the next piece of the frames: each frame's header, then its block, Huffman-compressed. The frame at
// Unknown1C is skipped.
void cReplay::writeFrames()
{
    if (WriteBlockData) {
        int options = 0;
        int size = HUFF_encode(WriteBlockData, WriteBlockDataSize, WriteTmp + 4, &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + 4);
        WriteBlockData = 0;
    } else if (WriteFrame) {
        WriteFrame->getFrameBlock(true);
        tReplayFrameSave* save = reinterpret_cast<tReplayFrameSave*>(WriteTmp);
        save->Marker = 0x11111113;
        save->Tick = WriteFrame->FrameStartTick;
        save->Size = WriteFrame->Size;
        save->Unknown0C = WriteFrame->FrameEndTick;
        save->Unknown10 = WriteFrame->FrameType;
        save->Data.Type = 0x11111111;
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

INCLUDE_ASM("replay/replay", func_00194400__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00194400()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_00194418__7cReplay);
#ifdef SKIP_ASM
// Saves the slots every player holds.
void cReplay::func_00194418()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < NumSlots[i]; j++) {
            PlayerSlots[i][j]->func_00193B00(&data);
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
    Unknown40F0 = 0;
    WriteCmdFrame = 0;
    WriteCmdFrameSize = 0;
    Unknown40F4 = 0;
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
        int size = HUFF_encode(WriteCmdFrame, WriteCmdFrameSize, WriteTmp + 4, &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + 4);
        WriteCmdFrame = 0;
    } else if (Unknown40F0) {
        int options = 0;
        int size = HUFF_encode(Unknown40F0, Unknown40F4, WriteTmp + 4, &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + 4);
        Unknown40F0 = 0;
    } else if (WriteIndex < WriteIndexMax) {
        WriteCmdFrame = 0;
        Unknown40F0 = 0;
        WriteCacheSave = 0;
        WriteCmdFrameSize = 0;
        Unknown40F4 = 0;
        cReplayCache*& slot = Caches[WriteIndex];
        cReplayCache* cache = slot;
        if (cache) {
            WriteCmdFrame = cache->Commands;
            WriteCmdFrameSize = sizeof(cache->Commands);
            Unknown40F0 = cache->Counts;
            Unknown40F4 = 0x1999;
            WriteCacheSave = reinterpret_cast<tReplayCacheSave*>(WriteTmp);
            WriteCacheSave->Type = 0x11111112;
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

INCLUDE_ASM("replay/replay", func_001946B8__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_001946B8()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_001946D0__7cReplay);
#ifdef SKIP_ASM
// Saves the players' records.
void cReplay::func_001946D0()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        if (Unknown3920[i]) {
            Unknown3920[i]->func_001938C8(&data);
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
    MEM_fill(WriteTmp, 0, 0xC800);
    WriteRemaining = 0x7F6D8 - WriteSaveSize;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePad__7cReplay);
#ifdef SKIP_ASM
// Writes the padding at the end of a save, at most 0x4000 bytes at a time.
void cReplay::writePad()
{
    if (WriteRemaining > 0) {
        int size = WriteRemaining;
        if (size > 0x4000) {
            size = 0x4000;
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

INCLUDE_ASM("replay/replay", func_00194870__7cReplay);
#ifdef SKIP_ASM
// Frees the save buffers.
void cReplay::func_00194870()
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

INCLUDE_ASM("replay/replay", func_001948C0__7cReplay);
#ifdef SKIP_ASM
// The same code as func_00194870 again.
void cReplay::func_001948C0()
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
// Loads a saved replay, moving *data past it, and gets ready to play it back. Fails if it was saved with a
// different number of players.
bool cReplay::load(char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    if (header->Players != cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown7C) {
        return false;
    }
    SaveFrameTicks = header->SaveFrameTicks;
    Loaded = true;
    ReplayError = header->ReplayError != 0;
    RecordTick = header->RecordTick;
    EndRecordTick = header->EndRecordTick;
    for (int i = 0; i < 4; i++) {
        NumSlots[i] = 0;
    }
    PlaybackTick = 0;
    *data = reinterpret_cast<char*>(header + 1);
    Unknown24 = header->Player;
    Unknown10 = 0;
    SaveFrame = 0;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown7C; i++) {
        MEM_copy(&Unknown5C[i], *data, sizeof(cUnknown194D18));
        *data += sizeof(cUnknown194D18);
    }
    for (int i = 0; i < header->NumSaveFrames; i++) {
        cReplayFrame* frame = allocReplayFrame();
        if (Unknown10) {
            Unknown10->Next = frame;
            frame->Prev = Unknown10;
            Unknown10 = frame;
        } else {
            Unknown00 = frame;
            Unknown10 = frame;
        }
        frame->loadFrame(data);
    }
    for (int i = 0; i < 4; i++) {
        NumSlots[i] = 0;
        while (NumSlots[i] < header->SlotCounts[i]) {
            PlayerSlots[i][NumSlots[i]] = FreeSlots;
            FreeSlots = FreeSlots->Unknown14;
            PlayerSlots[i][NumSlots[i]]->func_001956C0();
            PlayerSlots[i][NumSlots[i]]->func_00193BD0(data);
            NumSlots[i]++;
        }
    }
    for (int i = 0; i < header->Players; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->load(data);
        }
    }
    for (int i = 0; i < header->Players; i++) {
        cUnknown193118*& player = Unknown3920[i];
        if (player) {
            player->func_001939A0(data);
        }
    }
    Unknown391C = 0;
    State = kPlaybackLoad;
    Unknown28 = 1;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88; i++) {
        cAppMan::TheAppMan->Unknown730->getRider(i)->Unknown5AE0->updateLights();
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00194C88__14cUnknown194D18);
#ifdef SKIP_ASM
// The tick of the last entry, or 0.
unsigned int cUnknown194D18::func_00194C88()
{
    if (D_0032CA4C && Count > 0) {
        return Entries[Count - 1].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", clear__14cUnknown194D18);
#ifdef SKIP_ASM
void cUnknown194D18::clear()
{
    MEM_fill(Entries, 0, sizeof(Entries));
    MEM_fill(&Default, 0, sizeof(Default));
    Count = 0;
    Current = -1;
}
#endif

INCLUDE_ASM("replay/replay", func_00194D10__14cUnknown194D18);
#ifdef SKIP_ASM
void cUnknown194D18::func_00194D10()
{
    clear();
}
#endif

INCLUDE_ASM("replay/replay", init__14cUnknown194D18i);
#ifdef SKIP_ASM
// Starts the record with the replay camera's first settings for the player.
void cUnknown194D18::init(int player)
{
    func_00194D10();
    startReplayCamera(1, player);
    addCut(0);
    startReplayCamera(0, player);
    seek(0);
}
#endif

INCLUDE_ASM("replay/replay", addCut__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Records the camera's settings at the tick, in tick order. Gives whether an entry was added: one that is already
// there is changed instead.
int cUnknown194D18::addCut(unsigned int tick)
{
    float a, b, c, d;
    int rider;
    getReplayCamera(&a, &b, &c, &d, &rider);
    if (!tick) {
        Default.Mode = getReplayCameraMode();
        Default.Unknown00 = a;
        Default.Unknown04 = b;
        Default.Unknown08 = c;
        Default.Unknown0C = d;
        Default.Rider = rider;
    }
    for (int i = 0; i < Count; i++) {
        if (Entries[i].Tick == tick) {
            Entries[i].Mode = getReplayCameraMode();
            Entries[i].Unknown00 = a;
            Entries[i].Unknown04 = b;
            Entries[i].Unknown08 = c;
            Entries[i].Unknown0C = d;
            Entries[i].Rider = rider;
            seek(tick);
            return 0;
        }
    }
    if (Count < 0x80) {
        for (int i = Count - 1; i >= 0; i--) {
            if (Entries[i].Tick < tick) {
                for (int j = Count - 1; j > i; j--) {
                    Entries[j + 1] = Entries[j];
                }
                i++;
                Entries[i].Mode = getReplayCameraMode();
                Entries[i].Unknown00 = a;
                Entries[i].Unknown04 = b;
                Entries[i].Unknown08 = c;
                Entries[i].Unknown0C = d;
                Entries[i].Rider = rider;
                Entries[i].Tick = tick;
                Count++;
                seek(tick);
                return 1;
            }
        }
        Entries[Count].Mode = getReplayCameraMode();
        Entries[Count].Unknown00 = a;
        Entries[Count].Unknown04 = b;
        Entries[Count].Unknown08 = c;
        Entries[Count].Unknown0C = d;
        Entries[Count].Rider = rider;
        Entries[Count++].Tick = tick;
        seek(tick);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", updateCut__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Changes the entry in use at the tick to the camera's settings.
void cUnknown194D18::updateCut(unsigned int tick)
{
    float a, b, c, d;
    int rider;
    getReplayCamera(&a, &b, &c, &d, &rider);
    if (D_0032CA4C) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Entries[i].Mode = getReplayCameraMode();
                Entries[i].Unknown00 = a;
                Entries[i].Unknown04 = b;
                Entries[i].Unknown08 = c;
                Entries[i].Unknown0C = d;
                Entries[i].Rider = rider;
                break;
            }
        }
    } else {
        Default.Mode = getReplayCameraMode();
        Default.Unknown00 = a;
        Default.Unknown04 = b;
        Default.Unknown08 = c;
        Default.Unknown0C = d;
        Default.Rider = rider;
    }
}
#endif

INCLUDE_ASM("replay/replay", hasRoom__14cUnknown194D18);
#ifdef SKIP_ASM
// Whether there is room for another entry.
int cUnknown194D18::hasRoom()
{
    if (D_0032CA4C) {
        return Count < 0x80;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001951F8__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Removes the first entry at the tick or after it, except entry 0.
int cUnknown194D18::func_001951F8(unsigned int tick)
{
    if (D_0032CA4C) {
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

INCLUDE_ASM("replay/replay", seek__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Makes the last entry that is not after the tick the current one.
void cUnknown194D18::seek(unsigned int tick)
{
    if (D_0032CA4C) {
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

INCLUDE_ASM("replay/replay", advance__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Moves to the next entry once its tick is reached.
int cUnknown194D18::advance(unsigned int tick)
{
    if (D_0032CA4C) {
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

INCLUDE_ASM("replay/replay", func_001953A0__14cUnknown194D18i);
#ifdef SKIP_ASM
unsigned int cUnknown194D18::func_001953A0(int index)
{
    if (D_0032CA4C) {
        return Entries[index].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001953C8__14cUnknown194D18);
#ifdef SKIP_ASM
// Gives the current entry's settings to the replay camera.
void cUnknown194D18::func_001953C8()
{
    tUnknown194D18Entry* entry = &Default;
    if (D_0032CA4C) {
        entry = &Entries[Current];
    }
    setReplayCameraMode(entry->Mode);
    setReplayCamera(entry->Unknown00, entry->Unknown04, entry->Unknown08, entry->Unknown0C, entry->Rider, 1);
}
#endif

INCLUDE_ASM("replay/replay", getCurrent__14cUnknown195440);
#ifdef SKIP_ASM
cUnknown193A78* cUnknown195440::getCurrent()
{
    return Slots[Current];
}
#endif

INCLUDE_ASM("replay/replay", getStartTick__14cUnknown195440);
#ifdef SKIP_ASM
// The tick the current slot's frame starts at.
unsigned int cUnknown195440::getStartTick()
{
    return Slots[Current]->Unknown00->FrameStartTick;
}
#endif

INCLUDE_ASM("replay/replay", getEndTick__14cUnknown195440);
#ifdef SKIP_ASM
// The tick the current slot ends at.
unsigned int cUnknown195440::getEndTick()
{
    return Slots[Current]->Unknown00->FrameStartTick + Slots[Current]->Unknown04;
}
#endif

INCLUDE_ASM("replay/replay", next__14cUnknown195440);
#ifdef SKIP_ASM
int cUnknown195440::next()
{
    if (Current >= Count - 1) {
        return 0;
    }
    Current++;
    return 1;
}
#endif

INCLUDE_ASM("replay/replay", seekNext__14cUnknown195440Ui);
#ifdef SKIP_ASM
int cUnknown195440::seekNext(unsigned int tick)
{
    for (int i = 0; i < Count; i++) {
        if (tick < Slots[i]->Unknown00->FrameStartTick) {
            Current = i;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", seekPrev__14cUnknown195440Ui);
#ifdef SKIP_ASM
int cUnknown195440::seekPrev(unsigned int tick)
{
    for (int i = Count - 1; i > 0; i--) {
        if (Slots[i]->Unknown00->FrameStartTick == tick) {
            Current = i - 1;
            return 1;
        }
        if (Slots[i]->Unknown00->FrameStartTick < tick) {
            Current = i;
            return 1;
        }
    }
    if (Slots[0]->Unknown00->FrameStartTick < tick) {
        Current = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001955A0__14cUnknown195440);
#ifdef SKIP_ASM
cReplayFrame* cUnknown195440::func_001955A0()
{
    return Slots[Current]->Unknown00;
}
#endif

INCLUDE_ASM("replay/replay", func_001955B8__14cUnknown195440P14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown195440::func_001955B8(cUnknown193A78* slot)
{
    if (Count < 10) {
        Slots[Count++] = slot;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001955E0__14cUnknown195440i);
#ifdef SKIP_ASM
void cUnknown195440::func_001955E0(int index)
{
    Current = index;
}
#endif

INCLUDE_ASM("replay/replay", _GLOBAL_$I$__7cReplayiii);

INCLUDE_ASM("replay/replay", clear__14cUnknown195440);
#ifdef SKIP_ASM
void cUnknown195440::clear()
{
    Count = 0;
    Current = 0;
    MEM_fill(Slots, 0, sizeof(Slots));
}
#endif

INCLUDE_ASM("replay/replay", func_001956B0__14cUnknown1956B0);
#ifdef SKIP_ASM
void cUnknown1956B0::func_001956B0()
{
    MEM_fill(this, 0, sizeof(cUnknown1956B0));
}
#endif

INCLUDE_ASM("replay/replay", func_001956C0__14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193A78::func_001956C0()
{
    func_00193A78();
}
#endif

INCLUDE_ASM("replay/replay", func_001956C8__14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193A78::func_001956C8()
{
    clearFrame();
    func_00193A78();
}
#endif

INCLUDE_ASM("replay/replay", _$_14cUnknown193A78);
#ifdef SKIP_ASM
cUnknown193A78::~cUnknown193A78()
{
}
#endif

INCLUDE_ASM("replay/replay", _$_12cReplayFrame);
#ifdef SKIP_ASM
cReplayFrame::~cReplayFrame()
{
}
#endif

INCLUDE_ASM("replay/replay", func_00195730__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00195730(void* block)
{
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00195770__FPv);
#ifdef SKIP_ASM
// The same code as operator delete again.
void func_00195770(void* block)
{
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("replay/replay", D_0038A3F8);

// The buckets the replay saves and restores.
extern const int D_0038AAC0[4] = {
    2, 5, 7, 8,
};

INCLUDE_RODATA("replay/replay", D_0038AAD0);

