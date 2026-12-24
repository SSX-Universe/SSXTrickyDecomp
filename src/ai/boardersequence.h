#ifndef AI_BOARDERSEQUENCE_H
#define AI_BOARDERSEQUENCE_H

// The inline functions have out-of-line copies in ai/boardersequence (#pragma implementation in the .cpp), in the
// reverse of the declaration order.
#pragma interface

#include "ai/skelsequence.h"
#include "ai/animbank.h"
#include "replay/recordheader.h"

// Replay state occupies 0x40 bytes. Offsets below are relative to cBoarderSequence.
class cBoarderSequenceState : public cReplayRecordHeader { // the header is at 0x38
public:
    /* 0x40 */ int Id;
    /* 0x44 */ int Count;
    /* 0x48 */ float Frames[3];
    /* 0x54 */ float Weights[3];
    /* 0x60 */ int Unknown60;
    /* 0x64 */ bool Unknown64;
    /* 0x68 */ int Unknown68;
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ float Unknown70;
    /* 0x74 */ unsigned char Flags74;
    /* 0x75 */ unsigned char Flags75;
    /* 0x76 */ unsigned char Flags76;
    /* 0x77 */ unsigned char SoundFlags;
};

class cBoarderSequence : public cSkelSequence, public cBoarderSequenceState {
public:
    cBoarderSequence();
    virtual void unknownSlot0();
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    // Descriptive name: forgets the sequence's animations.
    void reset();
    // Descriptive name: puts an animation in a slot.
    void setAnim(int index, tSequenceAnim* anim);
    // Descriptive name: puts an animation in a slot, unless it is there already.
    void setAnimID(int index, int animation);
    // Descriptive name: makes the sequence fade out in a number of frames, or in those it has left.
    void fadeOut(int frames);
    // Descriptive name: makes the sequence fade in in a number of frames.
    void fadeIn(int frames);
    // Descriptive name: how much of the sequence has played, from 0 to 1.
    float getProgress();
    // Descriptive name: moves the sequence on and notes the marks and sounds it passes.
    void updateFrames(float delta);
    // Descriptive name: sets where before its end the sequence starts to fade out.
    void setFadeOutFrame(int frames);
    // Descriptive name: returns the animation in a slot.
    tSequenceAnim* getAnim(int index) const { return Animations[index]; }
    // Descriptive name: returns the animation in a slot.
    tSequenceAnim* getAnim(int index) { return Animations[index]; }
    // Descriptive name: returns how many animations are mixed.
    int getCount() const { return Count; }
    // Descriptive name: returns the frame an animation is at.
    float getFrame(int index) const { return Frames[index]; }
    // Descriptive name: returns the weight of an animation.
    float getWeight(int index) const { return Weights[index]; }
    // Descriptive name: returns the sequence's id.
    int getId() const { return Id; }
    // Descriptive name: returns the frame of one of the first animation's marks.
    unsigned short getMark(int index) const { return Animations[0]->Frames->Marks[index]; }
    int func_0015AB68(int index) const { return Animations[0]->Frames->Unknown1C[index]; }
    // Descriptive name: returns the number of frames of the first animation.
    int getNumFrames() const { return Animations[0]->Frames->Count; }
    int func_0015AB50() const { return Unknown68; }
    int func_0015AB48() const { return Unknown64; }
    // Descriptive name: inlined by updateFrames and in the rider's sequences (ai/boarderanim).
    bool hasEnded() const { return Frames[0] >= Animations[0]->Frames->Count - 1; }
    // Descriptive name: whether the sequence has passed a mark.
    int isEventSet(int index) const { return (Flags74 >> index) & 1; }
    // Descriptive name: whether the sequence passed a mark in this frame.
    int isEventJustSet(int index) const { return (Flags75 >> index) & 1; }
    int func_0015AAD8(int index) const { return (Flags76 >> index) & 1; }
    int func_0015AAC8(int index) const { return (SoundFlags >> index) & 1; }
    // Descriptive name: sets how many animations are mixed.
    void setCount(int count) { Count = count; }
    // Descriptive name: moves an animation to a frame, not before the first.
    void setFrame(int index, float frame) { Frames[index] = frame < 0.0f ? 0.0f : frame; }
    // Goes to a part of the animation from 0 to 1.
    // Descriptive name: moves an animation to a part of its length, from 0 to 1.
    void setProgress(int index, float part) { Frames[index] = part * (Animations[index]->Frames->Count - 1); }
    // Descriptive name: sets the weight of an animation.
    void setWeight(int index, float weight) { Weights[index] = weight; }
    // Descriptive name: sets the sequence's id.
    void setId(int id) { Id = id; }
    void func_0015AA38(int value) { Unknown68 = value; }
    void func_0015AA30(bool value) { Unknown64 = value; }
    void func_0015AA28(int value) { Unknown60 = value; }
    void func_0015AA18() { Unknown60 = -1; }

    /* 0x78 */ tSequenceAnim* Animations[3];
    /* 0x84 */ tAnimKey Keys[3];
};

#endif
