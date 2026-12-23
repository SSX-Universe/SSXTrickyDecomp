#include "common.h"
#ifdef SKIP_ASM
#include "ai/skelsequence.h"
#include "realmem.h"

struct tSequenceFrames {
    /* 0x00 */ char Unknown00[0xA];
    /* 0x0A */ unsigned short Count;
};

struct tSequenceAnim {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ tSequenceFrames* Frames;
};

class cBoarderSequenceState {
public:
    /* 0x38 */ int Size;
    /* 0x3C */ int Marker;
    /* 0x40 */ int Id;
    /* 0x44 */ int Count;
    /* 0x48 */ float Frame;
    /* 0x4C */ char Unknown4C[0x18];
    /* 0x64 */ int Unknown64;
    /* 0x68 */ char Unknown68[4];
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ float Unknown70;
    /* 0x74 */ char Unknown74[4];
};

class cBoarderSequence : public cSkelSequence, public cBoarderSequenceState {
public:
    cBoarderSequence();
    virtual void unknownSlot0();
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void func_00159B50();
    void func_00159BA8(int index, tSequenceAnim* anim);
    void func_00159D88(int frames);
    void func_00159E38(int frames);
    float func_00159E80();

    /* 0x78 */ tSequenceAnim* Animations[3];
    /* 0x84 */ int Unknown84[3];
};
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157DA0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157E10);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157E68);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157EA8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157ED8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158030);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001586C0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158798);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001587E8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158818);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158868);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158908);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001589B0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001589B8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158A30);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158AF0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158B10);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158C10);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158C38);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158CC8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158D18__FPvi);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158D68);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158DC0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158EA0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158FC0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159070__16cAIUnknown3211A8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159140);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159150);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159730);

INCLUDE_ASM("_Unknown/tu_00157DA0", AnimLoader_LoadAnim);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001597D0);

INCLUDE_ASM("_Unknown/tu_00157DA0", InitAnimationNameHash);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159880);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001598E8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159910);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159A80);

INCLUDE_ASM("_Unknown/tu_00157DA0", __16cBoarderSequence);
#ifdef SKIP_ASM
cBoarderSequence::cBoarderSequence()
{
    func_00159B50();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159B50__16cBoarderSequence);
#ifdef SKIP_ASM
// 91.6%, see doc/problematic_functions.md
void cBoarderSequence::func_00159B50()
{
    MEM_fill(Animations, 0, sizeof(Animations));
    MEM_fill(Unknown84, 0xFFFFFFFF, sizeof(Unknown84));
    unknownSlot1();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159BA8__16cBoarderSequenceiP13tSequenceAnim);
#ifdef SKIP_ASM
void cBoarderSequence::func_00159BA8(int index, tSequenceAnim* anim)
{
    Animations[index] = anim;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159BB8);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159D88__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159E38);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159E80);

INCLUDE_ASM("_Unknown/tu_00157DA0", unknownSlot1__16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", unknownSlot0__16cBoarderSequence);
#ifdef SKIP_ASM
void cBoarderSequence::unknownSlot0()
{
    unknownSlot1();
    delete this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A030);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A330);

INCLUDE_ASM("_Unknown/tu_00157DA0", unknownSlot2__16cBoarderSequence);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
void cBoarderSequence::unknownSlot2()
{
    if ((int)Frame >= Unknown6C) {
        Unknown0C = Unknown70;
    }
    cSkelSequence::unknownSlot2();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", writeToReplayFrame__16cBoarderSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
// 73.4%, see doc/problematic_functions.md
void cBoarderSequence::writeToReplayFrame(cBxReplayFrame* data)
{
    int i = 0;
    int first, second;
    cSkelSequence::writeToReplayFrame(data);
    cBoarderSequenceState* state = this;
    state->Size = sizeof(cBoarderSequenceState);
    state->Marker = 0xDEADBEF7;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBoarderSequenceState));
    for (; i < Count; i++) {
        first = Animations[i]->Unknown00;
        second = Animations[i]->Unknown04;
        data->write(reinterpret_cast<const char*>(&first), sizeof(first));
        data->write(reinterpret_cast<const char*>(&second), sizeof(second));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", readFromReplayFrame__16cBoarderSequenceP14cBxReplayFrame);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A600__17tSkelSequenceListi);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A600(int frames)
{
    cSkelSequence* end = &Tail;
    for (cSkelSequence* node = Head.Next; node != end; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->func_00159D88(frames);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A658__17tSkelSequenceListf);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A658(float delta)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        node->Unknown14 += delta;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A690__17tSkelSequenceListi);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A690(int value)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->Unknown64 = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A6C8__17tSkelSequenceListi);
#ifdef SKIP_ASM
cBoarderSequence* tSkelSequenceList::func_0015A6C8(int id)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        cBoarderSequence* sequence = static_cast<cBoarderSequence*>(node);
        if (sequence->Id == id) {
            return sequence;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A700__Fv);
#ifdef SKIP_ASM
cBoarderSequence* func_0015A700()
{
    return new ("BdrSeq", 0xC0000000) cBoarderSequence;
}
#endif
