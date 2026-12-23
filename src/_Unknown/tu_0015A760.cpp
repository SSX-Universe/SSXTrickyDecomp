#ifdef SKIP_ASM
#pragma implementation "boardersequence.h"
#endif
#include "common.h"
#ifdef SKIP_ASM
#include "ai/boardersequence.h"
#include "ai/animbank.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015A760__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A760()
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->Unknown68 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015A760", writeToReplayFrame__17tSkelSequenceListP14cBxReplayFrame);
#ifdef SKIP_ASM
void tSkelSequenceList::writeToReplayFrame(cBxReplayFrame* data)
{
    int count = getCount();
    data->write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (cSkelSequence* node = Tail.Previous; node != &Head; node = node->Previous) {
        node->writeToReplayFrame(data);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015A760", readFromReplayFrame__17tSkelSequenceListP14cBxReplayFrame);
#ifdef SKIP_ASM
void tSkelSequenceList::readFromReplayFrame(cBxReplayFrame* data)
{
    int count;
    data->read(reinterpret_cast<char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        cBoarderSequence* node = newSequence();
        node->readFromReplayFrame(data);
        node->Previous = &Head;
        node->Next = Head.Next;
        Head.Next->Previous = node;
        Head.Next = node;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015A760", _$_16cAIUnknown3211A8);
#ifdef SKIP_ASM
cAIUnknown3211A8 D_003211A8;
#endif

INCLUDE_ASM("_Unknown/tu_0015A760", _GLOBAL_$D$func_0015A760__17tSkelSequenceList);

INCLUDE_ASM("_Unknown/tu_0015A760", _GLOBAL_$I$func_0015A760__17tSkelSequenceList);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA18__16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA28__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA30__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA38__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA40__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA48__16cBoarderSequenceif);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA58__16cBoarderSequenceif);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AA90__16cBoarderSequenceif);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AAC0__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AAC8__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AAD8__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", isEventJustSet__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", isEventSet__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", hasEnded__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AB48__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AB50__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AB58__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AB68__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AB80__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AB98__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015ABA0__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015ABB0__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015ABC0__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015ABC8__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015ABD8__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_0015A760", __tf16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015A760", _$_14tAnimBankEntry);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AC98);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015ACD8);

INCLUDE_RODATA("_Unknown/tu_0015A760", D_003790B8);

INCLUDE_ASM("_Unknown/tu_0015A760", __tf21cBoarderSequenceState);

INCLUDE_ASM("_Unknown/tu_0015A760", func_0015AD68);
