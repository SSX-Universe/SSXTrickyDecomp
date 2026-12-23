#include "common.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/bxobjnode.h"
#include "replay/replay.h"
#include "ai/aiworld.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "realmem.h"
#include <string.h>
int func_00241E28(const unsigned char* src, int unused, unsigned char* dst);

// The base the replay saves pointers into the game's table of references against (unnamed).
extern char* D_0034649C;

// How a reference to a table entry is saved in a replay frame: its index, and what the entry holds.
struct tReplayRefRecord {
    int Id;
    unsigned short Flags;
    unsigned short Valid;
};

// The buckets a replay frame restores node by node.
extern const int D_0038AAC0[4];

void func_0023D5C0(cBxReplayFrame* data);

INCLUDE_ASM("replay/replay", isPauseAI__C7cReplay);
#ifdef SKIP_ASM
// Whether the AI should hold still for the current replay state (SSX 3's isPauseAI, older layout).
bool cReplay::isPauseAI() const
{
    bool ret = false;
    switch (State) {
    case 1:
    case 2:
    case 7:
        if (!Unknown48) {
            ret = true;
        }
        if (!(Unknown34 < Unknown30)) {
            ret = true;
        }
        if (Unknown391C && !(Unknown34 < Unknown391C->func_00195460())) {
            return true;
        }
        break;
    case 4:
        if (!(Unknown34 < Unknown30)) {
            ret = true;
        }
        break;
    case 3:
    case 5:
    case 6:
    case 8:
    case 9:
        ret = true;
        break;
    case 0:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", func_0018F0D8__7cReplay);
#ifdef SKIP_ASM
// 79.9%, see doc/problematic_functions.md
void cReplay::func_0018F0D8()
{
    Unknown48 = 0;
    if (Unknown391C) {
        Unknown34 = Unknown391C->func_00195440();
        Unknown14 = Unknown391C->func_001955A0();
    } else {
        Unknown34 = 0;
        Unknown14 = Unknown00;
    }
    cReplayCache** p = Caches;
    int n = 3;
    do {
        if (*p) {
            (*p)->moveTo(Unknown34);
        }
        n--;
        p++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_0018F168__7cReplay);
#ifdef SKIP_ASM
// 81.9%, see doc/problematic_functions.md
void cReplay::func_0018F168()
{
    Unknown48 = 0;
    if (Unknown391C) {
        Unknown34 = Unknown391C->func_00195440();
        Unknown14 = Unknown391C->func_001955A0();
    } else {
        cReplayFrame* frame = func_00190DB0(100000000);
        Unknown14 = frame;
        Unknown34 = frame->Unknown20;
    }
    cReplayCache** p = Caches;
    int n = 3;
    do {
        if (*p) {
            (*p)->moveTo(Unknown34);
        }
        n--;
        p++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_0018F208);

INCLUDE_ASM("replay/replay", func_0018F328__7cReplayii);

INCLUDE_ASM("replay/replay", func_0018F448);

INCLUDE_ASM("replay/replay", restoreFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::restoreFrame(cReplayFrame* frame)
{
    restoreFrame(static_cast<cBxReplayFrame*>(frame));
}
#endif

INCLUDE_ASM("replay/replay", saveBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// 88%, see doc/problematic_functions.md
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
// 59%, see doc/problematic_functions.md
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
// 29.9%, see doc/problematic_functions.md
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

INCLUDE_ASM("replay/replay", saveDeadBucket__7cReplayP14cBxReplayFrame);

INCLUDE_ASM("replay/replay", restoreDeadBucket__7cReplayP14cBxReplayFrame);

INCLUDE_ASM("replay/replay", func_00190878__7cReplayi);

INCLUDE_ASM("replay/replay", func_00190C28__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00190C28()
{
    Unknown5C[Unknown24].func_001953C8();
}
#endif

INCLUDE_ASM("replay/replay", func_00190C40__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00190C40()
{
    return Unknown5C[Unknown24].func_00194D78();
}
#endif

INCLUDE_ASM("replay/replay", func_00190C70__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00190C70()
{
    Unknown5C[Unknown24].func_001950B8();
}
#endif

INCLUDE_ASM("replay/replay", func_00190C88__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00190C88()
{
    return Unknown5C[Unknown24].func_001951D0();
}
#endif

INCLUDE_ASM("replay/replay", func_00190CB8__7cReplayi);
#ifdef SKIP_ASM
int cReplay::func_00190CB8(int arg)
{
    if (Unknown5C[Unknown24].func_001951F8()) {
        if (Unknown5C[Unknown24].func_00195340(arg)) {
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
        Unknown5C[i].func_00194D18(i);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00190D88__7cReplayi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_00190D88(int index)
{
    cReplayFrame* frame = Unknown00;
    while (index && frame) {
        frame = frame->Next;
        index--;
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", func_00190DB0__7cReplayUi);
#ifdef SKIP_ASM
// 65.5%, see doc/problematic_functions.md
cReplayFrame* cReplay::func_00190DB0(unsigned int ticks)
{
    cReplayFrame* p = Unknown00;
    while (p->Next) {
        if (p->Unknown20 == ticks) {
            if (!p->Unknown18 || func_00190F58(Unknown24, p)) {
                return p;
            }
        }
        if (p->Unknown20 < ticks && ticks < p->Next->Unknown20) {
            if (!p->Unknown18 || func_00190F58(Unknown24, p)) {
                return p;
            }
        }
        p = p->Next;
    }
    return p;
}
#endif

INCLUDE_ASM("replay/replay", func_00190E78__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_00190E78(unsigned int ticks)
{
    cReplayFrame* found = func_00190DB0(ticks);
    cReplayFrame* p = found->Next;
    while (p) {
        if (!p->Unknown18 || func_00190F58(Unknown24, p)) {
            break;
        }
        p = p->Next;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", func_00190EE8__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_00190EE8(unsigned int ticks)
{
    cReplayFrame* found = func_00190DB0(ticks);
    cReplayFrame* p = found->Prev;
    while (p) {
        if (!p->Unknown18 || func_00190F58(Unknown24, p)) {
            break;
        }
        p = p->Prev;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", func_00190F58__7cReplayiP12cReplayFrame);
#ifdef SKIP_ASM
// 71.6%, see doc/problematic_functions.md
int cReplay::func_00190F58(int player, cReplayFrame* frame)
{
    for (int i = 0; i < Unknown394C[player]; i++) {
        if (Unknown3DC8[player][i]->Unknown00 == frame) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00190FC0__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
int cReplay::func_00190FC0(cReplayFrame* frame)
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

INCLUDE_ASM("replay/replay", func_00190FF0__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00190FF0()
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
        if (p != Unknown1C) {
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
        if (p != Unknown1C) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", func_001910C0__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_001910C0()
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

INCLUDE_ASM("replay/replay", func_00191100__7cReplay);
#ifdef SKIP_ASM
// 79.9%, see doc/problematic_functions.md
void cReplay::func_00191100()
{
    if (Unknown391C) {
        Unknown14 = Unknown391C->func_001955A0();
    } else {
        Unknown14 = func_00190DB0(Unknown34);
    }
    Unknown34 = Unknown14->Unknown20;
    cReplayCache** p = Caches;
    int n = 3;
    do {
        if (*p) {
            (*p)->moveTo(Unknown34);
        }
        n--;
        p++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_00191190__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00191190()
{
    if (!Unknown391C) {
        cReplayFrame* frame = func_00190E78(Unknown34);
        Unknown14 = frame;
        Unknown34 = frame->Unknown20;
        func_00191100();
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001911E0__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_001911E0()
{
    if (!Unknown391C) {
        cReplayFrame* frame = func_00190EE8(Unknown34);
        Unknown14 = frame;
        Unknown34 = frame->Unknown20;
        func_00191100();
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
    if (State == 10) {
        State = 11;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00191298);

INCLUDE_ASM("replay/replay", func_00191728__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::func_00191728(cReplayFrame* frame)
{
    if (frame->Prev && frame->Next && frame->Next->Next && !frame->Unknown1C && !frame->Unknown18) {
        func_0018EFA0(frame);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00191778);

INCLUDE_ASM("replay/replay", func_00191820__7cReplay);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_00191820()
{
    return Unknown10->Prev ? Unknown10->Prev : Unknown10;
}
#endif

INCLUDE_ASM("replay/replay", func_00191830);

INCLUDE_ASM("replay/replay", func_00191A18);

INCLUDE_ASM("replay/replay", func_00191AC0__7cReplayP14cUnknown193118);
#ifdef SKIP_ASM
void cReplay::func_00191AC0(cUnknown193118* player)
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
        func_0018F0D8();
        func_00190878(1);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00191B60__7cReplayP14cUnknown195440);
#ifdef SKIP_ASM
void cReplay::func_00191B60(cUnknown195440* arg)
{
    func_00192458();
    if (!Loaded && !Unknown1C) {
        Unknown1C = func_0018F328(Unknown2C, 1);
    }
    Unknown391C = arg;
    Unknown28 = 0;
    AutoReplay = 0;
    State = 7;
    func_0018F0D8();
    func_00190878(1);
}
#endif

INCLUDE_ASM("replay/replay", func_00191BE0__7cReplay);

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

INCLUDE_ASM("replay/replay", func_00191D88);

INCLUDE_ASM("replay/replay", func_00191EB0__7cReplayUii);

INCLUDE_ASM("replay/replay", func_00192058__7cReplayiP14cUnknown193A78);

INCLUDE_ASM("replay/replay", func_00192178__7cReplayiUi);
#ifdef SKIP_ASM
// 75.4%, see doc/problematic_functions.md
cUnknown193A78* cReplay::func_00192178(int player, unsigned int ticks)
{
    for (int i = 0; i < Unknown394C[player]; i++) {
        cUnknown193A78* slot = Unknown3DC8[player][i];
        if (slot->Unknown00->Unknown20 == ticks) {
            return slot;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001921E0);

INCLUDE_ASM("replay/replay", func_001922A8);

INCLUDE_ASM("replay/replay", func_00192458__7cReplay);
#ifdef SKIP_ASM
// 72.8%, see doc/problematic_functions.md
void cReplay::func_00192458()
{
    cUnknown193118** p = Unknown3920;
    int n = 3;
    do {
        if (*p) {
            (*p)->func_001932F0();
        }
        n--;
        p++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_001924A0__7cReplay);

INCLUDE_ASM("replay/replay", func_001925F8);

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

INCLUDE_ASM("replay/replay", updateControlCmd__12cReplayCacheRUi);
#ifdef SKIP_ASM
// 90%, see doc/problematic_functions.md
bool cReplayCache::updateControlCmd(unsigned int& cmd)
{
    bool ret = false;
    switch (D_00337C58->Unknown730->Unknown40->State) {
    case 0:
        if (D_00337C58->Unknown730->Unknown40->EndReplay || D_00337C58->Unknown730->Unknown40->Loaded
            || D_00337C58->Unknown730->Unknown40->ReplayError) {
            break;
        }
        addControlCmd(cmd);
        ret = true;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    case 1:
    case 2:
    case 4:
        ret = getControlCmd(cmd);
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", addCmdFrame__12cReplayCacheRCUi);
#ifdef SKIP_ASM
// 96%, see doc/problematic_functions.md
void cReplayCache::addCmdFrame(const unsigned int& cmd)
{
    if (RecordCursor >= 0x1999) {
        D_00337C58->Unknown730->Unknown40->ReplayError = 1;
        D_00337C58->Unknown730->Unknown40->ShowError = 180;
    } else {
        Counts[RecordCursor] = 1;
        Commands[RecordCursor] = cmd;
        RecordCursor++;
    }
}
#endif

INCLUDE_ASM("replay/replay", addControlCmd__12cReplayCacheRCUi);
#ifdef SKIP_ASM
// 39%, see doc/problematic_functions.md
bool cReplayCache::addControlCmd(const unsigned int& cmd)
{
    if (RecordCursor > 0) {
        int last = RecordCursor - 1;
        if (Commands[last] == cmd && Counts[last] < 0xFF) {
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

INCLUDE_ASM("replay/replay", getControlCmd__12cReplayCacheRUi);
#ifdef SKIP_ASM
// 91%, see doc/problematic_functions.md
bool cReplayCache::getControlCmd(unsigned int& cmd)
{
    MEM_fill(&cmd, 0, 4);
    if (PlaybackCursor >= RecordCursor) {
        return false;
    }
    if (PlaybackLeft <= 0) {
        PlaybackLeft = Counts[PlaybackCursor];
    }
    cmd = Commands[PlaybackCursor];
    PlaybackLeft--;
    if (PlaybackLeft <= 0) {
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
    func_00241E28(reinterpret_cast<const unsigned char*>(*d), 0, reinterpret_cast<unsigned char*>(Commands));
    *d += size;
    MEM_copy(&size, *d, sizeof(size));
    *d += sizeof(size);
    func_00241E28(reinterpret_cast<const unsigned char*>(*d), 0, Counts);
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
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    if (!replay->Unknown58) {
        if (replay->Unknown0C - (WriteData - Block) < size) {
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

INCLUDE_ASM("replay/replay", func_00192CE8__14cBxReplayFramePci);
#ifdef SKIP_ASM
void cBxReplayFrame::func_00192CE8(char* data, int size)
{
    char* save = ReadData;
    read(data, size);
    ReadData = save;
}
#endif

INCLUDE_ASM("replay/replay", func_00192D20__FP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads the type of the node state that comes next in the frame, without moving the read cursor (SSX 3's
// cReplayFramePtr::peekObjNodeType, which is a member there).
int func_00192D20(cBxReplayFrame* frame)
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
    int size = func_00241E28(reinterpret_cast<const unsigned char*>(*d), 0, reinterpret_cast<unsigned char*>(Block));
    *d += packedSize;
    WriteData = Block + size;
    readRewind();
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00192DF0__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
// Reads a reference from the frame and gives the table entry it names, or 0. The first parameter is unused.
cAIUnknownRefItem* func_00192DF0(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    cAIUnknownRefItem* item = 0;
    int id;
    data->read(reinterpret_cast<char*>(&id), 4);
    if (id >= 0) {
        item = D_00346488.func_00254A28(id);
    }
    return item;
}
#endif

INCLUDE_ASM("replay/replay", func_00192E40__FP14cBxReplayFrameP10cBxObjNodeT0);
#ifdef SKIP_ASM
// As func_00192DF0, and when the saved reference was valid, points the entry at the node with its saved flags.
cAIUnknownRefItem* func_00192E40(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data)
{
    cAIUnknownRefItem* item = 0;
    tReplayRefRecord record;
    data->read(reinterpret_cast<char*>(&record), 8);
    if (record.Id >= 0) {
        item = D_00346488.func_00254A28(record.Id);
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
    return D_0034649C + offset;
}
#endif

INCLUDE_ASM("replay/replay", func_00192EF8__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* func_00192EF8(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return D_0034649C + offset;
}
#endif

INCLUDE_ASM("replay/replay", func_00192F30__FP14cBxReplayFrameP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
void func_00192F30(cBxReplayFrame* unused, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    int id = -1;
    if (item) {
        id = item - D_00346488.Header->Items;
    }
    data->write(reinterpret_cast<const char*>(&id), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00192F78__FP14cBxReplayFrameP10cBxObjNodeP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
void func_00192F78(cBxReplayFrame* unused, cBxObjNode* node, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    tReplayRefRecord record;
    if (item) {
        record.Valid = item->UnknownE4 == node;
        record.Flags = item->UnknownE8;
        record.Id = item - D_00346488.Header->Items;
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
    int offset = pointer - D_0034649C;
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00193020__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void func_00193020(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - D_0034649C;
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

void cBxReplayFrame::putFrameBlock(bool) {}

void cBxReplayFrame::getFrameBlock(bool) {}

INCLUDE_ASM("replay/replay", clearFrame__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::clearFrame()
{
    Unknown20 = 0;
    Unknown18 = 0;
    Unknown1C = 0;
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
    Unknown20 = tmp.Tick;
    Unknown18 = tmp.Unknown0C;
    Unknown1C = tmp.Unknown10;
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
// 71.9%, see doc/problematic_functions.md
void cUnknown193118::func_001931D0()
{
    func_001932F8();
    int n = 3;
    cUnknown193A78** p = Unknown08;
    do {
        cUnknown193A78* slot = *p;
        n--;
        if (slot) {
            D_00337C58->Unknown730->Unknown40->func_00192058(Unknown00, slot);
            *p = 0;
        }
        p++;
    } while (n >= 0);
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
        limit = D_00337C58->Unknown730->Unknown40->Unknown3940[1];
        break;
    case 2:
        limit = D_00337C58->Unknown730->Unknown40->Unknown3940[2];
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
        held->Unknown18--;
        D_00337C58->Unknown730->Unknown40->func_00191728(held);
        Unknown18 = 0;
    }
    Unknown18 = 0;
    if (Unknown04) {
        D_00337C58->Unknown730->Unknown40->func_00192058(Unknown00, Unknown04);
        Unknown04 = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00193370__14cUnknown193118i);
#ifdef SKIP_ASM
void cUnknown193118::func_00193370(int value)
{
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    if (replay->ReplayError || replay->isPlayback() || replay->EndReplay) {
        return;
    }
    func_001932F0();
    cReplayFrame* frame = D_00337C58->Unknown730->Unknown40->func_00191820();
    frame->Unknown18++;
    Unknown18 = frame;
    Unknown04 = D_00337C58->Unknown730->Unknown40->func_00191EB0(frame->Unknown20, Unknown00);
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
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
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
        Unknown04->func_00193AD8(Unknown18->Unknown20);
    }
    func_001937D0();
}
#endif

INCLUDE_ASM("replay/replay", func_001934F0__14cUnknown193118i);
#ifdef SKIP_ASM
// 81%, see doc/problematic_functions.md
// The index of the held slot with the smallest value of the given kind (see func_00193AA0), or -1.
int cUnknown193118::func_001934F0(int which)
{
    int best = -1;
    float bestValue = 1.0e10f;
    for (int i = 0; i < D_00337C58->Unknown730->Unknown40->Unknown3940[0]; i++) {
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

INCLUDE_ASM("replay/replay", func_001937D0__14cUnknown193118);
#ifdef SKIP_ASM
// 97.4%, see doc/problematic_functions.md
void cUnknown193118::func_001937D0()
{
    if (Unknown04 && Unknown04->Unknown08) {
        int player = Unknown04->Unknown18;
        int index = func_001935D8(Unknown04);
        if (index >= 0) {
            cUnknown193A78** slots = Unknown08;
            if (slots[index]) {
                D_00337C58->Unknown730->Unknown40->func_00192058(player, slots[index]);
            }
            slots[index] = Unknown04;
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
// 66%, see doc/problematic_functions.md
// Saves what the player holds: a header (marker, how many slots, each slot's frame tick), then each slot.
void cUnknown193118::func_001938C8(char** data)
{
    char* dest = *data;
    int header[6];
    header[0] = 0x11111114;
    *data = dest + 0x18;
    header[1] = 0;
    cUnknown193A78** slot = Unknown08;
    int n = 3;
    do {
        if (*slot) {
            header[2 + header[1]] = (*slot)->Unknown00->Unknown20;
            header[1]++;
        }
        n--;
        slot++;
    } while (n >= 0);
    MEM_copy(dest, header, 0x18);
    slot = Unknown08;
    n = 3;
    do {
        if (*slot) {
            (*slot)->func_00193B00(data);
        }
        slot++;
        n--;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_001939A0);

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

INCLUDE_ASM("replay/replay", func_00193AD0__14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193A78::func_00193AD0()
{
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00193AD8__14cUnknown193A78i);
#ifdef SKIP_ASM
void cUnknown193A78::func_00193AD8(int frames)
{
    Unknown04 = D_00337C58->Unknown730->Unknown40->Unknown2C - frames + 60;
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
        save.Tick = Unknown00->Unknown20;
        save.Unknown04 = Unknown04;
        save.Unknown0C = Unknown0C;
        save.Unknown10 = Unknown10;
        save.Index = D_00337C58->Unknown730->Unknown40->func_00191038(Unknown00);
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
        Unknown00 = D_00337C58->Unknown730->Unknown40->func_00190D88(save.Index);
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
    if (!AutoReplay && State != 9) {
        State = 9;
        D_00343050->BeginAllRiderSound();
    }
}
#endif

INCLUDE_ASM("replay/replay", stopAutoReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::stopAutoReplay()
{
    if (AutoReplay) {
        func_00191BE0();
        D_00343050->StopAllRiderSounds();
    }
    State = 13;
}
#endif

INCLUDE_ASM("replay/replay", func_00193CE0);

INCLUDE_ASM("replay/replay", func_00193D30__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00193D30()
{
    Unknown391C = 0;
    if (!Unknown1C) {
        if (!D_00337C58->Unknown730->Unknown40->Loaded) {
            func_001924A0();
            Unknown1C = func_0018F328(Unknown2C, 1);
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
    Unknown40C4 = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteSize = 0;
    WriteData = 0;
    Unknown40CC = 0;
    Unknown40D0 = 0;
    Unknown40DC = 0;
    Unknown40E0 = 0;
    Unknown40E4 = 0;
    Unknown40E8 = 0;
    Unknown40F0 = 0;
    Unknown40F8 = 0;
    WriteSaveSize = 0;
    Unknown40D8 = 0;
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
// 39.2%, see doc/problematic_functions.md
void cReplay::writeSetup(char* data, int size)
{
    WriteCheckSum.Size += size;
    for (int i = 0; i < size; i++) {
        WriteCheckSum.CheckSum += data[i];
    }
    WriteSrc = data;
    WriteSaveSize += size;
    WriteSrcSize = size;
}
#endif

INCLUDE_ASM("replay/replay", func_00193F70);
