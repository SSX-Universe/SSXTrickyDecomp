#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "skelsequence.h"
#include "ai/skelsequence.h"
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", unknownSlot2__13cSkelSequence);
#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_00203A40", addHead__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::addHead(cSkelSequence* node)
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

INCLUDE_ASM("_Unknown/tu_00203A40", init__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::init()
{
    cSkelSequence* tail = &Tail;
    Head.Previous = 0;
    Head.Next = tail;
    tail->Previous = &Head;
    tail->Next = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", get__17tSkelSequenceListi);
#ifdef SKIP_ASM
cSkelSequence* tSkelSequenceList::get(int index)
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

INCLUDE_ASM("_Unknown/tu_00203A40", getCount__17tSkelSequenceList);
#ifdef SKIP_ASM
int tSkelSequenceList::getCount()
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

INCLUDE_ASM("_Unknown/tu_00203A40", clear__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::clear()
{
    cSkelSequence* tail = &Tail;
    cSkelSequence* node = Head.Next;
    while (node != tail) {
        cSkelSequence* next = node->Next;
        node->unknownSlot0();
        node = next;
    }
    init();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", setNext__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::setNext(cSkelSequence* node)
{
    Next = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", setPrevious__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::setPrevious(cSkelSequence* node)
{
    Previous = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", getNext__13cSkelSequence);
#ifdef SKIP_ASM
cSkelSequence* cSkelSequence::getNext()
{
    return Next;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", getPrevious__13cSkelSequence);
#ifdef SKIP_ASM
cSkelSequence* cSkelSequence::getPrevious()
{
    return Previous;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", unlink__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::unlink()
{
    Previous->Next = Next;
    Next->Previous = Previous;
    Next = 0;
    Previous = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", insertAfter__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::insertAfter(cSkelSequence* node)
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

INCLUDE_ASM("_Unknown/tu_00203A40", unknownSlot0__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::unknownSlot0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00203A40", __13cSkelSequence);

INCLUDE_RODATA("_Unknown/tu_00203A40", D_0039E468);

INCLUDE_RODATA("_Unknown/tu_00203A40", D_0039E470);

INCLUDE_ASM("_Unknown/tu_00203A40", __tf13cSkelSequence);

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203DC8);

INCLUDE_ASM("_Unknown/tu_00203A40", __tf18cSkelSequenceState);

INCLUDE_ASM("_Unknown/tu_00203A40", func_00203E48);
