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

// The two sentinel nodes are 0x38 bytes apart. The list type name is unknown.
class cBoarderSequence;
// descriptive name
class tSkelSequenceList {
public:
    tSkelSequenceList() { init(); }
    // Descriptive name: makes every sequence of the list fade out.
    void fadeOutAll(int frames);
    // Descriptive name: turns every sequence of the list by an angle.
    void changeHeadingOffset(float delta);
    // Descriptive name: sets the mirror flag of every sequence of the list.
    void setIsFlipped(bool value);
    // Descriptive name: the list's sequence with this id.
    cBoarderSequence* getSequence(int id);
    // Descriptive name: makes a sequence.
    cBoarderSequence* newSequence();
    void func_0015A760();
    // Descriptive name: writes every sequence of the list to the replay.
    void writeToReplayFrame(cBxReplayFrame* data);
    // Descriptive name: reads the sequences of the list from the replay.
    void readFromReplayFrame(cBxReplayFrame* data);
    // Descriptive name: Adds the sequence at the front of the list.
    void addHead(cSkelSequence* node);
    void func_00203B00(cSkelSequence* node);
    // Descriptive name: Empties the list.
    void init();
    // Descriptive name: Returns the sequence with this index.
    cSkelSequence* get(int index);
    // Descriptive name: Returns the number of sequences in the list.
    int getCount();
    void func_00203BD8(cSkelSequence* node);
    // Descriptive name: Removes every sequence from the list.
    void clear();

    /* 0x00 */ cSkelSequence Head;
    /* 0x38 */ cSkelSequence Tail;
};

#endif
