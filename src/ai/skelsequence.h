#ifndef AI_SKELSEQUENCE_H
#define AI_SKELSEQUENCE_H

#pragma interface

#include "replay/recordheader.h"
#include "bx/bxobjnode.h"

class cSkelSequenceState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ unsigned int Unknown18;
    /* 0x1C */ char Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
};

class cSkelSequence : public cSkelSequenceState {
public:
    cSkelSequence() { unknownSlot1(); }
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
class cBoarderSequence;
// descriptive name
class tSkelSequenceList {
public:
    tSkelSequenceList() { func_00203B48(); }
    void func_0015A600(int frames);
    void func_0015A658(float delta);
    void func_0015A690(bool value);
    cBoarderSequence* func_0015A6C8(int id);
    cBoarderSequence* func_0015A700();
    void func_0015A760();
    void func_0015A798(cBxReplayFrame* data);
    void func_0015A818(cBxReplayFrame* data);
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
