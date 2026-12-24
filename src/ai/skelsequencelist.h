#ifndef AI_SKELSEQUENCELIST_H
#define AI_SKELSEQUENCELIST_H

// Descriptive file name. Not in ai/skelsequence.h: that header's inline functions are all written in
// animation/skelsequence (#pragma interface), and retail has cSkelSequence's constructor there but not the list's.

#include "ai/skelsequence.h"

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

#endif /* AI_SKELSEQUENCELIST_H */
