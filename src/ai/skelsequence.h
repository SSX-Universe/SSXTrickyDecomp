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
    // Descriptive name: Sets the next sequence.
    void setNext(cSkelSequence* node);
    // Descriptive name: Sets the previous sequence.
    void setPrevious(cSkelSequence* node);
    // Descriptive name: Returns the next sequence.
    cSkelSequence* getNext();
    // Descriptive name: Returns the previous sequence.
    cSkelSequence* getPrevious();
    // Descriptive name: Takes the sequence out of its list.
    void unlink();
    // Descriptive name: Puts the sequence into a list after another one.
    void insertAfter(cSkelSequence* node);

    /* 0x2C */ cSkelSequence* Previous;
    /* 0x30 */ cSkelSequence* Next;
};

#endif
