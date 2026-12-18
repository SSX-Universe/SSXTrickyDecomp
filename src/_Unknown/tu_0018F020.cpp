#include "common.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/bxobjnode.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "realmem.h"
#include <string.h>

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F020);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F0D8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F168);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F208);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F328);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F448);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F5C8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F5D0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F6C0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F800);

INCLUDE_ASM("_Unknown/tu_0018F020", func_0018F8A8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190660);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190780);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190878);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190C28__12cAIUnknown40);
#ifdef SKIP_ASM
void cAIUnknown40::func_00190C28()
{
    Unknown5C[Unknown24].func_001953C8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190C40__12cAIUnknown40);
#ifdef SKIP_ASM
int cAIUnknown40::func_00190C40()
{
    return Unknown5C[Unknown24].func_00194D78();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190C70__12cAIUnknown40);
#ifdef SKIP_ASM
void cAIUnknown40::func_00190C70()
{
    Unknown5C[Unknown24].func_001950B8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190C88__12cAIUnknown40);
#ifdef SKIP_ASM
int cAIUnknown40::func_00190C88()
{
    return Unknown5C[Unknown24].func_001951D0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190CB8__12cAIUnknown40i);
#ifdef SKIP_ASM
int cAIUnknown40::func_00190CB8(int arg)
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190D40__12cAIUnknown40);
#ifdef SKIP_ASM
void cAIUnknown40::func_00190D40()
{
    for (int i = 0; i < 4; i++) {
        Unknown5C[i].func_00194D18(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190D88__12cAIUnknown40i);
#ifdef SKIP_ASM
cReplayFrame* cAIUnknown40::func_00190D88(int index)
{
    cReplayFrame* frame = Unknown00;
    while (index && frame) {
        frame = frame->Next;
        index--;
    }
    return frame;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190DB0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190E78);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190EE8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190F58);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190FC0__12cAIUnknown40P12cReplayFrame);
#ifdef SKIP_ASM
int cAIUnknown40::func_00190FC0(cReplayFrame* frame)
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_00190FF0__12cAIUnknown40);
#ifdef SKIP_ASM
int cAIUnknown40::func_00190FF0()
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191038__12cAIUnknown40P12cReplayFrame);
#ifdef SKIP_ASM
int cAIUnknown40::func_00191038(cReplayFrame* frame)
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191078__12cAIUnknown40);
#ifdef SKIP_ASM
int cAIUnknown40::func_00191078()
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_001910C0__12cAIUnknown40);
#ifdef SKIP_ASM
int cAIUnknown40::func_001910C0()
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191100);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191190);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001911E0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191230__FP12cAIUnknown40);
#ifdef SKIP_ASM
void func_00191230(cAIUnknown40* net)
{
    if (!net->Unknown50 && !net->Unknown4C) {
        net->func_00192458();
    }
    net->Unknown50 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191278__FP12cAIUnknown40);
#ifdef SKIP_ASM
void func_00191278(cAIUnknown40* net)
{
    if (net->Unknown20 == 10) {
        net->Unknown20 = 11;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191298);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191728__12cAIUnknown40P12cReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown40::func_00191728(cReplayFrame* frame)
{
    if (frame->Prev && frame->Next && frame->Next->Next && !frame->Unknown1C && !frame->Unknown18) {
        func_0018EFA0(frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191778);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191820__12cAIUnknown40);
#ifdef SKIP_ASM
cReplayFrame* cAIUnknown40::func_00191820()
{
    return Unknown10->Prev ? Unknown10->Prev : Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191830);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191A18);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191AC0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191B18);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191B60);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191BE0__12cAIUnknown40);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191CA0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191D30);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191D88);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00191EB0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192058__12cAIUnknown40iP12cReplayFrame);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192178);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001921E0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001922A8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192458__12cAIUnknown40);
#ifdef SKIP_ASM
// 72.8%, see doc/problematic_functions.md
void cAIUnknown40::func_00192458()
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_001924A0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001925F8);

