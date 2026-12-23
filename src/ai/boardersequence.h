#ifndef AI_BOARDERSEQUENCE_H
#define AI_BOARDERSEQUENCE_H

#include "ai/skelsequence.h"
#include "ai/animbank.h"

// Replay state occupies 0x40 bytes. Offsets below are relative to cBoarderSequence.
class cBoarderSequenceState {
public:
    /* 0x38 */ int Size;
    /* 0x3C */ int Marker;
    /* 0x40 */ int Id;
    /* 0x44 */ int Count;
    /* 0x48 */ float Frames[3];
    /* 0x54 */ float Weights[3];
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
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
    void func_00159B50();
    void func_00159BA8(int index, tSequenceAnim* anim);
    void func_00159BB8(int index, int animation);
    void func_00159D88(int frames);
    void func_00159E38(int frames);
    float func_00159E80();
    void func_0015A030(float delta);
    void func_0015A330(int frames);
    // Descriptive name: inlined by func_0015A030 and in the rider's sequences (tu_0015F060).
    bool hasEnded() const { return Frames[0] >= Animations[0]->Frames->Count - 1; }

    /* 0x78 */ tSequenceAnim* Animations[3];
    /* 0x84 */ tAnimKey Keys[3];
};

#endif
