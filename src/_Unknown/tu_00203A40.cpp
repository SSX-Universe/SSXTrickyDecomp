#include "common.h"
#ifdef SKIP_ASM
#include "bx/bxobjnode.h"

class cSkelSequenceState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ unsigned int Unknown18;
    /* 0x1C */ char Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
};

class cSkelSequence : public cSkelSequenceState {
public:
    cSkelSequence();
    virtual void unknownSlot0();
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void func_00203C90(cSkelSequence* node);
    void func_00203C98(cSkelSequence* node);
    cSkelSequence* func_00203CA0();
    cSkelSequence* func_00203CA8();
    void func_00203CB0();
    void func_00203CD8(cSkelSequence* node);

    /* 0x2C */ cSkelSequence* Previous;
    /* 0x30 */ cSkelSequence* Next;
};

// The two sentinel nodes are 0x38 bytes apart. The list type name is unknown.
class tSkelSequenceList {
public:
    void func_00203AE0(cSkelSequence* node);
    void func_00203B00(cSkelSequence* node);
    void func_00203B48();
    cSkelSequence* func_00203B60(int index);
    int func_00203B98();
    void func_00203BD8(cSkelSequence* node);
    void func_00203C20();

    /* 0x00 */ cSkelSequence Head;
    /* 0x38 */ cSkelSequence Tail;
};
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", unknownSlot2__13cSkelSequence);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
void cSkelSequence::unknownSlot2()
{
    Unknown08 += Unknown0C;
    if (Unknown08 >= 1.0f) {
        Unknown08 = 1.0f;
        Unknown0C = 0.0f;
        return;
    }
    if (Unknown08 <= 0.0f) {
        Unknown0C = 0.0f;
        Unknown24 = 1;
        Unknown08 = 0.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", writeToReplayFrame__13cSkelSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSkelSequence::writeToReplayFrame(cBxReplayFrame* data)
{
    StateSize = sizeof(cSkelSequenceState);
    StateMarker = 0xDEADBF18;
    data->write(reinterpret_cast<const char*>(this), sizeof(cSkelSequenceState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", readFromReplayFrame__13cSkelSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSkelSequence::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), sizeof(cSkelSequenceState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203AE0__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::func_00203AE0(cSkelSequence* node)
{
    node->Previous = &Head;
    node->Next = Head.Next;
    Head.Next->Previous = node;
    Head.Next = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203B00__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::func_00203B00(cSkelSequence* node)
{
    node->Previous->Next = node->Next;
    node->Next->Previous = node->Previous;
    node->Next = 0;
    node->Previous = 0;
    node->unknownSlot1();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203B48__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::func_00203B48()
{
    cSkelSequence* tail = &Tail;
    Head.Previous = 0;
    Head.Next = tail;
    tail->Previous = &Head;
    tail->Next = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203B60__17tSkelSequenceListi);
#ifdef SKIP_ASM
cSkelSequence* tSkelSequenceList::func_00203B60(int index)
{
    int i = 0;
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        if (i == index) {
            return node;
        }
        i++;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203B98__17tSkelSequenceList);
#ifdef SKIP_ASM
int tSkelSequenceList::func_00203B98()
{
    int count = 0;
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203BD8__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::func_00203BD8(cSkelSequence* node)
{
    node->Previous->Next = node->Next;
    node->Next->Previous = node->Previous;
    node->Next = 0;
    node->Previous = 0;
    node->unknownSlot0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203C20__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::func_00203C20()
{
    cSkelSequence* tail = &Tail;
    cSkelSequence* node = Head.Next;
    while (node != tail) {
        cSkelSequence* next = node->Next;
        node->unknownSlot0();
        node = next;
    }
    func_00203B48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203C90__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::func_00203C90(cSkelSequence* node)
{
    Next = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203C98__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::func_00203C98(cSkelSequence* node)
{
    Previous = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203CA0__13cSkelSequence);
#ifdef SKIP_ASM
cSkelSequence* cSkelSequence::func_00203CA0()
{
    return Next;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203CA8__13cSkelSequence);
#ifdef SKIP_ASM
cSkelSequence* cSkelSequence::func_00203CA8()
{
    return Previous;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203CB0__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::func_00203CB0()
{
    Previous->Next = Next;
    Next->Previous = Previous;
    Next = 0;
    Previous = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203CD8__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::func_00203CD8(cSkelSequence* node)
{
    node->Previous = this;
    node->Next = Next;
    Next->Previous = node;
    Next = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", unknownSlot1__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::unknownSlot1()
{
    Unknown18 = 0xFFFFFFFF;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown0C = 0.0f;
    Unknown14 = 0;
    Unknown1C = 0;
    Unknown08 = 1.0f;
    Previous = 0;
    Next = 0;
    Unknown10 = 1.0f;
    Unknown20 = 0;
}
#endif

void func_00203D38()
{
}

INCLUDE_ASM("_Unknown/tu_00203A40", __13cSkelSequence);
#ifdef SKIP_ASM
cSkelSequence::cSkelSequence()
{
    unknownSlot1();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", __tf13cSkelSequence);

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203DC8);

INCLUDE_ASM("_Unknown/tu_00203A40", __tf18cSkelSequenceState);

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203E48);