INCLUDE_ASM("_Unknown/tu_0018F020", __12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::cReplayCache()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", _$_12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::~cReplayCache() {}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", reset__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::reset()
{
    RecordCursor = 0;
    PlaybackCursor = 0;
    PlaybackLeft = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192750__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::func_00192750()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", moveTo__12cReplayCacheUi);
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

INCLUDE_ASM("_Unknown/tu_0018F020", updateControlCmd__12cReplayCacheRUi);
#ifdef SKIP_ASM
// 90%, see doc/problematic_functions.md
bool cReplayCache::updateControlCmd(unsigned int& cmd)
{
    bool ret = false;
    switch (D_00337C58->Unknown730->Unknown40->Unknown20) {
    case 0:
        if (D_00337C58->Unknown730->Unknown40->Unknown50 || D_00337C58->Unknown730->Unknown40->Unknown4C
            || D_00337C58->Unknown730->Unknown40->Unknown40) {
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

INCLUDE_ASM("_Unknown/tu_0018F020", addCmdFrame__12cReplayCacheRCUi);
#ifdef SKIP_ASM
// 96%, see doc/problematic_functions.md
void cReplayCache::addCmdFrame(const unsigned int& cmd)
{
    if (RecordCursor >= 0x1999) {
        D_00337C58->Unknown730->Unknown40->Unknown40 = 1;
        D_00337C58->Unknown730->Unknown40->Unknown3C = 180;
    } else {
        Counts[RecordCursor] = 1;
        Commands[RecordCursor] = cmd;
        RecordCursor++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", addControlCmd__12cReplayCacheRCUi);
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

INCLUDE_ASM("_Unknown/tu_0018F020", getControlCmd__12cReplayCacheRUi);
#ifdef SKIP_ASM
// 91%, see doc/problematic_functions.md
bool cReplayCache::getControlCmd(unsigned int& cmd)
{
    libc__memset(&cmd, 0, 4);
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192A40);

INCLUDE_ASM("_Unknown/tu_0018F020", __14cBxReplayFrame);
#ifdef SKIP_ASM
cBxReplayFrame::cBxReplayFrame()
{
    Block = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", initBlock__14cBxReplayFramei);
#ifdef SKIP_ASM
void cBxReplayFrame::initBlock(int size)
{
    Block = new ("Frame Block", 0) char[size];
    WriteData = Block;
    ReadData = Block;
    Size = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", purgeBlock__14cBxReplayFrame);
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

INCLUDE_ASM("_Unknown/tu_0018F020", readRewind__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::readRewind()
{
    ReadData = Block;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", writeRewind__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::writeRewind()
{
    Size = 0;
    WriteData = Block;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", write__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// Appends to the block; a write that doesn't fit marks the replay as failed instead.
void cBxReplayFrame::write(const char* data, int size)
{
    cAIUnknown40* replay = D_00337C58->Unknown730->Unknown40;
    if (!replay->Unknown58) {
        if (replay->Unknown0C - (WriteData - Block) < size) {
            replay->Unknown58 = 1;
        } else {
            libc__memcpy(WriteData, data, size);
            WriteData += size;
            Size += size;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", read__14cBxReplayFramePci);
#ifdef SKIP_ASM
void cBxReplayFrame::read(char* data, int size)
{
    libc__memcpy(data, ReadData, size);
    ReadData += size;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192CE8__14cBxReplayFramePci);
#ifdef SKIP_ASM
void cBxReplayFrame::func_00192CE8(char* data, int size)
{
    char* save = ReadData;
    read(data, size);
    ReadData = save;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192D20);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192D60);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192DF0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192E40);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192EC0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192EF8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192F30__FP14cBxReplayFramePvT0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192F78);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00192FE8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193020);

void func_00193058()
{
}

void func_00193060()
{
}

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193068);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193088);

INCLUDE_ASM("_Unknown/tu_0018F020", __14cUnknown193118i);
#ifdef SKIP_ASM
cUnknown193118::cUnknown193118(int player)
{
    Unknown00 = player;
    func_00193198();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", _$_14cUnknown193118);
#ifdef SKIP_ASM
cUnknown193118::~cUnknown193118()
{
    func_001931D0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193198__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_00193198()
{
    Unknown04 = 0;
    Unknown18 = 0;
    int n = 3;
    cReplayFrame** p = &Unknown08[3];
    do {
        *p = 0;
        n--;
        p--;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_001931D0__14cUnknown193118);
#ifdef SKIP_ASM
// 71.9%, see doc/problematic_functions.md
void cUnknown193118::func_001931D0()
{
    func_001932F8();
    int n = 3;
    cReplayFrame** p = Unknown08;
    do {
        cReplayFrame* frame = *p;
        n--;
        if (frame) {
            D_00337C58->Unknown730->Unknown40->func_00192058(Unknown00, frame);
            *p = 0;
        }
        p++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193250);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001932A8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001932E8__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001932E8()
{
    func_001931D0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_001932F0__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001932F0()
{
    func_001932F8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_001932F8__14cUnknown193118);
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

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193370);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193448);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001934F0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001935D8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001937D0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001938A0__14cUnknown193118P12cReplayFrame);
#ifdef SKIP_ASM
void cUnknown193118::func_001938A0(cReplayFrame* frame)
{
    cReplayFrame** p = Unknown08;
    int n = 3;
    do {
        if (*p == frame) {
            *p = 0;
        }
        n--;
        p++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_001938C8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_001939A0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193A78);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193AA0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193AD0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193AD8);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193B00);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193BD0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193C68__12cAIUnknown40);
#ifdef SKIP_ASM
void cAIUnknown40::func_00193C68()
{
    if (!Unknown54 && Unknown20 != 9) {
        Unknown20 = 9;
        D_00343050->func_00210A38();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193C98__FP12cAIUnknown40);
#ifdef SKIP_ASM
void func_00193C98(cAIUnknown40* net)
{
    if (net->Unknown54) {
        net->func_00191BE0();
        D_00343050->func_00210B50();
    }
    net->Unknown20 = 13;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193CE0);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193D30);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193D98);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193E78);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193F10);

INCLUDE_ASM("_Unknown/tu_0018F020", func_00193F70);
